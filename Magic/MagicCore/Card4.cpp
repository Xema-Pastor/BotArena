#include "stdafx.h"
#include <map>

#define new DEBUG_NEW

//____________________________________________________________________________
//
CPlaneswalkerCard::CPlaneswalkerCard(CGame* pGame, LPCTSTR strCardName, UINT uID,
					  LPCTSTR strCostText, 
					  const PlaneswalkerType& subtype, int nLoyaltyCounter,
					  CardType cardType, 
					  AbilityType abilityType,
					  LPCTSTR strLoyaltyCounter)
	: CInPlaySpellCard(pGame, strCardName, cardType, uID, strCostText, abilityType)
	, m_Subtype(subtype)
	, m_pLoyaltyCounter(GetCounterContainer()->GetCounter(strLoyaltyCounter))
	, m_nLoyaltyCounter(nLoyaltyCounter)
	, m_bTurnAbilityUsed(FALSE)
{
	GetCounterContainer()->ScheduleCounter(strLoyaltyCounter, m_nLoyaltyCounter, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(
				m_pUntapAbility,
				CPlayableIfTrait::PlayableCallback(
				this, &CPlaneswalkerCard::CanPlay)));
				this->GetSpells().GetAt(0)->Add(cpTrait.GetPointer());
}

CPlaneswalkerCard::~CPlaneswalkerCard()
{
}

const PlaneswalkerType& CPlaneswalkerCard::GetSubtype() const
{
	return m_Subtype;
}

Counter* CPlaneswalkerCard::GetLoyaltyCounter()
{
	return m_pLoyaltyCounter;
}

const Counter* CPlaneswalkerCard::GetLoyaltyCounter() const
{
	return m_pLoyaltyCounter;
}

void CPlaneswalkerCard::AddAbility(CAbility* pAbility)
{
	counted_ptr<CPlaneswalkerTrait> cpTrait(::CreateObject<CPlaneswalkerTrait>(pAbility));

	pAbility->Add(cpTrait.GetPointer());	
	pAbility->SetAbilityType((pAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);

	__super::AddAbility(pAbility);
}

int CPlaneswalkerCard::GetScore() const
{
	int nScore = __super::GetScore();

	/*
		For each loyalty counter: +600
	*/

	if (m_pGame && (!m_pGame->IsThinking() ||
		m_pGame->IsCardVisible(this)))
	{
		int nLoyaltyCounter = m_pLoyaltyCounter->GetCount();
		nScore += nLoyaltyCounter * 600;
	}

	return nScore;
}

void CPlaneswalkerCard::Move(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement, BOOL can_dredge)
{

	if (GetIsAlsoA() &&  (moveType == MoveType::Destroy || moveType == MoveType::DestroyWithoutRegeneration))
	{
		if ((GetController()->GetPlayerEffect().HasPlayerEffect(PlayerEffectType::IndestructibleCreatures) || GetController()->GetPlayerEffect().HasPlayerEffect(PlayerEffectType::IndestructiblePermanents) || GetIsAlsoA()->GetCardKeyword()->HasIndestructible()) && GetIsAlsoA()->GetCardType().IsCreature())
		return;
	}

	__super::Move(pToZone, pByPlayer, moveType, cardPlacement, can_dredge);

	// Check for other planeswalker cards
	if (IsInplay())
		m_pGame->AddStatebasedHint(CGame::StatebasedHint::PlaneswalkerCards);	
}

void CPlaneswalkerCard::ResetTurnPropertiesNoFlag()
{
	__super::ResetTurnPropertiesNoFlag();

	m_bTurnAbilityUsed = FALSE;
}

void CPlaneswalkerCard::ResetTurnProperties()
{
	__super::ResetTurnProperties();

	m_bTurnAbilityUsed = FALSE;
}

BOOL CPlaneswalkerCard::CanPlay(BOOL bIncludeTricks)
{
	if (!GetCardType().IsPlaneswalker())	// (a battle)
		return TRUE;

	if (!GetController()->IsComputer()) return true;

	CCardFilter cardfilter(new PlaneswalkerTypeComparer(m_Subtype));
	return cardfilter.CountIncluded(GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) == 0;
}

//____________________________________________________________________________
//
CBattleCard::CBattleCard(CGame* pGame, LPCTSTR strCardName, UINT uID, LPCTSTR strCostText, int nDefense, CardType battleType)
	: CPlaneswalkerCard(pGame, strCardName, uID, strCostText, PlaneswalkerType::Null, nDefense,
		CardType::Battle | battleType, AbilityType::Creature, DEFENSE_COUNTER)
	, m_nProtector(-1)
{
}

int CBattleCard::GetDefense() const
{
	return m_pLoyaltyCounter->GetCount();
}

BOOL CBattleCard::IsSiege() const
{
	return (GetCardType() & CardType::Siege).Any() ? TRUE : FALSE;
}

CPlayer* CBattleCard::GetProtector() const
{
	int nProtector = m_nProtector;
	if (!m_pGame || nProtector < 0 || nProtector >= m_pGame->GetPlayerCount())
		return NULL;
	return m_pGame->GetPlayer(nProtector);
}

void CBattleCard::SetProtector(const CPlayer* pPlayer)
{
	m_nProtector = -1;
	for (int ip = 0; ip < m_pGame->GetPlayerCount(); ++ip)
		if (m_pGame->GetPlayer(ip) == pPlayer)
			m_nProtector = ip;

	CPlayer* pProtector = GetProtector();
	if (pProtector && !m_pGame->IsThinking())
	{
		CString strMessage;
		strMessage.Format(_T("%s protects %s"), pProtector->GetPlayerName(), GetCardName());
		m_pGame->Message(strMessage, pProtector->IsComputer() ? m_pGame->GetComputerImage() : m_pGame->GetHumanImage(),
			MessageImportance::Normal);
	}
}

BOOL CBattleCard::CanBeProtectedBy(const CPlayer* pPlayer) const
{
	if (!pPlayer)
		return FALSE;
	if (IsSiege())
		return pPlayer != GetController();	// rule 310.11a
	return pPlayer == GetController();		// rule 310.8a
}

void CBattleCard::CheckProtector()
{
	if (GetZoneId() != ZoneId::Battlefield)
		return;
	if (CanBeProtectedBy(GetProtector()))
		return;
	// (a two-player game: a Siege is protected by the next player)
	SetProtector(IsSiege() ? m_pGame->GetNextPlayer(GetController()) : GetController());
}

void CBattleCard::OnSiegeDefeated()
{
	// (by default it's exiled; a set with Sieges overrides it)
	Move(GetOwner()->GetZoneById(ZoneId::Exile), NULL, MoveType::Others);
}

CPlayer* CBattleCard::GetDefendingPlayer() const
{
	CPlayer* pProtector = GetProtector();
	return pProtector ? pProtector : GetController();
}

void CBattleCard::AddAbility(CAbility* pAbility)
{
	// (no planeswalker trait: a battle has no loyalty abilities)
	CInPlaySpellCard::AddAbility(pAbility);
}

void CBattleCard::Move(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement, BOOL can_dredge)
{
	BOOL bWasInplay = IsInplay();

	__super::Move(pToZone, pByPlayer, moveType, cardPlacement, can_dredge);

	// The protector is chosen as it enters the battlefield (rule 310.8a)
	if (IsInplay() && !bWasInplay)
	{
		m_nProtector = -1;
		CheckProtector();
	}
}

//____________________________________________________________________________
//
CDoubleFacedPlaneswalkerCard::CDoubleFacedPlaneswalkerCard(CGame* pGame, LPCTSTR strCardName,  UINT uID,  LPCTSTR strCostText, const PlaneswalkerType& subtype, int nLoyaltyCounter,
										LPCTSTR nFlipCardName)
	: CPlaneswalkerCard(pGame, strCardName, uID, strCostText, subtype, nLoyaltyCounter)
	, m_strFlipCardName(nFlipCardName)
	, p_type(-1)
{
	SetDoubleNamed(TRUE);
}

void CDoubleFacedPlaneswalkerCard::Transform()
{
	GetOrientation()->IsSecondFaced() ? FirstFace() : SecondFace();
}

void CDoubleFacedPlaneswalkerCard::SecondFace()
{
	GetOrientation()->SecondFace();
	m_CardModifiers.ApplyTo(this);

	/*	for (int i = 0; i < GetAbilityCount(); ++i)
		{
			CAbility* pAbility = GetAbility(i);

			CEnchantment* pEnchantmentAbility = dynamic_cast<CEnchantment*>(GetAbility(i));
			if (!pEnchantmentAbility) 
				continue;
			if ( pEnchantmentAbility->GetAbilityName() == _T("First Face Enchantment"))
				pEnchantmentAbility->EndSecondaryEnchantment();

			if ( pEnchantmentAbility->GetAbilityName() == _T("Second Face Enchantment"))
				pEnchantmentAbility->StartSecondaryEnchantment();
		}*/
}

void CDoubleFacedPlaneswalkerCard::FirstFace()
{
	GetOrientation()->FirstFace();
	m_CardModifiers.RemoveFrom(this);

	/*	for (int i = 0; i < GetAbilityCount(); ++i)
		{
			CAbility* pAbility = GetAbility(i);

			CEnchantment* pEnchantmentAbility = dynamic_cast<CEnchantment*>(GetAbility(i));
			if (!pEnchantmentAbility) 
				continue;
			if ( pEnchantmentAbility->GetAbilityName() == _T("First Face Enchantment"))
				pEnchantmentAbility->StartSecondaryEnchantment();

			if ( pEnchantmentAbility->GetAbilityName() == _T("Second Face Enchantment"))
				pEnchantmentAbility->EndSecondaryEnchantment();
		}*/
}

CString CDoubleFacedPlaneswalkerCard::GetCardName(BOOL bIncludeDetails) const
{
	if (GetOrientation()->IsSecondFaced()) return this->GetPrintedCardName() + __super::GetCardName(bIncludeDetails).Mid(__super::GetOriginalPrintedCardName().GetLength());
	return __super::GetCardName(bIncludeDetails);
}

void CDoubleFacedPlaneswalkerCard::Move(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement, BOOL can_dredge)
{
	ZoneId fromZoneId = GetZoneId();
	__super::Move(pToZone, pByPlayer, moveType, cardPlacement, can_dredge);

	if (fromZoneId == ZoneId::Battlefield && pToZone->GetZoneId() != ZoneId::Battlefield)
			m_CardModifiers.RemoveFrom(this);

	/*if (pFromZone->GetZoneId() != ZoneId::Battlefield&&  pToZone->GetZoneId() == ZoneId::Battlefield && GetOrientation()->IsSecondFaced())
	{
		for (int i = 0; i < GetAbilityCount(); ++i)
		{
			CAbility* pAbility = GetAbility(i);

			CEnchantment* pEnchantmentAbility = dynamic_cast<CEnchantment*>(GetAbility(i));
			if (!pEnchantmentAbility) 
				continue;
			if ( pEnchantmentAbility->GetAbilityName() == _T("First Face Enchantment"))
				pEnchantmentAbility->EndSecondaryEnchantment();

			if ( pEnchantmentAbility->GetAbilityName() == _T("Second Face Enchantment"))
				pEnchantmentAbility->StartSecondaryEnchantment();
		}
	}*/

	/*if (pFromZone->GetZoneId() != ZoneId::Battlefield&&  pToZone->GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
	{
		for (int i = 0; i < GetAbilityCount(); ++i)
		{
			CAbility* pAbility = GetAbility(i);

			CEnchantment* pEnchantmentAbility = dynamic_cast<CEnchantment*>(GetAbility(i));
			if (!pEnchantmentAbility) 
				continue;
			if ( pEnchantmentAbility->GetAbilityName() == _T("First Face Enchantment"))
				pEnchantmentAbility->StartSecondaryEnchantment();

			if ( pEnchantmentAbility->GetAbilityName() == _T("Second Face Enchantment"))
				pEnchantmentAbility->EndSecondaryEnchantment();
		}
	}*/
}

BOOL CDoubleFacedPlaneswalkerCard::CanPlaySecondFace(BOOL bIncludeTricks) const
{
	return (GetOrientation()->IsSecondFaced() && !m_bTurnAbilityUsed);
}

BOOL CDoubleFacedPlaneswalkerCard::CanPlayFirstFace(BOOL bIncludeTricks) const
{
	return (!GetOrientation()->IsSecondFaced() && !m_bTurnAbilityUsed);
}

CString CDoubleFacedPlaneswalkerCard::GetPrintedCardName() const
{
	if (GetOrientation()->IsSecondFaced()) return m_strFlipCardName; 
	return __super::GetPrintedCardName();
}

CString CDoubleFacedPlaneswalkerCard::GetSecondPrintedCardName() const
{
	return m_strFlipCardName; 
}

DWORD CDoubleFacedPlaneswalkerCard::GetConvertedManaCost() const
{
	// Current rules: the mana value of a transforming double-faced permanent with its back face up is calculated
	// from the mana cost of its front face (the back face itself has no mana cost, see GetManaCost)
	return __super::GetConvertedManaCost();
}

DWORD CDoubleFacedPlaneswalkerCard::GetManaCost(CManaCostBase::Color manaCost, BOOL bMax)
{
	if (GetOrientation()->IsSecondFaced())
		return 0;
	return __super::GetManaCost(manaCost, bMax);
}

//____________________________________________________________________________
//
CPlaneswalkerTransformCreatureCard::CPlaneswalkerTransformCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType,
	const CreatureType& creatureType, UINT uID, LPCTSTR strCostText, Power nPower, Life nToughness, LPCTSTR strBackName)
	: CCreatureCard(pGame, strCardName, cardType, creatureType, uID, strCostText, nPower, nToughness)
	, m_strBackName(strBackName)
{
}

CTransformedPlaneswalkerCard* CPlaneswalkerTransformCreatureCard::ExileAndReturnTransformed(const CPlayer* pByPlayer)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return NULL;

	CPlayer* pOwner = GetOwner();
	Move(pOwner->GetZoneById(ZoneId::Exile), pByPlayer, MoveType::Others);
	if (GetZoneId() != ZoneId::Exile)
		return NULL;

	// The back face's entry follows the front face's one in the .rc
	counted_ptr<CCard> cpBack(CCardFactory::GetInstance()->CreateCard(m_pGame, m_strBackName, GetImageID() + 1));
	CTransformedPlaneswalkerCard* pBack = dynamic_cast<CTransformedPlaneswalkerCard*>(cpBack.GetPointer());
	if (!pBack)
		return NULL;

	pBack->SetFrontFace(this);
	pOwner->GetZoneById(ZoneId::_Tokens)->AddCard(pBack);
	pBack->Move(pOwner->GetZoneById(ZoneId::Battlefield), pOwner, MoveType::Others);
	return pBack;
}

//____________________________________________________________________________
//
CTransformedPlaneswalkerCard::CTransformedPlaneswalkerCard(CGame* pGame, LPCTSTR strCardName, UINT uID, const PlaneswalkerType& subtype,
	int nLoyaltyCounter, CardType colors)
	: CPlaneswalkerCard(pGame, strCardName, uID, _T(""), subtype, nLoyaltyCounter, CardType::Planeswalker | CardType::Legendary)
	, m_pFrontFace(NULL)
	, m_nManaValue(-1)
{
	// The color indicator of the back face
	AddCardType(colors, CardType::_ColorMask);

	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(
			m_pUntapAbility,
			CPlayableIfTrait::PlayableCallback(this, &CTransformedPlaneswalkerCard::CanCast)));
	GetSpells().GetAt(0)->Add(cpTrait.GetPointer());
}

