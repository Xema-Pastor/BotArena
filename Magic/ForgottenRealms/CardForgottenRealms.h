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

class CSnowDualBase : public CNonbasicLandCard
{
protected:
	CSnowDualBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landTypes, LPCTSTR strMana1, LPCTSTR strMana2);
};

class CRuneBase : public CEnchantCard
{
protected:
	CRuneBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, int nPower, int nToughness,
		CreatureKeyword creatureKeyword, CardKeyword cardKeyword);

	bool BeforeDraw(CAbilityAction* pAction);
};

class CTokenEquipmentBase : public CInPlaySpellCard
{
protected:
	CTokenEquipmentBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, LPCTSTR strPayCost,
		LPCTSTR strTokenName, UINT uTokenID, LPCTSTR strEquipCost, int nPower, int nToughness, CreatureKeyword keywords);

	bool BeforeToken(CAbilityAction* pAction);

	CString m_strTokenName;
	UINT m_uTokenID;
};

class CLearnSupport
{
public:
	CLearnSupport(CCard* pCard);

	void Learn(CPlayer* pPlayer);

protected:
	void OnLearnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CCard* m_pCard;
	CSelectionSupport m_Selection;
};

class CStxCommandBase : public CCard
{
protected:
	CStxCommandBase(CGame* pGame, LPCTSTR strCardName, UINT nID, BOOL bInstant = FALSE);

	void AddModeSpells(LPCTSTR strCost);

	// A mode without targets (a pair with one targeted mode is a CTargetSpell, without any a CGenericSpell)
	virtual BOOL ModeHasTargets(int nMode) const { return TRUE; }
	// A mode that can't be chosen (not implemented)
	virtual BOOL ModeAvailable(int nMode) const { return TRUE; }
	virtual CardComparer* NewModeComparer(int nMode) const = 0;
	virtual BOOL ModeTargetsPlayers(int nMode) const = 0;
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const = 0;
	virtual LPCTSTR GetModeText(int nMode) const = 0;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction) = 0;

	bool BeforeModes(CAbilityAction* pAction);

	AbilityType m_AbilityType;
	std::vector<std::pair<const CAbility*, int> > m_Spells;	// the spell and its modes (nMode1 * 4 + nMode2)
};

// Comparers (from CardStrixhaven.h and earlier modules)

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

// Comparers (from CardKaldheim.h)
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

// Comparers (from CardStrixhaven.h)
// A monocolored permanent (exactly one color)
struct MonocoloredComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		CardType colors[] = { CardType::White, CardType::Blue, CardType::Black, CardType::Red, CardType::Green };
		int nColors = 0;
		for (int i = 0; i < 5; ++i)
			if (CardTypeComparer(colors[i], false)(pCard))
				++nColors;
		return nColors == 1;
	}

	virtual MonocoloredComparer* Clone() const
	{
		return new MonocoloredComparer();
	}
};

//____________________________________________________________________________
//
// "If you control two or more other lands, this land enters tapped." (the AFR creature lands)
class CAfrCreatureLandBase : public CNonbasicLandCard
{
protected:
	CAfrCreatureLandBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana);

	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CCaveoftheFrostDragonCard : public CAfrCreatureLandBase
{
	DECLARE_CARD_CSTOR(CCaveoftheFrostDragonCard);
};

//____________________________________________________________________________
//
class CDenoftheBugbearCard : public CAfrCreatureLandBase
{
	DECLARE_CARD_CSTOR(CDenoftheBugbearCard);
};

//____________________________________________________________________________
//
class CHallofStormGiantsCard : public CAfrCreatureLandBase
{
	DECLARE_CARD_CSTOR(CHallofStormGiantsCard);

protected:
	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CHiveoftheEyeTyrantCard : public CAfrCreatureLandBase
{
	DECLARE_CARD_CSTOR(CHiveoftheEyeTyrantCard);
};

//____________________________________________________________________________
//
class CLairoftheHydraCard : public CAfrCreatureLandBase
{
	DECLARE_CARD_CSTOR(CLairoftheHydraCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDungeonDescentCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CDungeonDescentCard);

protected:
	bool BeforeVenture(CAbilityAction* pAction);

	CCardFilter m_LegendaryFilter;
};

//____________________________________________________________________________
//
class CTempleoftheDragonQueenCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CTempleoftheDragonQueenCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnColorSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	BOOL IsWhite(BOOL bIncludeTricks) { return m_nColor == 0; }
	BOOL IsBlue(BOOL bIncludeTricks) { return m_nColor == 1; }
	BOOL IsBlack(BOOL bIncludeTricks) { return m_nColor == 2; }
	BOOL IsRed(BOOL bIncludeTricks) { return m_nColor == 3; }
	BOOL IsGreen(BOOL bIncludeTricks) { return m_nColor == 4; }

	CSelectionSupport m_ColorSelection;
	int m_nColor;		// the chosen color (0-4: W, U, B, R, G), -1 until it's chosen
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CTreasureVaultCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CTreasureVaultCard);

protected:
	bool BeforeTreasures(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEllywickTumblestrumCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CEllywickTumblestrumCard);

protected:
	bool BeforeVenture(CAbilityAction* pAction);
	bool BeforeLook(CAbilityAction* pAction);
	void OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CreatureSelection;
};

//____________________________________________________________________________
//
class CGrandMasterofFlowersCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CGrandMasterofFlowersCard);

protected:
	void Update() const;
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeCantAttack(CAbilityAction* pAction);
	bool BeforeSearch(CAbilityAction* pAction);

	mutable std::auto_ptr<CCardIsAlsoAModifier> m_apAnimate;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CLolthSpiderQueenCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CLolthSpiderQueenCard);

