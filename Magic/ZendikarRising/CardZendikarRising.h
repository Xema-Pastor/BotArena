#pragma once

//____________________________________________________________________________
//
__declspec(dllexport)
counted_ptr<CCard> _cdecl CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID);

//____________________________________________________________________________
//
// Helpers (from Ixalan, see no_vale/PATRONES_MOTOR.md)

class CRiotSupport
{
public:
	CRiotSupport(CCard* pCard);

	// The card itself has riot
	void AddRiotAbility();

	// pCreature enters with riot (Rhythm of the Wild)
	void ApplyRiot(CCard* pCreature);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	void OnRiotSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CCard* m_pCard;
	CSelectionSupport m_Selection;
	ListenerPtr<CardMovementEventSource::Listener> m_cpListener;
};

class CAfterlifeSupport
{
public:
	CAfterlifeSupport(CCard* pCard);

	void AddAfterlifeAbility(int nCount);

protected:
	bool BeforeTokens(CAbilityAction* pAction);

	CCard* m_pCard;
	int m_nCount;
};

class CAdaptSupport
{
public:
	CAdaptSupport(CCard* pCard);

	CAbility* AddAdaptAbility(LPCTSTR strCost, int nCount);

protected:
	bool BeforeAdapt(CAbilityAction* pAction);

	CCard* m_pCard;
	int m_nCount;
};

class CMentorSupport
{
public:
	CMentorSupport(CCreatureCard* pCreature);

	CAbility* AddMentorAbility();

protected:
	bool OnMentorResolving(CAbilityAction* pAction);

	CCreatureCard* m_pCreature;
};

class CProliferateSupport
{
public:
	CProliferateSupport(CCard* pCard);

	void AddProliferateTrigger();
	void Proliferate(CPlayer* pController);

protected:
	void OnPoisonSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CCard* m_pCard;
	CSelectionSupport m_PoisonSelection;
};

class CDuringYourTurnSupport
{
public:
	CDuringYourTurnSupport(CCard* pCard);

	void Add(CEnchantment* pEnchantment);
	void AddTurnTriggers();

protected:
	bool SetNodeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	void Update() const;

	CCard* m_pCard;
	std::vector<CEnchantment*> m_Enchantments;
};

class CCountReduction
{
public:
	typedef int (*CountFunction)(CCard* pCard);

	CCountReduction(CCard* pCard, CountFunction count, int nCount, BOOL bAtLeast)
		: m_pCard(pCard), m_Count(count), m_nCount(nCount), m_bAtLeast(bAtLeast)
	{}

	BOOL IsPlayable(BOOL bIncludeTricks)
	{
		int n = m_Count(m_pCard);
		return m_bAtLeast ? n >= m_nCount : n == m_nCount;
	}

protected:
	CCard* m_pCard;
	CountFunction m_Count;
	int m_nCount;
	BOOL m_bAtLeast;
};

class CColorMaskCondition
{
public:
	CColorMaskCondition(CCard* pCard, int nMask) : m_pCard(pCard), m_nMask(nMask) {}

	BOOL IsPlayable(BOOL bIncludeTricks);

protected:
	CCard* m_pCard;
	int m_nMask;
};

class CDevotionStatSupport
{
public:
	CDevotionStatSupport(CCreatureCard* pCard, CManaCost::Color color, BOOL bPower, BOOL bToughness);

	void Update() const;

protected:
	bool SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	CCreatureCard* m_pCard;
	CManaCost::Color m_Color;
	BOOL m_bPower;
	BOOL m_bToughness;
	mutable CPowerModifier m_PowerModifier;
	mutable CLifeModifier m_LifeModifier;
	mutable BOOL m_bApplied;
};

class CTriomeBase : public CNonbasicLandCard
{
protected:
	CTriomeBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landType,
		LPCTSTR strMana1, LPCTSTR strMana2, LPCTSTR strMana3);
};

class CCrystalBase : public CInPlaySpellCard
{
protected:
	CCrystalBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2, LPCTSTR strMana3);
};

// Comparers (from CardIkoria.h and earlier modules; M21 adds none to the .h)

// Comparers (from CardRivalsOfIxalan.h)
// Comparers (from CardIxalan.h)
// The card passes if it passes any of the comparers (as Hour of Devastation)
struct OrCardComparer : public CardComparer
{
	OrCardComparer(CardComparer* pComparer1, CardComparer* pComparer2)
		: m_pComparer1(pComparer1), m_pComparer2(pComparer2)
	{}

	virtual bool operator()(const CCard* value) const
	{
		return m_pComparer1->operator()(value) || m_pComparer2->operator()(value);
	}

	virtual OrCardComparer* Clone() const
	{
		return new OrCardComparer(m_pComparer1->Clone(), m_pComparer2->Clone());
	}

protected:
	std::auto_ptr<CardComparer> m_pComparer1;
	std::auto_ptr<CardComparer> m_pComparer2;
};

// The card passes if it passes both comparers (as Hour of Devastation)
struct AndCardComparer : public CardComparer
{
	AndCardComparer(CardComparer* pComparer1, CardComparer* pComparer2)
		: m_pComparer1(pComparer1), m_pComparer2(pComparer2)
	{}

	virtual bool operator()(const CCard* value) const
	{
		return m_pComparer1->operator()(value) && m_pComparer2->operator()(value);
	}

	virtual AndCardComparer* Clone() const
	{
		return new AndCardComparer(m_pComparer1->Clone(), m_pComparer2->Clone());
	}

protected:
	std::auto_ptr<CardComparer> m_pComparer1;
	std::auto_ptr<CardComparer> m_pComparer2;
};

// The creature was dealt damage this turn
struct DamagedThisTurnComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(const_cast<CCard*>(value));
		return pCreature && pCreature->GetDamageTakenThisTurn() > 0;
	}

	virtual DamagedThisTurnComparer* Clone() const
	{
		return new DamagedThisTurnComparer();
	}
};

// The card is a Vehicle (it has a crew ability)
struct VehicleComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		return CCrewSupport::Find(value) != NULL;
	}

	virtual VehicleComparer* Clone() const
	{
		return new VehicleComparer();
	}
};

// The controller of the card has the city's blessing
struct CityBlessingComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return pCard->GetController() && pCard->GetController()->HasCityBlessing();
	}

	virtual CityBlessingComparer* Clone() const
	{
		return new CityBlessingComparer();
	}
};

// A land that is the first one with its name among the lands on its battlefield (to count differently named lands)
struct FirstNamedLandComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		if (!pCard->GetCardType().IsLand() || pCard->GetZoneId() != ZoneId::Battlefield)
			return false;

		CZone* pZone = pCard->GetController()->GetZoneById(ZoneId::Battlefield);
		CString strName = pCard->GetPrintedCardName();
		for (int i = 0; i < pZone->GetSize(); ++i)
		{
			const CCard* pOther = pZone->GetAt(i);
			if (pOther == pCard)
				return true;
			if (pOther->GetCardType().IsLand() && pOther->GetPrintedCardName() == strName)
				return false;
		}
		return true;
	}

	virtual FirstNamedLandComparer* Clone() const
	{
		return new FirstNamedLandComparer();
	}
};

