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

class CAttachOnEnterEquipmentCard : public CInPlaySpellCard
{
protected:
	CAttachOnEnterEquipmentCard(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost);

	// Adds the equip ability with its bonus; returns it
	CEquipAbility* AddEquip(LPCTSTR strCost, int nPower, int nToughness, CreatureKeyword keywords);
	bool BeforeAttach(CAbilityAction* pAction);
};

class CMdfcLandBackFaceCard : public CNonbasicLandCard
{
protected:
	CMdfcLandBackFaceCard(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana);
};

// Comparers (from CardZendikarRising.h)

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
// Snow dual lands of Kaldheim: "Snow Land - <type> <type>. ({T}: Add {C1} or {C2}.) This land enters tapped."
class CSnowDualBase : public CNonbasicLandCard
{
protected:
	CSnowDualBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landTypes, LPCTSTR strMana1, LPCTSTR strMana2);
};

class CAlpineMeadowCard : public CSnowDualBase
{
	DECLARE_CARD_CSTOR(CAlpineMeadowCard);
};

class CArcticTreelineCard : public CSnowDualBase
{
	DECLARE_CARD_CSTOR(CArcticTreelineCard);
};

class CGlacialFloodplainCard : public CSnowDualBase
{
	DECLARE_CARD_CSTOR(CGlacialFloodplainCard);
};

class CHighlandForestCard : public CSnowDualBase
{
	DECLARE_CARD_CSTOR(CHighlandForestCard);
};

class CIceTunnelCard : public CSnowDualBase
{
	DECLARE_CARD_CSTOR(CIceTunnelCard);
};

class CRimewoodFallsCard : public CSnowDualBase
{
	DECLARE_CARD_CSTOR(CRimewoodFallsCard);
};

class CSnowfieldSinkholeCard : public CSnowDualBase
{
	DECLARE_CARD_CSTOR(CSnowfieldSinkholeCard);
};

class CSulfurousMireCard : public CSnowDualBase
{
	DECLARE_CARD_CSTOR(CSulfurousMireCard);
};

class CVolatileFjordCard : public CSnowDualBase
{
	DECLARE_CARD_CSTOR(CVolatileFjordCard);
};

class CWoodlandChasmCard : public CSnowDualBase
{
	DECLARE_CARD_CSTOR(CWoodlandChasmCard);
};

//____________________________________________________________________________
//
class CBarkchannelPathwayCard : public TModalDoubleFacedCard<CNonbasicLandCard>
{
	DECLARE_CARD_CSTOR(CBarkchannelPathwayCard);
};

class CTidechannelPathwayCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CTidechannelPathwayCard);
};

class CBlightstepPathwayCard : public TModalDoubleFacedCard<CNonbasicLandCard>
{
	DECLARE_CARD_CSTOR(CBlightstepPathwayCard);
};

class CSearstepPathwayCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CSearstepPathwayCard);
};

class CDarkborePathwayCard : public TModalDoubleFacedCard<CNonbasicLandCard>
{
	DECLARE_CARD_CSTOR(CDarkborePathwayCard);
};

class CSlitherborePathwayCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CSlitherborePathwayCard);
};

class CHengegatePathwayCard : public TModalDoubleFacedCard<CNonbasicLandCard>
{
	DECLARE_CARD_CSTOR(CHengegatePathwayCard);
};

class CMistgatePathwayCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CMistgatePathwayCard);
};

//____________________________________________________________________________
//
class CAxgardArmoryCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CAxgardArmoryCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_AuraFilter;
	CCardFilter m_EquipmentFilter;
};

//____________________________________________________________________________
//
class CBretagardStrongholdCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CBretagardStrongholdCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFacelessHavenCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CFacelessHavenCard);

protected:
	BOOL CanPaySnow(BOOL bIncludeTricks);
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGatesOfIstfellCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CGatesOfIstfellCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGnottvoldSlumbermoundCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CGnottvoldSlumbermoundCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGreatHallOfStarnheimCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CGreatHallOfStarnheimCard);

protected:
	bool BeforeAngel(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CImmersturmSkullcairnCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CImmersturmSkullcairnCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLittjaraMirrorlakeCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CLittjaraMirrorlakeCard);

protected:
	bool BeforeCopy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPortOfKarfellCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CPortOfKarfellCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_CreatureCardFilter;
};

//____________________________________________________________________________
//
class CShimmerdriftValeCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CShimmerdriftValeCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnColorSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	BOOL IsWhite(BOOL bIncludeTricks) { return m_nColor == 0; }
	BOOL IsBlue(BOOL bIncludeTricks) { return m_nColor == 1; }
	BOOL IsBlack(BOOL bIncludeTricks) { return m_nColor == 2; }
	BOOL IsRed(BOOL bIncludeTricks) { return m_nColor == 3; }
	BOOL IsGreen(BOOL bIncludeTricks) { return m_nColor == 4; }

	CSelectionSupport m_ColorSelection;
	int m_nColor;		// the chosen color (0-4: W, U, B, R, G), -1 until it's chosen
};

//____________________________________________________________________________
//
class CSkemfarElderhallCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CSkemfarElderhallCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSurtlandFrostpyreCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CSurtlandFrostpyreCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheWorldTreeCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CTheWorldTreeCard);

protected:
	counted_ptr<CAbility> CreateWhiteAbility(CCard* pCard);
	counted_ptr<CAbility> CreateBlueAbility(CCard* pCard);
	counted_ptr<CAbility> CreateBlackAbility(CCard* pCard);
	counted_ptr<CAbility> CreateRedAbility(CCard* pCard);
	counted_ptr<CAbility> CreateGreenAbility(CCard* pCard);
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_GodFilter;
};