// The mana value of a transformed permanent is that of its front face (rule 712.8e)
DWORD CTransformedPlaneswalkerCard::GetConvertedManaCost() const
{
	if (m_nManaValue >= 0)
		return (DWORD)m_nManaValue;
	return m_pFrontFace ? m_pFrontFace->GetConvertedManaCost() : 0;
}

void CTransformedPlaneswalkerCard::Move(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement, BOOL can_dredge)
{
	ZoneId toZoneId = pToZone->GetZoneId();

	// Leaving the battlefield to a public or hidden zone: the card that moves is the creature card in exile
	if (m_pFrontFace && GetZoneId() == ZoneId::Battlefield &&
		(toZoneId == ZoneId::Hand || toZoneId == ZoneId::Library || toZoneId == ZoneId::Graveyard || toZoneId == ZoneId::Exile))
	{
		CCard* pFrontFace = m_pFrontFace;
		m_pFrontFace = NULL;

		__super::Move(GetOwner()->GetZoneById(ZoneId::_Tokens), pByPlayer, moveType, cardPlacement, can_dredge);

		if (pFrontFace->GetZoneId() == ZoneId::Exile && toZoneId != ZoneId::Exile)
			pFrontFace->Move(pFrontFace->GetOwner()->GetZoneById(toZoneId), pByPlayer, moveType, cardPlacement, can_dredge);
		return;
	}

	__super::Move(pToZone, pByPlayer, moveType, cardPlacement, can_dredge);
}

//____________________________________________________________________________
//
CMdfcBackFaceCreatureCard::CMdfcBackFaceCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType,
	const CreatureType& creatureType, UINT uID, Power nPower, Life nToughness, CardType colors)
	: CCreatureCard(pGame, strCardName, cardType, creatureType, uID, _T(""), nPower, nToughness)
	, m_pFrontFace(NULL)
	, m_nManaValue(0)
{
	// The colors of the back face (it has no mana cost of its own here)
	AddCardType(colors, CardType::_ColorMask);

	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(
			GetSpells().GetAt(0),
			CPlayableIfTrait::PlayableCallback(this, &CMdfcBackFaceCreatureCard::CanCast)));
	GetSpells().GetAt(0)->Add(cpTrait.GetPointer());
}

// The mana value of the back face of a modal double-faced card is its own (rule 712.8)
DWORD CMdfcBackFaceCreatureCard::GetConvertedManaCost() const
{
	return (DWORD)m_nManaValue;
}

void CMdfcBackFaceCreatureCard::Move(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement, BOOL can_dredge)
{
	ZoneId toZoneId = pToZone->GetZoneId();

	// Leaving the battlefield to a public or hidden zone: the card that moves is the card in exile (as
	// CTransformedPlaneswalkerCard)
	if (m_pFrontFace && GetZoneId() == ZoneId::Battlefield &&
		(toZoneId == ZoneId::Hand || toZoneId == ZoneId::Library || toZoneId == ZoneId::Graveyard || toZoneId == ZoneId::Exile))
	{
		CCard* pFrontFace = m_pFrontFace;
		m_pFrontFace = NULL;

		__super::Move(GetOwner()->GetZoneById(ZoneId::_Tokens), pByPlayer, moveType, cardPlacement, can_dredge);

		if (pFrontFace->GetZoneId() == ZoneId::Exile && toZoneId != ZoneId::Exile)
			pFrontFace->Move(pFrontFace->GetOwner()->GetZoneById(toZoneId), pByPlayer, moveType, cardPlacement, can_dredge);
		return;
	}

	__super::Move(pToZone, pByPlayer, moveType, cardPlacement, can_dredge);
}

//____________________________________________________________________________
//
// Every adventurer card registers its Adventure support here (see Find)
static std::map<const CCard*, CAdventureSupport*>& GetAdventureSupports()
{
	static std::map<const CCard*, CAdventureSupport*> adventureSupports;
	return adventureSupports;
}

CAdventureSupport::CAdventureSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_bOnAdventure(FALSE)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CAdventureSupport::OnZoneChanged))
	, m_cpRListener(VAR_NAME(m_cpRListener), ResolutionCompletedEventSource::Listener::EventCallback(this, &CAdventureSupport::OnAdventureResolved))
{
	GetAdventureSupports()[pCard] = this;
	pCard->GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
}

CAdventureSupport::~CAdventureSupport()
{
	std::map<const CCard*, CAdventureSupport*>::iterator it = GetAdventureSupports().find(m_pCard);
	if (it != GetAdventureSupports().end() && it->second == this)
		GetAdventureSupports().erase(it);
}

CAdventureSupport* CAdventureSupport::Find(const CCard* pCard)
{
	std::map<const CCard*, CAdventureSupport*>::const_iterator it = GetAdventureSupports().find(pCard);
	return it != GetAdventureSupports().end() ? it->second : NULL;
}

BOOL CAdventureSupport::IsAdventureSpell(const CAbility* pAbility)
{
	return pAbility && pAbility->GetAbilityName() == ADVENTURE_ABILITY_NAME;
}

void CAdventureSupport::SetAdventureSpell(CSpell* pSpell, LPCTSTR strName)
{
	m_strName = strName;

	// Cast only from the hand; if it resolves, the card is exiled (instead of going to the graveyard)
	pSpell->SetHandOnly();
	pSpell->SetMainSpell(FALSE);
	pSpell->SetAbilityName(ADVENTURE_ABILITY_NAME);
	pSpell->SetToZoneIfSuccess(ZoneId::Exile, TRUE);

	CString strText;
	strText.Format(_T("%s (Adventure). Casts"), strName);
	pSpell->SetAbilityText(strText);

	// The card is moved before the event (CSpell::OnResolutionCompleted), so it's already in exile
	pSpell->GetResolutionCompletedEventSource()->AddListener(m_cpRListener.GetPointer());
}

CSpell* CAdventureSupport::AddCastFromExileSpell(LPCTSTR strManaCost)
{
	// "You may cast this card from exile" (as Eternal Scourge in Eldritch Moon), only after its Adventure
	counted_ptr<CSpell> cpSpell(
		::CreateObject<CSpell>(m_pCard, m_pCard->GetSpells().GetAt(0)->GetAbilityType(), strManaCost, TRUE));

	cpSpell->SetPlayableFrom(ZoneId::Exile);
	cpSpell->SetMainSpell(FALSE);
	cpSpell->SetAbilityText(_T("Casts from exile (after its Adventure)"));

	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(cpSpell.GetPointer(),
			CPlayableIfTrait::PlayableCallback(this, &CAdventureSupport::CanCastFromExile)));
	cpSpell->Add(cpTrait.GetPointer());

	m_pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

BOOL CAdventureSupport::IsOnAdventure() const
{
	return m_bOnAdventure && m_pCard->GetZoneId() == ZoneId::Exile;
}

BOOL CAdventureSupport::CanCastFromExile(BOOL bIncludeTricks)
{
	return IsOnAdventure();
}

void CAdventureSupport::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	// Any move ends the adventure (the resolution of the Adventure sets it again once the card is in exile)
	if (pCard == m_pCard)
		m_bOnAdventure = FALSE;
}

void CAdventureSupport::OnAdventureResolved(const CAbilityAction* pAction, BOOL bResult)
{
	if (bResult && m_pCard->GetZoneId() == ZoneId::Exile)
		m_bOnAdventure = TRUE;
}

//____________________________________________________________________________
//
// Every card with escape registers its Escape support here (see Find)
static std::map<const CCard*, CEscapeSupport*>& GetEscapeSupports()
{
	static std::map<const CCard*, CEscapeSupport*> escapeSupports;
	return escapeSupports;
}

CEscapeSupport::CEscapeSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_OtherCardsFilter(_T("another card"), _T("other cards"), new NegateCardComparer(new SpecificCardComparer(pCard)))
	, m_nEscapeCounters(0)
	, m_bCastFromGraveyard(FALSE)
	, m_bEscaped(FALSE)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CEscapeSupport::OnZoneChanged))
{
	GetEscapeSupports()[pCard] = this;
	pCard->GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
}

CEscapeSupport::~CEscapeSupport()
{
	std::map<const CCard*, CEscapeSupport*>::iterator it = GetEscapeSupports().find(m_pCard);
	if (it != GetEscapeSupports().end() && it->second == this)
		GetEscapeSupports().erase(it);
}

CEscapeSupport* CEscapeSupport::Find(const CCard* pCard)
{
	std::map<const CCard*, CEscapeSupport*>::const_iterator it = GetEscapeSupports().find(pCard);
	return it != GetEscapeSupports().end() ? it->second : NULL;
}

BOOL CEscapeSupport::IsEscapeSpell(const CAbility* pAbility)
{
	return pAbility && pAbility->GetAbilityName() == ESCAPE_ABILITY_NAME;
}

void CEscapeSupport::SetEscapeSpell(CSpell* pSpell, int nExile)
{
	// Cast only from the graveyard (as Oathsworn Vampire in Rivals of Ixalan), exiling N other cards (as Bone Dragon)
	pSpell->SetGraveyardOnly();
	pSpell->SetMainSpell(FALSE);
	pSpell->SetAbilityName(ESCAPE_ABILITY_NAME);
	if (nExile > 0)
		pSpell->GetCost().AddExileGraveyardCardCost(nExile, &m_OtherCardsFilter);

	CString strText;
	strText.Format(_T("Escape (exile %d other cards from your graveyard). Casts"), nExile);
	pSpell->SetAbilityText(strText);
}

CSpell* CEscapeSupport::AddEscapeSpell(LPCTSTR strManaCost, int nExile)
{
	counted_ptr<CSpell> cpSpell(
		::CreateObject<CSpell>(m_pCard, m_pCard->GetSpells().GetAt(0)->GetAbilityType(), strManaCost, TRUE));
	SetEscapeSpell(cpSpell.GetPointer(), nExile);
	m_pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

BOOL CEscapeSupport::IsEscaped() const
{
	ZoneId zone = m_pCard->GetZoneId();
	if (zone == ZoneId::Stack)
		return m_bCastFromGraveyard;
	return m_bEscaped && zone == ZoneId::Battlefield;
}

void CEscapeSupport::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != m_pCard || !pFromZone || !pToZone)
		return;

	ZoneId from = pFromZone->GetZoneId();
	ZoneId to = pToZone->GetZoneId();

	if (to == ZoneId::Stack)
	{
		// Only a cast moves a card from the graveyard to the stack, and only the escape spell can be cast from there
		m_bCastFromGraveyard = (from == ZoneId::Graveyard);
		m_bEscaped = FALSE;
		return;
	}

	if (from == ZoneId::Stack && to == ZoneId::Battlefield)
	{
		m_bEscaped = m_bCastFromGraveyard;
		m_bCastFromGraveyard = FALSE;

		// "This permanent escapes with N +1/+1 counters on it."
		if (m_bEscaped && m_nEscapeCounters > 0)
			CCardCounterModifier(_T("+1/+1"), m_nEscapeCounters).ApplyTo(m_pCard);
		return;
	}

	// Any other move: it isn't an escaped permanent any more
	m_bCastFromGraveyard = FALSE;
	m_bEscaped = FALSE;
}

//____________________________________________________________________________
//
CDevotionGodSupport::CDevotionGodSupport(CCard* pCard, int nRequired, LPCTSTR strCreatureToken, UINT uCreatureTokenID,
	CManaCost::Color color)
	: m_pCard(pCard)
	, m_nRequired(nRequired)
	, m_strCreatureToken(strCreatureToken)
	, m_uCreatureTokenID(uCreatureTokenID)
	, m_Color1(color)
	, m_Color2(color)
	, m_bTwoColors(FALSE)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CDevotionGodSupport::OnZoneChanged))
{
	// The God's own moves: it becomes a creature when it enters (if the devotion is enough) and stops when it leaves
	pCard->GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// Whenever a permanent enters or leaves the battlefield, check the devotion (without the stack; the context function
	// does it and returns false)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDevotionGodSupport::SetMovedContext));
		pCard->AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::Battlefield, ZoneId::_AllZones));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDevotionGodSupport::SetMovedContext));
		pCard->AddAbility(cpAbility.GetPointer());
	}
}

CDevotionGodSupport::~CDevotionGodSupport()
{
}

int CDevotionGodSupport::GetDevotion() const
{
	CPlayer* pController = m_pCard->GetController();
	if (!pController)
		return 0;
	int nDevotion = pController->GetDevotion(m_Color1);
	if (m_bTwoColors)
	{
		nDevotion += pController->GetDevotion(m_Color2);

		// Each Altar of the Pantheon was counted for both colors: the combination is increased by one
		CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (pBattlefield->GetAt(i)->GetPrintedCardName() == _T("Altar of the Pantheon"))
				--nDevotion;
	}
	return nDevotion;
}

void CDevotionGodSupport::Update() const
{
	if (m_pCard->GetZoneId() != ZoneId::Battlefield)
	{
		RemoveCreature();
		return;
	}

	BOOL bCreature = GetDevotion() >= m_nRequired;
	if (bCreature && !m_apAnimate.get() && !m_pCard->GetIsAlsoA())
	{
		m_apAnimate.reset(new CCardIsAlsoAModifier(m_strCreatureToken, m_uCreatureTokenID, m_pCard->GetController()));
		m_apAnimate->ApplyTo(m_pCard);
	}
	else if (!bCreature)
		RemoveCreature();
}

void CDevotionGodSupport::RemoveCreature() const
{
	if (!m_apAnimate.get())
		return;
	if (m_pCard->GetIsAlsoA())
		m_apAnimate->RemoveFrom(m_pCard);
	m_apAnimate.reset();
}

bool CDevotionGodSupport::SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	Update();
	return false;
}

void CDevotionGodSupport::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != m_pCard || !pFromZone || !pToZone)
		return;

	if (pFromZone->GetZoneId() == ZoneId::Battlefield && pToZone->GetZoneId() != ZoneId::Battlefield)
		RemoveCreature();
	else if (pToZone->GetZoneId() == ZoneId::Battlefield)
		Update();
}

//____________________________________________________________________________
//
// Every modal double-faced card registers its support here (see Find)
static std::map<const CCard*, CModalDoubleFacedFaces*>& GetModalDoubleFacedSupports()
{
	static std::map<const CCard*, CModalDoubleFacedFaces*> supports;
	return supports;
}

CModalDoubleFacedFaces::CModalDoubleFacedFaces(CCard* pCard, LPCTSTR strBackName, CardType backType, int nBackManaValue)
	: m_pMdfcCard(pCard)
	, m_strBackName(strBackName)
	, m_nBackManaValue(nBackManaValue)
	, m_bSeparateBack(FALSE)
	, m_bBackFaceUp(FALSE)
	, m_cpMdfcListener(VAR_NAME(m_cpMdfcListener), CardMovementEventSource::Listener::EventCallback(this, &CModalDoubleFacedFaces::OnMdfcZoneChanged))
{
	// The back face replaces the whole type of the card (colors included)
	m_BackModifiers.Add(new CCardTypeModifier(backType, FALSE, CardType::_All));

	GetModalDoubleFacedSupports()[pCard] = this;
	pCard->GetMovedEventSource()->AddListener(m_cpMdfcListener.GetPointer());
}

CModalDoubleFacedFaces::~CModalDoubleFacedFaces()
{
	std::map<const CCard*, CModalDoubleFacedFaces*>::iterator it = GetModalDoubleFacedSupports().find(m_pMdfcCard);
	if (it != GetModalDoubleFacedSupports().end() && it->second == this)
		GetModalDoubleFacedSupports().erase(it);
}

