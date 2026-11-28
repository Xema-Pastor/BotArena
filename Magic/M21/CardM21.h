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

// Comparers (from CardIkoria.h and earlier modules)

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
class CAnimalSanctuaryCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CAnimalSanctuaryCard);
};

//____________________________________________________________________________
//
class CRadiantFountainCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CRadiantFountainCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBasriKetCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CBasriKetCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeEffect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBasriDevotedPaladinCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CBasriDevotedPaladinCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeEffect(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGarrukUnleashedCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CGarrukUnleashedCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeBeast(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGarrukSavageHeraldCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CGarrukSavageHeraldCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeUnblocked(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLilianaWakerOfTheDeadCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CLilianaWakerOfTheDeadCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLilianaDeathMageCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CLilianaDeathMageCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
	bool BeforeLoseLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTeferiMasterOfTimeCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CTeferiMasterOfTimeCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
	bool BeforePhaseOut(CAbilityAction* pAction);
	bool BeforeExtraTurns(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTeferiTimelessVoyagerCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CTeferiTimelessVoyagerCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeTuck(CAbilityAction* pAction);
	bool BeforePhaseOut(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUginTheSpiritDragonCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CUginTheSpiritDragonCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeUltimate(CAbilityAction* pAction);

	CCardFilter m_PermanentFilter;
};

//____________________________________________________________________________
//
class CDemonicEmbraceCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CDemonicEmbraceCard);
};

//____________________________________________________________________________
//
class CDoubleVisionCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDoubleVisionCard);

protected:
	bool SetTriggerContext(CTriggeredCopyCastAbility1::TriggerContextType& triggerContext, CCard* pCard) const;

	mutable int m_nTurn;
	mutable int m_nSpells;
};

//____________________________________________________________________________
//
class CEnthrallingHoldCard : public CCard
{
	DECLARE_CARD_CSTOR(CEnthrallingHoldCard);
};

//____________________________________________________________________________
//
class CGarruksUprisingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGarruksUprisingCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGriffinAerieCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGriffinAerieCard);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLightOfPromiseCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CLightOfPromiseCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeCounters(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CRousingReadCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CRousingReadCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSanctumOfAllCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSanctumOfAllCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_ShrineFilter;
};

//____________________________________________________________________________
//
class CSanctumOfCalmWatersCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSanctumOfCalmWatersCard);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSanctumOfFruitfulHarvestCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSanctumOfFruitfulHarvestCard);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeMana(CAbilityAction* pAction);
	void OnColorSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_ColorSelection;
};

//____________________________________________________________________________
//
class CSanctumOfShatteredHeightsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSanctumOfShatteredHeightsCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CCardFilter m_DiscardFilter;
};

//____________________________________________________________________________
//
class CSanctumOfStoneFangsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSanctumOfStoneFangsCard);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSanctumOfTranquilLightCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSanctumOfTranquilLightCard);

protected:
	BOOL CanReduce0(BOOL bIncludeTricks);
	BOOL CanReduce1(BOOL bIncludeTricks);
	BOOL CanReduce2(BOOL bIncludeTricks);
	BOOL CanReduce3(BOOL bIncludeTricks);
	BOOL CanReduce4(BOOL bIncludeTricks);
	BOOL CanReduce5(BOOL bIncludeTricks);
	CAbility* AddTapAbility(LPCTSTR strCost);
};