// A creature whose power is greater than or equal to the life total of the controller of pSource (Blazing Hope)
struct PowerAtLeastLifeComparer : public CardComparer
{
	PowerAtLeastLifeComparer(const CCard* pSource)
		: m_pSource(pSource)
	{}

	virtual bool operator()(const CCard* pCard) const
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pCard);
		if (!pCreature || !pCard->GetCardType().IsCreature() || !m_pSource->GetController())
			return false;
		return (int)pCreature->GetPower() >= (int)m_pSource->GetController()->GetLife();
	}

	virtual PowerAtLeastLifeComparer* Clone() const
	{
		return new PowerAtLeastLifeComparer(m_pSource);
	}

protected:
	const CCard* m_pSource;
};

// A creature with the greatest power among creatures its controller controls (Triumph of Gerrard)
struct GreatestPowerComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pCard);
		if (!pCreature || !pCard->GetCardType().IsCreature() || pCard->GetZoneId() != ZoneId::Battlefield)
			return false;

		CZone* pBattlefield = pCard->GetController()->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			const CCreatureCard* pOther = dynamic_cast<const CCreatureCard*>(pBattlefield->GetAt(i));
			if (pOther && pOther->GetCardType().IsCreature() && (int)pOther->GetPower() > (int)pCreature->GetPower())
				return false;
		}
		return true;
	}

	virtual GreatestPowerComparer* Clone() const
	{
		return new GreatestPowerComparer();
	}
};

// A player controls a black permanent (Knight of Grace)
struct AnyBlackPermanentComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		CGame* pGame = pCard->GetGame();
		for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
		{
			CZone* pBattlefield = pGame->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
			for (int i = 0; i < pBattlefield->GetSize(); ++i)
				if ((pBattlefield->GetAt(i)->GetCardType() & CardType::Black).Any())
					return true;
		}
		return false;
	}

	virtual AnyBlackPermanentComparer* Clone() const
	{
		return new AnyBlackPermanentComparer();
	}
};

// The card is a Saga (Keldon Warcaller)
struct SagaComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return CSagaSupport::Find(pCard) != NULL;
	}

	virtual SagaComparer* Clone() const
	{
		return new SagaComparer();
	}
};

// A creature blocked by two or more creatures (Rampaging Cyclops)
struct BlockedByTwoComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pCard);
		return pCreature && pCreature->GetBlockedByCount() >= 2;
	}

	virtual BlockedByTwoComparer* Clone() const
	{
		return new BlockedByTwoComparer();
	}
};

// Any player controls a white permanent (Knight of Malice)
struct AnyWhitePermanentComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		CGame* pGame = pCard->GetGame();
		for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
		{
			CZone* pBattlefield = pGame->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
			for (int i = 0; i < pBattlefield->GetSize(); ++i)
				if ((pBattlefield->GetAt(i)->GetCardType() & CardType::White).Any())
					return true;
		}
		return false;
	}

	virtual AnyWhitePermanentComparer* Clone() const
	{
		return new AnyWhitePermanentComparer();
	}
};

// The card is colorless (Infernal Reckoning)
struct ColorlessComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return !(pCard->GetCardType() & CardType::_ColorMask).Any();
	}

	virtual ColorlessComparer* Clone() const
	{
		return new ColorlessComparer();
	}
};

// The creature isn't enchanted or equipped (Novice Knight)
struct NotEnchantedOrEquippedComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		if (pCard->GetEnchantCount() > 0)
			return false;

		CGame* pGame = pCard->GetGame();
		for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
		{
			CZone* pBattlefield = pGame->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
			for (int i = 0; i < pBattlefield->GetSize(); ++i)
				if (pBattlefield->GetAt(i)->GetEquippedOn() == pCard)
					return false;
		}
		return true;
	}

	virtual NotEnchantedOrEquippedComparer* Clone() const
	{
		return new NotEnchantedOrEquippedComparer();
	}
};

// A creature with less power than the given creature (Mentor)
struct LesserPowerComparer : public CardComparer
{
	LesserPowerComparer(const CCreatureCard* pCreature)
		: m_pCreature(pCreature)
	{}

	virtual bool operator()(const CCard* pCard) const
	{
		const CCreatureCard* pOther = dynamic_cast<const CCreatureCard*>(pCard);
		return pOther && pOther != m_pCreature && pOther->GetPower() < m_pCreature->GetPower();
	}

	virtual LesserPowerComparer* Clone() const
	{
		return new LesserPowerComparer(m_pCreature);
	}

protected:
	const CCreatureCard* m_pCreature;
};

// Comparers (from CardRavnicaAllegiance.h)
// "During your turn": the card's controller isn't the active player (spells of the opponents during your turn)
struct NotActivePlayerComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		CCard* pThis = const_cast<CCard*>(pCard);
		return pThis->GetController() != pThis->GetGame()->GetActivePlayer();
	}

	virtual NotActivePlayerComparer* Clone() const
	{
		return new NotActivePlayerComparer();
	}
};

// Comparers (from CardWarOfTheSpark.h)
//
// Creature cards with mana value X or less (Vivien's Arkbow; X is a member of the card)
struct ManaValueAtMostComparer : public CardComparer
{
	ManaValueAtMostComparer(const int* pMaxValue) : m_pMaxValue(pMaxValue) {}

	virtual bool operator()(const CCard* pCard) const
	{
		return pCard->GetCardType().IsCreature() && (int)pCard->GetConvertedManaCost() <= *m_pMaxValue;
	}

	virtual ManaValueAtMostComparer* Clone() const
	{
		return new ManaValueAtMostComparer(m_pMaxValue);
	}

protected:
	const int* m_pMaxValue;
};

//
// Creature cards with the mana value a card is looking for (Neoform; the value is a member of the card)
struct ManaValueEqualComparer : public CardComparer
{
	ManaValueEqualComparer(const int* pValue) : m_pValue(pValue) {}

	virtual bool operator()(const CCard* pCard) const
	{
		return pCard->GetCardType().IsCreature() && (int)pCard->GetConvertedManaCost() == *m_pValue;
	}

	virtual ManaValueEqualComparer* Clone() const
	{
		return new ManaValueEqualComparer(m_pValue);
	}

protected:
	const int* m_pValue;
};