protected:
	bool BeforeLoyalty(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeSpiders(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMordenkainenCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CMordenkainenCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeDog(CAbilityAction* pAction);
	bool BeforeExchange(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CZarielArchdukeofAvernusCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CZarielArchdukeofAvernusCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeDevil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// Classes (Adventures in the Forgotten Realms): "(Gain the next level as a sorcery to add its ability.)"
// Member CClassSupport m_Class(this). The level is 1 + the level counters on the Class (lost when it leaves the battlefield).
// - AddLevelAbility(N, cost): "{cost}: Level N" (sorcery speed, only at level N-1).
// - AddLevelStatic(N, enchantment): a static ability of level N (started only at level N or more).
// - AddBecomesLevelTrigger / AddBecomesLevelTargetTrigger: "When this Class becomes level N, ..." (a real triggered ability,
//   CSpecialTrigger with CLASS_LEVEL_TRIGGER_ID + N; the target trigger has no comparer: the card adds it).
// - Triggered abilities of level N check HasLevel(N) in their context functions.
#define CLASS_LEVEL_TRIGGER_ID		60390	// + the level (60392, 60393)
#define CLASS_LEVEL_COUNTER			_T("level counter")

class CClassSupport
{
public:
	CClassSupport(CCard* pClass);

	CAbility* AddLevelAbility(int nLevel, LPCTSTR strCost);
	void AddLevelStatic(int nLevel, CEnchantment* pEnchantment);
	CAbility* AddBecomesLevelTrigger(int nLevel, CAbility::ResolutionStartedCallback callback);
	CTargeting* AddBecomesLevelTargetTrigger(int nLevel, CAbility::ResolutionStartedCallback callback, Characteristic characteristic);

	int GetLevel() const;
	BOOL HasLevel(int nLevel) const { return GetLevel() >= nLevel; }

protected:
	BOOL CanLevel2(BOOL bIncludeTricks);
	BOOL CanLevel3(BOOL bIncludeTricks);
	bool BeforeLevelUp(CAbilityAction* pAction);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	void Update() const;

	CCard* m_pClass;
	CAbility* m_pLevelAbilities[4];
	std::vector<std::pair<int, CEnchantment*> > m_Statics;
};

// "As long as the controller of pSource has completed a dungeon" (Precipitous Drop)
struct SourceCompletedDungeonComparer : public CardComparer
{
	SourceCompletedDungeonComparer(const CCard* pSource) : m_pSource(pSource) {}

	virtual bool operator()(const CCard* pCard) const
	{
		return m_pSource->GetController() && CDungeonSupport::HasCompletedDungeon(m_pSource->GetController()) == TRUE;
	}

	virtual SourceCompletedDungeonComparer* Clone() const
	{
		return new SourceCompletedDungeonComparer(m_pSource);
	}

	const CCard* m_pSource;
};

//____________________________________________________________________________
//
class CBarbarianClassCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBarbarianClassCard);

protected:
	bool SetRollContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const;
	bool BeforePump(CAbilityAction* pAction);

	CClassSupport m_Class;
};

//____________________________________________________________________________
//
class CBardClassCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBardClassCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	CClassSupport m_Class;
};

//____________________________________________________________________________
//
class CCharmedSleepCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CCharmedSleepCard);

protected:
	ListenerPtr<ResolutionCompletedEventSource::Listener> m_cpEventListener;
	void OnResolutionCompleted(const CAbilityAction* pAbilityAction, BOOL bResult);
};

//____________________________________________________________________________
//
class CClericClassCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CClericClassCard);

protected:
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeGainLife(CTriggeredAbility<>::TriggeredActionType* pAction);
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CClassSupport m_Class;
	static bool s_bGaining;	// the extra life is being gained (it doesn't trigger any Cleric Class again)
};

//____________________________________________________________________________
//
class CDruidClassCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDruidClassCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
	bool BeforeAnimate(CAbilityAction* pAction);

	CClassSupport m_Class;
};

//____________________________________________________________________________
//
class CFighterClassCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CFighterClassCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_EquipmentFilter;
};

//____________________________________________________________________________
//
class CFindthePathCard : public CCard
{
	DECLARE_CARD_CSTOR(CFindthePathCard);

protected:
	counted_ptr<CAbility> CreateManaAbility(CCard* pCard);
	bool BeforeVenture(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFlyCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CFlyCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeVenture(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMonkClassCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMonkClassCard);

protected:
	void UpdateReduction() const;
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool SetNodeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeBounce(CAbilityAction* pAction);

	CClassSupport m_Class;
	CEnchantment* m_pReduction;
};

//____________________________________________________________________________
//
class CPaladinClassCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CPaladinClassCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePump(CAbilityAction* pAction);

	CClassSupport m_Class;
	CDuringYourTurnSupport m_DuringYourTurn;
};

//____________________________________________________________________________
//
class CPrecipitousDropCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CPrecipitousDropCard);

protected:
	bool BeforeVenture(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRangerClassCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRangerClassCard);

protected:
	bool BeforeWolf(CAbilityAction* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);

	CClassSupport m_Class;
};

//____________________________________________________________________________
//
class CRayofFrostCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CRayofFrostCard);

protected:
	ListenerPtr<ResolutionCompletedEventSource::Listener> m_cpEventListener;
	void OnResolutionCompleted(const CAbilityAction* pAbilityAction, BOOL bResult);
};

//____________________________________________________________________________
//
class CRogueClassCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRogueClassCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeExile(CAbilityAction* pAction);

	CClassSupport m_Class;
};

//____________________________________________________________________________
//
class CSkeletalSwarmingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSkeletalSwarmingCard);