//____________________________________________________________________________
//
class CTeferisTutelageCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTeferisTutelageCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBadDealCard : public CCard
{
	DECLARE_CARD_CSTOR(CBadDealCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBasrisAegisCard : public CCard
{
	DECLARE_CARD_CSTOR(CBasrisAegisCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBasrisSolidarityCard : public CCard
{
	DECLARE_CARD_CSTOR(CBasrisSolidarityCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExperimentalOverloadCard : public CCard
{
	DECLARE_CARD_CSTOR(CExperimentalOverloadCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHuntersEdgeCard : public CCard
{
	DECLARE_CARD_CSTOR(CHuntersEdgeCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLilianasScornCard : public CCard
{
	DECLARE_CARD_CSTOR(CLilianasScornCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPeerIntoTheAbyssCard : public CCard
{
	DECLARE_CARD_CSTOR(CPeerIntoTheAbyssCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPestilentHazeCard : public CCard
{
	DECLARE_CARD_CSTOR(CPestilentHazeCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
	bool BeforeLoyalty(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPrimalMightCard : public CCard
{
	DECLARE_CARD_CSTOR(CPrimalMightCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CReadTheTidesCard : public CCard
{
	DECLARE_CARD_CSTOR(CReadTheTidesCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRiseAgainCard : public CCard
{
	DECLARE_CARD_CSTOR(CRiseAgainCard);
};

//____________________________________________________________________________
//
class CSanguineIndulgenceCard : public CCard
{
	DECLARE_CARD_CSTOR(CSanguineIndulgenceCard);

protected:
	BOOL CanReduce(BOOL bIncludeTricks);
	CTargetMoveCardSpell* AddReturnSpell(LPCTSTR strCost);
};

//____________________________________________________________________________
//
class CSecureTheSceneCard : public CCard
{
	DECLARE_CARD_CSTOR(CSecureTheSceneCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSeeTheTruthCard : public CCard
{
	DECLARE_CARD_CSTOR(CSeeTheTruthCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTrackDownCard : public CCard
{
	DECLARE_CARD_CSTOR(CTrackDownCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTraitorousGreedCard : public CCard
{
	DECLARE_CARD_CSTOR(CTraitorousGreedCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	void OnColorSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_ColorSelection;
};

//____________________________________________________________________________
//
class CTransmogrifyCard : public CCard
{
	DECLARE_CARD_CSTOR(CTransmogrifyCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVolcanicSalvoCard : public CCard
{
	DECLARE_CARD_CSTOR(CVolcanicSalvoCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CAlchemistsGiftCard : public CCard
{
	DECLARE_CARD_CSTOR(CAlchemistsGiftCard);

protected:
	bool BeforeDeathtouch(CAbilityAction* pAction);
	bool BeforeLifelink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAngelicAscensionCard : public CCard
{
	DECLARE_CARD_CSTOR(CAngelicAscensionCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDiscontinuityCard : public CCard
{
	DECLARE_CARD_CSTOR(CDiscontinuityCard);

protected:
	BOOL IsYourTurn(BOOL bIncludeTricks);
	void OnResolutionCompleted(const CAbilityAction* pAbilityAction, BOOL bResult);

	ListenerPtr<ResolutionCompletedEventSource::Listener> m_cpEventListener;
	ListenerPtr<ResolutionCompletedEventSource::Listener> m_cpEventListener2;
};

//____________________________________________________________________________
//
class CEliminateCard : public CCard
{
	DECLARE_CARD_CSTOR(CEliminateCard);
};

//____________________________________________________________________________
//
class CFinishingBlowCard : public CCard
{
	DECLARE_CARD_CSTOR(CFinishingBlowCard);
};

//____________________________________________________________________________
//
class CFranticInventoryCard : public CCard
{
	DECLARE_CARD_CSTOR(CFranticInventoryCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFungalRebirthCard : public CCard
{
	DECLARE_CARD_CSTOR(CFungalRebirthCard);

protected:
	bool CountDeath(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeResolution(CAbilityAction* pAction);

	mutable int m_nDeathTurn;
};

//____________________________________________________________________________
//
class CGoblinWizardryCard : public CCard
{
	DECLARE_CARD_CSTOR(CGoblinWizardryCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInvigoratingSurgeCard : public CCard
{
	DECLARE_CARD_CSTOR(CInvigoratingSurgeCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLoftyDenialCard : public CCounterSpellCard
{
	DECLARE_CARD_CSTOR(CLoftyDenialCard);

protected:
	BOOL ControlsFlyer(BOOL bIncludeTricks);
	BOOL ControlsNoFlyer(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CMiscastCard : public CCounterSpellCard
{
	DECLARE_CARD_CSTOR(CMiscastCard);
};

//____________________________________________________________________________
//
class CRainOfRevelationCard : public CCard
{
	DECLARE_CARD_CSTOR(CRainOfRevelationCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRookieMistakeCard : public CCard
{
	DECLARE_CARD_CSTOR(CRookieMistakeCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRunAfoulCard : public CCard
{
	DECLARE_CARD_CSTOR(CRunAfoulCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CCardFilter m_FlyingFilter;
};

//____________________________________________________________________________
//
class CSoulSearCard : public CCard
{
	DECLARE_CARD_CSTOR(CSoulSearCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSwiftResponseCard : public CCard
{
	DECLARE_CARD_CSTOR(CSwiftResponseCard);
};

//____________________________________________________________________________
//
class CUnleashFuryCard : public CCard
{
	DECLARE_CARD_CSTOR(CUnleashFuryCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVillageRitesCard : public CCard
{
	DECLARE_CARD_CSTOR(CVillageRitesCard);
};

//____________________________________________________________________________
//
class CAdherentOfHopeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAdherentOfHopeCard);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAlpineWatchdogCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAlpineWatchdogCard);
};

//____________________________________________________________________________
//
class CAnointedChoristerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAnointedChoristerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAvenGagglemasterCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAvenGagglemasterCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBasrisAcolyteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBasrisAcolyteCard);
};

//____________________________________________________________________________
//
class CBasrisLieutenantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBasrisLieutenantCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int nOld, int nNew);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeToken(CAbilityAction* pAction);

	CCardFilter m_MulticoloredFilter;
	mutable std::map<const CCard*, int> m_PlusCounters;
};

//____________________________________________________________________________
//
class CCelestialEnforcerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCelestialEnforcerCard);

protected:
	BOOL ControlsFlyer(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CDaybreakChargerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDaybreakChargerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFalconerAdeptCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFalconerAdeptCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGaleSwooperCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGaleSwooperCard);

protected:
	bool BeforeFlying(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMangaraTheDiplomatCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMangaraTheDiplomatCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nAttackTurn;
	mutable int m_nAttackers;
	mutable int m_nSpellTurn;
	mutable int m_nSpells;
};

//____________________________________________________________________________
//
class CPackLeaderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPackLeaderCard);

protected:
	bool BeforePrevent(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRambunctiousMuttCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRambunctiousMuttCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSeasonedHallowbladeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSeasonedHallowbladeCard);

protected:
	bool BeforeIndestructible(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSelflessSaviorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSelflessSaviorCard);

protected:
	bool BeforeIndestructible(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSiegeStrikerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSiegeStrikerCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
	void OnCreaturesSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSigiledContenderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSigiledContenderCard);
};

//____________________________________________________________________________
//
class CSpeakerOfTheHeavensCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpeakerOfTheHeavensCard);

protected:
	BOOL HasSevenMoreLife(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CStaunchShieldmateCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStaunchShieldmateCard);
};

//____________________________________________________________________________
//
class CTemperedVeteranCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTemperedVeteranCard);
};

//____________________________________________________________________________
//
class CValorousSteedCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CValorousSteedCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWardedBattlementsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWardedBattlementsCard);
};

//____________________________________________________________________________
//
class CBurlfistOakCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBurlfistOakCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCanopyStalkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCanopyStalkerCard);

protected:
	bool CountDeath(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeGainLife(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDeaths;
};

//____________________________________________________________________________
//
class CDrowsingTyrannodonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDrowsingTyrannodonCard);
};

//____________________________________________________________________________
//
class CElderGargarothCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CElderGargarothCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::BlockEventCallback,
						   &CWhenSelfAttackedBlocked::SetBlockingEventCallback > BlockTriggeredAbility;

	bool BeforeChoose(CAbilityAction* pAction);
	void OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_ModeSelection;
};

//____________________________________________________________________________
//
class CFelineSovereignCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFelineSovereignCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeDestroy(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CGarruksGorehornCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGarruksGorehornCard);
};

//____________________________________________________________________________
//
class CGarruksHarbingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGarruksHarbingerCard);

protected:
	bool SetPlayerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool SetPlaneswalkerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlaneswalkerCard* pPlaneswalker, Damage damage) const;
	bool BeforeLook(CTriggeredAbility<>::TriggeredActionType* pAction);

	CHexproofFromSupport m_HexproofFrom;
	CCardFilter m_LookFilter;
};

//____________________________________________________________________________
//
class CGarruksWarsteedCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGarruksWarsteedCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGnarledSageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGnarledSageCard);

protected:
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforePump(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDraws;
};

//____________________________________________________________________________
//
class CJolraelMwonvuliRecluseCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJolraelMwonvuliRecluseCard);

protected:
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeToken(CAbilityAction* pAction);
	bool BeforeBase(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDraws;
};

//____________________________________________________________________________
//
class CLlanowarVisionaryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLlanowarVisionaryCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COrneryDilophosaurCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COrneryDilophosaurCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPredatoryWurmCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPredatoryWurmCard);
};

//____________________________________________________________________________
//
class CPridemalkinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPridemalkinCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSabertoothMaulerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSabertoothMaulerCard);

protected:
	bool CountDeath(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);

	mutable int m_nDeathTurn;
};

//____________________________________________________________________________
//
class CSkywaySniperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkywaySniperCard);
};

//____________________________________________________________________________
//
class CSporewebWeaverCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSporewebWeaverCard);

protected:
	bool SetEnrageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const;
	bool BeforeToken(CAbilityAction* pAction);

	CHexproofFromSupport m_HexproofFrom;
};

//____________________________________________________________________________
//
class CTrufflesnoutCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTrufflesnoutCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_ModeSelection;
};

//____________________________________________________________________________
//
class CWardenOfTheWoodsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWardenOfTheWoodsCard);

protected:
	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWildwoodPatrolCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWildwoodPatrolCard);
};

//____________________________________________________________________________
//
class CWildwoodScourgeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWildwoodScourgeCard);

protected:
	BOOL Never(BOOL bIncludeTricks) { return FALSE; }
	bool BeforeResolution(CAbilityAction* pAction);
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int nOld, int nNew);
	bool BeforeCounter(CAbilityAction* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
	int m_nX;
};

//____________________________________________________________________________
//
class CBoltHoundCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBoltHoundCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBonePitBruteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBonePitBruteCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBrashTaunterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBrashTaunterCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const;
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeFight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChandrasFiremawCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChandrasFiremawCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChandrasIncineratorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChandrasIncineratorCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChandrasMagmuttCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChandrasMagmuttCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChandrasPyrelingCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChandrasPyrelingCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGadrakTheCrownScourgeCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGadrakTheCrownScourgeCard);

protected:
	bool CountDeath(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeTreasures(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDeaths;
};

//____________________________________________________________________________
//
class CHavocJesterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHavocJesterCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHeartfireImmolatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHeartfireImmolatorCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHellkitePunisherCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CHellkitePunisherCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHobblefiendCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHobblefiendCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CIgneousCurCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIgneousCurCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKeralKeepDisciplesCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKeralKeepDisciplesCard);

protected:
	bool SetLoyaltyContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int nOld, int nNew);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKineticAugurCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKineticAugurCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStormCallerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStormCallerCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSubiraTulzidiCaravannerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSubiraTulzidiCaravannerCard);

protected:
	bool BeforeActivate(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeDraw(CAbilityAction* pAction);

	int m_nActiveTurn;
};

//____________________________________________________________________________
//
class CTerrorOfThePeaksCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTerrorOfThePeaksCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CArchfiendsVesselCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArchfiendsVesselCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDemon(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBloodGluttonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodGluttonCard);
};

//____________________________________________________________________________
//
class CCagedZombieCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCagedZombieCard);

protected:
	bool CountDeath(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	BOOL CreatureDied(BOOL bIncludeTricks);
	bool BeforeLoseLife(CAbilityAction* pAction);

	mutable int m_nDeathTurn;
};

//____________________________________________________________________________
//
class CCarrionGrubCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCarrionGrubCard);

protected:
	bool SetGraveyardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	void UpdateBonus();
	bool BeforeMill(CAbilityAction* pAction);

	int m_nBonus;
};

//____________________________________________________________________________
//
class CCryptLurkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCryptLurkerCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_ModeSelection;
	CCardFilter m_CreatureCardFilter;
};

//____________________________________________________________________________
//
class CGloomSowerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGloomSowerCard);

protected:
	bool SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCreatureCard* pCreature1, CCreatureCard* pCreature2, int n1, int n2) const;
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGoremandCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGoremandCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHoodedBlightfangCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHoodedBlightfangCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeDrain(CAbilityAction* pAction);
	bool SetPlaneswalkerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CPlaneswalkerCard* pPlaneswalker, Damage damage) const;
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKaervekTheSpitefulCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKaervekTheSpitefulCard);
};

//____________________________________________________________________________
//
class CLilianasDevoteeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLilianasDevoteeCard);