//
// Creatures that attacked or blocked this turn (Gideon's Triumph)
struct AttackedOrBlockedThisTurnComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pCard);
		return pCreature && pCreature->GetCardType().IsCreature() &&
			(pCreature->AttackedThisTurn() || pCreature->IsBlocking() || pCreature->GetCreatureFlag()->HasBlocked());
	}

	virtual AttackedOrBlockedThisTurnComparer* Clone() const
	{
		return new AttackedOrBlockedThisTurnComparer;
	}
};

// Comparers (from CardTherosBeyondDeath.h)
//
// An enchanted creature or an enchantment creature (Nyx Herald)
struct EnchantedOrEnchantmentCreatureComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		return value->GetEnchantCount() > 0 || CardTypeComparer(CardType::GlobalEnchantment, false)(value);
	}
	virtual CardComparer* Clone() const { return new EnchantedOrEnchantmentCreatureComparer(*this); }
};

//
// The card is in a graveyard (Gravebreaker Lamia: "spells you cast from your graveyard")
struct InGraveyardComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		return value->GetZoneId() == ZoneId::Graveyard;
	}

	virtual InGraveyardComparer* Clone() const
	{
		return new InGraveyardComparer();
	}
};

//
// There are ten or more cards in a single graveyard (Swimmer in Nightmares)
struct TenInAnyGraveyardComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		CGame* pGame = const_cast<CCard*>(value)->GetGame();
		for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
			if (pGame->GetPlayer(ip)->GetZoneById(ZoneId::Graveyard)->GetSize() >= 10)
				return true;
		return false;
	}

	virtual TenInAnyGraveyardComparer* Clone() const
	{
		return new TenInAnyGraveyardComparer();
	}
};

//
// The creature is equipped (Dalakos, Crafter of Wonders)
struct EquippedCreatureComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		CCard* pCard = const_cast<CCard*>(value);
		if (!pCard->GetController())
			return false;
		CZone* pBattlefield = pCard->GetController()->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (pBattlefield->GetAt(i)->GetEquippedOn() == pCard)
				return true;
		return false;
	}

	virtual EquippedCreatureComparer* Clone() const
	{
		return new EquippedCreatureComparer();
	}
};

// Its controller doesn't control another creature with power 4 or greater (Warden of the Chained)
struct NoOtherPowerFourComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		CCard* pCard = const_cast<CCard*>(value);
		if (!pCard->GetController())
			return true;
		CZone* pBattlefield = pCard->GetController()->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pBattlefield->GetAt(i));
			if (pCreature && pCreature != pCard && pCreature->GetCardType().IsCreature() && (int)pCreature->GetPower() >= 4)
				return false;
		}
		return true;
	}

	virtual NoOtherPowerFourComparer* Clone() const
	{
		return new NoOtherPowerFourComparer();
	}
};

// Comparers (from CardIkoria.h)
//
// The card has a cycling ability (Zenith Flare; as HasCyclingComparer of Hour of Devastation)
struct HasCyclingAbilityComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		for (int i = 0; i < value->GetAbilityCount(); ++i)
			if (dynamic_cast<const CCyclingSpell*>(value->GetAbility(i)))
				return true;
		return false;
	}

	virtual HasCyclingAbilityComparer* Clone() const
	{
		return new HasCyclingAbilityComparer();
	}
};

// The permanent has no counters (Heartless Act)
struct NoCountersComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		return !value->GetCounterContainer()->HasAnyCounters();
	}

	virtual NoCountersComparer* Clone() const
	{
		return new NoCountersComparer();
	}
};

//
// The card isn't in a hand (Drannith Magistrate: "spells from anywhere other than their hands")
struct NotInHandComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		return value->GetZoneId() != ZoneId::Hand;
	}

	virtual NotInHandComparer* Clone() const
	{
		return new NotInHandComparer();
	}
};

//
// Three or more instant and/or sorcery cards in its controller's graveyard (Spelleater Wolverine)
struct ThreeInstantsSorceriesComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		CPlayer* pController = const_cast<CCard*>(value)->GetController();
		if (!pController)
			return false;
		return CCardFilter::GetFilter(_T("instant cards or sorcery cards"))->CountIncluded(
			pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer()) >= 3;
	}

	virtual ThreeInstantsSorceriesComparer* Clone() const
	{
		return new ThreeInstantsSorceriesComparer();
	}
};

//
// The card has mutate (Pollywog Symbiote): the Ikoria creature cards with mutate, by name (Mutate isn't implemented, but the
// cards still have the keyword)
struct HasMutateComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		static LPCTSTR names[] = {
			_T("Archipelagore"), _T("Auspicious Starrix"), _T("Boneyard Lurker"), _T("Brokkos, Apex of Forever"),
			_T("Cavern Whisperer"), _T("Chittering Harvester"), _T("Cloudpiercer"), _T("Cubwarden"), _T("Dirge Bat"),
			_T("Dreamtail Heron"), _T("Everquill Phoenix"), _T("Gemrazer"), _T("Glowstone Recluse"), _T("Huntmaster Liger"),
			_T("Illuna, Apex of Wishes"), _T("Insatiable Hemophage"), _T("Lore Drakkis"), _T("Majestic Auricorn"),
			_T("Migratory Greathorn"), _T("Necropanther"), _T("Nethroi, Apex of Death"), _T("Parcelbeast"), _T("Porcuparrot"),
			_T("Pouncing Shoreshark"), _T("Regal Leosaur"), _T("Sea-Dasher Octopus"), _T("Snapdax, Apex of the Hunt"),
			_T("Trumpeting Gnarr"), _T("Vadrok, Apex of Thunder"), _T("Vulpikeet"), _T("Zagoth Mamba") };
		for (int i = 0; i < sizeof(names) / sizeof(names[0]); ++i)
			if (!_tcsicmp(value->GetCardName(), names[i]))
				return true;
		return false;
	}

	virtual HasMutateComparer* Clone() const
	{
		return new HasMutateComparer();
	}
};

//____________________________________________________________________________
//
class CBaseCampCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CBaseCampCard);
};

//____________________________________________________________________________
//
class CCrawlingBarrensCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CCrawlingBarrensCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThroneOfMakindiCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CThroneOfMakindiCard);

protected:
	bool BeforeCharge(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// Pathways (modal double-faced lands): the front face is the card class; the back face has a display-only class
class CBranchloftPathwayCard : public TModalDoubleFacedCard<CNonbasicLandCard>
{
	DECLARE_CARD_CSTOR(CBranchloftPathwayCard);
};

class CBoulderloftPathwayCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CBoulderloftPathwayCard);
};

//____________________________________________________________________________
//
class CBrightclimbPathwayCard : public TModalDoubleFacedCard<CNonbasicLandCard>
{
	DECLARE_CARD_CSTOR(CBrightclimbPathwayCard);
};

class CGrimclimbPathwayCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CGrimclimbPathwayCard);
};