CModalDoubleFacedFaces* CModalDoubleFacedFaces::Find(const CCard* pCard)
{
	std::map<const CCard*, CModalDoubleFacedFaces*>::const_iterator it = GetModalDoubleFacedSupports().find(pCard);
	return it != GetModalDoubleFacedSupports().end() ? it->second : NULL;
}

BOOL CModalDoubleFacedFaces::IsBackFaceUp() const
{
	return m_bBackFaceUp;
}

void CModalDoubleFacedFaces::TurnToBackFace()
{
	if (m_bBackFaceUp)
		return;

	m_bBackFaceUp = TRUE;
	m_pMdfcCard->GetOrientation()->SecondFace();
	m_BackModifiers.ApplyTo(m_pMdfcCard);
}

void CModalDoubleFacedFaces::TurnToFrontFace()
{
	if (!m_bBackFaceUp)
		return;

	m_bBackFaceUp = FALSE;
	m_BackModifiers.RemoveFrom(m_pMdfcCard);
	m_pMdfcCard->GetOrientation()->FirstFace();
}

BOOL CModalDoubleFacedFaces::CanPlayFrontFace(BOOL bIncludeTricks)
{
	return !m_bBackFaceUp;
}

BOOL CModalDoubleFacedFaces::CanPlayBackFace(BOOL bIncludeTricks)
{
	return m_bBackFaceUp;
}

void CModalDoubleFacedFaces::SetFace(CAbility* pAbility, BOOL bFrontFace)
{
	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(pAbility,
			CPlayableIfTrait::PlayableCallback(this,
				bFrontFace ? &CModalDoubleFacedFaces::CanPlayFrontFace : &CModalDoubleFacedFaces::CanPlayBackFace)));
	pAbility->Add(cpTrait.GetPointer());
}

CAbility* CModalDoubleFacedFaces::AddBackFaceLand(BOOL bTapped, int nLifeCost)
{
	counted_ptr<CBackFaceLandAbility> cpAbility(::CreateObject<CBackFaceLandAbility>(m_pMdfcCard, bTapped, nLifeCost));

	CString strText;
	if (nLifeCost > 0)
		strText.Format(_T("plays %s untapped, paying %d life"), (LPCTSTR)m_strBackName, nLifeCost);
	else if (bTapped)
		strText.Format(_T("plays %s tapped"), (LPCTSTR)m_strBackName);
	else
		strText.Format(_T("plays %s"), (LPCTSTR)m_strBackName);
	cpAbility->SetAbilityText(strText);

	m_pMdfcCard->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

CAbility* CModalDoubleFacedFaces::AddBackFaceManaAbility(LPCTSTR strMana)
{
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(m_pMdfcCard, _T(""), AbilityType::Activated, strMana));
	cpAbility->AddTapCost();
	SetFace(cpAbility.GetPointer(), FALSE);
	m_pMdfcCard->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

void CModalDoubleFacedFaces::SetBackFaceSpell(CSpell* pSpell)
{
	// Stack.cpp turns the card to its back face as it's put onto the stack with this ability name
	pSpell->SetAbilityName(MDFC_BACK_FACE_ABILITY_NAME);
	pSpell->SetMainSpell(FALSE);
}

BOOL CModalDoubleFacedFaces::EnterAsBackFaceObject(CZone* pToZone, const CPlayer* pByPlayer)
{
	if (!m_bSeparateBack || !m_bBackFaceUp || !pToZone || pToZone->GetZoneId() != ZoneId::Battlefield ||
		m_pMdfcCard->GetZoneId() == ZoneId::Battlefield)
		return FALSE;

	// The back face's entry follows the front face's one in the .rc (as CPlaneswalkerTransformCreatureCard)
	CGame* pGame = m_pMdfcCard->GetGame();
	counted_ptr<CCard> cpBack(CCardFactory::GetInstance()->CreateCard(pGame, m_strBackName, m_pMdfcCard->GetImageID() + 1));
	CCard* pBack = cpBack.GetPointer();
	CTransformedPlaneswalkerCard* pBackPlaneswalker = dynamic_cast<CTransformedPlaneswalkerCard*>(pBack);
	CMdfcBackFaceCreatureCard* pBackCreature = dynamic_cast<CMdfcBackFaceCreatureCard*>(pBack);
	if (!pBackPlaneswalker && !pBackCreature)
		return FALSE;

	CPlayer* pController = m_pMdfcCard->GetController();

	// The card waits in exile while the back face object is on the battlefield (it turns to its front face there)
	m_pMdfcCard->Move(m_pMdfcCard->GetOwner()->GetZoneById(ZoneId::Exile), pByPlayer, MoveType::Others);
	if (m_pMdfcCard->GetZoneId() != ZoneId::Exile)
		return TRUE;

	if (pBackPlaneswalker)
	{
		pBackPlaneswalker->SetFrontFace(m_pMdfcCard);
		pBackPlaneswalker->SetManaValue(m_nBackManaValue);
	}
	else
	{
		pBackCreature->SetFrontFace(m_pMdfcCard);
		pBackCreature->SetManaValue(m_nBackManaValue);
	}
	pController->GetZoneById(ZoneId::_Tokens)->AddCard(pBack);
	pBack->Move(pController->GetZoneById(ZoneId::Battlefield), pController, MoveType::Others);
	return TRUE;
}

void CModalDoubleFacedFaces::OnMdfcZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	// In every zone but the stack and the battlefield the card has only its front face (rule 712.8)
	if (pCard != m_pMdfcCard || !pToZone)
		return;
	if (!(pToZone->GetZoneId() & (ZoneId::Battlefield | ZoneId::Stack | ZoneId::_PhasedOut)).Any())
		TurnToFrontFace();
}

//____________________________________________________________________________
//
CBackFaceLandAbility::CBackFaceLandAbility(CCard* pCard, BOOL bTapped, int nLifeCost)
	: CLandAbility(pCard)
	, m_bTapped(bTapped)
	, m_nLifeCost(nLifeCost)
{
	SetAbilityName(_T("Play Back Face"));
}

BOOL CBackFaceLandAbility::IsPlayable(BOOL bIncludeTricks, BOOL bAssumeSufficientMana) const
{
	// Only as a land play in a main phase of its controller's turn, with an empty stack (not the flash exceptions of
	// CLandAbility)
	CPlayer* pPlayer = GetController();
	if (!pPlayer || pPlayer != m_pGame->GetActivePlayer())
		return FALSE;

	CNode* pNode = pPlayer->GetGraph()->GetCurrentNode();
	if (!pNode || pNode->GetNodeId() != NodeId::MainPhaseStep || m_pGame->GetStack().GetStackSize())
		return FALSE;

	if (m_nLifeCost > 0 && pPlayer->GetLife() < Life(m_nLifeCost))
		return FALSE;

	return __super::IsPlayable(bIncludeTricks, bAssumeSufficientMana);
}

BOOL CBackFaceLandAbility::ResolveImpl(const CAbilityAction* pAction)
{
	const CNonStackAbilityAction* pAction1 = (const CNonStackAbilityAction*)pAction;
	CPlayer* pController = const_cast<CPlayer*>(pAction1->GetController());

	if (m_nLifeCost > 0 && pController)
		CLifeModifier(Life(-m_nLifeCost), m_pCard, PreventableType::NotPreventable, DamageType::NotDealingDamage).ApplyTo(pController);

	// The back face is up as the card enters the battlefield
	CModalDoubleFacedFaces* pFaces = CModalDoubleFacedFaces::Find(m_pCard);
	if (pFaces)
		pFaces->TurnToBackFace();

	BOOL bResult = __super::ResolveImpl(pAction);

	if (m_bTapped && m_pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(m_pCard);
	return bResult;
}

//____________________________________________________________________________
//
// Every card with foretell registers its Foretell support here (see Find)
static std::map<const CCard*, CForetellSupport*>& GetForetellSupports()
{
	static std::map<const CCard*, CForetellSupport*> foretellSupports;
	return foretellSupports;
}

CForetellSupport::CForetellSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_bAbilityAdded(FALSE)
	, m_nForetoldTurn(-1)
	, m_bForetoldCard(FALSE)
	, m_bCastForetold(FALSE)
	, m_bForetoldPermanent(FALSE)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CForetellSupport::OnZoneChanged))
{
	GetForetellSupports()[pCard] = this;
	pCard->GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
}

CForetellSupport::~CForetellSupport()
{
	std::map<const CCard*, CForetellSupport*>::iterator it = GetForetellSupports().find(m_pCard);
	if (it != GetForetellSupports().end() && it->second == this)
		GetForetellSupports().erase(it);
}

CForetellSupport* CForetellSupport::Find(const CCard* pCard)
{
	std::map<const CCard*, CForetellSupport*>::const_iterator it = GetForetellSupports().find(pCard);
	return it != GetForetellSupports().end() ? it->second : NULL;
}

BOOL CForetellSupport::IsForetoldSpell(const CAbility* pAbility)
{
	return pAbility && pAbility->GetAbilityName() == FORETOLD_ABILITY_NAME;
}

int CForetellSupport::CountForetold(const CPlayer* pPlayer)
{
	if (!pPlayer)
		return 0;
	int nCount = 0;
	CZone* pExile = pPlayer->GetZoneById(ZoneId::Exile);
	for (int i = 0; i < pExile->GetSize(); ++i)
	{
		CForetellSupport* pForetell = Find(pExile->GetAt(i));
		if (pForetell && pForetell->IsForetoldCard())
			++nCount;
	}
	return nCount;
}

void CForetellSupport::AddForetellAbility()
{
	if (m_bAbilityAdded)
		return;
	m_bAbilityAdded = TRUE;

	// "During your turn, you may pay {2} and exile this card from your hand face down" (an activated ability from the hand, as
	// Tetzimoc in Rivals of Ixalan)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(m_pCard, _T("2")));
	cpAbility->SetPlayableFrom(ZoneId::Hand);
	cpAbility->SetAbilityName(FORETELL_ABILITY_NAME);
	cpAbility->SetAbilityText(_T("Foretell (exile it from your hand; cast it on a later turn for its foretell cost). Activates"));

	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(cpAbility.GetPointer(),
			CPlayableIfTrait::PlayableCallback(this, &CForetellSupport::CanForetell)));
	cpAbility->Add(cpTrait.GetPointer());

	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CForetellSupport::BeforeForetell));
	m_pCard->AddAbility(cpAbility.GetPointer());
}

void CForetellSupport::SetForetoldSpell(CSpell* pSpell)
{
	// Cast only from exile (as the cast from exile of the Adventures), on a later turn, while the card is foretold
	pSpell->SetPlayableFrom(ZoneId::Exile);
	pSpell->SetMainSpell(FALSE);
	pSpell->SetAbilityName(FORETOLD_ABILITY_NAME);
	pSpell->SetAbilityText(_T("Casts foretold (from exile, for its foretell cost)"));

	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(pSpell,
			CPlayableIfTrait::PlayableCallback(this, &CForetellSupport::CanCastForetold)));
	pSpell->Add(cpTrait.GetPointer());

	AddForetellAbility();
}

CSpell* CForetellSupport::AddForetoldSpell(LPCTSTR strManaCost)
{
	counted_ptr<CSpell> cpSpell(
		::CreateObject<CSpell>(m_pCard, m_pCard->GetSpells().GetAt(0)->GetAbilityType(), strManaCost, TRUE));
	SetForetoldSpell(cpSpell.GetPointer());
	m_pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

BOOL CForetellSupport::IsForetoldCard() const
{
	return m_bForetoldCard && m_pCard->GetZoneId() == ZoneId::Exile;
}

BOOL CForetellSupport::IsForetold() const
{
	ZoneId zone = m_pCard->GetZoneId();
	if (zone == ZoneId::Stack)
		return m_bCastForetold;
	return m_bForetoldPermanent && zone == ZoneId::Battlefield;
}

BOOL CForetellSupport::CanForetell(BOOL bIncludeTricks)
{
	// Only from the hand, during its owner's turn
	CPlayer* pController = m_pCard->GetController();
	return m_pCard->GetZoneId() == ZoneId::Hand && pController && pController == m_pCard->GetGame()->GetActivePlayer();
}

BOOL CForetellSupport::CanCastForetold(BOOL bIncludeTricks)
{
	// On a later turn than the one it was foretold
	return IsForetoldCard() && m_pCard->GetGame()->GetGameTurnNumber() != m_nForetoldTurn;
}

bool CForetellSupport::BeforeForetell(CAbilityAction* pAction)
{
	if (m_pCard->GetZoneId() != ZoneId::Hand)
		return true;

	m_pCard->Move(m_pCard->GetOwner()->GetZoneById(ZoneId::Exile), pAction->GetController(), MoveType::Others);
	if (m_pCard->GetZoneId() != ZoneId::Exile)
		return true;

	// The move cleared the flags (OnZoneChanged): it's foretold now
	m_bForetoldCard = TRUE;
	m_nForetoldTurn = m_pCard->GetGame()->GetGameTurnNumber();

	// "Whenever you foretell a card"
	CSpecialEffectModifier foretellEffect(m_pCard, FORETELL_TRIGGER_ID);
	foretellEffect.ApplyTo(m_pCard);
	return true;
}

void CForetellSupport::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != m_pCard || !pFromZone || !pToZone)
		return;

	ZoneId from = pFromZone->GetZoneId();
	ZoneId to = pToZone->GetZoneId();

	if (to == ZoneId::Stack)
	{
		// Only the foretold spell can be cast from exile while the card is foretold
		m_bCastForetold = (from == ZoneId::Exile && m_bForetoldCard);
		m_bForetoldCard = FALSE;
		m_bForetoldPermanent = FALSE;
		return;
	}

	if (from == ZoneId::Stack && to == ZoneId::Battlefield)
	{
		m_bForetoldPermanent = m_bCastForetold;
		m_bCastForetold = FALSE;
		return;
	}

	// Any other move: it isn't foretold any more (BeforeForetell sets it again once the card is in exile)
	m_bForetoldCard = FALSE;
	m_bCastForetold = FALSE;
	m_bForetoldPermanent = FALSE;
}

//____________________________________________________________________________
//
// Every card with boast registers its Boast support here (see Find)
static std::map<const CCard*, CBoastSupport*>& GetBoastSupports()
{
	static std::map<const CCard*, CBoastSupport*> boastSupports;
	return boastSupports;
}

CBoastSupport::CBoastSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_nBoastTurn(-1)
	, m_nBoastCount(0)
{
	GetBoastSupports()[pCard] = this;
}

CBoastSupport::~CBoastSupport()
{
	std::map<const CCard*, CBoastSupport*>::iterator it = GetBoastSupports().find(m_pCard);
	if (it != GetBoastSupports().end() && it->second == this)
		GetBoastSupports().erase(it);
}

CBoastSupport* CBoastSupport::Find(const CCard* pCard)
{
	std::map<const CCard*, CBoastSupport*>::const_iterator it = GetBoastSupports().find(pCard);
	return it != GetBoastSupports().end() ? it->second : NULL;
}

BOOL CBoastSupport::IsBoastAbility(const CAbility* pAbility)
{
	return pAbility && pAbility->GetAbilityName() == BOAST_ABILITY_NAME;
}

void CBoastSupport::SetBoastAbility(CAbility* pAbility)
{
	pAbility->SetAbilityName(BOAST_ABILITY_NAME);

	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(pAbility,
			CPlayableIfTrait::PlayableCallback(this, &CBoastSupport::CanBoast)));
	pAbility->Add(cpTrait.GetPointer());
}