protected:
	void UpdateBonus() const;
	void RemoveBonus() const;
	bool SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeSkeletons(CAbilityAction* pAction);

	mutable std::map<CCard*, int> m_Bonus;	// the +X/+0 given to each Skeleton
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CSorcererClassCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSorcererClassCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
	counted_ptr<CAbility> CreateBlueAbility(CCard* pCard);
	counted_ptr<CAbility> CreateRedAbility(CCard* pCard);
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDamage(CAbilityAction* pAction);

	CClassSupport m_Class;
	mutable int m_nTurn;		// the turn of the instant and sorcery spells counted
	mutable int m_nSpells;		// the instant and sorcery spells cast this turn
};

//____________________________________________________________________________
//
class CTeleportationCircleCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTeleportationCircleCard);

protected:
	bool BeforeFlicker(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWarlockClassCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CWarlockClassCard);

protected:
	bool SetDiedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDrain(CAbilityAction* pAction);
	bool BeforeLook(CAbilityAction* pAction);
	bool SetLevel3Context(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeLoseLife(CAbilityAction* pAction);

	CClassSupport m_Class;
};

//____________________________________________________________________________
//
class CWizardClassCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CWizardClassCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeCounter(CAbilityAction* pAction);

	CClassSupport m_Class;
};

//____________________________________________________________________________
//
// An Equipment whose only abilities are its bonus and its equip ability ("+2 Mace", Boots of Speed, Greataxe, Ranger's Longbow)
class CAfrSimpleEquipmentCard : public CInPlaySpellCard
{
protected:
	CAfrSimpleEquipmentCard(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, LPCTSTR strEquipCost,
		int nPower, int nToughness, CreatureKeyword keywords);
};

//____________________________________________________________________________
//
class CMaceCard : public CAfrSimpleEquipmentCard
{
	DECLARE_CARD_CSTOR(CMaceCard);
};

//____________________________________________________________________________
//
class CBagofHoldingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBagofHoldingCard);

protected:
	bool SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeLoot(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CBootsofSpeedCard : public CAfrSimpleEquipmentCard
{
	DECLARE_CARD_CSTOR(CBootsofSpeedCard);
};

//____________________________________________________________________________
//
class CDancingSwordCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDancingSwordCard);

protected:
	counted_ptr<CAbility> CreateDiesAbility(CCard* pCard);
	bool BeforeAnimate(CAbilityAction* pAction);
	BOOL CanEquip(BOOL bIncludeTricks) { return !GetIsAlsoA(); }

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CDelversTorchCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDelversTorchCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeVenture(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDuelingRapierCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDuelingRapierCard);

protected:
	bool BeforeAttach(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDungeonMapCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDungeonMapCard);

protected:
	bool BeforeVenture(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEyeofVecnaCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CEyeofVecnaCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFiftyFeetofRopeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CFiftyFeetofRopeCard);

protected:
	bool BeforeCantBlock(CAbilityAction* pAction);
	bool BeforeTieUp(CAbilityAction* pAction);
	bool BeforeVenture(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGoblinMorningstarCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGoblinMorningstarCard);

protected:
	bool BeforeRoll(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGreataxeCard : public CAfrSimpleEquipmentCard
{
	DECLARE_CARD_CSTOR(CGreataxeCard);
};

//____________________________________________________________________________
//
class CHandofVecnaCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHandofVecnaCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeEquip(CAbilityAction* pAction);
	BOOL HandIs(int nCount) const;
	BOOL HandIs0(BOOL bIncludeTricks) { return HandIs(0); }
	BOOL HandIs1(BOOL bIncludeTricks) { return HandIs(1); }
	BOOL HandIs2(BOOL bIncludeTricks) { return HandIs(2); }
	BOOL HandIs3(BOOL bIncludeTricks) { return HandIs(3); }
	BOOL HandIs4(BOOL bIncludeTricks) { return HandIs(4); }
	BOOL HandIs5(BOOL bIncludeTricks) { return HandIs(5); }
	BOOL HandIs6(BOOL bIncludeTricks) { return HandIs(6); }
	BOOL HandIs7(BOOL bIncludeTricks) { return HandIs(7); }
};

//____________________________________________________________________________
//
class CInstrumentoftheBardsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CInstrumentoftheBardsCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeSearch(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CardSelection;
};

//____________________________________________________________________________
//
class CLeatherArmorCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CLeatherArmorCard);
};

//____________________________________________________________________________
//
class CMimicCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMimicCard);
};

//____________________________________________________________________________
//
class COrbofDragonkindCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(COrbofDragonkindCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CardSelection;
};

//____________________________________________________________________________
//
class CPaladinsShieldCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CPaladinsShieldCard);

protected:
	bool BeforeAttach(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPlateArmorCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CPlateArmorCard);

protected:
	bool BeforeEquip(CAbilityAction* pAction);
	BOOL OthersAre(int nCount) const;
	BOOL Others0(BOOL bIncludeTricks) { return OthersAre(0); }
	BOOL Others1(BOOL bIncludeTricks) { return OthersAre(1); }
	BOOL Others2(BOOL bIncludeTricks) { return OthersAre(2); }
	BOOL Others3(BOOL bIncludeTricks) { return OthersAre(3); }
};

//____________________________________________________________________________
//
class CPortableHoleCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CPortableHoleCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CPotionofHealingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CPotionofHealingCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRangersLongbowCard : public CAfrSimpleEquipmentCard
{
	DECLARE_CARD_CSTOR(CRangersLongbowCard);
};