//____________________________________________________________________________
//
class CClearwaterPathwayCard : public TModalDoubleFacedCard<CNonbasicLandCard>
{
	DECLARE_CARD_CSTOR(CClearwaterPathwayCard);
};

class CMurkwaterPathwayCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CMurkwaterPathwayCard);
};

//____________________________________________________________________________
//
class CCragcrownPathwayCard : public TModalDoubleFacedCard<CNonbasicLandCard>
{
	DECLARE_CARD_CSTOR(CCragcrownPathwayCard);
};

class CTimbercrownPathwayCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CTimbercrownPathwayCard);
};

//____________________________________________________________________________
//
class CNeedlevergePathwayCard : public TModalDoubleFacedCard<CNonbasicLandCard>
{
	DECLARE_CARD_CSTOR(CNeedlevergePathwayCard);
};

class CPillarvergePathwayCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CPillarvergePathwayCard);
};

//____________________________________________________________________________
//
class CRiverglidePathwayCard : public TModalDoubleFacedCard<CNonbasicLandCard>
{
	DECLARE_CARD_CSTOR(CRiverglidePathwayCard);
};

class CLavaglidePathwayCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CLavaglidePathwayCard);
};

//____________________________________________________________________________
//
class CJaceMirrorMageCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CJaceMirrorMageCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCopy(CAbilityAction* pAction);
	bool BeforeScry(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);

	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
class CNahiriHeirOfTheAncientsCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CNahiriHeirOfTheAncientsCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
	void OnEquipmentSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeLook(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);

	CSelectionSupport m_EquipmentSelection;
	CCardFilter m_LookFilter;
};

//____________________________________________________________________________
//
class CNissaOfShadowedBoughsCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CNissaOfShadowedBoughsCard);

protected:
	bool BeforeLoyalty(CAbilityAction* pAction);
	bool BeforeUntap(CAbilityAction* pAction);
	bool BeforeUntapAnimate(CAbilityAction* pAction);
	bool BeforeCreature(CAbilityAction* pAction);
	void OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CreatureSelection;
};

//____________________________________________________________________________
//
class CBubbleSnareCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CBubbleSnareCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeTap(CAbilityAction* pAction);

	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
class CConfoundingConundrumCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CConfoundingConundrumCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool SetLandContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable std::map<const CPlayer*, int> m_LandsEntered;
};

//____________________________________________________________________________
//
class CFelidarRetreatCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CFelidarRetreatCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_ModeSelection;
};

//____________________________________________________________________________
//
class CJourneyToOblivionCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CJourneyToOblivionCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CNahirisBindingCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CNahirisBindingCard);

protected:
	CCardFilter m_CardFilter;
};

//____________________________________________________________________________
//
class CNissasZendikonCard : public CCard
{
	DECLARE_CARD_CSTOR(CNissasZendikonCard);
};

//____________________________________________________________________________
//
class CRoilingVortexCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRoilingVortexCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRoostOfDrakesCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRoostOfDrakesCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetKickedSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDrake(CAbilityAction* pAction);

	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
// An Equipment with "When this Equipment enters, attach it to target creature you control." (Zendikar Rising)
class CAttachOnEnterEquipmentCard : public CInPlaySpellCard
{
protected:
	CAttachOnEnterEquipmentCard(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost);

	// Adds the equip ability with its bonus; returns it
	CEquipAbility* AddEquip(LPCTSTR strCost, int nPower, int nToughness, CreatureKeyword keywords);
	bool BeforeAttach(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCliffhavenKitesailCard : public CAttachOnEnterEquipmentCard
{
	DECLARE_CARD_CSTOR(CCliffhavenKitesailCard);
};

//____________________________________________________________________________
//
class CForsakenMonumentCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CForsakenMonumentCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMaulOfTheSkyclavesCard : public CAttachOnEnterEquipmentCard
{
	DECLARE_CARD_CSTOR(CMaulOfTheSkyclavesCard);
};

//____________________________________________________________________________
//
class CMindCarverCard : public CAttachOnEnterEquipmentCard
{
	DECLARE_CARD_CSTOR(CMindCarverCard);
};

//____________________________________________________________________________
//
class CRavagersMaceCard : public CAttachOnEnterEquipmentCard
{
	DECLARE_CARD_CSTOR(CRavagersMaceCard);
};

//____________________________________________________________________________
//
class CRelicAmuletCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRelicAmuletCard);

protected:
	bool BeforeCharge(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRelicAxeCard : public CAttachOnEnterEquipmentCard
{
	DECLARE_CARD_CSTOR(CRelicAxeCard);
};

//____________________________________________________________________________
//
class CRelicVialCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRelicVialCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScavengedBladeCard : public CAttachOnEnterEquipmentCard
{
	DECLARE_CARD_CSTOR(CScavengedBladeCard);
};

//____________________________________________________________________________
//
class CSkyclavePickAxeCard : public CAttachOnEnterEquipmentCard
{
	DECLARE_CARD_CSTOR(CSkyclavePickAxeCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSkyclaveRelicCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSkyclaveRelicCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCopies(CAbilityAction* pAction);

	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
class CSpareSuppliesCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSpareSuppliesCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUtilityKnifeCard : public CAttachOnEnterEquipmentCard
{
	DECLARE_CARD_CSTOR(CUtilityKnifeCard);
};

//____________________________________________________________________________
//
// A display-only class for the land back face of a modal double-faced card (its abilities are in the front face's card)
class CMdfcLandBackFaceCard : public CNonbasicLandCard
{
protected:
	CMdfcLandBackFaceCard(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana);
};

//____________________________________________________________________________
//
class CAdventureAwaitsCard : public CCard
{
	DECLARE_CARD_CSTOR(CAdventureAwaitsCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	CCardFilter m_CreatureFilter;
};

//____________________________________________________________________________
//
class CAgadeemsAwakeningCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CAgadeemsAwakeningCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	void OnCreaturesSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

class CAgadeemTheUndercryptCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CAgadeemTheUndercryptCard);
};

//____________________________________________________________________________
//
class CBalaGedRecoveryCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CBalaGedRecoveryCard);
};

class CBalaGedSanctuaryCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CBalaGedSanctuaryCard);
};

//____________________________________________________________________________
//
class CBloodBeckoningCard : public CCard
{
	DECLARE_CARD_CSTOR(CBloodBeckoningCard);
};

//____________________________________________________________________________
//
class CBloodchiefsThirstCard : public CCard
{
	DECLARE_CARD_CSTOR(CBloodchiefsThirstCard);
};