void CBoastSupport::OnBoastActivated()
{
	int nTurn = m_pCard->GetGame()->GetGameTurnNumber();
	if (m_nBoastTurn != nTurn)
	{
		m_nBoastTurn = nTurn;
		m_nBoastCount = 0;
	}
	++m_nBoastCount;

	// "Whenever you activate a boast ability"
	CSpecialEffectModifier boastEffect(m_pCard, BOAST_TRIGGER_ID);
	boastEffect.ApplyTo(m_pCard);
}

int CBoastSupport::GetBoastLimit() const
{
	// "Creatures you control can boast twice during each of your turns rather than once." (Birgi, God of Storytelling)
	CPlayer* pController = m_pCard->GetController();
	if (!pController || pController != m_pCard->GetGame()->GetActivePlayer())
		return 1;

	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetPrintedCardName() == _T("Birgi, God of Storytelling"))
			return 2;
	return 1;
}

BOOL CBoastSupport::CanBoast(BOOL bIncludeTricks)
{
	// Only if this creature attacked this turn, and only once each turn (twice with Birgi)
	if (m_pCard->GetZoneId() != ZoneId::Battlefield || !m_pCard->GetCardType().IsCreature())
		return FALSE;

	const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(m_pCard);
	if (!pCreature || !pCreature->AttackedThisTurn())
		return FALSE;

	int nCount = (m_nBoastTurn == m_pCard->GetGame()->GetGameTurnNumber()) ? m_nBoastCount : 0;
	return nCount < GetBoastLimit();
}

//____________________________________________________________________________
//
// Every card with ward registers its Ward support here (see Find)
static std::map<const CCard*, CWardSupport*>& GetWardSupports()
{
	static std::map<const CCard*, CWardSupport*> wardSupports;
	return wardSupports;
}

// The permanent a ward protects (the card with the ward, or the creature its Aura enchants)
struct WardProtectedCardComparer : public CardComparer
{
	WardProtectedCardComparer(const CWardSupport* pWard) : m_pWard(pWard) {}

	virtual bool operator()(const CCard* pCard) const
	{
		return pCard && pCard == m_pWard->GetProtectedCard();
	}

	virtual WardProtectedCardComparer* Clone() const
	{
		return new WardProtectedCardComparer(m_pWard);
	}

protected:
	const CWardSupport* m_pWard;
};

CWardSupport::CWardSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_nLife(0)
	, m_nDiscardCount(0)
	, m_pDiscardFilter(NULL)
	, m_nSacrificeCount(0)
	, m_pSacrificeFilter(NULL)
	, m_bCreatureOnly(FALSE)
	, m_bEnchantedCreature(FALSE)
	, m_bFaceDownOnly(FALSE)
{
	GetWardSupports()[pCard] = this;

	// Whenever this permanent becomes the target of a spell or ability an opponent controls, counter that spell or ability
	// unless that player pays the ward cost
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
						   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, TRUE, TRUE));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new WardProtectedCardComparer(this));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWardSupport::SetTargetedContext));
	cpAbility->SetDenialSetupCallback(TriggeredAbility::DenialSetupCallback(this, &CWardSupport::SetupDenial));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CWardSupport::BeforeCounter));
	pCard->AddAbility(cpAbility.GetPointer());
}

CWardSupport::~CWardSupport()
{
	std::map<const CCard*, CWardSupport*>::iterator it = GetWardSupports().find(m_pCard);
	if (it != GetWardSupports().end() && it->second == this)
		GetWardSupports().erase(it);
}

CCard* CWardSupport::GetProtectedCard() const
{
	if (!m_bEnchantedCreature)
		return m_pCard;

	for (int i = 0; i < m_pCard->GetAbilityCount(); ++i)
	{
		CEnchant* pEnchant = dynamic_cast<CEnchant*>(m_pCard->GetAbility(i));
		if (pEnchant)
			return pEnchant->GetEnchantedOnCard();
	}
	return NULL;
}

CWardSupport* CWardSupport::Find(const CCard* pCard)
{
	std::map<const CCard*, CWardSupport*>::const_iterator it = GetWardSupports().find(pCard);
	return it != GetWardSupports().end() ? it->second : NULL;
}

const CStackAbilityAction* CWardSupport::FindStackAction(CGame* pGame, int nActionID)
{
	CStack& stack = pGame->GetStack();
	for (int i = 0; i < stack.GetStackSize(); ++i)
	{
		const CStackAbilityAction* pStackAction = stack.GetStackAction(i).GetPointer();
		if (pStackAction && pStackAction->GetActionID() == nActionID)
			return pStackAction;
	}
	return NULL;
}

BOOL CWardSupport::TargetsCard(const CStackAbilityAction* pAction, const CCard* pCard)
{
	if (!pAction || !pCard)
		return FALSE;

	if (pAction->IsTargeting())
	{
		const CTargetActionCommon* pTargetAction = dynamic_cast<const CTargetActionCommon*>(pAction);
		return pTargetAction && pTargetAction->GetTargetGroup().HasSubject(pCard);
	}

	if (pAction->IsDoubleTargeting())
	{
		const CDoubleTargetActionCommon* pTargetAction = dynamic_cast<const CDoubleTargetActionCommon*>(pAction);
		return pTargetAction &&
			(pTargetAction->GetTargetGroup1().HasSubject(pCard) || pTargetAction->GetTargetGroup2().HasSubject(pCard));
	}

	return FALSE;
}

// The ward trigger: the top of the stack is a spell or ability of an opponent that targets this permanent. (When a
// targeted triggered ability selects its targets, the event is fired before it is put on the stack, and it is fired
// again from CStack::AddAction: only the second one is used.)
bool CWardSupport::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pByPlayer) const
{
	CCard* pProtected = GetProtectedCard();
	if (!pProtected || !pByPlayer || m_pCard->GetZoneId() != ZoneId::Battlefield || pProtected->GetZoneId() != ZoneId::Battlefield)
		return false;

	// (an opponent of the controller of the protected permanent)
	if (pByPlayer == pProtected->GetController())
		return false;

	if (m_bCreatureOnly && !pProtected->GetCardType().IsCreature() && !pProtected->GetIsAlsoA())
		return false;

	if (m_bFaceDownOnly && !pProtected->GetOrientation()->IsMorphed())
		return false;

	CStack& stack = m_pCard->GetGame()->GetStack();
	if (!stack.GetStackSize())
		return false;

	const CStackAbilityAction* pTopAction = stack.GetTopAction();
	if (!pTopAction || pTopAction->GetController() != pByPlayer || !TargetsCard(pTopAction, pProtected))
		return false;

	triggerContext.nValue1 = (DWORD)pTopAction->GetActionID();
	return true;
}

// When the ward trigger is put on the stack: its denial cost is the ward cost, and only the targeting player can pay it
void CWardSupport::SetupDenial(CTriggeredAbility<>::TriggeredActionType* pAction)
{
	const CStackAbilityAction* pTargetingAction = FindStackAction(m_pCard->GetGame(), (int)pAction->GetTriggerContext().nValue1);
	if (!pTargetingAction)
	{
		pAction->SetCanBeDenied(FALSE);
		return;
	}

	CPlayer* pPayer = pTargetingAction->GetController();
	CCard* pSource = pTargetingAction->GetAbility()->GetCard();	// controlled by the payer: the life cost is paid by its controller

	pAction->SetDenialPlayer(pPayer);

	CCost& cost = pAction->GetDenialCost();
	if (!m_strManaCost.IsEmpty())
		cost.SetManaCost(m_strManaCost);
	if (m_nLife > 0)
		cost.SetPlayerLifeCost(pSource, Life(-m_nLife));
	if (m_nDiscardCount > 0 && m_pDiscardFilter)
		cost.AddDiscardCardCost(m_nDiscardCount, m_pDiscardFilter);
	if (m_nSacrificeCount > 0 && m_pSacrificeFilter)
		cost.AddSacrificeCardCost(m_nSacrificeCount, m_pSacrificeFilter);
	if (!m_CostCallback.empty())
		m_CostCallback(cost, m_pCard, pPayer);
}

// The ward cost wasn't paid: counter the spell or ability (if it's still on the stack)
bool CWardSupport::BeforeCounter(CTriggeredAbility<>::TriggeredActionType* pAction)
{
	CGame* pGame = m_pCard->GetGame();
	int nActionID = (int)pAction->GetTriggerContext().nValue1;

	const CStackAbilityAction* pTargetingAction = FindStackAction(pGame, nActionID);
	if (!pTargetingAction)
		return true;

	CStack& stack = pGame->GetStack();
	CPlayer* pController = pAction->GetController();

	if (pTargetingAction->IsSpell())
	{
		CCard* pSpell = pTargetingAction->GetAbility()->GetCard();
		if (stack.CanCounterSpell(pController, pSpell, TRUE, ZoneId::Graveyard, CardPlacement::Top))
			stack.CounterSpell(pController, pSpell, TRUE, ZoneId::Graveyard, CardPlacement::Top);
		return true;
	}

	// An activated or triggered ability (as Stifle)
	for (int i = 0; i < stack.GetStackSize(); ++i)
		if (stack.GetStackAction(i)->GetActionID() == nActionID)
		{
			stack.RemoveActionAt(i);
			pGame->AddStatebasedHint(CGame::StatebasedHint::PhenomenonRemoval);
			break;
		}
	return true;
}

//____________________________________________________________________________
//
// Every dungeon card registers its support here (see Find)
static std::map<const CCard*, CDungeonSupport*>& GetDungeonSupports()
{
	static std::map<const CCard*, CDungeonSupport*> dungeonSupports;
	return dungeonSupports;
}

static void DungeonMessage(CPlayer* pPlayer, LPCTSTR strMessage)
{
	CGame* pGame = pPlayer->GetGame();
	if (pGame->IsThinking())
		return;

	pGame->Message(
		strMessage,
		pPlayer->IsComputer() ? pGame->GetComputerImage() : pGame->GetHumanImage(),
		MessageImportance::High
		);
}

CDungeonSupport::CDungeonSupport(CCard* pDungeon, int nDungeonId)
	: m_pDungeon(pDungeon)
	, m_nDungeonId(nDungeonId)
	, m_nRoom(-1)
{
	GetDungeonSupports()[pDungeon] = this;
}

CDungeonSupport::~CDungeonSupport()
{
	std::map<const CCard*, CDungeonSupport*>::iterator it = GetDungeonSupports().find(m_pDungeon);
	if (it != GetDungeonSupports().end() && it->second == this)
		GetDungeonSupports().erase(it);
}

CDungeonSupport* CDungeonSupport::Find(const CCard* pCard)
{
	std::map<const CCard*, CDungeonSupport*>::const_iterator it = GetDungeonSupports().find(pCard);
	return it != GetDungeonSupports().end() ? it->second : NULL;
}

void CDungeonSupport::AddRoomAbility(CAbility* pAbility, int nRoom, LPCTSTR strName, int nNext1, int nNext2, CAbility::ResolutionStartedCallback callback)
{
	Room room;
	room.pAbility = pAbility;
	room.nRoom = nRoom;
	room.strName = strName;
	room.nNext1 = nNext1;
	room.nNext2 = nNext2;
	room.callback = callback;
	m_Rooms.push_back(room);
}

CAbility* CDungeonSupport::AddRoom(int nRoom, LPCTSTR strName, int nNext1, int nNext2, CAbility::ResolutionStartedCallback callback)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pDungeon));

	cpAbility->GetTrigger().SetTriggerIndex(DUNGEON_ROOM_TRIGGER_ID + nRoom);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(m_pDungeon));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::_Effects);
	cpAbility->SetPlayableFrom(ZoneId::_Effects);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDungeonSupport::OnRoomResolving));
	cpAbility->SetAbilityText(strName);

	m_pDungeon->AddAbility(cpAbility.GetPointer());
	AddRoomAbility(cpAbility.GetPointer(), nRoom, strName, nNext1, nNext2, callback);
	return cpAbility.GetPointer();
}

CTargeting* CDungeonSupport::AddRoomTarget(int nRoom, LPCTSTR strName, int nNext1, int nNext2, CAbility::ResolutionStartedCallback callback,
	Characteristic characteristic)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pDungeon));

	cpAbility->GetTrigger().SetTriggerIndex(DUNGEON_ROOM_TRIGGER_ID + nRoom);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(m_pDungeon));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::_Effects);
	cpAbility->SetPlayableFrom(ZoneId::_Effects);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDungeonSupport::OnRoomResolving));
	cpAbility->SetAbilityText(strName);

	m_pDungeon->AddAbility(cpAbility.GetPointer());
	AddRoomAbility(cpAbility.GetPointer(), nRoom, strName, nNext1, nNext2, callback);
	return &cpAbility->GetTargeting();
}

const CDungeonSupport::Room* CDungeonSupport::FindRoom(int nRoom) const
{
	for (size_t i = 0; i < m_Rooms.size(); ++i)
		if (m_Rooms[i].nRoom == nRoom)
			return &m_Rooms[i];
	return NULL;
}

LPCTSTR CDungeonSupport::GetDungeonName(int nDungeonId)
{
	switch (nDungeonId)
	{
	case DUNGEON_ID_LOST_MINE_OF_PHANDELVER:	return LOST_MINE_OF_PHANDELVER_NAME;
	case DUNGEON_ID_DUNGEON_OF_THE_MAD_MAGE:	return DUNGEON_OF_THE_MAD_MAGE_NAME;
	case DUNGEON_ID_TOMB_OF_ANNIHILATION:		return TOMB_OF_ANNIHILATION_NAME;
	}
	return _T("");
}

UINT CDungeonSupport::GetDungeonTokenId(int nDungeonId)
{
	switch (nDungeonId)
	{
	case DUNGEON_ID_LOST_MINE_OF_PHANDELVER:	return LOST_MINE_OF_PHANDELVER_TOKEN_ID;
	case DUNGEON_ID_DUNGEON_OF_THE_MAD_MAGE:	return DUNGEON_OF_THE_MAD_MAGE_TOKEN_ID;
	case DUNGEON_ID_TOMB_OF_ANNIHILATION:		return TOMB_OF_ANNIHILATION_TOKEN_ID;
	}
	return 0;
}

CCard* CDungeonSupport::GetDungeon(CPlayer* pPlayer)
{
	CZone* pEffects = pPlayer->GetZoneById(ZoneId::_Effects);
	if (!pEffects)
		return NULL;

	for (int i = 0; i < pEffects->GetSize(); ++i)
	{
		CDungeonSupport* pSupport = Find(pEffects->GetAt(i));
		if (pSupport && pSupport->GetCurrentRoom() >= 0)
			return pEffects->GetAt(i);
	}
	return NULL;
}

BOOL CDungeonSupport::HasCompletedDungeon(const CPlayer* pPlayer)
{
	return pPlayer->GetCompletedDungeonCount() > 0;
}

BOOL CDungeonSupport::HasCompleted(const CPlayer* pPlayer, int nDungeonId)
{
	return (pPlayer->GetCompletedDungeons() & (1 << nDungeonId)) != 0;
}

int CDungeonSupport::CountCompletedDungeons(const CPlayer* pPlayer)
{
	return pPlayer->GetCompletedDungeonCount();
}

int CDungeonSupport::CountDifferentCompletedDungeons(const CPlayer* pPlayer)
{
	int nCount = 0;
	for (int i = 0; i < DUNGEON_ID_COUNT; ++i)
		if (HasCompleted(pPlayer, i))
			++nCount;
	return nCount;
}

// The last turn each player ventured into the dungeon (Keen-Eared Sentry)
static std::map<const CPlayer*, int>& GetLastVentureTurns()
{
	static std::map<const CPlayer*, int> lastTurns;
	return lastTurns;
}