//____________________________________________________________________________
//
class CReapersTalismanCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CReapersTalismanCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeDeathtouch(CAbilityAction* pAction);
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpareDaggerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSpareDaggerCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSphereofAnnihilationCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSphereofAnnihilationCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeExile(CAbilityAction* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CSpikedPitTrapCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSpikedPitTrapCard);

protected:
	bool BeforeRoll(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheBlackstaffofWaterdeepCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheBlackstaffofWaterdeepCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);
	bool SetUntapContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeLeave(CAbilityAction* pAction);
	void RemoveAnimation() const;

	mutable std::auto_ptr<CCardIsAlsoAModifier> m_apAnimate;
	mutable CCard* m_pAnimated;
};

//____________________________________________________________________________
//
class CTheBookofExaltedDeedsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheBookofExaltedDeedsCard);

protected:
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeAngel(CAbilityAction* pAction);
	bool BeforeEnlighten(CAbilityAction* pAction);
	counted_ptr<CAbility> CreateCantLoseAbility(CCard* pCard);
};

//____________________________________________________________________________
//
class CTheBookofVileDarknessCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheBookofVileDarknessCard);

protected:
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeZombie(CAbilityAction* pAction);
	CCard* FindNamed(LPCTSTR strName) const;
	BOOL CanCreateVecna(BOOL bIncludeTricks);
	bool BeforeVecna(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheDeckofManyThingsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheDeckofManyThingsCard);

protected:
	bool BeforeRoll(CAbilityAction* pAction);
	void OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CreatureSelection;
};

//____________________________________________________________________________
//
class CThievesToolsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CThievesToolsCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTreasureChestCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTreasureChestCard);

protected:
	bool BeforeRoll(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CardSelection;
};

//____________________________________________________________________________
//
class CTrickstersTalismanCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTrickstersTalismanCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeCopy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVorpalSwordCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CVorpalSwordCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	bool BeforeActivate(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeLose(CAbilityAction* pAction);

	int m_nActiveTurn;		// the turn of the activated ability ("until end of turn")
};