//____________________________________________________________________________
//
class CBloodPriceCard : public CCard
{
	DECLARE_CARD_CSTOR(CBloodPriceCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCleansingWildfireCard : public CCard
{
	DECLARE_CARD_CSTOR(CCleansingWildfireCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCovetedPrizeCard : public CCard
{
	DECLARE_CARD_CSTOR(CCovetedPrizeCard);

protected:
	CSpell* CreateSpell(LPCTSTR strCost);
	bool BeforeResolution(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CEmeriasCallCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CEmeriasCallCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

class CEmeriaShatteredSkyclaveCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CEmeriaShatteredSkyclaveCard);
};

//____________________________________________________________________________
//
class CFeedTheSwarmCard : public CCard
{
	DECLARE_CARD_CSTOR(CFeedTheSwarmCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFieldResearchCard : public CCard
{
	DECLARE_CARD_CSTOR(CFieldResearchCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
class CInscriptionOfInsightCard : public CCard
{
	DECLARE_CARD_CSTOR(CInscriptionOfInsightCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeIllusion(CAbilityAction* pAction);
	bool BeforeAll(CAbilityAction* pAction);
	void CreateIllusion(CPlayer* pPlayer);
};

//____________________________________________________________________________
//
class CInscriptionOfRuinCard : public CCard
{
	DECLARE_CARD_CSTOR(CInscriptionOfRuinCard);

protected:
	bool BeforeAll(CAbilityAction* pAction);

	CCardFilter m_ReturnFilter;
};

//____________________________________________________________________________
//
class CLullmagesDominationCard : public CCard
{
	DECLARE_CARD_CSTOR(CLullmagesDominationCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	bool BeforeCheaper(CAbilityAction* pAction);
	void GainControl(CAbilityAction* pAction, int nX);
};

//____________________________________________________________________________
//
class CMaddeningCacophonyCard : public CCard
{
	DECLARE_CARD_CSTOR(CMaddeningCacophonyCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
class CMakindiStampedeCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CMakindiStampedeCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

class CMakindiMesasCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CMakindiMesasCard);
};

//____________________________________________________________________________
//
class CMindDrainCard : public CCard
{
	DECLARE_CARD_CSTOR(CMindDrainCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNahirisLithoformingCard : public CCard
{
	DECLARE_CARD_CSTOR(CNahirisLithoformingCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COnduInversionCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(COnduInversionCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

class COnduSkyruinsCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(COnduSkyruinsCard);
};

//____________________________________________________________________________
//
class CPelakkaPredationCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CPelakkaPredationCard);

protected:
	CCardFilter m_DiscardFilter;
};

class CPelakkaCavernsCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CPelakkaCavernsCard);
};

//____________________________________________________________________________
//
class CReclaimTheWastesCard : public CCard
{
	DECLARE_CARD_CSTOR(CReclaimTheWastesCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
class CRoilEruptionCard : public CCard
{
	DECLARE_CARD_CSTOR(CRoilEruptionCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
class CScaleTheHeightsCard : public CCard
{
	DECLARE_CARD_CSTOR(CScaleTheHeightsCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSeaGateRestorationCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CSeaGateRestorationCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

class CSeaGateRebornCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CSeaGateRebornCard);
};

//____________________________________________________________________________
//
class CShadowsVerdictCard : public CCard
{
	DECLARE_CARD_CSTOR(CShadowsVerdictCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShatterskullSmashingCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CShatterskullSmashingCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

class CShatterskullTheHammerPassCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CShatterskullTheHammerPassCard);
};

//____________________________________________________________________________
//
class CSkyclavePlunderCard : public CCard
{
	DECLARE_CARD_CSTOR(CSkyclavePlunderCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSongMadTreacheryCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CSongMadTreacheryCard);
};

class CSongMadRuinsCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CSongMadRuinsCard);
};

//____________________________________________________________________________
//
class CStrengthOfSolidarityCard : public CCard
{
	DECLARE_CARD_CSTOR(CStrengthOfSolidarityCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThunderingRebukeCard : public CCard
{
	DECLARE_CARD_CSTOR(CThunderingRebukeCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThwartTheGraveCard : public CCard
{
	DECLARE_CARD_CSTOR(CThwartTheGraveCard);

protected:
	CSpell* CreateSpell(LPCTSTR strCost);
	bool BeforeResolution(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CTurntimberSymbiosisCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CTurntimberSymbiosisCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	CCardFilter m_CreatureFilter;
};

class CTurntimberSerpentineWoodCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CTurntimberSerpentineWoodCard);
};

//____________________________________________________________________________
//
class CVastwoodSurgeCard : public CCard
{
	DECLARE_CARD_CSTOR(CVastwoodSurgeCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
class CZofConsumptionCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CZofConsumptionCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

class CZofBloodbogCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CZofBloodbogCard);
};

//____________________________________________________________________________
//
class CAlliedAssaultCard : public CCard
{
	DECLARE_CARD_CSTOR(CAlliedAssaultCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAnticognitionCard : public CCard
{
	DECLARE_CARD_CSTOR(CAnticognitionCard);

protected:
	BOOL NoOpponentWithEight(BOOL bIncludeTricks);
	BOOL OpponentWithEight(BOOL bIncludeTricks);
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBeyeenVeilCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CBeyeenVeilCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

class CBeyeenCoastCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CBeyeenCoastCard);
};

//____________________________________________________________________________
//
class CBrokenWingsCard : public CCard
{
	DECLARE_CARD_CSTOR(CBrokenWingsCard);
};

//____________________________________________________________________________
//
class CChillingTrapCard : public CCard
{
	DECLARE_CARD_CSTOR(CChillingTrapCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCinderclasmCard : public CCard
{
	DECLARE_CARD_CSTOR(CCinderclasmCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
class CConcertedDefenseCard : public CCard
{
	DECLARE_CARD_CSTOR(CConcertedDefenseCard);

protected:
	std::list<CCountReduction> m_Conditions;
};

//____________________________________________________________________________
//
class CDauntlessUnityCard : public CCard
{
	DECLARE_CARD_CSTOR(CDauntlessUnityCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
class CDeadlyAllianceCard : public CCard
{
	DECLARE_CARD_CSTOR(CDeadlyAllianceCard);

protected:
	CSpell* CreateSpell(LPCTSTR strCost);
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CDeliberateCard : public CCard
{
	DECLARE_CARD_CSTOR(CDeliberateCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGlacialGraspCard : public CCard
{
	DECLARE_CARD_CSTOR(CGlacialGraspCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHagraMaulingCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CHagraMaulingCard);

protected:
	BOOL OpponentWithoutBasicLands(BOOL bIncludeTricks);
};

class CHagraBroodpitCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CHagraBroodpitCard);
};

//____________________________________________________________________________
//
class CInordinateRageCard : public CCard
{
	DECLARE_CARD_CSTOR(CInordinateRageCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInscriptionOfAbundanceCard : public CCard
{
	DECLARE_CARD_CSTOR(CInscriptionOfAbundanceCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
	bool BeforeLife(CAbilityAction* pAction);
	bool BeforeFight(CAbilityAction* pAction);
	bool BeforeAll(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJwariDisruptionCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CJwariDisruptionCard);
};

class CJwariRuinsCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CJwariRuinsCard);
};

//____________________________________________________________________________
//
class CKabiraTakedownCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CKabiraTakedownCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

class CKabiraPlateauCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CKabiraPlateauCard);
};

//____________________________________________________________________________
//
class CKazuulsFuryCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CKazuulsFuryCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

class CKazuulsCliffsCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CKazuulsCliffsCard);
};

//____________________________________________________________________________
//
class CKhalniAmbushCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CKhalniAmbushCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

class CKhalniTerritoryCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CKhalniTerritoryCard);
};

//____________________________________________________________________________
//
class CMalakirRebirthCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CMalakirRebirthCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CCard* m_pTarget;
	int m_nTurn;
};

class CMalakirMireCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CMalakirMireCard);
};

//____________________________________________________________________________
//
class CMightOfMurasaCard : public CCard
{
	DECLARE_CARD_CSTOR(CMightOfMurasaCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
class CMoltenBlastCard : public CCard
{
	DECLARE_CARD_CSTOR(CMoltenBlastCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COblivionsHungerCard : public CCard
{
	DECLARE_CARD_CSTOR(COblivionsHungerCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPracticedTacticsCard : public CCard
{
	DECLARE_CARD_CSTOR(CPracticedTacticsCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CResoluteStrikeCard : public CCard
{
	DECLARE_CARD_CSTOR(CResoluteStrikeCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	void OnEquipmentSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_EquipmentSelection;
};

//____________________________________________________________________________
//
class CRoilingRegrowthCard : public CCard
{
	DECLARE_CARD_CSTOR(CRoilingRegrowthCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSejiriShelterCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CSejiriShelterCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	void OnColorSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_ColorSelection;
};

class CSejiriGlacierCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CSejiriGlacierCard);
};

//____________________________________________________________________________
//
class CShellShieldCard : public CCard
{
	DECLARE_CARD_CSTOR(CShellShieldCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
class CSilundiVisionCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CSilundiVisionCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

class CSilundiIsleCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CSilundiIsleCard);
};

//____________________________________________________________________________
//
class CSizzlingBarrageCard : public CCard
{
	DECLARE_CARD_CSTOR(CSizzlingBarrageCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSoulShatterCard : public CCard
{
	DECLARE_CARD_CSTOR(CSoulShatterCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpikefieldHazardCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CSpikefieldHazardCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

class CSpikefieldCaveCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CSpikefieldCaveCard);
};

//____________________________________________________________________________
//
class CSpoilsOfAdventureCard : public CCard
{
	DECLARE_CARD_CSTOR(CSpoilsOfAdventureCard);

protected:
	CSpell* CreateSpell(LPCTSTR strCost);
	bool BeforeResolution(CAbilityAction* pAction);
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CSynchronizedSpellcraftCard : public CCard
{
	DECLARE_CARD_CSTOR(CSynchronizedSpellcraftCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CValakutAwakeningCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CValakutAwakeningCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

class CValakutStoneforgeCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CValakutStoneforgeCard);
};

//____________________________________________________________________________
//
class CVastwoodFortificationCard : public TModalDoubleFacedCard<CCard>
{
	DECLARE_CARD_CSTOR(CVastwoodFortificationCard);
};

class CVastwoodThicketCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CVastwoodThicketCard);
};

//____________________________________________________________________________
//
class CAngelheartProtectorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAngelheartProtectorCard);

protected:
	bool BeforeIndestructible(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAngelOfDestinyCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAngelOfDestinyCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeGainLife(CAbilityAction* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeLose(CAbilityAction* pAction);

	mutable int m_nAttackTurn;
	mutable std::set<CPlayer*> m_AttackedPlayers;
};

//____________________________________________________________________________
//
class CArchonOfEmeriaCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CArchonOfEmeriaCard);

protected:
	CCardFilter m_NonbasicFilter;
};

//____________________________________________________________________________
//
class CArchpriestOfIonaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArchpriestOfIonaCard);

protected:
	bool SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	void UpdatePower();
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePump(CAbilityAction* pAction);

	int m_nBonus;
};

//____________________________________________________________________________
//
class CAttendedHealerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAttendedHealerCard);

protected:
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeToken(CAbilityAction* pAction);
	bool BeforeLifelink(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CCanyonJerboaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCanyonJerboaCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCliffhavenSellSwordCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCliffhavenSellSwordCard);
};

//____________________________________________________________________________
//
class CEmeriaCaptainCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CEmeriaCaptainCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExpeditionHealerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CExpeditionHealerCard);
};

//____________________________________________________________________________
//
class CFarsightAdeptCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFarsightAdeptCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFearlessFledglingCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFearlessFledglingCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKabiraOutriderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKabiraOutriderCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKitesailClericCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CKitesailClericCard);

protected:
	bool SetKickedContext(CTriggeredModifyCardAbility::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
class CKorBlademasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKorBlademasterCard);
};

//____________________________________________________________________________
//
class CKorCelebrantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKorCelebrantCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLegionAngelCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CLegionAngelCard);
};

//____________________________________________________________________________
//
class CLuminarchAspirantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLuminarchAspirantCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMakindiOxCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMakindiOxCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMesaLynxCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMesaLynxCard);

protected:
	CDuringYourTurnSupport m_DuringYourTurn;
};

//____________________________________________________________________________
//
class CPairedTacticianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPairedTacticianCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CProwlingFelidarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CProwlingFelidarCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSeaGateBanneretCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSeaGateBanneretCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShepherdOfHeroesCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CShepherdOfHeroesCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSkyclaveApparitionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkyclaveApparitionCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeIllusion(CAbilityAction* pAction);

	CCard* m_pExiled;
};

//____________________________________________________________________________
//
class CSkyclaveClericCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CSkyclaveClericCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeGainLife(CAbilityAction* pAction);
};

class CSkyclaveBasilicaCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CSkyclaveBasilicaCard);
};

//____________________________________________________________________________
//
class CSquadCommanderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSquadCommanderCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTazeemRaptorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTazeemRaptorCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTazriBeaconOfUnityCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTazriBeaconOfUnityCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
	CCardFilter m_LookFilter;
};

//____________________________________________________________________________
//
class CAncientGreenwardenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAncientGreenwardenCard);
};

//____________________________________________________________________________
//
class CAshayaSoulOfTheWildCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAshayaSoulOfTheWildCard);

protected:
	counted_ptr<CAbility> CreateManaAbility(CCard* pCard);
};

//____________________________________________________________________________
//
class CCanopyBalothCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCanopyBalothCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCragplateBalothCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCragplateBalothCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CManaCost m_KickerCost;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;	// Listen to this card's zone changes
};