// Keen-Eared Sentry (Adventures in the Forgotten Realms): "Each opponent can't venture into the dungeon more than once each
// turn." (checked by name)
static BOOL IsVentureLimited(CPlayer* pPlayer)
{
	CGame* pGame = pPlayer->GetGame();
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = pGame->GetPlayer(ip);
		if (pOpponent == pPlayer)
			continue;
		const CCountedCardContainer& battlefield = pOpponent->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
			if (battlefield.GetAt(i)->GetCardName(FALSE) == _T("Keen-Eared Sentry"))
				return TRUE;
	}
	return FALSE;
}

void CDungeonSupport::Venture(CPlayer* pPlayer)
{
	// (not while the computer is thinking: the record isn't part of the game state)
	if (!pPlayer->GetGame()->IsThinking())
	{
		int nTurn = pPlayer->GetGame()->GetGameTurnNumber();
		std::map<const CPlayer*, int>::const_iterator itTurn = GetLastVentureTurns().find(pPlayer);
		if (itTurn != GetLastVentureTurns().end() && itTurn->second == nTurn && IsVentureLimited(pPlayer))
			return;
		GetLastVentureTurns()[pPlayer] = nTurn;
	}

	CCard* pDungeon = GetDungeon(pPlayer);
	if (pDungeon)
	{
		CDungeonSupport* pSupport = Find(pDungeon);
		const Room* pRoom = pSupport->FindRoom(pSupport->GetCurrentRoom());
		if (pRoom && pRoom->nNext1 >= 0)
		{
			// The venture marker moves to the next room (the player chooses if there are two)
			if (pRoom->nNext2 < 0)
			{
				pSupport->EnterRoom(pRoom->nNext1);
				return;
			}

			std::vector<SelectionEntry> entries;
			int nNext[2] = { pRoom->nNext1, pRoom->nNext2 };
			for (int i = 0; i < 2; ++i)
			{
				const Room* pNext = pSupport->FindRoom(nNext[i]);
				SelectionEntry entry;
				entry.dwContext = (DWORD)nNext[i];
				entry.strText.Format(_T("Venture into %s"), pNext ? (LPCTSTR)pNext->strName : _T("the next room"));
				entries.push_back(entry);
			}
			pPlayer->RequestDungeonSelection(entries, DUNGEON_SELECTION_ROOM, (DWORD)pDungeon);
			return;
		}

		// The venture marker is on the bottommost room (its ability is still on the stack): the player completes the dungeon
		// and enters a new one
		pSupport->Complete();
	}

	// The player chooses a dungeon and enters its first room
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < DUNGEON_ID_COUNT; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.strText.Format(_T("Venture into %s"), GetDungeonName(i));
		entries.push_back(entry);
	}
	pPlayer->RequestDungeonSelection(entries, DUNGEON_SELECTION_DUNGEON, 0);
}

void CDungeonSupport::OnSelection(CPlayer* pPlayer, const std::vector<SelectionEntry>& selection, DWORD dwContext1, DWORD dwContext2)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (dwContext1 == DUNGEON_SELECTION_ROOM)
		{
			CCard* pDungeon = (CCard*)dwContext2;
			CDungeonSupport* pSupport = Find(pDungeon);
			if (pSupport && pDungeon->GetZoneId() == ZoneId::_Effects)
				pSupport->EnterRoom((int)it->dwContext);
			return;
		}

		// A new dungeon in the player's _Effects zone
		int nDungeonId = (int)it->dwContext;
		CCountedCardContainer created;
		CTokenCreationModifier pModifier = CTokenCreationModifier(pPlayer->GetGame(), GetDungeonName(nDungeonId),
			GetDungeonTokenId(nDungeonId), 1, FALSE, ZoneId::_Effects, &created);
		pModifier.SetDoubling(false);
		pModifier.ApplyTo(pPlayer);

		for (int i = 0; i < created.GetSize(); ++i)
		{
			CDungeonSupport* pSupport = Find(created.GetAt(i));
			if (pSupport)
			{
				pSupport->EnterRoom(0);
				break;
			}
		}
		return;
	}
}

void CDungeonSupport::EnterRoom(int nRoom)
{
	const Room* pRoom = FindRoom(nRoom);
	if (!pRoom)
		return;

	m_nRoom = nRoom;
	CPlayer* pPlayer = m_pDungeon->GetController();

	CString strMessage;
	strMessage.Format(_T("%s ventures into %s (%s)"), (LPCTSTR)pPlayer->GetPlayerName(), (LPCTSTR)pRoom->strName,
		GetDungeonName(m_nDungeonId));
	DungeonMessage(pPlayer, strMessage);

	// "Whenever you venture into the dungeon"
	CSpecialEffectModifier pVenture(m_pDungeon, VENTURE_TRIGGER_ID);
	pVenture.ApplyTo(m_pDungeon);

	// The room ability triggers (an additional time for each Hama Pashar, Ruin Seeker its owner controls)
	int nTimes = 1;
	const CCountedCardContainer& battlefield = pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardName(FALSE) == _T("Hama Pashar, Ruin Seeker"))
			++nTimes;

	for (int i = 0; i < nTimes; ++i)
	{
		CSpecialEffectModifier pRoomTrigger(m_pDungeon, DUNGEON_ROOM_TRIGGER_ID + nRoom);
		pRoomTrigger.ApplyTo(m_pDungeon);
	}
}

void CDungeonSupport::Complete()
{
	if (m_nRoom < 0 || m_pDungeon->GetZoneId() != ZoneId::_Effects)
		return;

	CPlayer* pPlayer = m_pDungeon->GetController();
	m_nRoom = -1;
	pPlayer->AddCompletedDungeon(m_nDungeonId);

	CString strMessage;
	strMessage.Format(_T("%s completes %s"), (LPCTSTR)pPlayer->GetPlayerName(), GetDungeonName(m_nDungeonId));
	DungeonMessage(pPlayer, strMessage);

	// "Whenever you complete a dungeon"
	CSpecialEffectModifier pCompleted(m_pDungeon, DUNGEON_COMPLETED_TRIGGER_ID);
	pCompleted.ApplyTo(m_pDungeon);

	// The dungeon is removed from the game
	CMoveCardModifier pRemove = CMoveCardModifier(ZoneId::_Effects, ZoneId::Exile, TRUE, MoveType::Others);
	pRemove.ApplyTo(m_pDungeon);
}

bool CDungeonSupport::OnRoomResolving(CAbilityAction* pAction)
{
	bool bResult = true;
	const Room* pRoom = NULL;
	for (size_t i = 0; i < m_Rooms.size(); ++i)
		if (m_Rooms[i].pAbility == pAction->GetAbility())
		{
			pRoom = &m_Rooms[i];
			if (!pRoom->callback.empty())
				bResult = pRoom->callback(pAction);
			break;
		}

	// After the ability of the bottommost room resolves, the player completes the dungeon
	if (pRoom && pRoom->nNext1 < 0 && m_nRoom == pRoom->nRoom)
		Complete();
	return bResult;
}

//____________________________________________________________________________
//
// The result of the last die each player rolled (read by the context functions of the "whenever you roll" triggers)
static std::map<const CPlayer*, int>& GetLastDieResults()
{
	static std::map<const CPlayer*, int> lastResults;
	return lastResults;
}

int CDiceSupport::RollDie(CPlayer* pPlayer, int nSides, CCard* pSource)
{
	if (nSides < 1)
		nSides = 1;

	// Barbarian Class and Pixie Guide: roll one more die and ignore the lowest roll
	int nDice = 1;
	const CCountedCardContainer& battlefield = pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CString strName = battlefield.GetAt(i)->GetCardName(FALSE);
		if (strName == _T("Barbarian Class") || strName == _T("Pixie Guide"))
			++nDice;
	}

	int nResult = 0;
	CGame* pGame = pPlayer->GetGame();
	if (pGame->IsThinking())
		nResult = (nSides + 1) / 2;		// no random numbers while thinking: the average
	else
	{
		for (int i = 0; i < nDice; ++i)
		{
			int nRoll = (int)(pPlayer->GetRand() % nSides) + 1;
			if (nRoll > nResult)
				nResult = nRoll;
		}

		CString strMessage;
		if (nDice > 1)
			strMessage.Format(_T("%s rolls %d d%d and keeps %d"), (LPCTSTR)pPlayer->GetPlayerName(), nDice, nSides, nResult);
		else
			strMessage.Format(_T("%s rolls a d%d: %d"), (LPCTSTR)pPlayer->GetPlayerName(), nSides, nResult);
		pGame->Message(
			strMessage,
			pPlayer->IsComputer() ? pGame->GetComputerImage() : pGame->GetHumanImage(),
			MessageImportance::High
			);
	}

	GetLastDieResults()[pPlayer] = nResult;

	// "Whenever you roll one or more dice"
	if (pSource)
	{
		CSpecialEffectModifier pRolled(pSource, DIE_ROLL_TRIGGER_ID);
		pRolled.ApplyTo(pSource);
	}
	return nResult;
}

int CDiceSupport::GetLastResult(const CPlayer* pPlayer)
{
	std::map<const CPlayer*, int>::const_iterator it = GetLastDieResults().find(pPlayer);
	return it != GetLastDieResults().end() ? it->second : 0;
}

//____________________________________________________________________________
//
// Day and night (Innistrad: Midnight Hunt)

static std::map<const CCard*, CDayNightSupport*>& GetDayNightSupports()
{
	static std::map<const CCard*, CDayNightSupport*> dayNightSupports;
	return dayNightSupports;
}

static void DayNightMessage(CGame* pGame, LPCTSTR strMessage)
{
	if (pGame->IsThinking())
		return;

	CPlayer* pPlayer = pGame->GetActivePlayer();
	pGame->Message(
		strMessage,
		pPlayer && pPlayer->IsComputer() ? pGame->GetComputerImage() : pGame->GetHumanImage(),
		MessageImportance::High
		);
}

CDayNightSupport::CDayNightSupport(CCard* pCard, BOOL bDaybound)
	: m_pCard(pCard)
	, m_bDaybound(bDaybound)
{
	GetDayNightSupports()[pCard] = this;
}

CDayNightSupport::~CDayNightSupport()
{
	std::map<const CCard*, CDayNightSupport*>::iterator it = GetDayNightSupports().find(m_pCard);
	if (it != GetDayNightSupports().end() && it->second == this)
		GetDayNightSupports().erase(it);
}

BOOL CDayNightSupport::HasDaybound(const CCard* pCard)
{
	std::map<const CCard*, CDayNightSupport*>::const_iterator it = GetDayNightSupports().find(pCard);
	return it != GetDayNightSupports().end() && it->second->m_bDaybound;
}

BOOL CDayNightSupport::IsDay(const CGame* pGame)
{
	return pGame->GetDayNight() == DAY_NIGHT_DAY;
}

BOOL CDayNightSupport::IsNight(const CGame* pGame)
{
	return pGame->GetDayNight() == DAY_NIGHT_NIGHT;
}

BOOL CDayNightSupport::IsNeither(const CGame* pGame)
{
	return pGame->GetDayNight() == DAY_NIGHT_NEITHER;
}

void CDayNightSupport::BecomeDay(CGame* pGame, CCard* pSource)
{
	SetDayNight(pGame, DAY_NIGHT_DAY, pSource);
}

void CDayNightSupport::BecomeNight(CGame* pGame, CCard* pSource)
{
	SetDayNight(pGame, DAY_NIGHT_NIGHT, pSource);
}

void CDayNightSupport::TransformTo(CCard* pCard, BOOL bBackFace, BOOL bFireTransformTrigger)
{
	if (pCard->GetOrientation()->IsSecondFaced() == (bBackFace != FALSE))
		return;

	CDoubleFacedCreatureCard* pCreature = dynamic_cast<CDoubleFacedCreatureCard*>(pCard);
	if (pCreature)
	{
		if (bBackFace)
			pCreature->SecondFace(bFireTransformTrigger);
		else
			pCreature->FirstFace();
		return;
	}

	CDoubleFacedPlaneswalkerCard* pPlaneswalker = dynamic_cast<CDoubleFacedPlaneswalkerCard*>(pCard);
	if (pPlaneswalker)
	{
		if (bBackFace)
			pPlaneswalker->SecondFace();
		else
			pPlaneswalker->FirstFace();
	}
}

void CDayNightSupport::SetDayNight(CGame* pGame, int nDayNight, CCard* pSource)
{
	int nPrevious = pGame->GetDayNight();
	if (nPrevious == nDayNight)
		return;

	pGame->SetDayNight(nDayNight);
	DayNightMessage(pGame, nDayNight == DAY_NIGHT_DAY ? _T("It becomes day") : _T("It becomes night"));

	// Daybound permanents transform as it becomes night, nightbound permanents as it becomes day
	CCountedCardContainer permanents;
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
	{
		const CCountedCardContainer& battlefield = pGame->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
			if (HasDaybound(battlefield.GetAt(i)))
				permanents.AddCard(battlefield.GetAt(i), CardPlacement::Top);
	}
	for (int i = 0; i < permanents.GetSize(); ++i)
		TransformTo(permanents.GetAt(i), nDayNight == DAY_NIGHT_NIGHT, TRUE);

	// "Whenever day becomes night or night becomes day"
	if (nPrevious == DAY_NIGHT_NEITHER)
		return;

	if (!pSource)
	{
		for (int ip = 0; ip < pGame->GetPlayerCount() && !pSource; ++ip)
		{
			CZone* pBattlefield = pGame->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
			if (pBattlefield->GetSize() > 0)
				pSource = pBattlefield->GetAt(0);
		}
	}
	if (pSource)
	{
		CSpecialEffectModifier modifier(pSource, DAY_NIGHT_TRIGGER_ID);
		modifier.ApplyTo(pSource);
	}
}

void CDayNightSupport::CheckUntapStep(CGame* pGame)
{
	int nDayNight = pGame->GetDayNight();
	if (nDayNight == DAY_NIGHT_NEITHER)
		return;

	// The previous turn's active player: the player whose next player is the active player
	CPlayer* pActive = pGame->GetActivePlayer();
	CPlayer* pPrevious = NULL;
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
		if (pGame->GetNextPlayer(pGame->GetPlayer(ip)) == pActive)
			pPrevious = pGame->GetPlayer(ip);
	if (!pPrevious)
		return;

	int nSpells = pPrevious->GetLastTurnCastedSpellCount();
	if (nDayNight == DAY_NIGHT_DAY && nSpells == 0)
		BecomeNight(pGame);
	else if (nDayNight == DAY_NIGHT_NIGHT && nSpells >= 2)
		BecomeDay(pGame);
}

void CDayNightSupport::OnEnteringBattlefield(CCard* pCard)
{
	CGame* pGame = pCard->GetGame();
	if (!pGame)
		return;

	// Disturb: the spell enters the battlefield with its back face up
	if (CDisturbSupport::IsCastWithDisturb(pCard))
		TransformTo(pCard, TRUE, FALSE);

	std::map<const CCard*, CDayNightSupport*>::const_iterator it = GetDayNightSupports().find(pCard);
	if (it == GetDayNightSupports().end())
		return;

	// "If it's neither day nor night, it becomes day" (daybound, and the cards with that ability)
	if (IsNeither(pGame))
	{
		SetDayNight(pGame, DAY_NIGHT_DAY, pCard);
		return;
	}

	// "If it is night and this permanent is represented by a double-faced card, it enters transformed"
	if (it->second->m_bDaybound && IsNight(pGame))
		TransformTo(pCard, TRUE, FALSE);
}