//____________________________________________________________________________
//
class CTyriteSanctumCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CTyriteSanctumCard);

protected:
	bool BeforeGod(CAbilityAction* pAction);
	bool BeforeIndestructible(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKayaTheInexorableCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CKayaTheInexorableCard);

protected:
	bool BeforeGhostform(CAbilityAction* pAction);
	bool SetGhostformContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeExile(CAbilityAction* pAction);

	mutable std::set<CCard*> m_Ghostform;		// the creatures with Kaya's ghostform counter
};

//____________________________________________________________________________
//
class CNikoArisCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CNikoArisCard);

protected:
	BOOL Never(BOOL bIncludeTricks) { return FALSE; }
	bool BeforeResolution(CAbilityAction* pAction);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeShards(CAbilityAction* pAction);
	bool BeforeUnblockable(CAbilityAction* pAction);
	bool SetPlayerDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool SetCreatureDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const;
	bool BeforeBounce(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeShard(CAbilityAction* pAction);

	int m_nX;
	CCard* m_pUnblockable;		// the creature of the +1 ability (returned to the hand when it deals damage this turn)
	int m_nUnblockableTurn;
};

//____________________________________________________________________________
//
class CTyvarKellCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CTyvarKellCard);

protected:
	counted_ptr<CAbility> CreateManaAbility(CCard* pCard);
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// A creature enchanted by the Rune, or equipped by an Equipment enchanted by the Rune (Kaldheim Runes)
struct RuneBearerComparer : public CardComparer
{
	RuneBearerComparer(CCard* pRune) : m_pRune(pRune) {}

	virtual bool operator()(const CCard* value) const
	{
		CCard* pCard = const_cast<CCard*>(value);
		if (!pCard->GetCardType().IsCreature())
			return false;
		if (EnchantedByComparer(m_pRune)(pCard))
			return true;
		if (!pCard->GetController())
			return false;
		CZone* pBattlefield = pCard->GetController()->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pEquipment = pBattlefield->GetAt(i);
			if (pEquipment->GetEquippedOn() == pCard && EnchantedByComparer(m_pRune)(pEquipment))
				return true;
		}
		return false;
	}

	virtual RuneBearerComparer* Clone() const
	{
		return new RuneBearerComparer(m_pRune);
	}

protected:
	CCard* m_pRune;
};

// A card with foretell (Niko Defies Destiny)
struct HasForetellComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		return CForetellSupport::Find(value) != NULL;
	}

	virtual HasForetellComparer* Clone() const
	{
		return new HasForetellComparer();
	}
};

//____________________________________________________________________________
//
// The Runes: "Enchant permanent. When this Aura enters, draw a card. As long as enchanted permanent is a creature, it <bonus>.
// As long as enchanted permanent is an Equipment, it has 'Equipped creature <bonus>.'"
class CRuneBase : public CEnchantCard
{
protected:
	CRuneBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, int nPower, int nToughness,
		CreatureKeyword creatureKeyword, CardKeyword cardKeyword);

	bool BeforeDraw(CAbilityAction* pAction);
};

class CRuneOfFlightCard : public CRuneBase
{
	DECLARE_CARD_CSTOR(CRuneOfFlightCard);
};

class CRuneOfMightCard : public CRuneBase
{
	DECLARE_CARD_CSTOR(CRuneOfMightCard);
};

class CRuneOfMortalityCard : public CRuneBase
{
	DECLARE_CARD_CSTOR(CRuneOfMortalityCard);
};

class CRuneOfSpeedCard : public CRuneBase
{
	DECLARE_CARD_CSTOR(CRuneOfSpeedCard);
};

class CRuneOfSustenanceCard : public CRuneBase
{
	DECLARE_CARD_CSTOR(CRuneOfSustenanceCard);
};

//____________________________________________________________________________
//
class CArachnoformCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CArachnoformCard);
};

//____________________________________________________________________________
//
class CBindTheMonsterCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CBindTheMonsterCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBoundInGoldCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CBoundInGoldCard);

protected:
	CCardFilter m_CardFilter;
};

//____________________________________________________________________________
//
class CGiantsGraspCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CGiantsGraspCard);

protected:
	bool BeforeSteal(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCard* m_pStolen;
};

//____________________________________________________________________________
//
class CGlitteringFrostCard : public CCard
{
	DECLARE_CARD_CSTOR(CGlitteringFrostCard);

protected:
	counted_ptr<CAbility> CreateEnchantAbility(CCard* pEnchantedCard, CCard* pEnchantCard, ContextValue_& contextValue);
};

//____________________________________________________________________________
//
class CMistsOfLittjaraCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CMistsOfLittjaraCard);
};

//____________________________________________________________________________
//
class CSpectralSteelCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CSpectralSteelCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_ThisCardFilter;
};

//____________________________________________________________________________
//
class CValorOfTheWorthyCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CValorOfTheWorthyCard);

protected:
	bool SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSpirit(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWithercrownCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CWithercrownCard);

protected:
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeChoice(CAbilityAction* pAction);
	void OnChoiceSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_ChoiceSelection;
};

//____________________________________________________________________________
//
class CDoggedPursuitCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDoggedPursuitCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPathToTheWorldTreeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CPathToTheWorldTreeCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRallyTheRanksCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRallyTheRanksCard);

protected:
	OVERRIDE(void, Move)(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType,
		CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);
	void OnTypeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	counted_ptr<CAbility> CreateBonusAbility(CCard* pCard);

	CSelectionSupport m_TypeSelection;
	SingleCreatureType m_SelectedType;
};

//____________________________________________________________________________
//
class CRampageOfTheValkyriesCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRampageOfTheValkyriesCard);

protected:
	bool BeforeAngel(CAbilityAction* pAction);
	bool SetAngelDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSacrifice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// The Sagas of Kaldheim
class CArniSlaysTheTrollCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CArniSlaysTheTrollCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

class CAscentOfTheWorthyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CAscentOfTheWorthyCard);

protected:
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

class CBattleForBretagardCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBattleForBretagardCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

class CBattleOfFrostAndFireCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBattleOfFrostAndFireCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeLoot(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	int m_nTurn;		// the turn chapter III resolved
};

class CBindingTheOldGodsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBindingTheOldGodsCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	CCardFilter m_ForestFilter;
};

class CFallOfTheImpostorCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CFallOfTheImpostorCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

class CFirjasRetributionCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CFirjasRetributionCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

class CForgingTheTyriteSwordCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CForgingTheTyriteSwordCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	CCardFilter m_SearchFilter;
};

class CHaraldUnitesTheElvesCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHaraldUnitesTheElvesCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeShrink(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	CCardFilter m_ElfFilter;
	int m_nTurn;		// the turn chapter III resolved
};

class CInvasionOfTheGiantsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CInvasionOfTheGiantsCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

class CKardursViciousReturnCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CKardursViciousReturnCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

class CNikoDefiesDestinyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CNikoDefiesDestinyCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

class CTheBearsOfLittjaraCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheBearsOfLittjaraCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

class CTheBloodskyMassacreCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheBloodskyMassacreCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeDraw(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	int m_nChapter2Turn;
};

class CTheRavensWarningCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheRavensWarningCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeDraw(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	int m_nChapter2Turn;
	mutable int m_nDrawTurn;
};

class CTheThreeSeasonsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheThreeSeasonsCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

class CTheTricksterGodsHeistCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheTricksterGodsHeistCard);

protected:
	bool BeforeExchange(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

class CWakingTheTrollsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CWakingTheTrollsCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

//____________________________________________________________________________
//
// A Rune card (the engine has no Rune subtype: the Runes of Kaldheim are named "Rune of ...")
struct RuneCardComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		return CardTypeComparer(CardType::_Enchantment, false)(value) && value->GetPrintedCardName().Left(8) == _T("Rune of ");
	}

	virtual RuneCardComparer* Clone() const
	{
		return new RuneCardComparer();
	}
};

//____________________________________________________________________________
//
// The Equipment of Kaldheim that create a creature when they enter: "When this Equipment enters, you may pay <cost>. If you do,
// create <token>, then attach this Equipment to it."
class CTokenEquipmentBase : public CInPlaySpellCard
{
protected:
	CTokenEquipmentBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, LPCTSTR strPayCost,
		LPCTSTR strTokenName, UINT uTokenID, LPCTSTR strEquipCost, int nPower, int nToughness, CreatureKeyword keywords);

	bool BeforeToken(CAbilityAction* pAction);

	CString m_strTokenName;
	UINT m_uTokenID;
};

class CDraugrsHelmCard : public CTokenEquipmentBase
{
	DECLARE_CARD_CSTOR(CDraugrsHelmCard);
};

class CDwarvenHammerCard : public CTokenEquipmentBase
{
	DECLARE_CARD_CSTOR(CDwarvenHammerCard);
};

class CElvenBowCard : public CTokenEquipmentBase
{
	DECLARE_CARD_CSTOR(CElvenBowCard);
};

class CGiantsAmuletCard : public CTokenEquipmentBase
{
	DECLARE_CARD_CSTOR(CGiantsAmuletCard);
};

class CValkyriesSwordCard : public CTokenEquipmentBase
{
	DECLARE_CARD_CSTOR(CValkyriesSwordCard);
};

//____________________________________________________________________________
//
class CBeardedAxeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBeardedAxeCard);

protected:
	bool BeforeEquip(CAbilityAction* pAction);
	counted_ptr<CAbility> CreateEquipmentAbility(CCard* pCard);
};

//____________________________________________________________________________
//
class CGoldveinPickCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGoldveinPickCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRavenWingsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRavenWingsCard);
};

//____________________________________________________________________________
//
class CRunedCrownCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRunedCrownCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_RuneFilter;
};

//____________________________________________________________________________
//
class CTormentorsHelmCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTormentorsHelmCard);

protected:
	bool SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CColossalPlowCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CColossalPlowCard);

protected:
	CCrewSupport m_Crew;
};

class CEsikasChariotCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CEsikasChariotCard);

protected:
	bool BeforeCats(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

class CFuneralLongboatCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CFuneralLongboatCard);

protected:
	CCrewSupport m_Crew;
};

class CGildedAssaultCartCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGildedAssaultCartCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

class CRaidersKarveCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRaidersKarveCard);

protected:
	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CCosmosElixirCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCosmosElixirCard);

protected:
	bool BeforeEndStep(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIcebindPillarCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CIcebindPillarCard);