//____________________________________________________________________________
//
class CDauntlessSurvivorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDauntlessSurvivorCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGnarlidColonyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGnarlidColonyCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CManaCost m_KickerCost;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;	// Listen to this card's zone changes
};

//____________________________________________________________________________
//
class CIridescentHornbeetleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIridescentHornbeetleCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeInsects(CAbilityAction* pAction);

	int m_nTurn;
	int m_nCounters;
};

//____________________________________________________________________________
//
class CJoragaVisionaryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJoragaVisionaryCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKazanduMammothCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CKazanduMammothCard);

protected:
	bool SetLandfallContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforePump(CAbilityAction* pAction);
};

class CKazanduValleyCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CKazanduValleyCard);
};

//____________________________________________________________________________
//
class CKazanduNectarpotCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKazanduNectarpotCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKazanduStomperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKazanduStomperCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMurasaBruteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMurasaBruteCard);
};

//____________________________________________________________________________
//
class COranRiefOozeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COranRiefOozeCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeAttackCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScuteSwarmCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScuteSwarmCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpringmantleClericCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpringmantleClericCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;	// Listen to this card's zone changes
};

//____________________________________________________________________________
//
class CSwarmShamblerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSwarmShamblerCard);

protected:
	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforeInsect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTajuruBlightbladeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTajuruBlightbladeCard);
};