//____________________________________________________________________________
//
// Disturb (Innistrad: Midnight Hunt)

static std::map<const CCard*, CDisturbSupport*>& GetDisturbSupports()
{
	static std::map<const CCard*, CDisturbSupport*> disturbSupports;
	return disturbSupports;
}

CDisturbSupport::CDisturbSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_bDisturbed(FALSE)
{
	GetDisturbSupports()[pCard] = this;
}

CDisturbSupport::~CDisturbSupport()
{
	std::map<const CCard*, CDisturbSupport*>::iterator it = GetDisturbSupports().find(m_pCard);
	if (it != GetDisturbSupports().end() && it->second == this)
		GetDisturbSupports().erase(it);
}

CDisturbSupport* CDisturbSupport::Find(const CCard* pCard)
{
	std::map<const CCard*, CDisturbSupport*>::const_iterator it = GetDisturbSupports().find(pCard);
	return it != GetDisturbSupports().end() ? it->second : NULL;
}

CSpell* CDisturbSupport::AddDisturbSpell(LPCTSTR strCost)
{
	// Cast only from the graveyard (as Escape and Oathsworn Vampire), transformed
	counted_ptr<CSpell> cpSpell(
		::CreateObject<CSpell>(m_pCard, m_pCard->GetSpells().GetAt(0)->GetAbilityType(), strCost, TRUE));
	cpSpell->SetGraveyardOnly();
	cpSpell->SetMainSpell(FALSE);
	cpSpell->SetAbilityName(DISTURB_ABILITY_NAME);
	cpSpell->SetAbilityText(_T("Disturb (cast transformed). Casts"));
	m_pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

BOOL CDisturbSupport::IsCastWithDisturb(const CCard* pCard)
{
	CDisturbSupport* pSupport = Find(pCard);
	return pSupport && pSupport->m_bDisturbed;
}

void CDisturbSupport::OnCast(CCard* pCard)
{
	CDisturbSupport* pSupport = Find(pCard);
	if (pSupport)
		pSupport->m_bDisturbed = TRUE;
}

void CDisturbSupport::OnZoneChanged(CCard* pCard, ZoneId toZone)
{
	// The card is no longer the disturbed spell or permanent once it goes to another zone (the stack keeps it: Stack.cpp
	// marks it after moving it there)
	if (toZone == ZoneId::Battlefield || toZone == ZoneId::Stack)
		return;

	CDisturbSupport* pSupport = Find(pCard);
	if (pSupport && pSupport->m_bDisturbed)
		pSupport->m_bDisturbed = FALSE;
}

//____________________________________________________________________________
//
// Prototype (The Brothers' War)

static std::map<const CCard*, CPrototypeSupport*>& GetPrototypeSupports()
{
	static std::map<const CCard*, CPrototypeSupport*> prototypeSupports;
	return prototypeSupports;
}

CPrototypeSupport::CPrototypeSupport(CCreatureCard* pCard)
	: m_pCard(pCard)
	, m_pSpell(NULL)
	, m_nPower(0)
	, m_nToughness(0)
	, m_bPrototyped(FALSE)
{
	GetPrototypeSupports()[pCard] = this;
}

CPrototypeSupport::~CPrototypeSupport()
{
	std::map<const CCard*, CPrototypeSupport*>::iterator it = GetPrototypeSupports().find(m_pCard);
	if (it != GetPrototypeSupports().end() && it->second == this)
		GetPrototypeSupports().erase(it);
}

CPrototypeSupport* CPrototypeSupport::Find(const CCard* pCard)
{
	std::map<const CCard*, CPrototypeSupport*>::const_iterator it = GetPrototypeSupports().find(pCard);
	return it != GetPrototypeSupports().end() ? it->second : NULL;
}

CSpell* CPrototypeSupport::AddPrototypeSpell(LPCTSTR strCost, Power nPower, Life nToughness)
{
	m_nPower = GET_INTEGER(nPower);
	m_nToughness = GET_INTEGER(nToughness);

	// Cast from the same zones as the normal spell; it isn't the main spell (it isn't the card's mana cost outside the stack)
	counted_ptr<CSpell> cpSpell(
		::CreateObject<CSpell>(m_pCard, m_pCard->GetSpells().GetAt(0)->GetAbilityType(), strCost, TRUE));
	cpSpell->SetMainSpell(FALSE);
	cpSpell->SetAbilityName(PROTOTYPE_ABILITY_NAME);
	CString strText;
	strText.Format(_T("Prototype %d/%d. Casts"), m_nPower, m_nToughness);
	cpSpell->SetAbilityText(strText);
	m_pCard->AddSpell(cpSpell.GetPointer());
	m_pSpell = cpSpell.GetPointer();
	return m_pSpell;
}

BOOL CPrototypeSupport::IsPrototyped(const CCard* pCard)
{
	CPrototypeSupport* pSupport = Find(pCard);
	return pSupport && pSupport->m_bPrototyped;
}

DWORD CPrototypeSupport::GetPrototypeManaValue() const
{
	return m_pSpell ? m_pSpell->GetCost().GetOriginalManaCost().GetTotal() : 0;
}

void CPrototypeSupport::ApplyCharacteristics() const
{
	if (!m_pSpell || (m_pCard->GetZoneId() != ZoneId::Stack && m_pCard->GetZoneId() != ZoneId::Battlefield))
		return;

	// Base power and toughness (rule 718.3b)
	CPowerModifier powerModifier;
	powerModifier.SetPowerDelta(Power(m_nPower));
	powerModifier.SetToBase(TRUE);
	powerModifier.SetReplacement(TRUE);
	powerModifier.SetOneTurnOnly(FALSE);
	powerModifier.ApplyTo(m_pCard);

	CLifeModifier lifeModifier;
	lifeModifier.SetLifeDelta(Life(m_nToughness));
	lifeModifier.SetToBase(TRUE);
	lifeModifier.SetReplacement(TRUE);
	lifeModifier.SetOneTurnOnly(FALSE);
	lifeModifier.ApplyTo(m_pCard);

	// The colors of the prototype cost (a temporary card type, discarded as the card changes zones)
	const CManaCost& cost = m_pSpell->GetCost().GetOriginalManaCost();
	CardType colors = CardType::Null;
	if (cost.GetCost(CManaCost::Color::White))
		colors = colors | CardType::White;
	if (cost.GetCost(CManaCost::Color::Blue))
		colors = colors | CardType::Blue;
	if (cost.GetCost(CManaCost::Color::Black))
		colors = colors | CardType::Black;
	if (cost.GetCost(CManaCost::Color::Red))
		colors = colors | CardType::Red;
	if (cost.GetCost(CManaCost::Color::Green))
		colors = colors | CardType::Green;
	if ((colors & CardType::_ColorMask).Any())
		CCardTypeModifier(colors).ApplyTo(m_pCard);
}

void CPrototypeSupport::OnCast(CCard* pCard)
{
	CPrototypeSupport* pSupport = Find(pCard);
	if (!pSupport)
		return;
	pSupport->m_bPrototyped = TRUE;
	pSupport->ApplyCharacteristics();
}

void CPrototypeSupport::OnZoneChanged(CCard* pCard, ZoneId toZone)
{
	// The card is no longer the prototyped spell or permanent once it goes to another zone (the stack keeps it: Stack.cpp marks
	// it after moving it there; a phased-out permanent keeps it)
	if (toZone == ZoneId::Battlefield || toZone == ZoneId::Stack || toZone == ZoneId::_PhasedOut)
		return;

	CPrototypeSupport* pSupport = Find(pCard);
	if (pSupport && pSupport->m_bPrototyped)
		pSupport->m_bPrototyped = FALSE;
}

void CPrototypeSupport::OnEnteringBattlefield(CCard* pCard)
{
	// The prototyped spell becomes a prototyped permanent: the zone change reset its characteristics
	CPrototypeSupport* pSupport = Find(pCard);
	if (pSupport && pSupport->m_bPrototyped)
		pSupport->ApplyCharacteristics();
}

//____________________________________________________________________________
//

//____________________________________________________________________________
//
static std::map<const CCard*, CReconfigureSupport*>& GetReconfigureSupports()
{
	static std::map<const CCard*, CReconfigureSupport*> reconfigureSupports;
	return reconfigureSupports;
}

CReconfigureSupport::CReconfigureSupport(CCreatureCard* pCard)
	: m_pCard(pCard)
	, m_pEquip(NULL)
{
	GetReconfigureSupports()[pCard] = this;

	// When the creature it's attached to leaves the battlefield, the card becomes a creature again (without the stack; the context
	// function does it and returns false, as CDevotionGodSupport)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::Battlefield, ZoneId::_AllZones));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetSkipStack(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CReconfigureSupport::SetMovedContext));
	pCard->AddAbility(cpAbility.GetPointer());
}

CReconfigureSupport::~CReconfigureSupport()
{
	std::map<const CCard*, CReconfigureSupport*>::iterator it = GetReconfigureSupports().find(m_pCard);
	if (it != GetReconfigureSupports().end() && it->second == this)
		GetReconfigureSupports().erase(it);
}

CReconfigureSupport* CReconfigureSupport::Find(const CCard* pCard)
{
	std::map<const CCard*, CReconfigureSupport*>::iterator it = GetReconfigureSupports().find(pCard);
	return it != GetReconfigureSupports().end() ? it->second : NULL;
}

CEquipAbility* CReconfigureSupport::AddReconfigureAbilities(LPCTSTR strCost)
{
	// The equip ability that attaches the card: never activated (reconfigure isn't an equip ability)
	{
		counted_ptr<CEquipAbility> cpEquip(::CreateObject<CEquipAbility>(m_pCard, _T("0")));
		counted_ptr<CPlayableIfTrait> cpTrait(::CreateObject<CPlayableIfTrait>(cpEquip.GetPointer(),
			CPlayableIfTrait::PlayableCallback(this, &CReconfigureSupport::CanNeverActivate)));
		cpEquip->Add(cpTrait.GetPointer());
		cpEquip->SetAbilityText(_T("(attached by reconfigure)"));
		m_pCard->AddAbility(cpEquip.GetPointer());
		m_pEquip = cpEquip.GetPointer();
	}

	// [Cost]: Attach this permanent to another target creature you control. Activate only as a sorcery.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(m_pCard, strCost, new AnyCreatureComparer, FALSE));
		cpAbility->GetTargeting()->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(m_pCard)));
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetAbilityText(_T("Reconfigure - Attach this permanent to target creature you control. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CReconfigureSupport::BeforeAttach));
		m_pCard->AddAbility(cpAbility.GetPointer());
	}

	// [Cost]: Unattach this permanent. Activate only if this permanent is attached to a creature and only as a sorcery.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(m_pCard, strCost));
		counted_ptr<CPlayableIfTrait> cpTrait(::CreateObject<CPlayableIfTrait>(cpAbility.GetPointer(),
			CPlayableIfTrait::PlayableCallback(this, &CReconfigureSupport::CanUnattach)));
		cpAbility->Add(cpTrait.GetPointer());
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetAbilityText(_T("Reconfigure - Unattach this permanent. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CReconfigureSupport::BeforeUnattach));
		m_pCard->AddAbility(cpAbility.GetPointer());
	}

	return m_pEquip;
}

CCreatureCard* CReconfigureSupport::GetAttachedCreature() const
{
	return m_pEquip ? m_pEquip->GetEquippedOnCreature() : NULL;
}

void CReconfigureSupport::Attach(CCreatureCard* pCreature)
{
	if (!m_pEquip || !pCreature || pCreature == m_pCard || m_pCard->GetZoneId() != ZoneId::Battlefield ||
		pCreature->GetZoneId() != ZoneId::Battlefield || !pCreature->GetCardType().IsCreature())
		return;

	// It stops being a creature first (an equip ability unattaches an Equipment that is a creature), then it's attached
	if (m_pCard->GetCardType().IsCreature())
		CCardTypeModifier(CardType::Null, FALSE, CardType::Creature).ApplyTo(m_pCard);
	m_pEquip->Equip(pCreature);
}

void CReconfigureSupport::Unattach()
{
	if (m_pEquip)
		m_pEquip->Unequip();
	BecomeCreature();
}

void CReconfigureSupport::BecomeCreature() const
{
	if (m_pCard->GetZoneId() == ZoneId::Battlefield && !m_pCard->GetCardType().IsCreature())
		CCardTypeModifier(CardType::Creature, FALSE, CardType::Creature).ApplyTo(m_pCard);
}

BOOL CReconfigureSupport::CanUnattach(BOOL bIncludeTricks)
{
	return m_pCard->GetZoneId() == ZoneId::Battlefield && IsAttached();
}

bool CReconfigureSupport::BeforeAttach(CAbilityAction* pAction)
{
	Attach(dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard()));
	return false;
}

bool CReconfigureSupport::BeforeUnattach(CAbilityAction* pAction)
{
	Unattach();
	return true;
}

bool CReconfigureSupport::SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	// The creature it's attached to leaves the battlefield (the equip ability unattaches it, before or after this)
	if (m_pCard->GetZoneId() != ZoneId::Battlefield || m_pCard->GetCardType().IsCreature())
		return false;
	CCreatureCard* pAttached = GetAttachedCreature();
	if (!pAttached || pAttached == pCard)
		BecomeCreature();	// (becoming a creature unattaches the equip ability)
	return false;
}

//____________________________________________________________________________
//
bool ToxicComparer::operator()(const CCard* pCard) const
{
	return pCard->GetToxic() > 0;
}

//____________________________________________________________________________
//
CCard* CIncubateSupport::Incubate(CCard* pSource, CPlayer* pPlayer, int nCount)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(pSource->GetGame(), INCUBATOR_TOKEN_NAME, INCUBATOR_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pPlayer);
	if (tokens.GetSize() == 0)
		return NULL;

	for (int i = 0; i < tokens.GetSize(); ++i)
		if (nCount > 0 && tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(_T("+1/+1"), +nCount).ApplyTo(tokens.GetAt(i));
	return tokens.GetAt(0);
}

BOOL CIncubateSupport::IsIncubatorToken(const CCard* pCard)
{
	if (!pCard || !pCard->GetCardType().IsToken())
		return FALSE;
	if ((pCard->GetCardType() & CardType::Incubator).Any())
		return TRUE;
	return IsTransformed(pCard);
}

BOOL CIncubateSupport::IsTransformed(const CCard* pCard)
{
	return pCard && pCard->GetCardType().IsToken() && pCard->GetOrientation()->IsSecondFaced() &&
		pCard->GetCardName(FALSE) == INCUBATOR_BACK_FACE_NAME;
}

BOOL CIncubateSupport::CanTransform(const CCard* pCard)
{
	return pCard && pCard->GetZoneId() == ZoneId::Battlefield && pCard->GetCardType().IsToken() &&
		(pCard->GetCardType() & CardType::Incubator).Any() && !pCard->GetOrientation()->IsSecondFaced();
}

void CIncubateSupport::Transform(CCard* pCard)
{
	if (!CanTransform(pCard))
		return;
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (!pCreature)
		return;

	// The +1/+1 counters (and the other power/toughness counters) only change the power and toughness of a creature: they're
	// removed while it isn't a creature and put back once it is
	std::vector<std::pair<Counter*, int> > counters;
	pCard->GetCounterContainer()->ForEachCounter([&counters](Counter* pCounter)
	{
		if (pCounter->IsPTCounter() && pCounter->GetCount() > 0)
			counters.push_back(std::make_pair(pCounter, pCounter->GetCount()));
	});
	for (size_t i = 0; i < counters.size(); ++i)
		counters[i].first->SetCount(0);

	pCard->GetOrientation()->SecondFace();
	CCardTypeModifier(CardType::Creature, FALSE, CardType::Incubator).ApplyTo(pCard);
	CCreatureTypeModifier(SingleCreatureType::Phyrexian, TRUE).ApplyTo(pCreature);

	for (size_t i = 0; i < counters.size(); ++i)
		counters[i].first->SetCount(counters[i].second);

	CSpecialEffectModifier modifier(pCard, TRANSFORM_TRIGGER_ID);
	modifier.ApplyTo(pCard);
}