protected:
	bool CountDeath(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeToken(CAbilityAction* pAction);

	mutable int m_nDeathTurn;
};

//____________________________________________________________________________
//
class CLilianasScroungerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLilianasScroungerCard);

protected:
	bool CountDeath(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeLoyalty(CAbilityAction* pAction);
	CCard* FindLiliana() const;

	mutable int m_nDeathTurn;
};

//____________________________________________________________________________
//
class CLilianasStandardBearerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLilianasStandardBearerCard);

protected:
	bool CountDeath(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDeaths;
};

//____________________________________________________________________________
//
class CLilianasStewardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLilianasStewardCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMaskedBlackguardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMaskedBlackguardCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSilversmoteGhoulCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSilversmoteGhoulCard);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpiritOfMalevolenceCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpiritOfMalevolenceCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThievesGuildEnforcerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThievesGuildEnforcerCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVitoThornOfTheDuskRoseCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVitoThornOfTheDuskRoseCard);

protected:
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeLoseLife(CAbilityAction* pAction);
	bool BeforeLifelink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBarrinTolarianArchmageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBarrinTolarianArchmageCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	bool CountReturn(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nReturnTurn;
};

//____________________________________________________________________________
//
class CGhostlyPilfererCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGhostlyPilfererCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeUnblockable(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHistorianOfZhalfirCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHistorianOfZhalfirCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKeenGlidemasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKeenGlidemasterCard);
};