//____________________________________________________________________________
//
class CTajuruParagonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTajuruParagonCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReveal(CAbilityAction* pAction);

	CManaCost m_KickerCost;
	CCardFilter m_SharedTypeFilter;
};

//____________________________________________________________________________
//
class CTajuruSnarecasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTajuruSnarecasterCard);
};

//____________________________________________________________________________
//
class CTangledFlorahedronCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CTangledFlorahedronCard);
};

class CTangledValeCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CTangledValeCard);
};

//____________________________________________________________________________
//
class CTauntingArbormageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTauntingArbormageCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeLure(CAbilityAction* pAction);

	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
class CTerritorialScythecatCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTerritorialScythecatCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTurntimberAsceticCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTurntimberAsceticCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVeteranAdventurerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVeteranAdventurerCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CVineGeckoCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVineGeckoCard);

public:
	bool SetKickedSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// The controller of the card has four or more instant and/or sorcery cards in their graveyard (Magmatic Channeler)
struct ControllerFourInstantSorceryComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		if (!value->GetController())
			return false;
		return CCardFilter::GetFilter(_T("instant cards or sorcery cards"))->CountIncluded(
			value->GetController()->GetZoneById(ZoneId::Graveyard)->GetCardContainer()) >= 4;
	}

	virtual ControllerFourInstantSorceryComparer* Clone() const
	{
		return new ControllerFourInstantSorceryComparer();
	}
};

//____________________________________________________________________________
//
class CAkoumHellhoundCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAkoumHellhoundCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAkoumWarriorCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CAkoumWarriorCard);
};

class CAkoumTeethCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CAkoumTeethCard);
};

//____________________________________________________________________________
//
class CArdentElectromancerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArdentElectromancerCard);

protected:
	bool BeforeMana(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExpeditionChampionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CExpeditionChampionCard);
};

//____________________________________________________________________________
//
class CFirebladeChargerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFirebladeChargerCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFissureWizardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFissureWizardCard);

protected:
	bool BeforeRummage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGomaFadaVanguardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGomaFadaVanguardCard);

protected:
	bool BeforeCantBlock(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGrotagBugCatcherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGrotagBugCatcherCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKarganIntimidatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKarganIntimidatorCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeCoward(CAbilityAction* pAction);
	bool BeforeTrample(CAbilityAction* pAction);

	CCardFilter m_NonWarriorFilter;
};

//____________________________________________________________________________
//
class CMagmaticChannelerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMagmaticChannelerCard);
};

//____________________________________________________________________________
//
class CPyroclasticHellionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPyroclasticHellionCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRelicRobberCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRelicRobberCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRockslideSorcererCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRockslideSorcererCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScorchRiderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScorchRiderCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeHaste(CAbilityAction* pAction);

	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
class CShatterskullChargerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShatterskullChargerCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CManaCost m_KickerCost;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;	// Listen to this card's zone changes
};

//____________________________________________________________________________
//
class CShatterskullMinotaurCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShatterskullMinotaurCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CSkyclaveGeopedeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkyclaveGeopedeCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSneakingGuideCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSneakingGuideCard);

protected:
	bool BeforeUnblockable(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpitfireLagacCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpitfireLagacCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTeeterpeakAmbusherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTeeterpeakAmbusherCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThunderingSparkmageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThunderingSparkmageCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTuktukRubblefortCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTuktukRubblefortCard);
};

//____________________________________________________________________________
//
class CWaywardGuideBeastCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWaywardGuideBeastCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAcquisitionsExpertCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAcquisitionsExpertCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CardSelection;
};

//____________________________________________________________________________
//
class CBlackbloomRogueCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CBlackbloomRogueCard);
};

class CBlackbloomBogCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CBlackbloomBogCard);
};

//____________________________________________________________________________
//
class CDemonsDiscipleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDemonsDiscipleCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDranasSilencerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDranasSilencerCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDranaTheLastBloodchiefCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDranaTheLastBloodchiefCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CardSelection;
};

//____________________________________________________________________________
//
class CDreadwurmCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDreadwurmCard);

protected:
	bool BeforeIndestructible(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExpeditionSkulkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CExpeditionSkulkerCard);
};

//____________________________________________________________________________
//
class CGhastlyGloomhunterCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGhastlyGloomhunterCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CManaCost m_KickerCost;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;	// Listen to this card's zone changes
};

//____________________________________________________________________________
//
class CGuulDrazMucklordCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGuulDrazMucklordCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHagraConstrictorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHagraConstrictorCard);
};

//____________________________________________________________________________
//
class CHighbornVampireCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHighbornVampireCard);
};

//____________________________________________________________________________
//
class CMalakirBloodPriestCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMalakirBloodPriestCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMaraudingBlightPriestCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMaraudingBlightPriestCard);

protected:
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeLoseLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNighthawkScavengerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CNighthawkScavengerCard);

protected:
	bool SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	void UpdatePower();

	int m_nBonus;
};

//____________________________________________________________________________
//
class CNimanaSkitterSneakCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNimanaSkitterSneakCard);
};

//____________________________________________________________________________
//
class CNimanaSkydancerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CNimanaSkydancerCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNullpriestOfOblivionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNullpriestOfOblivionCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
class CScionOfTheSwarmCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CScionOfTheSwarmCard);

protected:
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShadowStingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShadowStingerCard);

protected:
	bool BeforeDeathtouch(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforeMill(CAbilityAction* pAction);

	CCardFilter m_RogueFilter;
};