//____________________________________________________________________________
//
CMdfcBackFacePermanentCard::CMdfcBackFacePermanentCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, UINT uID, CardType colors)
	: CInPlaySpellCard(pGame, strCardName, cardType, uID, _T(""),
		(cardType & CardType::Artifact).Any() ? AbilityType::Artifact : AbilityType::Enchantment)
	, m_pFrontFace(NULL)
	, m_nManaValue(0)
{
	// The colors of the back face (it has no mana cost of its own here)
	AddCardType(colors, CardType::_ColorMask);

	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(
			GetSpells().GetAt(0),
			CPlayableIfTrait::PlayableCallback(this, &CMdfcBackFacePermanentCard::CanCast)));
	GetSpells().GetAt(0)->Add(cpTrait.GetPointer());
}

DWORD CMdfcBackFacePermanentCard::GetConvertedManaCost() const
{
	return (DWORD)m_nManaValue;
}

void CMdfcBackFacePermanentCard::Move(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement, BOOL can_dredge)
{
	ZoneId toZoneId = pToZone->GetZoneId();

	// Leaving the battlefield to a public or hidden zone: the card that moves is the card in exile (as
	// CMdfcBackFaceCreatureCard)
	if (m_pFrontFace && GetZoneId() == ZoneId::Battlefield &&
		(toZoneId == ZoneId::Hand || toZoneId == ZoneId::Library || toZoneId == ZoneId::Graveyard || toZoneId == ZoneId::Exile))
	{
		CCard* pFrontFace = m_pFrontFace;
		m_pFrontFace = NULL;

		__super::Move(GetOwner()->GetZoneById(ZoneId::_Tokens), pByPlayer, moveType, cardPlacement, can_dredge);

		if (pFrontFace->GetZoneId() == ZoneId::Exile && toZoneId != ZoneId::Exile)
			pFrontFace->Move(pFrontFace->GetOwner()->GetZoneById(toZoneId), pByPlayer, moveType, cardPlacement, can_dredge);
		return;
	}

	__super::Move(pToZone, pByPlayer, moveType, cardPlacement, can_dredge);
}

//____________________________________________________________________________
//
CMdfcBackFaceLandCard::CMdfcBackFaceLandCard(CGame* pGame, LPCTSTR strCardName, UINT uID, CardType landType)
	: CNonbasicLandCard(pGame, strCardName, uID, landType)
	, m_pFrontFace(NULL)
	, m_nManaValue(0)
{
}

DWORD CMdfcBackFaceLandCard::GetConvertedManaCost() const
{
	return (DWORD)m_nManaValue;
}

void CMdfcBackFaceLandCard::Move(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement, BOOL can_dredge)
{
	ZoneId toZoneId = pToZone->GetZoneId();

	// Leaving the battlefield to a public or hidden zone: the card that moves is the card in exile (as
	// CMdfcBackFacePermanentCard)
	if (m_pFrontFace && GetZoneId() == ZoneId::Battlefield &&
		(toZoneId == ZoneId::Hand || toZoneId == ZoneId::Library || toZoneId == ZoneId::Graveyard || toZoneId == ZoneId::Exile))
	{
		CCard* pFrontFace = m_pFrontFace;
		m_pFrontFace = NULL;

		__super::Move(GetOwner()->GetZoneById(ZoneId::_Tokens), pByPlayer, moveType, cardPlacement, can_dredge);

		if (pFrontFace->GetZoneId() == ZoneId::Exile && toZoneId != ZoneId::Exile)
			pFrontFace->Move(pFrontFace->GetOwner()->GetZoneById(toZoneId), pByPlayer, moveType, cardPlacement, can_dredge);
		return;
	}

	__super::Move(pToZone, pByPlayer, moveType, cardPlacement, can_dredge);
}

//____________________________________________________________________________
//
CDiscoverSupport::CDiscoverSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_pAbility(NULL)
	, m_nPendingValue(0)
{
	typedef
		TTriggeredAbility< CTriggeredDiscoverAbility, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetManaSourcesBeforeSelection(TRUE);
	cpAbility->SetPlayableFrom(ZoneId::_AllZones);
	cpAbility->GetTrigger().SetTriggerIndex(DISCOVER_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(pCard));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDiscoverSupport::SetDiscoverContext));

	m_pAbility = cpAbility.GetPointer();
	// (CCard::AddAbility: a planeswalker would make it a loyalty ability)
	pCard->CCard::AddAbility(cpAbility.GetPointer());
}

void CDiscoverSupport::Discover(int nValue)
{
	m_nPendingValue = nValue;
	CSpecialEffectModifier modifier(m_pCard, DISCOVER_TRIGGER_ID);
	modifier.ApplyTo(m_pCard);
}

void CDiscoverSupport::SetDiscoveredCallback(CTriggeredDiscoverAbility::DiscoveredCallback callback)
{
	m_pAbility->SetDiscoveredCallback(callback);
}

bool CDiscoverSupport::SetDiscoverContext(CTriggeredDiscoverAbility::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	triggerContext.nDiscoverValue = m_nPendingValue;
	return true;
}

//____________________________________________________________________________
//
BOOL CSuspectSupport::IsSuspected(const CCard* pCard)
{
	return pCard && (pCard->GetCardFlag()->Get() & CardFlag::Suspected).Any();
}

void CSuspectSupport::ApplyFlag(CCard* pCard, BOOL bAdd)
{
	CCardFlagModifier modifier;
	modifier.GetModifier().SetToAdd(CardFlag::Suspected);
	modifier.GetModifier().SetOneTurnOnly(FALSE);
	if (bAdd)
		modifier.ApplyTo(pCard);
	else
		modifier.RemoveFrom(pCard);
}

void CSuspectSupport::Suspect(CCard* pCard)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (!pCreature || pCard->GetZoneId() != ZoneId::Battlefield || IsSuspected(pCard))
		return;

	ApplyFlag(pCard, TRUE);
	pCreature->GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
	pCreature->GetCreatureKeyword()->AddCantBlock(FALSE);
}

void CSuspectSupport::Unsuspect(CCard* pCard)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (!pCreature || !IsSuspected(pCard))
		return;

	ApplyFlag(pCard, FALSE);
	pCreature->GetCreatureKeyword()->RemoveCantBeBlockedByOne(FALSE, NULL);
	pCreature->GetCreatureKeyword()->RemoveCantBlock(FALSE, NULL);
}

//____________________________________________________________________________
//
CDisguiseCreatureCard::CDisguiseCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType,
	UINT uID, LPCTSTR strCostText, Power nPower, Life nToughness, LPCTSTR strDisguiseCost)
	: CMorphCreatureCard(pGame, strCardName, cardType, creatureType, uID, strCostText, nPower, nToughness, strDisguiseCost)
	, m_FaceDownWard(this)
{
	// The face-down permanent has ward {2}
	m_FaceDownWard.SetManaCost(_T("2"));
	m_FaceDownWard.SetFaceDownOnly(TRUE);
}

void CDisguiseCreatureCard::AddDisguiseCost(LPCTSTR strDisguiseCost)
{
	counted_ptr<CMorphAbility1> cpAbility(::CreateObject<CMorphAbility1>(this, strDisguiseCost));

	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(
			cpAbility.GetPointer(),
			CPlayableIfTrait::PlayableCallback(this, &CMorphCreatureCard::CanPlayMorph)));
	cpAbility->Add(cpTrait.GetPointer());

	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
// Cloak and Manifest: puts pCard onto the battlefield face down; any card but a morph is exiled and the token strToken enters
static CCard* PutOntoBattlefieldFaceDown(CCard* pCard, CPlayer* pController, LPCTSTR strToken, UINT uTokenID)
{
	if (!pCard || !pController)
		return NULL;
	ZoneId fromZone = pCard->GetZoneId();
	if (fromZone == ZoneId::Battlefield || fromZone == ZoneId::Stack)
		return NULL;

	// A card with disguise or morph: face down itself (as a morph spell that resolves)
	CMorphCreatureCard* pMorph = dynamic_cast<CMorphCreatureCard*>(pCard);
	if (pMorph)
	{
		pMorph->Morph();
		CMoveCardModifier move(fromZone, ZoneId::Battlefield, TRUE, MoveType::Others, pController);
		move.SetToPlayer(pController);
		move.ApplyTo(pCard);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			return NULL;

		for (int i = 0; i < pCard->GetAbilityCount(); ++i)
		{
			CEnchantment* pEnchantmentAbility = dynamic_cast<CEnchantment*>(pCard->GetAbility(i));
			if (pEnchantmentAbility && pEnchantmentAbility->GetAbilityName() == _T("Morph Enchantment"))
				pEnchantmentAbility->EndEnchantment();
		}
		return pCard;
	}

	// Any other card: exiled, and a Cloaked token linked to it
	CMoveCardModifier(fromZone, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Exile)
		return NULL;

	CCountedCardContainer tokens;
	CTokenCreationModifier(pCard->GetGame(), strToken, uTokenID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
	if (tokens.GetSize() == 0)
		return NULL;

	CCard* pToken = tokens.GetAt(0);
	CCloakedPermanent* pLink = dynamic_cast<CCloakedPermanent*>(pToken);
	if (pLink)
	{
		pLink->SetCloakedCard(pCard);
		if (pLink->GetTurnFaceUpAbility() && pCard->GetSpells().GetSize() > 0)
			pLink->GetTurnFaceUpAbility()->GetCost().SetManaCost(pCard->GetSpells().GetAt(0)->GetCost().GetManaCost().ToString());
	}
	return pToken;
}

CCard* CCloakSupport::Cloak(CCard* pCard, CPlayer* pController)
{
	return PutOntoBattlefieldFaceDown(pCard, pController, CLOAKED_TOKEN_NAME, CLOAKED_TOKEN_ID);
}

CCard* CCloakSupport::Manifest(CCard* pCard, CPlayer* pController)
{
	return PutOntoBattlefieldFaceDown(pCard, pController, MANIFESTED_TOKEN_NAME, MANIFESTED_TOKEN_ID);
}

BOOL CCloakSupport::IsFaceDown(const CCard* pCard)
{
	if (!pCard)
		return FALSE;
	if (pCard->GetOrientation()->IsMorphed())
		return TRUE;
	const CCloakedPermanent* pLink = dynamic_cast<const CCloakedPermanent*>(pCard);
	return (pLink && pLink->GetCloakedCard()) ? TRUE : FALSE;
}

BOOL CCloakSupport::CanTurnFaceUp(const CCard* pPermanent)
{
	const CCloakedPermanent* pLink = dynamic_cast<const CCloakedPermanent*>(pPermanent);
	if (!pLink || !pLink->GetCloakedCard() || pPermanent->GetZoneId() != ZoneId::Battlefield)
		return FALSE;
	CCard* pCard = pLink->GetCloakedCard();
	return (pCard->GetZoneId() == ZoneId::Exile && (pCard->GetCardType() & CardType::Creature).Any()) ? TRUE : FALSE;
}

CCard* CCloakSupport::TurnFaceUp(CCard* pPermanent)
{
	if (!pPermanent || pPermanent->GetZoneId() != ZoneId::Battlefield)
		return NULL;

	// Morph or disguise
	CMorphCreatureCard* pMorph = dynamic_cast<CMorphCreatureCard*>(pPermanent);
	if (pMorph)
	{
		if (pPermanent->GetOrientation()->IsMorphed())
			pMorph->UnMorph();
		return pPermanent;
	}

	// A Cloaked token
	if (!CanTurnFaceUp(pPermanent))
		return NULL;
	CCloakedPermanent* pLink = dynamic_cast<CCloakedPermanent*>(pPermanent);
	CCard* pCard = pLink->GetCloakedCard();
	CPlayer* pController = pPermanent->GetController();

	BOOL bHaste = FALSE;
	CCreatureCard* pToken = dynamic_cast<CCreatureCard*>(pPermanent);
	if (pToken)
	{
		int nTurnInControl = pToken->GetControllerTurnChanged();
		bHaste = pToken->GetCreatureKeyword()->HasteTap() ||
			(nTurnInControl >= 0 && nTurnInControl < pController->GetPlayerTurnNumber());
	}
	int nCounters = pPermanent->GetCounterContainer()->GetCount(_T("+1/+1"));

	pLink->SetCloakedCard(NULL);
	pPermanent->Move(pPermanent->GetOwner()->GetZoneById(ZoneId::_Tokens), pController, MoveType::Others);

	CMoveCardModifier move(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pController);
	move.SetToPlayer(pController);
	move.ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Battlefield)
		return NULL;

	if (nCounters > 0)
		CCardCounterModifier(_T("+1/+1"), nCounters).ApplyTo(pCard);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (bHaste && pCreature)
		pCreature->GetCreatureKeyword()->AddHaste(TRUE);

	CSpecialEffectModifier modifier(pCard, UNMORPH_TRIGGER_ID);
	modifier.ApplyTo(pCard);
	return pCard;
}

//____________________________________________________________________________
//
// Every card with plot registers its Plot support here (see Find)
static std::map<const CCard*, CPlotSupport*>& GetPlotSupports()
{
	static std::map<const CCard*, CPlotSupport*> plotSupports;
	return plotSupports;
}

CPlotSupport::CPlotSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_nPlottedTurn(-1)
	, m_bPlottedCard(FALSE)
	, m_bCastPlotted(FALSE)
	, m_bPlottedPermanent(FALSE)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CPlotSupport::OnZoneChanged))
{
	GetPlotSupports()[pCard] = this;
	pCard->GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
}

CPlotSupport::~CPlotSupport()
{
	std::map<const CCard*, CPlotSupport*>::iterator it = GetPlotSupports().find(m_pCard);
	if (it != GetPlotSupports().end() && it->second == this)
		GetPlotSupports().erase(it);
}

CPlotSupport* CPlotSupport::Find(const CCard* pCard)
{
	std::map<const CCard*, CPlotSupport*>::const_iterator it = GetPlotSupports().find(pCard);
	return it != GetPlotSupports().end() ? it->second : NULL;
}

BOOL CPlotSupport::IsPlottedSpell(const CAbility* pAbility)
{
	return pAbility && pAbility->GetAbilityName() == PLOTTED_ABILITY_NAME;
}

BOOL CPlotSupport::IsCardPlotted(const CCard* pCard)
{
	CPlotSupport* pPlot = Find(pCard);
	return pPlot && pPlot->IsPlottedCard();
}

int CPlotSupport::CountPlotted(const CPlayer* pPlayer)
{
	if (!pPlayer)
		return 0;
	int nCount = 0;
	CZone* pExile = pPlayer->GetZoneById(ZoneId::Exile);
	for (int i = 0; i < pExile->GetSize(); ++i)
		if (IsCardPlotted(pExile->GetAt(i)))
			++nCount;
	return nCount;
}