//____________________________________________________________________________
//
class CLibraryLarcenistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLibraryLarcenistCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMistralSingerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMistralSingerCard);
};

//____________________________________________________________________________
//
class CMysticSkyfishCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMysticSkyfishCard);

protected:
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeFlying(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDraws;
};

//____________________________________________________________________________
//
class CPursuedWhaleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPursuedWhaleCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRoamingGhostlightCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CRoamingGhostlightCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShacklegeistCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CShacklegeistCard);

protected:
	CCardFilter m_SpiritFilter;
};

//____________________________________________________________________________
//
class CShipwreckDowserCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShipwreckDowserCard);
};

//____________________________________________________________________________
//
class CSpinedMegalodonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpinedMegalodonCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStormwingEntityCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CStormwingEntityCard);

protected:
	bool CountCast(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	BOOL CastInstantOrSorcery(BOOL bIncludeTricks);
	bool BeforeScry(CAbilityAction* pAction);

	mutable int m_nCastTurn;
};

//____________________________________________________________________________
//
class CTeferisProtegeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTeferisProtegeCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTeferisWavecasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTeferisWavecasterCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTideSkimmerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTideSkimmerCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nFlyers;
};

//____________________________________________________________________________
//
class CTolarianKrakenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTolarianKrakenCard);

protected:
	bool BeforeTapUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTomeAnimaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTomeAnimaCard);