//____________________________________________________________________________
//
class CSkyclaveShadeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkyclaveShadeCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetLandfallContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	BOOL CanCastFromGraveyard(BOOL bIncludeTricks);

	CManaCost m_KickerCost;
	mutable int m_nLandfallTurn;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;	// Listen to this card's zone changes
};

//____________________________________________________________________________
//
class CSkyclaveShadowcatCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkyclaveShadowcatCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable std::map<CCard*, int> m_Counters;
	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CTaboraxHopesDemiseCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTaboraxHopesDemiseCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCascadeSeerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCascadeSeerCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCharixTheRagingIsleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCharixTheRagingIsleCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CClericOfChillDepthsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CClericOfChillDepthsCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::BlockEventCallback,
						   &CWhenSelfAttackedBlocked::SetBlockingEventCallback > TriggeredAbility;

	bool SetBlockContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCreatureCard* pCreature1, CCreatureCard* pCreature2, int n1, int n2) const;
	bool BeforeSkipUntap(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CCoralhelmChroniclerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCoralhelmChroniclerCard);

public:
	bool SetKickedSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCunningGeysermageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCunningGeysermageCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeBounce(CAbilityAction* pAction);

	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
class CExpeditionDivinerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CExpeditionDivinerCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLivingTempestCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CLivingTempestCard);
};

//____________________________________________________________________________
//
class CMasterOfWindsCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMasterOfWindsCard);

protected:
	bool BeforeDrawDiscard(CAbilityAction* pAction);
	bool BeforeChoose(CAbilityAction* pAction);
	void OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_ModeSelection;
};

//____________________________________________________________________________
//
class CMerfolkFalconerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMerfolkFalconerCard);

public:
	bool SetKickedSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMerfolkWindrobberCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMerfolkWindrobberCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforeMill(CAbilityAction* pAction);
	BOOL OpponentWithEight(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CNimbleTrapfinderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNimbleTrapfinderCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CRisenRiptideCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRisenRiptideCard);

public:
	bool SetKickedSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;

protected:
	bool BeforeBase(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRuinCrabCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRuinCrabCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSeafloorStalkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSeafloorStalkerCard);

protected:
	bool BeforeUnblockable(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CSkyclaveSquidCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkyclaveSquidCard);

protected:
	bool BeforeAttack(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSureFootedInfiltratorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSureFootedInfiltratorCard);

protected:
	bool BeforeUnblockable(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_RogueFilter;
};

//____________________________________________________________________________
//
class CTazeemRoilmageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTazeemRoilmageCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
class CThievingSkydiverCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CThievingSkydiverCard);

protected:
	bool BeforeUnkicked(CAbilityAction* pAction);
	bool BeforeKicked(CAbilityAction* pAction);
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSteal(CAbilityAction* pAction);

	int m_nX;
};

//____________________________________________________________________________
//
class CUmaraWizardCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CUmaraWizardCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeFlying(CAbilityAction* pAction);
};

class CUmaraSkyfallsCard : public CMdfcLandBackFaceCard
{
	DECLARE_CARD_CSTOR(CUmaraSkyfallsCard);
};

//____________________________________________________________________________
//
class CWindriderWizardCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CWindriderWizardCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CZulaportDuelistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CZulaportDuelistCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAkiriFearlessVoyagerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAkiriFearlessVoyagerCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeUnattach(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CBrushfireElementalCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBrushfireElementalCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CCardFilter m_BlockerFilter;
};

//____________________________________________________________________________
//
class CClericOfLifesBondCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CClericOfLifesBondCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeCounter(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CGrakmawSkyclaveRavagerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGrakmawSkyclaveRavagerCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
	bool SetSelfDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeHydra(CAbilityAction* pAction);

	mutable std::map<CCard*, int> m_Counters;
};

//____________________________________________________________________________
//
class CKarganWarleaderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKarganWarleaderCard);
};

//____________________________________________________________________________
//
class CKazaRoilChaserCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CKazaRoilChaserCard);
};

//____________________________________________________________________________
//
class CLinvalaShieldOfSeaGateCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CLinvalaShieldOfSeaGateCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeLock(CAbilityAction* pAction);
	bool BeforeChoose(CAbilityAction* pAction);
	void OnKeywordSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_KeywordSelection;
};

//____________________________________________________________________________
//
class CLullmagesFamiliarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLullmagesFamiliarCard);

public:
	bool SetKickedSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMossPitSkeletonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMossPitSkeletonCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CManaCost m_KickerCost;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;	// Listen to this card's zone changes
};

//____________________________________________________________________________
//
class CMurasaRootgrazerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMurasaRootgrazerCard);

protected:
	bool BeforePutLand(CAbilityAction* pAction);
	bool BeforeReturnLand(CAbilityAction* pAction);

	CCardFilter m_BasicLandFilter;
};

//____________________________________________________________________________
//
class CMyriadConstructCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMyriadConstructCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforeSplit(CAbilityAction* pAction);

	CManaCost m_KickerCost;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;	// Listen to this card's zone changes
};

//____________________________________________________________________________
//
class COmnathLocusOfCreationCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COmnathLocusOfCreationCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeLandfall(CAbilityAction* pAction);

	int m_nTurn;
	int m_nResolved;
};

//____________________________________________________________________________
//
class COrahSkyclaveHierophantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COrahSkyclaveHierophantCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPhylathWorldSculptorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPhylathWorldSculptorCard);

protected:
	bool BeforePlants(CAbilityAction* pAction);
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRelicGolemCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRelicGolemCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSeaGateColossusCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSeaGateColossusCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CSkyclaveSentinelCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSkyclaveSentinelCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CManaCost m_KickerCost;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;	// Listen to this card's zone changes
};

//____________________________________________________________________________
//
class CSoaringThoughtThiefCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSoaringThoughtThiefCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeMill(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CStoneworkPackbeastCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStoneworkPackbeastCard);
};

//____________________________________________________________________________
//
class CUmaraMysticCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CUmaraMysticCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVerazolTheSplitCurrentCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVerazolTheSplitCurrentCard);

protected:
	BOOL Never(BOOL bIncludeTricks) { return FALSE; }
	bool BeforeResolution(CAbilityAction* pAction);
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;	// Listen to this card's zone changes
	int m_nX;
};

//____________________________________________________________________________
//
class CYasharnImplacableEarthCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CYasharnImplacableEarthCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_ForestFilter;
	CCardFilter m_PlainsFilter;
};

//____________________________________________________________________________
//
class CZagrasThiefOfHeartbeatsCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CZagrasThiefOfHeartbeatsCard);

protected:
	bool SetPlaneswalkerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CPlaneswalkerCard* pPlaneswalker, Damage damage) const;
	bool BeforeDestroy(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CZarethSanTheTricksterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CZarethSanTheTricksterCard);

protected:
	bool BeforeReanimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
