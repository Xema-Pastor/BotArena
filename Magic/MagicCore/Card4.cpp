#include "stdafx.h"
#include <map>

#define new DEBUG_NEW

//____________________________________________________________________________
//
CPlaneswalkerCard::CPlaneswalkerCard(CGame* pGame, LPCTSTR strCardName, UINT uID,
					  LPCTSTR strCostText, 
					  const PlaneswalkerType& subtype, int nLoyaltyCounter,
					  CardType cardType, 
					  AbilityType abilityType)
	: CInPlaySpellCard(pGame, strCardName, cardType, uID, strCostText, abilityType)
	, m_Subtype(subtype)
	, m_pLoyaltyCounter(GetCounterContainer()->GetCounter(LOYALTY_COUNTER))
	, m_nLoyaltyCounter(nLoyaltyCounter)
	, m_bTurnAbilityUsed(FALSE)
{
	GetCounterContainer()->ScheduleCounter(LOYALTY_COUNTER, m_nLoyaltyCounter, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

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
	if (!GetController()->IsComputer()) return true;

	CCardFilter cardfilter(new PlaneswalkerTypeComparer(m_Subtype));
	return cardfilter.CountIncluded(GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) == 0;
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