protected:
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeUnblockable(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDraws;
};

//____________________________________________________________________________
//
class CWakerOfWavesCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWakerOfWavesCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_SelfFilter;
};

//____________________________________________________________________________
//
class CAlpineHoundmasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAlpineHoundmasterCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChromeReplicatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChromeReplicatorCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CConclaveMentorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CConclaveMentorCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int nOld, int nNew);
	bool BeforeGainLife(CAbilityAction* pAction);

	BOOL m_bAdding;
};

//____________________________________________________________________________
//
class CDireFleetWarmongerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDireFleetWarmongerCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CForgottenSentinelCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CForgottenSentinelCard);
};

//____________________________________________________________________________
//
class CIndulgingPatricianCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CIndulgingPatricianCard);

protected:
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeLoseLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLeafkinAvengerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLeafkinAvengerCard);

protected:
	bool BeforeMana(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNiambiEsteemedSpeakerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNiambiEsteemedSpeakerCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_LegendaryFilter;
};

//____________________________________________________________________________
//
class CObsessiveStitcherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CObsessiveStitcherCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRadhaHeartOfKeldCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRadhaHeartOfKeldCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CDuringYourTurnSupport m_DuringYourTurn;
};

//____________________________________________________________________________
//
class CRinAndSeriInseparableCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRinAndSeriInseparableCard);

protected:
	bool BeforeCat(CAbilityAction* pAction);
	bool BeforeDog(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSparkhunterMasticoreCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSparkhunterMasticoreCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeIndestructible(CAbilityAction* pAction);

	CCardFilter m_PlaneswalkerFilter;
};

//____________________________________________________________________________
//
class CTwinbladeAssassinsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTwinbladeAssassinsCard);

protected:
	bool CountDeath(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nDeathTurn;
};

//____________________________________________________________________________
//
class CWatcherOfTheSpheresCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CWatcherOfTheSpheresCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChromaticOrreryCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CChromaticOrreryCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMaleficScytheCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMaleficScytheCard);

protected:
	bool BeforeEquip(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeLeave(CAbilityAction* pAction);
	void RemoveBonus();

	mutable CCard* m_pBonusCreature;
	int m_nBonus;
};

//____________________________________________________________________________
//
class CMazemindTomeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMazemindTomeCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int nOld, int nNew);
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWitchsCauldronCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CWitchsCauldronCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