// The plot cost reduced by {2} (Doc Aurlock): only the generic part (the leading number)
static CString ReducePlotCost(LPCTSTR strPlotCost)
{
	CString strCost(strPlotCost);
	int nDigits = 0;
	while (nDigits < strCost.GetLength() && _istdigit(strCost[nDigits]))
		++nDigits;
	int nGeneric = nDigits > 0 ? _ttoi(strCost.Left(nDigits)) : 0;
	CString strRest = strCost.Mid(nDigits);
	nGeneric = nGeneric > 2 ? nGeneric - 2 : 0;
	if (nGeneric > 0)
	{
		CString strGeneric;
		strGeneric.Format(_T("%d"), nGeneric);
		return strGeneric + strRest;
	}
	return strRest.IsEmpty() ? CString(_T("0")) : strRest;
}

void CPlotSupport::AddPlotAbility(LPCTSTR strPlotCost, BOOL bDocAurlock)
{
	// "You may pay [cost] and exile this card from your hand. Plot only as a sorcery." (an activated ability from the hand, as
	// Foretell)
	CString strCost = bDocAurlock ? ReducePlotCost(strPlotCost) : CString(strPlotCost);
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(m_pCard, (LPCTSTR)strCost));
	cpAbility->SetPlayableFrom(ZoneId::Hand);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityName(PLOT_ABILITY_NAME);
	if (bDocAurlock)
		cpAbility->SetAbilityText(_T("Plot, {2} less with Doc Aurlock (exile it from your hand; cast it on a later turn without paying its mana cost). Activates"));
	else
		cpAbility->SetAbilityText(_T("Plot (exile it from your hand; cast it on a later turn without paying its mana cost). Activates"));

	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(cpAbility.GetPointer(),
			bDocAurlock ? CPlayableIfTrait::PlayableCallback(this, &CPlotSupport::CanPlotDocAurlock)
						: CPlayableIfTrait::PlayableCallback(this, &CPlotSupport::CanPlot)));
	cpAbility->Add(cpTrait.GetPointer());

	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPlotSupport::BeforePlot));
	m_pCard->AddAbility(cpAbility.GetPointer());
}

void CPlotSupport::SetPlottedSpell(CSpell* pSpell)
{
	// Cast only from exile, as a sorcery, on a later turn, while the card is plotted
	pSpell->SetPlayableFrom(ZoneId::Exile);
	pSpell->SetMainSpell(FALSE);
	pSpell->SetAbilityName(PLOTTED_ABILITY_NAME);
	pSpell->SetAbilityText(_T("Casts plotted (from exile, without paying its mana cost)"));
	if (pSpell->GetAbilityType() == AbilityType::Instant)
		pSpell->SetAbilityType(m_pCard->GetCardType().IsCreature() ? AbilityType::Creature :
			m_pCard->GetCardType().IsArtifact() ? AbilityType::Artifact :
			m_pCard->GetCardType().IsEnchantment() ? AbilityType::Enchantment : AbilityType::Sorcery);

	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(pSpell,
			CPlayableIfTrait::PlayableCallback(this, &CPlotSupport::CanCastPlotted)));
	pSpell->Add(cpTrait.GetPointer());
}

CSpell* CPlotSupport::AddPlot(LPCTSTR strPlotCost)
{
	AddPlotAbility(strPlotCost, FALSE);
	AddPlotAbility(strPlotCost, TRUE);

	counted_ptr<CSpell> cpSpell(
		::CreateObject<CSpell>(m_pCard, m_pCard->GetSpells().GetAt(0)->GetAbilityType(), PLOTTED_SPELL_COST, TRUE));
	SetPlottedSpell(cpSpell.GetPointer());
	m_pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

void CPlotSupport::AddPlot(LPCTSTR strPlotCost, CSpell* pPlottedSpell)
{
	AddPlotAbility(strPlotCost, FALSE);
	AddPlotAbility(strPlotCost, TRUE);
	SetPlottedSpell(pPlottedSpell);
}

BOOL CPlotSupport::IsPlottedCard() const
{
	return m_bPlottedCard && m_pCard->GetZoneId() == ZoneId::Exile;
}

BOOL CPlotSupport::IsCastPlotted() const
{
	ZoneId zone = m_pCard->GetZoneId();
	if (zone == ZoneId::Stack)
		return m_bCastPlotted;
	return m_bPlottedPermanent && zone == ZoneId::Battlefield;
}

// Does pPlayer control Doc Aurlock, Grizzled Genius ("Plotting cards from your hand costs {2} less")?
static BOOL ControlsDocAurlock(const CPlayer* pPlayer)
{
	if (!pPlayer)
		return FALSE;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetPrintedCardName() == _T("Doc Aurlock, Grizzled Genius"))
			return TRUE;
	return FALSE;
}

BOOL CPlotSupport::CanPlot(BOOL bIncludeTricks)
{
	// Only from the hand (the ability is activated as a sorcery)
	return m_pCard->GetZoneId() == ZoneId::Hand;
}

BOOL CPlotSupport::CanPlotDocAurlock(BOOL bIncludeTricks)
{
	return m_pCard->GetZoneId() == ZoneId::Hand && ControlsDocAurlock(m_pCard->GetController());
}

BOOL CPlotSupport::CanCastPlotted(BOOL bIncludeTricks)
{
	// On a later turn than the one it was plotted
	return IsPlottedCard() && m_pCard->GetGame()->GetGameTurnNumber() != m_nPlottedTurn;
}

BOOL CPlotSupport::MakePlotted(CPlayer* pByPlayer)
{
	if (m_pCard->GetZoneId() != ZoneId::Exile)
		m_pCard->Move(m_pCard->GetOwner()->GetZoneById(ZoneId::Exile), pByPlayer, MoveType::Others);
	if (m_pCard->GetZoneId() != ZoneId::Exile)
		return FALSE;

	// The move cleared the flags (OnZoneChanged): it's plotted now
	m_bPlottedCard = TRUE;
	m_nPlottedTurn = m_pCard->GetGame()->GetGameTurnNumber();

	// "When this card becomes plotted"
	CSpecialEffectModifier plotEffect(m_pCard, PLOT_TRIGGER_ID);
	plotEffect.ApplyTo(m_pCard);
	return TRUE;
}

bool CPlotSupport::BeforePlot(CAbilityAction* pAction)
{
	if (m_pCard->GetZoneId() != ZoneId::Hand)
		return true;

	MakePlotted(pAction->GetController());
	return true;
}

void CPlotSupport::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != m_pCard || !pFromZone || !pToZone)
		return;

	ZoneId from = pFromZone->GetZoneId();
	ZoneId to = pToZone->GetZoneId();

	if (to == ZoneId::Stack)
	{
		// Only the plotted spell can be cast from exile while the card is plotted
		m_bCastPlotted = (from == ZoneId::Exile && m_bPlottedCard);
		m_bPlottedCard = FALSE;
		m_bPlottedPermanent = FALSE;
		return;
	}

	if (from == ZoneId::Stack && to == ZoneId::Battlefield)
	{
		m_bPlottedPermanent = m_bCastPlotted;
		m_bCastPlotted = FALSE;
		return;
	}

	// Any other move: it isn't plotted any more (MakePlotted sets it again once the card is in exile)
	m_bPlottedCard = FALSE;
	m_bCastPlotted = FALSE;
	m_bPlottedPermanent = FALSE;
}

//____________________________________________________________________________
//
// The crimes of each player: the turn and the number of crimes that turn
static std::map<const CPlayer*, std::pair<int, int> >& GetCrimes()
{
	static std::map<const CPlayer*, std::pair<int, int> > crimes;
	return crimes;
}

BOOL CCrimeSupport::IsCrime(const CPlayer* pController, const CSubjectGroup& group)
{
	if (!pController)
		return FALSE;

	for (CSubjectGroup::PlayerSubjectIterator it = group.PlayerSubjectBegin(); it != group.PlayerSubjectEnd(); ++it)
	{
		const CPlayer* pPlayer = *it;
		if (pPlayer && pPlayer != pController)
			return TRUE;
	}

	for (CSubjectGroup::CardSubjectIterator it = group.CardSubjectBegin(); it != group.CardSubjectEnd(); ++it)
	{
		const CCard* pCard = it->GetPointer();
		if (!pCard)
			continue;
		ZoneId zone = pCard->GetZoneId();
		if ((zone == ZoneId::Battlefield || zone == ZoneId::Stack) && pCard->GetController() && pCard->GetController() != pController)
			return TRUE;
		if (zone == ZoneId::Graveyard && pCard->GetOwner() && pCard->GetOwner() != pController)
			return TRUE;
	}
	return FALSE;
}

void CCrimeSupport::OnTargets(CCard* pSource, CPlayer* pController, const CSubjectGroup* pGroup1, const CSubjectGroup* pGroup2)
{
	if (!pSource || !pController)
		return;
	if (!(pGroup1 && IsCrime(pController, *pGroup1)) && !(pGroup2 && IsCrime(pController, *pGroup2)))
		return;

	int nTurn = pSource->GetGame()->GetGameTurnNumber();
	std::pair<int, int>& crimes = GetCrimes()[pController];
	if (crimes.first != nTurn)
	{
		crimes.first = nTurn;
		crimes.second = 0;
	}
	++crimes.second;

	// "Whenever you commit a crime"
	CSpecialEffectModifier crimeEffect(pSource, CRIME_TRIGGER_ID);
	crimeEffect.ApplyTo(pSource);
}

BOOL CCrimeSupport::HasCommittedCrimeThisTurn(const CPlayer* pPlayer)
{
	return CountCrimesThisTurn(pPlayer) > 0;
}

int CCrimeSupport::CountCrimesThisTurn(const CPlayer* pPlayer)
{
	if (!pPlayer)
		return 0;
	std::map<const CPlayer*, std::pair<int, int> >::const_iterator it = GetCrimes().find(pPlayer);
	if (it == GetCrimes().end() || it->second.first != pPlayer->GetGame()->GetGameTurnNumber())
		return 0;
	return it->second.second;
}

//____________________________________________________________________________
//
// The mana each player spent to cast spells: the turn and the total that turn
static std::map<const CPlayer*, std::pair<int, int> >& GetExpendTotals()
{
	static std::map<const CPlayer*, std::pair<int, int> > totals;
	return totals;
}

void CExpendSupport::OnSpellCast(CCard* pSpell, CPlayer* pController, int nMana)
{
	if (!pSpell || !pController || nMana <= 0)
		return;

	int nTurn = pSpell->GetGame()->GetGameTurnNumber();
	std::pair<int, int>& total = GetExpendTotals()[pController];
	if (total.first != nTurn)
	{
		total.first = nTurn;
		total.second = 0;
	}
	int nBefore = total.second;
	total.second += nMana;

	// "Whenever you expend 4" / "Whenever you expend 8"
	if (nBefore < 4 && total.second >= 4)
	{
		CSpecialEffectModifier expendEffect(pSpell, EXPEND_4_TRIGGER_ID);
		expendEffect.ApplyTo(pSpell);
	}
	if (nBefore < 8 && total.second >= 8)
	{
		CSpecialEffectModifier expendEffect(pSpell, EXPEND_8_TRIGGER_ID);
		expendEffect.ApplyTo(pSpell);
	}
}

int CExpendSupport::GetManaSpentThisTurn(const CPlayer* pPlayer)
{
	if (!pPlayer)
		return 0;
	std::map<const CPlayer*, std::pair<int, int> >::const_iterator it = GetExpendTotals().find(pPlayer);
	if (it == GetExpendTotals().end() || it->second.first != pPlayer->GetGame()->GetGameTurnNumber())
		return 0;
	return it->second.second;
}

//____________________________________________________________________________
//
// Every permanent with "Start your engines!" registers here (see HasStartYourEngines)
static std::map<const CCard*, CSpeedSupport*>& GetSpeedSupports()
{
	static std::map<const CCard*, CSpeedSupport*> speedSupports;
	return speedSupports;
}

CSpeedSupport::CSpeedSupport(CCard* pPermanent)
	: m_pPermanent(pPermanent)
{
	GetSpeedSupports()[pPermanent] = this;
}

CSpeedSupport::~CSpeedSupport()
{
	std::map<const CCard*, CSpeedSupport*>::iterator it = GetSpeedSupports().find(m_pPermanent);
	if (it != GetSpeedSupports().end() && it->second == this)
		GetSpeedSupports().erase(it);
}

BOOL CSpeedSupport::HasStartYourEngines(const CCard* pCard)
{
	return GetSpeedSupports().find(pCard) != GetSpeedSupports().end();
}

void CSpeedSupport::OnEnteringBattlefield(CCard* pCard, CPlayer* pController)
{
	// "If you have no speed, it starts at 1."
	if (pController && pController->GetSpeed() <= 0 && HasStartYourEngines(pCard))
		pController->SetSpeed(1);
}

int CSpeedSupport::GetSpeed(const CPlayer* pPlayer)
{
	return pPlayer ? pPlayer->GetSpeed() : 0;
}

BOOL CSpeedSupport::HasMaxSpeed(const CPlayer* pPlayer)
{
	return pPlayer && pPlayer->HasMaxSpeed();
}

//____________________________________________________________________________
//
// Every card with exhaust registers its Exhaust support here (see Find)
static std::map<const CCard*, CExhaustSupport*>& GetExhaustSupports()
{
	static std::map<const CCard*, CExhaustSupport*> exhaustSupports;
	return exhaustSupports;
}

CExhaustSupport::CExhaustSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_bExhausted(FALSE)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CExhaustSupport::OnZoneChanged))
{
	GetExhaustSupports()[pCard] = this;
	pCard->GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
}

CExhaustSupport::~CExhaustSupport()
{
	std::map<const CCard*, CExhaustSupport*>::iterator it = GetExhaustSupports().find(m_pCard);
	if (it != GetExhaustSupports().end() && it->second == this)
		GetExhaustSupports().erase(it);
}

CExhaustSupport* CExhaustSupport::Find(const CCard* pCard)
{
	std::map<const CCard*, CExhaustSupport*>::const_iterator it = GetExhaustSupports().find(pCard);
	return it != GetExhaustSupports().end() ? it->second : NULL;
}

BOOL CExhaustSupport::IsExhaustAbility(const CAbility* pAbility)
{
	return pAbility && pAbility->GetAbilityName() == EXHAUST_ABILITY_NAME;
}

void CExhaustSupport::SetExhaustAbility(CAbility* pAbility)
{
	pAbility->SetAbilityName(EXHAUST_ABILITY_NAME);

	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(pAbility,
			CPlayableIfTrait::PlayableCallback(this, &CExhaustSupport::CanExhaust)));
	pAbility->Add(cpTrait.GetPointer());
}

void CExhaustSupport::OnExhaustActivated(CPlayer* pController)
{
	m_bExhausted = TRUE;
	if (pController)
		pController->SetActivatedExhaustThisTurn();

	// "Whenever you activate an exhaust ability"
	CSpecialEffectModifier exhaustEffect(m_pCard, EXHAUST_TRIGGER_ID);
	exhaustEffect.ApplyTo(m_pCard);
}

BOOL CExhaustSupport::CanExhaust(BOOL bIncludeTricks)
{
	if (!m_bExhausted)
		return TRUE;

	// Elvish Refueler: "During your turn, as long as you haven't activated an exhaust ability this turn, you may activate exhaust
	// abilities as though they haven't been activated."
	CPlayer* pController = m_pCard->GetController();
	if (!pController || pController != m_pCard->GetGame()->GetActivePlayer() || pController->HasActivatedExhaustThisTurn())
		return FALSE;

	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetPrintedCardName() == _T("Elvish Refueler"))
			return TRUE;
	return FALSE;
}

void CExhaustSupport::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	// A card that changes zones is a new object: its exhaust ability can be activated again
	if (pCard == m_pCard)
		m_bExhausted = FALSE;
}