protected:
	BOOL CanPaySnow(BOOL bIncludeTricks);
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMaskwoodNexusCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMaskwoodNexusCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPyreOfHeroesCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CPyreOfHeroesCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CReplicatingRingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CReplicatingRingCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAlrundsEpiphanyCard : public CCard
{
	DECLARE_CARD_CSTOR(CAlrundsEpiphanyCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CBlessingOfFrostCard : public CCard
{
	DECLARE_CARD_CSTOR(CBlessingOfFrostCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBlizzardBrawlCard : public CCard
{
	DECLARE_CARD_CSTOR(CBlizzardBrawlCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBloodOnTheSnowCard : public CCard
{
	DECLARE_CARD_CSTOR(CBloodOnTheSnowCard);

protected:
	bool BeforeCreatures(CAbilityAction* pAction);
	bool BeforePlaneswalkers(CAbilityAction* pAction);
	void ReturnFromGraveyard(CPlayer* pController);
};

//____________________________________________________________________________
//
class CCripplingFearCard : public CCard
{
	DECLARE_CARD_CSTOR(CCripplingFearCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	void OnTypeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_TypeSelection;
};

//____________________________________________________________________________
//
class CCrushTheWeakCard : public CCard
{
	DECLARE_CARD_CSTOR(CCrushTheWeakCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CDivineGambitCard : public CCard
{
	DECLARE_CARD_CSTOR(CDivineGambitCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CCardFilter m_PermanentFilter;
};

//____________________________________________________________________________
//
class CDoomskarCard : public CCard
{
	DECLARE_CARD_CSTOR(CDoomskarCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CDwarvenReinforcementsCard : public CCard
{
	DECLARE_CARD_CSTOR(CDwarvenReinforcementsCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CFireGiantsFuryCard : public CCard
{
	DECLARE_CARD_CSTOR(CFireGiantsFuryCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGlimpseTheCosmosCard : public CCard
{
	DECLARE_CARD_CSTOR(CGlimpseTheCosmosCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	BOOL ControlsGiant(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CHauntingVoyageCard : public CCard
{
	DECLARE_CARD_CSTOR(CHauntingVoyageCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	void OnTypeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CForetellSupport m_Foretell;
	CSelectionSupport m_TypeSelection;
};

//____________________________________________________________________________
//
class CKingHaraldsRevengeCard : public CCard
{
	DECLARE_CARD_CSTOR(CKingHaraldsRevengeCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRavenformCard : public CCard
{
	DECLARE_CARD_CSTOR(CRavenformCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CRecklessCrewCard : public CCard
{
	DECLARE_CARD_CSTOR(CRecklessCrewCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CReturnUponTheTideCard : public CCard
{
	DECLARE_CARD_CSTOR(CReturnUponTheTideCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CRootsOfWisdomCard : public CCard
{
	DECLARE_CARD_CSTOR(CRootsOfWisdomCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CCardFilter m_ReturnFilter;
};

//____________________________________________________________________________
//
class CSearchForGloryCard : public CCard
{
	DECLARE_CARD_CSTOR(CSearchForGloryCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CCardFilter m_SearchFilter;
};

//____________________________________________________________________________
//
class CSeizeTheSpoilsCard : public CCard
{
	DECLARE_CARD_CSTOR(CSeizeTheSpoilsCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShacklesOfTreacheryCard : public CCard
{
	DECLARE_CARD_CSTOR(CShacklesOfTreacheryCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSkullRaidCard : public CCard
{
	DECLARE_CARD_CSTOR(CSkullRaidCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CStarnheimUnleashedCard : public CCard
{
	DECLARE_CARD_CSTOR(CStarnheimUnleashedCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	bool BeforeForetold(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CStruggleForSkemfarCard : public CCard
{
	DECLARE_CARD_CSTOR(CStruggleForSkemfarCard);

protected:
	void AddFightSpell(LPCTSTR strCost, BOOL bForetold);
	bool BeforeResolution(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CTundraFumaroleCard : public CCard
{
	DECLARE_CARD_CSTOR(CTundraFumaroleCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWeighDownCard : public CCard
{
	DECLARE_CARD_CSTOR(CWeighDownCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CCardFilter m_CreatureCardFilter;
};

//____________________________________________________________________________
//
class CAbsorbIdentityCard : public CCard
{
	DECLARE_CARD_CSTOR(CAbsorbIdentityCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CArmedAndArmoredCard : public CCard
{
	DECLARE_CARD_CSTOR(CArmedAndArmoredCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	void OnDwarfSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_DwarfSelection;
};

//____________________________________________________________________________
//
class CBeholdTheMultiverseCard : public CCard
{
	DECLARE_CARD_CSTOR(CBeholdTheMultiverseCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CDemonBoltCard : public CCard
{
	DECLARE_CARD_CSTOR(CDemonBoltCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CDemonicGiftsCard : public CCard
{
	DECLARE_CARD_CSTOR(CDemonicGiftsCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CCard* m_pTarget;
	int m_nTurn;
};

//____________________________________________________________________________
//
class CDepartTheRealmCard : public CCard
{
	DECLARE_CARD_CSTOR(CDepartTheRealmCard);

protected:
	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CElvenAmbushCard : public CCard
{
	DECLARE_CARD_CSTOR(CElvenAmbushCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFeedTheSerpentCard : public CCard
{
	DECLARE_CARD_CSTOR(CFeedTheSerpentCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFrostBiteCard : public CCard
{
	DECLARE_CARD_CSTOR(CFrostBiteCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGravenLoreCard : public CCard
{
	DECLARE_CARD_CSTOR(CGravenLoreCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIronVerdictCard : public CCard
{
	DECLARE_CARD_CSTOR(CIronVerdictCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CKayasOnslaughtCard : public CCard
{
	DECLARE_CARD_CSTOR(CKayasOnslaughtCard);

protected:
	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CMammothGrowthCard : public CCard
{
	DECLARE_CARD_CSTOR(CMammothGrowthCard);

protected:
	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class COpenTheOmenpathsCard : public CCard
{
	DECLARE_CARD_CSTOR(COpenTheOmenpathsCard);

protected:
	bool BeforeMana(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);

	std::vector<CAbility*> m_ManaSpells;
	std::vector<CString> m_Mana;
};

//____________________________________________________________________________
//
class CPoisonTheCupCard : public CCard
{
	DECLARE_CARD_CSTOR(CPoisonTheCupCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CProvokeTheTrollsCard : public CCard
{
	DECLARE_CARD_CSTOR(CProvokeTheTrollsCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRaiseTheDraugrCard : public CCard
{
	DECLARE_CARD_CSTOR(CRaiseTheDraugrCard);

protected:
	bool BeforeOne(CAbilityAction* pAction);
	bool BeforeTwo(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRiseOfTheDreadMarnCard : public CCard
{
	DECLARE_CARD_CSTOR(CRiseOfTheDreadMarnCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeResolution(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
	mutable int m_nTurn;
	mutable int m_nDied;
};

//____________________________________________________________________________
//
class CRunAshoreCard : public CCard
{
	DECLARE_CARD_CSTOR(CRunAshoreCard);

protected:
	bool BeforeLibrary(CAbilityAction* pAction);
	bool BeforeBounce(CAbilityAction* pAction);
	bool BeforeBoth(CAbilityAction* pAction);
	void AskTopOrBottom(CCard* pCard);
	void OnPlaceSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_PlaceSelection;
};

//____________________________________________________________________________
//
class CSawItComingCard : public CCard
{
	DECLARE_CARD_CSTOR(CSawItComingCard);

protected:
	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CSmashingSuccessCard : public CCard
{
	DECLARE_CARD_CSTOR(CSmashingSuccessCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSnakeskinVeilCard : public CCard
{
	DECLARE_CARD_CSTOR(CSnakeskinVeilCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSquashCard : public CCard
{
	DECLARE_CARD_CSTOR(CSquashCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	BOOL ControlsGiant(BOOL bIncludeTricks);
	BOOL NoGiant(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CTergridsShadowCard : public CCard
{
	DECLARE_CARD_CSTOR(CTergridsShadowCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CWarhornBlastCard : public CCard
{
	DECLARE_CARD_CSTOR(CWarhornBlastCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CWingsOfTheCosmosCard : public CCard
{
	DECLARE_CARD_CSTOR(CWingsOfTheCosmosCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// The controller of the card has at least N life more than their starting life total (Righteous Valkyrie)
struct LifeAboveStartingComparer : public CardComparer
{
	LifeAboveStartingComparer(int nMore) : m_nMore(nMore) {}

	virtual bool operator()(const CCard* value) const
	{
		CPlayer* pPlayer = value->GetController();
		return pPlayer && pPlayer->GetLife() >= pPlayer->GetStartingLife() + Life(m_nMore);
	}

	virtual LifeAboveStartingComparer* Clone() const
	{
		return new LifeAboveStartingComparer(m_nMore);
	}

protected:
	int m_nMore;
};

// A creature that is enchanted or equipped (Halvar, God of Battle; Warchanter Skald)
struct EnchantedOrEquippedCreatureComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		return value->GetCardType().IsCreature() && (value->GetEnchantCount() > 0 || EquippedCreatureComparer()(value));
	}

	virtual EnchantedOrEquippedCreatureComparer* Clone() const
	{
		return new EnchantedOrEquippedCreatureComparer();
	}
};

//____________________________________________________________________________
//
class CAxgardBraggartCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAxgardBraggartCard);

protected:
	bool BeforeBoast(CAbilityAction* pAction);

	CBoastSupport m_Boast;
};

class CBattershieldWarriorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBattershieldWarriorCard);

protected:
	bool BeforeBoast(CAbilityAction* pAction);

	CBoastSupport m_Boast;
};

class CGoldmawChampionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGoldmawChampionCard);

protected:
	bool BeforeBoast(CAbilityAction* pAction);

	CBoastSupport m_Boast;
};

class CUsherOfTheFallenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUsherOfTheFallenCard);

protected:
	bool BeforeBoast(CAbilityAction* pAction);

	CBoastSupport m_Boast;
};

//____________________________________________________________________________
//
class CBattlefieldRaptorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CBattlefieldRaptorCard);
};

class CBeskirShieldmateCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBeskirShieldmateCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

class CClarionSpiritCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CClarionSpiritCard);

protected:
	bool SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeToken(CAbilityAction* pAction);
};

class CCodespellClericCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCodespellClericCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);

	BOOL m_bSecondSpell;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;	// Listen to this card's zone changes
};

class CDoomskarOracleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDoomskarOracleCard);

protected:
	bool SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeGainLife(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

class CGiantOxCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGiantOxCard);
};

class CGloriousProtectorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGloriousProtectorCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	void OnCreaturesSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeReturn(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
	CSelectionSupport m_CreatureSelection;
	CCountedCardContainer_ m_Exiled;
};

class CGodsHallGuardianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGodsHallGuardianCard);

protected:
	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CHalvarGodOfBattleCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CHalvarGodOfBattleCard);

protected:
	bool SetFaceContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CEnchantment* m_pDoubleStrike;
};

class CSwordOfTheRealmsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSwordOfTheRealmsCard);
};

//____________________________________________________________________________
//
class CMasterSkaldCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMasterSkaldCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_CreatureCardFilter;
};

//____________________________________________________________________________
//
class CReidaneGodOfTheWorthyCard : public TModalDoubleFacedCard<CFlyingCreatureCard>
{
	DECLARE_CARD_CSTOR(CReidaneGodOfTheWorthyCard);

protected:
	bool SetFaceContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	CCardFilter m_SnowLandFilter;
	std::vector<CEnchantment*> m_FrontStatics;
};

class CValkmiraProtectorsShieldCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CValkmiraProtectorsShieldCard);
};

//____________________________________________________________________________
//
class CResplendentMarshalCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CResplendentMarshalCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CardSelection;
};

class CRighteousValkyrieCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CRighteousValkyrieCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeGainLife(CAbilityAction* pAction);
};

class CRuneforgeChampionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRuneforgeChampionCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_RuneFilter;
};

class CShepherdOfTheCosmosCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CShepherdOfTheCosmosCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

class CSigridGodFavoredCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSigridGodFavoredCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

class CStalwartValkyrieCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CStalwartValkyrieCard);

protected:
	CCardFilter m_CreatureCardFilter;
};

class CStarnheimAspirantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStarnheimAspirantCard);
};

class CStarnheimCourserCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CStarnheimCourserCard);
};

class CStorySeekerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStorySeekerCard);
};

class CValkyrieHarbingerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CValkyrieHarbingerCard);

protected:
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeAngel(CAbilityAction* pAction);
};

class CWarchanterSkaldCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWarchanterSkaldCard);

protected:
	bool SetTapContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeToken(CAbilityAction* pAction);
};

class CYouthfulValkyrieCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CYouthfulValkyrieCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBattleMammothCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBattleMammothCard);

protected:
	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforeDraw(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

class CBorealOutriderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBorealOutriderCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	mutable std::set<CCard*> m_Pending;		// the creature spells cast with snow mana (approximated)
};

class CCanopyTacticianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCanopyTacticianCard);
};

class CElderleafMentorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CElderleafMentorCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

class CElvishWarmasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CElvishWarmasterCard);

protected:
	bool SetElfContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeToken(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CEsikaGodOfTheTreeCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CEsikaGodOfTheTreeCard);

protected:
	counted_ptr<CAbility> CreateWhiteAbility(CCard* pCard);
	counted_ptr<CAbility> CreateBlueAbility(CCard* pCard);
	counted_ptr<CAbility> CreateBlackAbility(CCard* pCard);
	counted_ptr<CAbility> CreateRedAbility(CCard* pCard);
	counted_ptr<CAbility> CreateGreenAbility(CCard* pCard);
	bool SetFaceContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeReveal(CAbilityAction* pAction);

	std::vector<CEnchantment*> m_FrontStatics;
};

class CThePrismaticBridgeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CThePrismaticBridgeCard);
};

//____________________________________________________________________________
//
class CFynnTheFangbearerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFynnTheFangbearerCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforePoison(CAbilityAction* pAction);
};

class CGladewalkerRitualistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGladewalkerRitualistCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

class CGnottvoldRecluseCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGnottvoldRecluseCard);
};

class CGrizzledOutriderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGrizzledOutriderCard);
};

class CGuardianGladewalkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGuardianGladewalkerCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

class CHorizonSeekerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHorizonSeekerCard);

protected:
	bool BeforeBoast(CAbilityAction* pAction);

	CBoastSupport m_Boast;
};

class CIcehideTrollCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIcehideTrollCard);

protected:
	BOOL CanPaySnow(BOOL bIncludeTricks);
	bool BeforePump(CAbilityAction* pAction);
};

class CJasperaSentinelCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJasperaSentinelCard);

protected:
	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CJornGodOfWinterCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CJornGodOfWinterCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeUntap(CAbilityAction* pAction);
};

class CKaldringTheRimestaffCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CKaldringTheRimestaffCard);
};

class CKolvoriGodOfKinshipCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CKolvoriGodOfKinshipCard);

protected:
	bool SetFaceContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeLook(CAbilityAction* pAction);

	std::vector<CEnchantment*> m_FrontStatics;
	CCardFilter m_LegendaryFilter;
};

class CTheRinghartCrestCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheRinghartCrestCard);
};

//____________________________________________________________________________
//
class CLittjaraGladeWardenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLittjaraGladeWardenCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);

	CCardFilter m_CreatureCardFilter;
};

class CMaskedVandalCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMaskedVandalCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);

	CCardFilter m_CreatureCardFilter;
};

class COldGrowthTrollCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COldGrowthTrollCard);
};

class CRavenousLindwurmCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRavenousLindwurmCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
};

class CRealmwalkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRealmwalkerCard);
};

class CRootlessYewCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRootlessYewCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_BigCreatureFilter;
};

class CSarulfsPackmateCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSarulfsPackmateCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

class CSculptorOfWinterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSculptorOfWinterCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
};

class CSpiritOfTheAldergardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpiritOfTheAldergardCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_SnowLandFilter;
};

class CToskiBearerOfSecretsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CToskiBearerOfSecretsCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

class CVorinclexMonstrousRaiderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVorinclexMonstrousRaiderCard);
};

//____________________________________________________________________________
//
class CArniBrokenbrowCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArniBrokenbrowCard);

protected:
	bool BeforeBoast(CAbilityAction* pAction);

	CBoastSupport m_Boast;
};

class CAxgardCavalryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAxgardCavalryCard);

protected:
	bool BeforeHaste(CAbilityAction* pAction);
};

class CBasaltRavagerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBasaltRavagerCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBirgiGodOfStorytellingCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CBirgiGodOfStorytellingCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeMana(CAbilityAction* pAction);
};

class CHarnfelHornOfBountyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHarnfelHornOfBountyCard);
};

//____________________________________________________________________________
//
class CBreakneckBerserkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBreakneckBerserkerCard);
};

class CCalamityBearerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCalamityBearerCard);
};

class CCinderheartGiantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCinderheartGiantCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

class CCravenHulkCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCravenHulkCard);
};

class CDoomskarTitanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDoomskarTitanCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

class CDragonkinBerserkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDragonkinBerserkerCard);

protected:
	bool BeforeBoast(CAbilityAction* pAction);

	CBoastSupport m_Boast;
	std::list<CCountReduction> m_Reductions;
};

class CFearlessLiberatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFearlessLiberatorCard);

protected:
	bool BeforeBoast(CAbilityAction* pAction);

	CBoastSupport m_Boast;
};

class CFearlessPupCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFearlessPupCard);

protected:
	bool BeforeBoast(CAbilityAction* pAction);

	CBoastSupport m_Boast;
};

class CFrenziedRaiderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFrenziedRaiderCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

class CGoldspanDragonCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGoldspanDragonCard);

protected:
	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforeTreasure(CAbilityAction* pAction);
};

class CHagiMobCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHagiMobCard);

protected:
	bool BeforeBoast(CAbilityAction* pAction);

	CBoastSupport m_Boast;
};

class CImmersturmRaiderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CImmersturmRaiderCard);

protected:
	bool BeforeRummage(CAbilityAction* pAction);
};

class CMagdaBrazenOutlawCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMagdaBrazenOutlawCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_SearchFilter;
};

class CQuakebringerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CQuakebringerCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

class CSurtlandFlingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSurtlandFlingerCard);

protected:
	bool BeforeFling(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CToralfGodOfFuryCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CToralfGodOfFuryCard);

protected:
	bool SetFaceContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeEquip(CAbilityAction* pAction);
	counted_ptr<CAbility> CreateHammerAbility(CCard* pCard);
	bool BeforeHammer(CAbilityAction* pAction);

	std::vector<CEnchantment*> m_BackStatics;
};

class CToralfsHammerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CToralfsHammerCard);
};

//____________________________________________________________________________
//
class CVaultRobberCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVaultRobberCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);

	CCardFilter m_CreatureCardFilter;
};

//____________________________________________________________________________
//
class CBloodskyBerserkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodskyBerserkerCard);

protected:
	bool SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeCounters(CAbilityAction* pAction);
};

class CBurningRuneDemonCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CBurningRuneDemonCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	void OnCardsSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void OnCardChosen(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_SearchSelection;
	CSelectionSupport m_ChoiceSelection;
};

class CCleavingReaperCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CCleavingReaperCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	BOOL CanReturn(BOOL bIncludeTricks);
	bool BeforeReturn(CAbilityAction* pAction);

	mutable int m_nEnterTurn;
};

class CDeathknellBerserkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDeathknellBerserkerCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeToken(CAbilityAction* pAction);
};

class CDraugrNecromancerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDraugrNecromancerCard);
};

class CDraugrRecruiterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDraugrRecruiterCard);

protected:
	CBoastSupport m_Boast;
};

class CDreadRiderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDreadRiderCard);

protected:
	bool BeforeLoseLife(CAbilityAction* pAction);

	CCardFilter m_CreatureCardFilter;
};

class CDreamDevourerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDreamDevourerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

class CDuskwielderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDuskwielderCard);

protected:
	bool BeforeBoast(CAbilityAction* pAction);

	CBoastSupport m_Boast;
};

//____________________________________________________________________________
//
class CEgonGodOfDeathCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CEgonGodOfDeathCard);

protected:
	bool SetFrontUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool SetBackUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeMill(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_CreatureCardFilter;
};

class CThroneOfDeathCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CThroneOfDeathCard);
};

//____________________________________________________________________________
//
class CElderfangDiscipleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CElderfangDiscipleCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
};

class CElderfangRitualistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CElderfangRitualistCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

class CEradicatorValkyrieCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CEradicatorValkyrieCard);

protected:
	bool BeforeBoast(CAbilityAction* pAction);

	CBoastSupport m_Boast;
	CHexproofFromSupport m_HexproofFrom;
	CCardFilter m_SacrificeFilter;
};

class CGrimDraugrCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGrimDraugrCard);

protected:
	BOOL CanPaySnow(BOOL bIncludeTricks);
	bool BeforePump(CAbilityAction* pAction);
};

class CHailstormValkyrieCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CHailstormValkyrieCard);

protected:
	BOOL CanPaySnow(BOOL bIncludeTricks);
	bool BeforePump(CAbilityAction* pAction);
};

class CInfernalPetCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CInfernalPetCard);

protected:
	bool SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

class CJarlOfTheForsakenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJarlOfTheForsakenCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);

	CForetellSupport m_Foretell;
};

class CKarfellKennelMasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKarfellKennelMasterCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

class CKomasFaithfulCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKomasFaithfulCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

class CPriestOfTheHauntedEdgeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPriestOfTheHauntedEdgeCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

class CRenegadeReaperCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CRenegadeReaperCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

class CSkemfarAvengerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkemfarAvengerCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

class CSkemfarShadowsageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkemfarShadowsageCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_ModeSelection;
};

//____________________________________________________________________________
//
class CTergridGodOfFrightCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CTergridGodOfFrightCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSteal(CAbilityAction* pAction);
	bool BeforeLantern(CAbilityAction* pAction);
	void OnChoiceSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeUntap(CAbilityAction* pAction);

	CSelectionSupport m_ChoiceSelection;
	CCardFilter m_NonlandFilter;
};

class CTergridsLanternCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTergridsLanternCard);
};

//____________________________________________________________________________
//
class CThornmantleStrikerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThornmantleStrikerCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CValkiGodOfLiesCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CValkiGodOfLiesCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReveal(CAbilityAction* pAction);
	void OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeReturn(CAbilityAction* pAction);

	CSelectionSupport m_CreatureSelection;
	CCountedCardContainer_ m_Exiled;
};

class CTibaltCosmicImpostorCard : public CTransformedPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CTibaltCosmicImpostorCard);

protected:
	bool BeforeExileTop(CAbilityAction* pAction);
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeExileGraveyards(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVarragothBloodskySireCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVarragothBloodskySireCard);

protected:
	bool BeforeBoast(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CBoastSupport m_Boast;
	CSelectionSupport m_SearchSelection;
};

class CVengefulReaperCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CVengefulReaperCard);

protected:
	CForetellSupport m_Foretell;
};

//____________________________________________________________________________
//
class CAlrundGodOfTheCosmosCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CAlrundGodOfTheCosmosCard);

protected:
	bool SetFaceContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeChooseType(CAbilityAction* pAction);
	void OnTypeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CSelectionSupport m_TypeSelection;
	std::vector<CEnchantment*> m_BackStatics;
};

class CHakkaWhisperingRavenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHakkaWhisperingRavenCard);
};

//____________________________________________________________________________
//
class CAscendantSpiritCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAscendantSpiritCard);

protected:
	BOOL CanPayTwoSnow(BOOL bIncludeTricks);
	BOOL CanPayThreeSnow(BOOL bIncludeTricks);
	BOOL CanPayFourSnow(BOOL bIncludeTricks);
	bool BeforeWarrior(CAbilityAction* pAction);
	bool BeforeAngel(CAbilityAction* pAction);
	bool BeforeCounters(CAbilityAction* pAction);
	bool SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable BOOL m_bDraws;		// it gained "Whenever this creature deals combat damage to a player, draw a card"
};

class CAuguryRavenCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAuguryRavenCard);

protected:
	CForetellSupport m_Foretell;
};

class CAvalancheCallerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAvalancheCallerCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);
};

class CBergStriderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBergStriderCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

class CBrinebarrowIntruderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBrinebarrowIntruderCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCosimaGodOfTheVoyageCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CCosimaGodOfTheVoyageCard);

protected:
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeExile(CAbilityAction* pAction);
	bool SetLandContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeVoyage(CAbilityAction* pAction);
	void OnVoyageSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool SetVehicleDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeExileTop(CAbilityAction* pAction);

	CSelectionSupport m_VoyageSelection;
	CCrewSupport m_Crew;
	BOOL m_bVoyaging;		// Cosima was exiled by its upkeep ability
};

class CTheOmenkeelCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheOmenkeelCard);
};

//____________________________________________________________________________
//
class CCosmosChargerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CCosmosChargerCard);

protected:
	CForetellSupport m_Foretell;
};

class CCycloneSummonerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCycloneSummonerCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeBounce(CAbilityAction* pAction);
};

class CDraugrThoughtThiefCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDraugrThoughtThiefCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CardSelection;
};

class CFrostAugurCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFrostAugurCard);

protected:
	BOOL CanPaySnow(BOOL bIncludeTricks);
	bool BeforeLook(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CardSelection;
};

class CFrostpeakYetiCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFrostpeakYetiCard);

protected:
	BOOL CanPaySnow(BOOL bIncludeTricks);
	bool BeforeUnblockable(CAbilityAction* pAction);
};

class CFrostpyreArcanistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFrostpyreArcanistCard);

protected:
	BOOL ControlsGiantOrWizard(BOOL bIncludeTricks);
	BOOL NoGiantOrWizard(BOOL bIncludeTricks);
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_SearchFilter;
};

class CIcebreakerKrakenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIcebreakerKrakenCard);

protected:
	bool BeforeFreeze(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
	CCardFilter m_SnowLandFilter;
};

class CIngaRuneEyesCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIngaRuneEyesCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
	bool SetDeathContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDeaths;		// the creatures that died this turn
};

class CKarfellHarbingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKarfellHarbingerCard);
};

class CLittjaraKinseekersCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLittjaraKinseekersCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

class CMistwalkerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMistwalkerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

class COrvarTheAllFormCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COrvarTheAllFormCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeCopy(CAbilityAction* pAction);
};

class CPilferingHawkCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CPilferingHawkCard);

protected:
	BOOL CanPaySnow(BOOL bIncludeTricks);
	bool BeforeLoot(CAbilityAction* pAction);
};

class CSurtlandElementalistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSurtlandElementalistCard);

protected:
	CCardFilter m_GiantFilter;
};

class CUnderseaInvaderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnderseaInvaderCard);
};

//____________________________________________________________________________
//
class CBloodlinePretenderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodlinePretenderCard);

protected:
	bool BeforeChooseType(CAbilityAction* pAction);
	void OnTypeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);

	CSelectionSupport m_TypeSelection;
	SingleCreatureType m_SelectedType;
};

class CFirjaJudgeOfValorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CFirjaJudgeOfValorCard);

protected:
	bool SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeLook(CAbilityAction* pAction);
};

class CHaraldKingOfSkemfarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHaraldKingOfSkemfarCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_LookFilter;
};

class CImmersturmPredatorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CImmersturmPredatorCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeIndestructible(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

class CKardurDoomscourgeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKardurDoomscourgeCard);

protected:
	bool BeforeAttack(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDrain(CAbilityAction* pAction);
};

class CKollTheForgemasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKollTheForgemasterCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);
};

class CKomaCosmosSerpentCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKomaCosmosSerpentCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
	bool BeforeTap(CAbilityAction* pAction);
	bool BeforeIndestructible(CAbilityAction* pAction);

	CCardFilter m_OtherSerpentFilter;
};

class CMajaBretagardProtectorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMajaBretagardProtectorCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

class CNarfiBetrayerKingCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNarfiBetrayerKingCard);

protected:
	BOOL CanPaySnow(BOOL bIncludeTricks);
	bool BeforeReturn(CAbilityAction* pAction);
};

class CSarulfRealmEaterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSarulfRealmEaterCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeExile(CAbilityAction* pAction);
};

class CScornEffigyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScornEffigyCard);

protected:
	CForetellSupport m_Foretell;
};

class CSvellaIceShaperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSvellaIceShaperCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

class CVegaTheWatcherCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CVegaTheWatcherCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