//____________________________________________________________________________
//
class CCheckforTrapsCard : public CCard
{
	DECLARE_CARD_CSTOR(CCheckforTrapsCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CardSelection;
};

//____________________________________________________________________________
//
class CCompelledDuelCard : public CCard
{
	DECLARE_CARD_CSTOR(CCompelledDuelCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDemogorgonsClutchesCard : public CCard
{
	DECLARE_CARD_CSTOR(CDemogorgonsClutchesCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDevourIntellectCard : public CCard
{
	DECLARE_CARD_CSTOR(CDevourIntellectCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
	bool BeforeChoose(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CardSelection;
};

//____________________________________________________________________________
//
class CFatesReversalCard : public CCard
{
	DECLARE_CARD_CSTOR(CFatesReversalCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGrimBountyCard : public CCard
{
	DECLARE_CARD_CSTOR(CGrimBountyCard);
};

//____________________________________________________________________________
//
class CImprovisedWeaponryCard : public CCard
{
	DECLARE_CARD_CSTOR(CImprovisedWeaponryCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKickintheDoorCard : public CCard
{
	DECLARE_CARD_CSTOR(CKickintheDoorCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	CCardFilter m_NonWallFilter;
};

//____________________________________________________________________________
//
class CLongRestCard : public CCard
{
	DECLARE_CARD_CSTOR(CLongRestCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	void RequestNext(CPlayer* pPlayer);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void Finish(CPlayer* pPlayer);

	CSelectionSupport m_CardSelection;
	int m_nRemaining;				// the cards that can still be returned
	int m_nReturned;				// the cards returned
	std::set<int> m_UsedValues;		// the mana values of the cards returned
};

//____________________________________________________________________________
//
class CMagicMissileCard : public CCard
{
	DECLARE_CARD_CSTOR(CMagicMissileCard);
};

//____________________________________________________________________________
//
class CMeteorSwarmCard : public CCard
{
	DECLARE_CARD_CSTOR(CMeteorSwarmCard);
};

//____________________________________________________________________________
//
class CPowerofPersuasionCard : public CCard
{
	DECLARE_CARD_CSTOR(CPowerofPersuasionCard);

protected:
	bool BeforeRoll(CAbilityAction* pAction);
	void OnPlacementSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_PlacementSelection;
};

//____________________________________________________________________________
//
class CPriceofLoyaltyCard : public CCard
{
	DECLARE_CARD_CSTOR(CPriceofLoyaltyCard);

protected:
	bool BeforeControl(CAbilityAction* pAction);
	bool BeforeControlTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSplitthePartyCard : public CCard
{
	DECLARE_CARD_CSTOR(CSplitthePartyCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	void OnCreaturesSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CreatureSelection;
};

//____________________________________________________________________________
//
class CTashasHideousLaughterCard : public CCard
{
	DECLARE_CARD_CSTOR(CTashasHideousLaughterCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWishCard : public CCard
{
	DECLARE_CARD_CSTOR(CWishCard);

protected:
	bool BeforeWish(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CardSelection;
};

//____________________________________________________________________________
//
class CYouFindaCursedIdolCard : public CCard
{
	DECLARE_CARD_CSTOR(CYouFindaCursedIdolCard);

protected:
	bool BeforeStealEyes(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CYouMeetinaTavernCard : public CCard
{
	DECLARE_CARD_CSTOR(CYouMeetinaTavernCard);

protected:
	bool BeforeFormParty(CAbilityAction* pAction);
	bool BeforeBrawl(CAbilityAction* pAction);

	CCardFilter m_CreatureFilter;
};

//____________________________________________________________________________
//
class CBartheGateCard : public CCard
{
	DECLARE_CARD_CSTOR(CBartheGateCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBullsStrengthCard : public CCard
{
	DECLARE_CARD_CSTOR(CBullsStrengthCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBurningHandsCard : public CCard
{
	DECLARE_CARD_CSTOR(CBurningHandsCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChooseYourWeaponCard : public CCard
{
	DECLARE_CARD_CSTOR(CChooseYourWeaponCard);

protected:
	bool BeforeDouble(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CContactOtherPlaneCard : public CCard
{
	DECLARE_CARD_CSTOR(CContactOtherPlaneCard);

protected:
	bool BeforeRoll(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCriticalHitCard : public CCard
{
	DECLARE_CARD_CSTOR(CCriticalHitCard);

protected:
	bool SetRollContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const;
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDeadlyDisputeCard : public CCard
{
	DECLARE_CARD_CSTOR(CDeadlyDisputeCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CDivineSmiteCard : public CCard
{
	DECLARE_CARD_CSTOR(CDivineSmiteCard);

protected:
	bool BeforeSmite(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDragonsFireCard : public CCard
{
	DECLARE_CARD_CSTOR(CDragonsFireCard);

protected:
	int GetDragonPower() const;
	BOOL HasDragon(BOOL bIncludeTricks) { return GetDragonPower() >= 0; }
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeDragonDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEyesoftheBeholderCard : public CCard
{
	DECLARE_CARD_CSTOR(CEyesoftheBeholderCard);
};

//____________________________________________________________________________
//
class CFaridehsFireballCard : public CCard
{
	DECLARE_CARD_CSTOR(CFaridehsFireballCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFeignDeathCard : public CCard
{
	DECLARE_CARD_CSTOR(CFeignDeathCard);

protected:
	bool BeforeGrant(CAbilityAction* pAction);
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CCard* m_pTarget;	// the creature that gained the ability, until the end of the turn m_nTurn
	int m_nTurn;
};

//____________________________________________________________________________
//
class CHuntersMarkCard : public CCard
{
	DECLARE_CARD_CSTOR(CHuntersMarkCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMordenkainensPolymorphCard : public CCard
{
	DECLARE_CARD_CSTOR(CMordenkainensPolymorphCard);

protected:
	bool BeforePolymorph(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPlummetCard : public CCard
{
	DECLARE_CARD_CSTOR(CPlummetCard);
};

//____________________________________________________________________________
//
class CPowerWordKillCard : public CCard
{
	DECLARE_CARD_CSTOR(CPowerWordKillCard);
};

//____________________________________________________________________________
//
class CRallyManeuverCard : public CCard
{
	DECLARE_CARD_CSTOR(CRallyManeuverCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRayofEnfeeblementCard : public CCard
{
	DECLARE_CARD_CSTOR(CRayofEnfeeblementCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShockingGraspCard : public CCard
{
	DECLARE_CARD_CSTOR(CShockingGraspCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpoilsoftheHuntCard : public CCard
{
	DECLARE_CARD_CSTOR(CSpoilsoftheHuntCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);

	CSpell* m_pSpells[4];	// the versions with 0 to 3 Treasures
};

//____________________________________________________________________________
//
class CSuddenInsightCard : public CCard
{
	DECLARE_CARD_CSTOR(CSuddenInsightCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnexpectedWindfallCard : public CCard
{
	DECLARE_CARD_CSTOR(CUnexpectedWindfallCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWildShapeCard : public CCard
{
	DECLARE_CARD_CSTOR(CWildShapeCard);

protected:
	bool BeforeTurtle(CAbilityAction* pAction);
	bool BeforeSpider(CAbilityAction* pAction);
	bool BeforeElephant(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CYouCometoaRiverCard : public CCard
{
	DECLARE_CARD_CSTOR(CYouCometoaRiverCard);

protected:
	bool BeforeCrossing(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CYouCometotheGnollCampCard : public CCard
{
	DECLARE_CARD_CSTOR(CYouCometotheGnollCampCard);

protected:
	bool BeforeIntimidate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CYouFindSomePrisonersCard : public CCard
{
	DECLARE_CARD_CSTOR(CYouFindSomePrisonersCard);
};

//____________________________________________________________________________
//
class CYouFindtheVillainsLairCard : public CCard
{
	DECLARE_CARD_CSTOR(CYouFindtheVillainsLairCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CYouHappenOnaGladeCard : public CCard
{
	DECLARE_CARD_CSTOR(CYouHappenOnaGladeCard);

protected:
	bool BeforeJourney(CAbilityAction* pAction);
	bool BeforeMakeCamp(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CYouHearSomethingonWatchCard : public CCard
{
	DECLARE_CARD_CSTOR(CYouHearSomethingonWatchCard);

protected:
	bool BeforeRouse(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CYoureAmbushedontheRoadCard : public CCard
{
	DECLARE_CARD_CSTOR(CYoureAmbushedontheRoadCard);
};

//____________________________________________________________________________
//
class CYouSeeaGuardApproachCard : public CCard
{
	DECLARE_CARD_CSTOR(CYouSeeaGuardApproachCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
	bool BeforeHide(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CYouSeeaPairofGoblinsCard : public CCard
{
	DECLARE_CARD_CSTOR(CYouSeeaPairofGoblinsCard);

protected:
	bool BeforeCharge(CAbilityAction* pAction);
	bool BeforeBefriend(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CArboreaPegasusCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CArboreaPegasusCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBlinkDogCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBlinkDogCard);

protected:
	bool BeforePhase(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCelestialUnicornCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCelestialUnicornCard);

protected:
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCloisterGargoyleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCloisterGargoyleCard);

protected:
	bool BeforeVenture(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDawnbringerClericCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDawnbringerClericCard);

protected:
	enum { SELECTION_MODE = 1, SELECTION_ENCHANTMENT, SELECTION_GRAVEYARD };

	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CDevotedPaladinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDevotedPaladinCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDragonsDiscipleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDragonsDiscipleCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CDwarfholdChampionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDwarfholdChampionCard);
};

//____________________________________________________________________________
//
class CFlumphCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CFlumphCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGloomStalkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGloomStalkerCard);
};

//____________________________________________________________________________
//
class CGuardianofFaithCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGuardianofFaithCard);

protected:
	bool BeforePhase(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHalfElfMonkCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHalfElfMonkCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIcingdeathFrostTyrantCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CIcingdeathFrostTyrantCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIngeniousSmithCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIngeniousSmithCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);

	CSelectionSupport m_CardSelection;
	mutable int m_nTurn;	// the turn of the last +1/+1 counter ("only once each turn")
};

//____________________________________________________________________________
//
class CKeenEaredSentryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKeenEaredSentryCard);
};

//____________________________________________________________________________
//
class CLoyalWarhoundCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLoyalWarhoundCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_PlainsFilter;
};

//____________________________________________________________________________
//
class CMonkoftheOpenHandCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMonkoftheOpenHandCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMoonBlessedClericCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMoonBlessedClericCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_EnchantmentFilter;
};

//____________________________________________________________________________
//
class CNadaarSelflessPaladinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNadaarSelflessPaladinCard);

protected:
	bool BeforeVenture(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COswaldFiddlebenderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COswaldFiddlebenderCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CardSelection;
};

//____________________________________________________________________________
//
class CPlanarAllyCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CPlanarAllyCard);

protected:
	bool BeforeVenture(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPriestofAncientLoreCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPriestofAncientLoreCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRangersHawkCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CRangersHawkCard);

protected:
	bool BeforeVenture(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CSteadfastPaladinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSteadfastPaladinCard);
};

//____________________________________________________________________________
//
class CVeteranDungeoneerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVeteranDungeoneerCard);

protected:
	bool BeforeVenture(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWhiteDragonCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CWhiteDragonCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBuletteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBuletteCard);

protected:
	bool SetDiedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCircleofDreamsDruidCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCircleofDreamsDruidCard);

protected:
	bool BeforeMana(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCircleoftheMoonDruidCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCircleoftheMoonDruidCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeBearForm(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDireWolfProwlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDireWolfProwlerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CElturgardRangerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CElturgardRangerCard);

protected:
	bool BeforeWolf(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFroghemothCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFroghemothCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::PlayerEventCallback, &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforeExile(TriggeredAbility::TriggeredActionType* pAction);
	void OnCardsSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CardSelection;
};

//____________________________________________________________________________
//
class CGnollHunterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGnollHunterCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGreenDragonCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGreenDragonCard);

protected:
	bool BeforePoison(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const;
	bool BeforeDestroy(CAbilityAction* pAction);

	int m_nPoisonTurn;		// the turn of Poison Breath
};

//____________________________________________________________________________
//
class CHillGiantHerdgorgerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHillGiantHerdgorgerCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInspiringBardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CInspiringBardCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CIntrepidOutlanderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIntrepidOutlanderCard);

protected:
	bool BeforeVenture(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLoathsomeTrollCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLoathsomeTrollCard);

protected:
	bool BeforeRoll(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLurkingRoperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLurkingRoperCard);

protected:
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNeverwinterDryadCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNeverwinterDryadCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_ForestFilter;
};

//____________________________________________________________________________
//
class COchreJellyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COchreJellyCard);

protected:
	BOOL Never(BOOL bIncludeTricks) { return FALSE; }
	bool BeforeResolution(CAbilityAction* pAction);
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool BeforeSplit(CAbilityAction* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
	int m_nX;
	int m_nCounters;	// the +1/+1 counters it had on the battlefield
};

//____________________________________________________________________________
//
class COldGnawboneCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(COldGnawboneCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeTreasures(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COwlbearCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COwlbearCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CProsperousInnkeeperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CProsperousInnkeeperCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPurpleWormCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPurpleWormCard);

protected:
	BOOL CreatureDied(BOOL bIncludeTricks) { return GetGame()->GetCertainTypeDiedCount(CardType::Creature) > 0; }
	BOOL NoCreatureDied(BOOL bIncludeTricks) { return !CreatureDied(bIncludeTricks); }

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CScaledHerbalistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScaledHerbalistCard);

protected:
	bool BeforeLand(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSylvanShepherdCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSylvanShepherdCard);

protected:
	bool BeforeRoll(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheTarrasqueCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTheTarrasqueCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeFight(CAbilityAction* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CUnderdarkBasiliskCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnderdarkBasiliskCard);
};

//____________________________________________________________________________
//
class CVarisSilverymoonRangerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVarisSilverymoonRangerCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeVenture(CAbilityAction* pAction);
	bool BeforeWolf(CAbilityAction* pAction);

	CWardSupport m_Ward;
	mutable int m_nTurn;	// the turn of the last venture ("only once each turn")
};

//____________________________________________________________________________
//
class CWanderingTroubadourCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWanderingTroubadourCard);

protected:
	bool SetLandContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeVenture(CAbilityAction* pAction);

	mutable int m_nLandTurn;	// the last turn a land entered under your control
};

//____________________________________________________________________________
//
class CWerewolfPackLeaderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWerewolfPackLeaderCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeTransform(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
#define INFERNO_TRIGGER_ID		60396	// "When its power becomes 20 this way" (Inferno of the Star Mounts)

class CArmoryVeteranCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArmoryVeteranCard);
};

//____________________________________________________________________________
//
class CBattleCryGoblinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBattleCryGoblinCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeGoblin(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBrazenDwarfCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBrazenDwarfCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEarthCultElementalCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEarthCultElementalCard);

protected:
	bool BeforeRoll(CAbilityAction* pAction);

	CCardFilter m_PermanentFilter;
};

//____________________________________________________________________________
//
class CFlameskullCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CFlameskullCard);
};

//____________________________________________________________________________
//
class CGoblinJavelineerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGoblinJavelineerCard);

protected:
	bool SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCreatureCard* pCreature1, CCreatureCard* pCreature2, int nValue1, int nValue2) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHoardingOgreCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHoardingOgreCard);

protected:
	bool BeforeRoll(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHobgoblinBanditLordCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHobgoblinBanditLordCard);

protected:
	bool SetGoblinContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDamage(CAbilityAction* pAction);
	int GetGoblinsThisTurn() const;

	mutable int m_nTurn;		// the turn of the Goblins counted
	mutable int m_nGoblins;		// the Goblins that entered under your control that turn
};

//____________________________________________________________________________
//
class CHobgoblinCaptainCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHobgoblinCaptainCard);

protected:
	bool BeforeFirstStrike(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHulkingBugbearCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHulkingBugbearCard);
};

//____________________________________________________________________________
//
class CInfernooftheStarMountsCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CInfernooftheStarMountsCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJadedSellSwordCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJadedSellSwordCard);

protected:
	bool BeforeNormal(CAbilityAction* pAction);
	bool BeforeTreasure(CAbilityAction* pAction);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeHaste(CAbilityAction* pAction);

	BOOL m_bTreasure;	// the last spell was cast with mana from a Treasure
};

//____________________________________________________________________________
//
class CMinionoftheMightyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMinionoftheMightyCard);

protected:
	bool BeforeDragon(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CardSelection;
};

//____________________________________________________________________________
//
class CPlunderingBarbarianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPlunderingBarbarianCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CRedDragonCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CRedDragonCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRustMonsterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRustMonsterCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSwarmingGoblinsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSwarmingGoblinsCard);

protected:
	bool BeforeRoll(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTigerTribeHunterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTigerTribeHunterCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
	void OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CreatureSelection;
};

//____________________________________________________________________________
//
class CValorSingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CValorSingerCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CXornCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CXornCard);
};

//____________________________________________________________________________
//
class CZaltoFireGiantDukeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CZaltoFireGiantDukeCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const;
	bool BeforeVenture(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// "Whenever this creature deals combat damage to a player" with the damage in nValue1 and the player in nValue2 (as Gishath)
typedef
	TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
					   CWhenSelfDamageDealt::PlayerEventCallback, &CWhenSelfDamageDealt::SetPlayerEventCallback > AfrCombatDamageAbility;

class CAcererakTheArchlichCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAcererakTheArchlichCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeAttack(CAbilityAction* pAction);
	void OnChoice(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CBalefulBeholderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBalefulBeholderCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CCardFilter m_EnchantmentFilter;
};

//____________________________________________________________________________
//
class CBlackDragonCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CBlackDragonCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CClatteringSkeletonsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CClatteringSkeletonsCard);

protected:
	bool BeforeVenture(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDeathPriestofMyrkulCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDeathPriestofMyrkulCard);

protected:
	bool SetDiedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeSkeleton(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDriderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDriderCard);

protected:
	bool BeforeSpider(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDungeonCrawlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDungeonCrawlerCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEbondeathDracolichCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CEbondeathDracolichCard);

protected:
	bool SetDiedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	BOOL CanCastFromGraveyard(BOOL bIncludeTricks);

	mutable int m_nDiedTurn;	// the last turn a creature not named Ebondeath, Dracolich died
};

//____________________________________________________________________________
//
class CForswornPaladinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CForswornPaladinCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);
	bool BeforePumpTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGelatinousCubeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGelatinousCubeCard);

protected:
	bool BeforeEngulf(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeDissolve(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CGrimWandererCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGrimWandererCard);

protected:
	BOOL CreatureDied(BOOL bIncludeTricks) { return GetGame()->GetCertainTypeDiedCount(CardType::Creature) > 0; }
};

//____________________________________________________________________________
//
class CHeraldofHadarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHeraldofHadarCard);

protected:
	bool BeforeRoll(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHiredHexbladeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHiredHexbladeCard);

protected:
	bool BeforeNormal(CAbilityAction* pAction);
	bool BeforeTreasure(CAbilityAction* pAction);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	BOOL m_bTreasure;	// the last spell was cast with mana from a Treasure
};

//____________________________________________________________________________
//
class CHoardRobberCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHoardRobberCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLightfootRogueCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLightfootRogueCard);

protected:
	bool BeforeRoll(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CManticoreCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CManticoreCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSepulcherGhoulCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSepulcherGhoulCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CShamblingGhastCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShamblingGhastCard);

protected:
	bool BeforeDies(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSkullportMerchantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkullportMerchantCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CVampireSpawnCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVampireSpawnCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWestgateRegentCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CWestgateRegentCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforeCounters(AfrCombatDamageAbility::TriggeredActionType* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CWightCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWightCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::CreatureEventCallback, &CWhenSelfDamageDealt::SetCreatureEventCallback > DamageAbility;

	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, Damage damage) const;
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeZombie(CAbilityAction* pAction);

	mutable int m_nTurn;						// the turn of the damaged creatures
	mutable std::vector<const CCard*> m_Damaged;	// the creatures dealt damage by this creature that turn
};

//____________________________________________________________________________
//
class CYuanTiFangBladeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CYuanTiFangBladeCard);

protected:
	bool BeforeVenture(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CZombieOgreCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CZombieOgreCard);

protected:
	bool SetDiedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeVenture(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAberrantMindSorcererCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAberrantMindSorcererCard);

protected:
	bool BeforeRoll(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAirCultElementalCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAirCultElementalCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CArcaneInvestigatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArcaneInvestigatorCard);

protected:
	bool BeforeRoll(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBlueDragonCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CBlueDragonCard);

protected:
	bool BeforeBreath(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCleverConjurerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCleverConjurerCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDisplacerBeastCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDisplacerBeastCard);

protected:
	bool BeforeVenture(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDjinniWindseerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDjinniWindseerCard);

protected:
	bool BeforeRoll(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDragonTurtleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDragonTurtleCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEccentricApprenticeCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CEccentricApprenticeCard);

protected:
	bool BeforeVenture(CAbilityAction* pAction);
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeBird(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFeywildTricksterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFeywildTricksterCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGrazilaxxIllithidScholarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGrazilaxxIllithidScholarCard);

protected:
	bool SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature) const;
	bool BeforeReturn(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nTurn;	// the turn of the last draw ("one or more creatures")
};

//____________________________________________________________________________
//
class CGuildThiefCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGuildThiefCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeUnblockable(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIymrithDesertDoomCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CIymrithDesertDoomCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CMindFlayerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMindFlayerCard);

protected:
	bool BeforeControl(CAbilityAction* pAction);
	bool BeforeLeave(CAbilityAction* pAction);

	CCard* m_pControlled;	// the creature it controls
};

//____________________________________________________________________________
//
class CPixieGuideCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CPixieGuideCard);
};

//____________________________________________________________________________
//
class CRimeshieldFrostGiantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRimeshieldFrostGiantCard);

protected:
	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CScionofStygiaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScionofStygiaCard);

protected:
	bool BeforeRoll(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSecretDoorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSecretDoorCard);

protected:
	bool BeforeVenture(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShortcutSeekerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShortcutSeekerCard);

protected:
	bool BeforeVenture(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSilverRavenCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSilverRavenCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSoulknifeSpyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSoulknifeSpyCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CYuanTiMalisonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CYuanTiMalisonCard);

protected:
	bool SetAloneContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeVenture(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// The creature has at least N Equipment attached to it (Bruenor Battlehammer)
struct EquipmentAttachedComparer : public CardComparer
{
	EquipmentAttachedComparer(int nCount) : m_nCount(nCount) {}

	virtual bool operator()(const CCard* value) const
	{
		CCard* pCard = const_cast<CCard*>(value);
		if (!pCard->GetController() || !pCard->GetCardType().IsCreature())
			return false;
		int nCount = 0;
		CZone* pBattlefield = pCard->GetController()->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (pBattlefield->GetAt(i)->GetEquippedOn() == pCard)
				++nCount;
		return nCount >= m_nCount;
	}

	virtual EquipmentAttachedComparer* Clone() const
	{
		return new EquipmentAttachedComparer(m_nCount);
	}

	int m_nCount;
};

//____________________________________________________________________________
//
class CAdultGoldDragonCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAdultGoldDragonCard);
};

//____________________________________________________________________________
//
class CBarrowinofClanUndurrCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBarrowinofClanUndurrCard);

protected:
	bool BeforeVenture(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBruenorBattlehammerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBruenorBattlehammerCard);
};

//____________________________________________________________________________
//
class CDrizztDoUrdenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDrizztDoUrdenCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFaridehDevilsChosenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFaridehDevilsChosenCard);

protected:
	bool SetRollContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const;
	bool BeforeLuck(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGretchenTitchwillowCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGretchenTitchwillowCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHamaPasharRuinSeekerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHamaPasharRuinSeekerCard);
};

//____________________________________________________________________________
//
class CIronGolemCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIronGolemCard);
};

//____________________________________________________________________________
//
class CKalainReclusivePainterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKalainReclusivePainterCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKrydleofBaldursGateCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKrydleofBaldursGateCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforeDrain(AfrCombatDamageAbility::TriggeredActionType* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeUnblockable(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMinscBelovedRangerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMinscBelovedRangerCard);

protected:
	bool BeforeBoo(CAbilityAction* pAction);
	bool BeforeGiant(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COrcusPrinceofUndeathCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(COrcusPrinceofUndeathCard);

protected:
	BOOL Never(BOOL bIncludeTricks) { return FALSE; }
	bool BeforeResolution(CAbilityAction* pAction);
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeChoose(CAbilityAction* pAction);
	void RequestNextCard(CPlayer* pPlayer);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	enum { SELECTION_MODE = 1, SELECTION_CARD };

	CSelectionSupport m_Selection;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
	int m_nX;				// the X of the spell
	int m_nEnteredX;		// the X it entered with
	int m_nRemaining;		// the mana value that the returned cards can still add up to
	int m_nCount;			// the cards that can still be returned
};

//____________________________________________________________________________
//
class CShessraDeathsWhisperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShessraDeathsWhisperCard);

protected:
	bool SetDiedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTargNarDemonFangGnollCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTargNarDemonFangGnollCard);

protected:
	bool BeforePack(CAbilityAction* pAction);
	bool BeforeDouble(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTiamatCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTiamatCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSearch(CAbilityAction* pAction);
	void OnCardsSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CardSelection;
};

//____________________________________________________________________________
//
class CTrelasarraMoonDancerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTrelasarraMoonDancerCard);

protected:
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTriumphantAdventurerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTriumphantAdventurerCard);

protected:
	bool BeforeVenture(CAbilityAction* pAction);

	CDuringYourTurnSupport m_DuringYourTurn;
};

//____________________________________________________________________________
//
