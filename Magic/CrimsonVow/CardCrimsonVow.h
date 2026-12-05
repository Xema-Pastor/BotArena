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

// Comparers (from CardMidnightHunt.h and earlier modules)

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

// Comparers (from CardForgottenRealms.h)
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

// Comparers (from CardMidnightHunt.h)
//
// An artifact card with a mana ability (Moonsilver Key)
struct ArtifactWithManaAbilityComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		if (!pCard->GetCardType().IsArtifact())
			return false;
		CCard* pNonConst = const_cast<CCard*>(pCard);
		for (int i = 0; i < pNonConst->GetAbilityCount(); ++i)
			if (dynamic_cast<CManaProductionAbility*>(pNonConst->GetAbility(i)))
				return true;
		return false;
	}

	virtual ArtifactWithManaAbilityComparer* Clone() const
	{
		return new ArtifactWithManaAbilityComparer;
	}
};

//
// The source double-faced card has its back face up (abilities of the back face: Untamed Pup)
struct BackFaceUpComparer : public CardComparer
{
	BackFaceUpComparer(const CCard* pSource) : m_pSource(pSource) {}

	virtual bool operator()(const CCard* pCard) const
	{
		return m_pSource->GetOrientation()->IsSecondFaced() == TRUE;
	}

	virtual BackFaceUpComparer* Clone() const
	{
		return new BackFaceUpComparer(m_pSource);
	}

	const CCard* m_pSource;
};

//
// A creature with decayed (the Zombie (W) tokens: Zombies that can't block)
struct DecayedCreatureComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		if (!pCard->GetCardType().IsCreature() || !pCard->GetCardType().IsToken())
			return false;
		return CreatureTypeComparer(CREATURE_TYPE(Zombie), false)(pCard) &&
			CreatureKeywordComparer(CreatureKeyword::CantBlock, false)(pCard);
	}

	virtual DecayedCreatureComparer* Clone() const
	{
		return new DecayedCreatureComparer;
	}
};

//
// A card with flashback or disturb (Phantom Carriage): a spell named "Flashback" or a disturb support
struct FlashbackOrDisturbComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		if (CDisturbSupport::Find(pCard))
			return true;
		const CPtrContainer_<CSpell>& spells = pCard->GetSpells();
		for (int i = 0; i < spells.GetSize(); ++i)
			if (spells.GetAt(i)->GetAbilityName() == _T("Flashback"))
				return true;
		return false;
	}

	virtual FlashbackOrDisturbComparer* Clone() const
	{
		return new FlashbackOrDisturbComparer;
	}
};

//
// The source creature has power N or greater (Vadrik, Astral Archmage: one {1} reduction for each point of power)
struct SourcePowerAtLeastComparer : public CardComparer
{
	SourcePowerAtLeastComparer(const CCard* pSource, int nPower) : m_pSource(pSource), m_nPower(nPower) {}

	virtual bool operator()(const CCard* pCard) const
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(m_pSource);
		return pCreature && GET_INTEGER(pCreature->GetPower()) >= m_nPower;
	}

	virtual SourcePowerAtLeastComparer* Clone() const
	{
		return new SourcePowerAtLeastComparer(m_pSource, m_nPower);
	}

	const CCard* m_pSource;
	int m_nPower;
};

//____________________________________________________________________________
//
// "This land enters tapped unless you control two or more other lands. {T}: Add {C1} or {C2}." (the slow lands of
// Innistrad: Midnight Hunt)
class CSlowlandBase : public CNonbasicLandCard
{
protected:
	CSlowlandBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2);

	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CDeathcapGladeCard : public CSlowlandBase
{
	DECLARE_CARD_CSTOR(CDeathcapGladeCard);
};

//____________________________________________________________________________
//
class CDreamrootCascadeCard : public CSlowlandBase
{
	DECLARE_CARD_CSTOR(CDreamrootCascadeCard);
};

//____________________________________________________________________________
//
class CShatteredSanctumCard : public CSlowlandBase
{
	DECLARE_CARD_CSTOR(CShatteredSanctumCard);
};

//____________________________________________________________________________
//
class CStormcarvedCoastCard : public CSlowlandBase
{
	DECLARE_CARD_CSTOR(CStormcarvedCoastCard);
};

//____________________________________________________________________________
//
class CSundownPassCard : public CSlowlandBase
{
	DECLARE_CARD_CSTOR(CSundownPassCard);
};

//____________________________________________________________________________
//
class CVoldarenEstateCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CVoldarenEstateCard);

protected:
	bool BeforeBlood(CAbilityAction* pAction);
	bool BeforeLoseLife(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CChandraDressedtoKillCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CChandraDressedtoKillCard);

protected:
	bool BeforeManaDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKayaGeistHunterCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CKayaGeistHunterCard);

protected:
	bool BeforeDeathtouch(CAbilityAction* pAction);
	bool BeforeExileGraveyards(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSorintheMirthlessCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CSorintheMirthlessCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeDamage(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
// The controller of the source has at least N cards in their graveyard (Fear of Death: one -1/-0 bonus for each card)
struct GraveyardAtLeastComparer : public CardComparer
{
	GraveyardAtLeastComparer(const CCard* pSource, int nCount) : m_pSource(pSource), m_nCount(nCount) {}

	virtual bool operator()(const CCard* pCard) const
	{
		CPlayer* pController = m_pSource->GetController();
		return pController && pController->GetZoneById(ZoneId::Graveyard)->GetSize() >= m_nCount;
	}

	virtual GraveyardAtLeastComparer* Clone() const
	{
		return new GraveyardAtLeastComparer(m_pSource, m_nCount);
	}

	const CCard* m_pSource;
	int m_nCount;
};

//____________________________________________________________________________
//
class CCircleofConfinementCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCircleofConfinementCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeGainLife(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CCradleofSafetyCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CCradleofSafetyCard);

protected:
	bool BeforeHexproof(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCrawlingInfestationCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCrawlingInfestationCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	bool SetGraveyardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeToken(CAbilityAction* pAction);

	mutable int m_nLastTurn;
};

//____________________________________________________________________________
//
class CDyingtoServeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDyingtoServeCard);

protected:
	bool SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeToken(CAbilityAction* pAction);

	mutable int m_nLastTurn;
};

//____________________________________________________________________________
//
class CFearofDeathCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CFearofDeathCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGiftofFangsCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CGiftofFangsCard);
};

//____________________________________________________________________________
//
class CGloriousSunriseCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGloriousSunriseCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CHallowedHauntingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHallowedHauntingCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHowlingMoonCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHowlingMoonCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePump(CAbilityAction* pAction);
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeWolf(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLaidtoRestCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CLaidtoRestCard);

protected:
	bool SetHumanContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNaturesEmbraceCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CNaturesEmbraceCard);
};

//____________________________________________________________________________
//
class CNecrodualityCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CNecrodualityCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCopy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNurturingPresenceCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CNurturingPresenceCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShelteringBoughsCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CShelteringBoughsCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSigardasImprisonmentCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CSigardasImprisonmentCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStensiaUprisingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CStensiaUprisingCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSupernaturalRescueCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CSupernaturalRescueCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWeddingAnnouncementCard : public CDoubleFacedInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CWeddingAnnouncementCard);

protected:
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeInvitation(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// Back face of Wedding Announcement: its abilities are in CWeddingAnnouncementCard
class CWeddingFestivityCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CWeddingFestivityCard);
};

//____________________________________________________________________________
//
// An Equipment with that name is attached to a creature the source's controller controls (Bride's Gown, Groom's Finery)
struct NamedEquipmentAttachedComparer : public CardComparer
{
	NamedEquipmentAttachedComparer(const CCard* pSource, LPCTSTR strName) : m_pSource(pSource), m_strName(strName) {}

	virtual bool operator()(const CCard* pCard) const
	{
		CPlayer* pController = m_pSource->GetController();
		if (!pController)
			return false;
		const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
		{
			CCard* pEquipment = battlefield.GetAt(i);
			CCard* pCreature = pEquipment->GetEquippedOn();
			if (pEquipment->GetCardName(FALSE) == m_strName && pCreature && pCreature->GetController() == pController)
				return true;
		}
		return false;
	}

	virtual NamedEquipmentAttachedComparer* Clone() const
	{
		return new NamedEquipmentAttachedComparer(m_pSource, m_strName);
	}

	const CCard* m_pSource;
	CString m_strName;
};

//____________________________________________________________________________
//
class CBloodFountainCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBloodFountainCard);

protected:
	bool BeforeBlood(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBoardedWindowCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBoardedWindowCard);

protected:
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBridesGownCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBridesGownCard);
};

//____________________________________________________________________________
//
class CCeremonialKnifeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCeremonialKnifeCard);

protected:
	bool BeforeBlood(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGroomsFineryCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGroomsFineryCard);
};

//____________________________________________________________________________
//
class CHoneymoonHearseCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHoneymoonHearseCard);

protected:
	CCardFilter m_UntappedCreatureFilter;
};

//____________________________________________________________________________
//
class CHonoredHeirloomCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHonoredHeirloomCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInvestigatorsJournalCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CInvestigatorsJournalCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeDraw(CAbilityAction* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CLanternoftheLostCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CLanternoftheLostCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeExileAll(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSanguineStatuetteCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSanguineStatuetteCard);

protected:
	bool BeforeBlood(CAbilityAction* pAction);
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpikedRipsawCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSpikedRipsawCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeSacrifice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWeddingInvitationCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CWeddingInvitationCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeUnblockable(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAimfortheHeadCard : public CCard
{
	DECLARE_CARD_CSTOR(CAimfortheHeadCard);

protected:
	bool BeforeExileHand(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAlchemistsGambitCard : public CCard
{
	DECLARE_CARD_CSTOR(CAlchemistsGambitCard);
};

//____________________________________________________________________________
//
class CAncestralAngerCard : public CCard
{
	DECLARE_CARD_CSTOR(CAncestralAngerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CArmtheCatharsCard : public CCard
{
	DECLARE_CARD_CSTOR(CArmtheCatharsCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBloodyBetrayalCard : public CCard
{
	DECLARE_CARD_CSTOR(CBloodyBetrayalCard);

protected:
	bool BeforeControl(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CByInvitationOnlyCard : public CCard
{
	DECLARE_CARD_CSTOR(CByInvitationOnlyCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CCartographersSurveyCard : public CCard
{
	DECLARE_CARD_CSTOR(CCartographersSurveyCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChangeofFortuneCard : public CCard
{
	DECLARE_CARD_CSTOR(CChangeofFortuneCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CConsumingTideCard : public CCard
{
	DECLARE_CARD_CSTOR(CConsumingTideCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	void RequestChoice(int nPlayerIndex, CPlayer* pCaster);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void Finish(CPlayer* pCaster);

	CSelectionSupport m_Selection;
	CCountedCardContainer m_Chosen;	// the permanent each player chose
};

//____________________________________________________________________________
//
class CDemonicBargainCard : public CCard
{
	DECLARE_CARD_CSTOR(CDemonicBargainCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDigUpCard : public CCard
{
	DECLARE_CARD_CSTOR(CDigUpCard);

protected:
	bool BeforeBasic(CAbilityAction* pAction);
	bool BeforeAny(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDreadFugueCard : public CCard
{
	DECLARE_CARD_CSTOR(CDreadFugueCard);

protected:
	CCardFilter m_CheapFilter;
	CCardFilter m_NonlandFilter;
};

//____________________________________________________________________________
//
class CEdgarsAwakeningCard : public CCard
{
	DECLARE_CARD_CSTOR(CEdgarsAwakeningCard);
};

//____________________________________________________________________________
//
class CEndtheFestivitiesCard : public CCard
{
	DECLARE_CARD_CSTOR(CEndtheFestivitiesCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGrislyRitualCard : public CCard
{
	DECLARE_CARD_CSTOR(CGrislyRitualCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInspiredIdeaCard : public CCard
{
	DECLARE_CARD_CSTOR(CInspiredIdeaCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIntotheNightCard : public CCard
{
	DECLARE_CARD_CSTOR(CIntotheNightCard);

protected:
	bool BeforeNight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLacerateFleshCard : public CCard
{
	DECLARE_CARD_CSTOR(CLacerateFleshCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMarkovRetributionCard : public CCard
{
	DECLARE_CARD_CSTOR(CMarkovRetributionCard);

protected:
	bool BeforePumpAll(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeBoth(CAbilityAction* pAction);
	CSpell* AddDamageSpell(BOOL bBoth);
};

//____________________________________________________________________________
//
class CPathofPerilCard : public CCard
{
	DECLARE_CARD_CSTOR(CPathofPerilCard);

protected:
	bool BeforeDestroyCheap(CAbilityAction* pAction);
	bool BeforeDestroyAll(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPointedDiscussionCard : public CCard
{
	DECLARE_CARD_CSTOR(CPointedDiscussionCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRetrieveCard : public CCard
{
	DECLARE_CARD_CSTOR(CRetrieveCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSanctifyCard : public CCard
{
	DECLARE_CARD_CSTOR(CSanctifyCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVampiresKissCard : public CCard
{
	DECLARE_CARD_CSTOR(CVampiresKissCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWitnesstheFutureCard : public CCard
{
	DECLARE_CARD_CSTOR(CWitnesstheFutureCard);

protected:
	bool BeforeShuffle(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// A spell on the stack that wasn't cast from its owner's hand (Wash Away): the spell that put it on the stack can't be played
// from the hand (flashback, disturb, escape, aftermath, foretold, cast from exile...)
struct NotCastFromHandComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		CStack& stack = pCard->GetGame()->GetStack();
		for (int i = 0; i < stack.GetStackSize(); ++i)
		{
			const CStackAbilityAction* pStackAction = stack.GetStackAction(i).GetPointer();
			if (!pStackAction || !pStackAction->IsSpell())
				continue;
			CAbility* pAbility = pStackAction->GetAbility();
			if (pAbility && pAbility->GetCard() == pCard)
				return !(pAbility->GetPlayableFrom() & ZoneId::Hand).Any();
		}
		return false;
	}

	virtual NotCastFromHandComparer* Clone() const
	{
		return new NotCastFromHandComparer();
	}
};

//____________________________________________________________________________
//
class CAlchemistsRetrievalCard : public CCard
{
	DECLARE_CARD_CSTOR(CAlchemistsRetrievalCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBleedDryCard : public CCard
{
	DECLARE_CARD_CSTOR(CBleedDryCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChilloftheGraveCard : public CCard
{
	DECLARE_CARD_CSTOR(CChilloftheGraveCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
	BOOL CanPayFull(BOOL bIncludeTricks);
	BOOL CanPayReduced(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CFierceRetributionCard : public CCard
{
	DECLARE_CARD_CSTOR(CFierceRetributionCard);
};

//____________________________________________________________________________
//
class CFlameBlessedBoltCard : public CCard
{
	DECLARE_CARD_CSTOR(CFlameBlessedBoltCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGeistlightSnareCard : public CCard
{
	DECLARE_CARD_CSTOR(CGeistlightSnareCard);

protected:
	int GetReduction() const;
	BOOL IsReduction0(BOOL bIncludeTricks);
	BOOL IsReduction1(BOOL bIncludeTricks);
	BOOL IsReduction2(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CLanternFlareCard : public CCard
{
	DECLARE_CARD_CSTOR(CLanternFlareCard);

protected:
	bool BeforeCount(CAbilityAction* pAction);
	bool BeforeX(CAbilityAction* pAction);
	void DoFlare(CAbilityAction* pAction, int nX);
};

//____________________________________________________________________________
//
class CLunarRejectionCard : public CCard
{
	DECLARE_CARD_CSTOR(CLunarRejectionCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMassiveMightCard : public CCard
{
	DECLARE_CARD_CSTOR(CMassiveMightCard);
};

//____________________________________________________________________________
//
class CParasiticGraspCard : public CCard
{
	DECLARE_CARD_CSTOR(CParasiticGraspCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPiercingLightCard : public CCard
{
	DECLARE_CARD_CSTOR(CPiercingLightCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRendingFlameCard : public CCard
{
	DECLARE_CARD_CSTOR(CRendingFlameCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScatteredThoughtsCard : public CCard
{
	DECLARE_CARD_CSTOR(CScatteredThoughtsCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSerpentineAmbushCard : public CCard
{
	DECLARE_CARD_CSTOR(CSerpentineAmbushCard);

protected:
	bool BeforeChange(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSyphonEssenceCard : public CCard
{
	DECLARE_CARD_CSTOR(CSyphonEssenceCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThirstforDiscoveryCard : public CCard
{
	DECLARE_CARD_CSTOR(CThirstforDiscoveryCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CUndyingMaliceCard : public CCard
{
	DECLARE_CARD_CSTOR(CUndyingMaliceCard);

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
class CValorousStanceCard : public CCard
{
	DECLARE_CARD_CSTOR(CValorousStanceCard);

protected:
	bool BeforeIndestructible(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVampiresVengeanceCard : public CCard
{
	DECLARE_CARD_CSTOR(CVampiresVengeanceCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWashAwayCard : public CCard
{
	DECLARE_CARD_CSTOR(CWashAwayCard);
};

//____________________________________________________________________________
//
class CWingedPortentCard : public CCard
{
	DECLARE_CARD_CSTOR(CWingedPortentCard);

protected:
	bool BeforeDrawFlyers(CAbilityAction* pAction);
	bool BeforeDrawAll(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWitchsWebCard : public CCard
{
	DECLARE_CARD_CSTOR(CWitchsWebCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWolfStrikeCard : public CCard
{
	DECLARE_CARD_CSTOR(CWolfStrikeCard);

protected:
	bool BeforeStrike(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAngelicQuartermasterCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAngelicQuartermasterCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCemeteryProtectorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCemeteryProtectorCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool SharesType(const CCard* pCard) const;
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool SetLandContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeToken(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
	CCard* m_pExiled;	// the card exiled by the enter trigger
};

//____________________________________________________________________________
//
class CDawnhartGeistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDawnhartGeistCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDistractingGeistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDistractingGeistCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCleverDistractionCard : public CCard
{
	DECLARE_CARD_CSTOR(CCleverDistractionCard);
};

//____________________________________________________________________________
//
class CDrogskolInfantryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDrogskolInfantryCard);
};

//____________________________________________________________________________
//
class CDrogskolArmamentsCard : public CCard
{
	DECLARE_CARD_CSTOR(CDrogskolArmamentsCard);
};

//____________________________________________________________________________
//
class CEstwaldShieldbasherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEstwaldShieldbasherCard);

protected:
	bool BeforeIndestructible(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFaithboundJudgeCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CFaithboundJudgeCard);

protected:
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSinnersJudgmentCard : public CCard
{
	DECLARE_CARD_CSTOR(CSinnersJudgmentCard);
};

//____________________________________________________________________________
//
class CFleetingSpiritCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFleetingSpiritCard);

protected:
	bool BeforeFirstStrike(CAbilityAction* pAction);
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGryffRiderCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGryffRiderCard);

protected:
	bool BeforeTraining(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGryffwingCavalryCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGryffwingCavalryCard);

protected:
	bool BeforeTraining(CAbilityAction* pAction);
	bool BeforeFlying(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHeronBlessedGeistCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CHeronBlessedGeistCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
	BOOL CanActivate(BOOL bIncludeTricks);

	CCardFilter m_ThisCardFilter;
};

//____________________________________________________________________________
//
class CHeronofHopeCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CHeronofHopeCard);

protected:
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeGainLife(CTriggeredAbility<>::TriggeredActionType* pAction);
	bool BeforeLifelink(CAbilityAction* pAction);

	static bool s_bGaining;	// the extra life is being gained (it doesn't trigger any Heron of Hope again)
};

//____________________________________________________________________________
//
class CHopefulInitiateCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHopefulInitiateCard);

protected:
	bool BeforeTraining(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKatildaDawnhartMartyrCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CKatildaDawnhartMartyrCard);
};

//____________________________________________________________________________
//
class CKatildasRisingDawnCard : public CCard
{
	DECLARE_CARD_CSTOR(CKatildasRisingDawnCard);
};

//____________________________________________________________________________
//
class CKindlyAncestorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKindlyAncestorCard);
};

//____________________________________________________________________________
//
class CAncestorsEmbraceCard : public CCard
{
	DECLARE_CARD_CSTOR(CAncestorsEmbraceCard);
};

//____________________________________________________________________________
//
class CMilitiaRallierCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMilitiaRallierCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNebelgastBeguilerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNebelgastBeguilerCard);
};

//____________________________________________________________________________
//
class COllenbockEscortCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COllenbockEscortCard);

protected:
	bool BeforeProtect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPanickedBystanderCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CPanickedBystanderCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
	bool SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeTransform(CAbilityAction* pAction);
	bool BeforeDeathtouch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCacklingCulpritCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CCacklingCulpritCard);
};

//____________________________________________________________________________
//
class CParishBladeTraineeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CParishBladeTraineeCard);

protected:
	bool BeforeTraining(CAbilityAction* pAction);
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CResistanceSquadCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CResistanceSquadCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSaviorofOllenbockCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSaviorofOllenbockCard);

protected:
	bool BeforeTraining(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeReturn(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CTravelingMinisterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTravelingMinisterCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTwinbladeGeistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTwinbladeGeistCard);
};

//____________________________________________________________________________
//
class CTwinbladeInvocationCard : public CCard
{
	DECLARE_CARD_CSTOR(CTwinbladeInvocationCard);
};

//____________________________________________________________________________
//
class CUnholyOfficiantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnholyOfficiantCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVampireSlayerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVampireSlayerCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::CreatureEventCallback, &CWhenSelfDamageDealt::SetCreatureEventCallback > TriggeredAbility;

	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pToCreature, Damage damage) const;
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVoiceoftheBlessedCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVoiceoftheBlessedCard);

protected:
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWelcomingVampireCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CWelcomingVampireCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nTurn;	// the turn it last triggered
};

//____________________________________________________________________________
//
// A spell that shares one card type (nType: 0 artifact, 1 creature, 2 enchantment, 3 instant, 4 planeswalker, 5 sorcery) with a
// card exiled with Cemetery Prowler
struct ExiledCardTypeComparer : public CardComparer
{
	ExiledCardTypeComparer(CCountedCardContainer_* pExiled, int nType) : m_pExiled(pExiled), m_nType(nType) {}

	static bool HasType(const CCard* pCard, int nType)
	{
		CardType cardType = pCard->GetCardType();
		switch (nType)
		{
		case 0: return cardType.IsArtifact();
		case 1: return cardType.IsCreature();
		case 2: return cardType.IsEnchantment();
		case 3: return cardType.IsInstant();
		case 4: return cardType.IsPlaneswalker();
		default: return cardType.IsSorcery();
		}
	}

	virtual bool operator()(const CCard* pCard) const
	{
		if (!HasType(pCard, m_nType))
			return false;
		for (int i = 0; i < m_pExiled->GetSize(); ++i)
		{
			const CCard* pExiled = m_pExiled->GetAt(i);
			if (pExiled->GetZoneId() == ZoneId::Exile && HasType(pExiled, m_nType))
				return true;
		}
		return false;
	}

	virtual ExiledCardTypeComparer* Clone() const
	{
		return new ExiledCardTypeComparer(m_pExiled, m_nType);
	}

	CCountedCardContainer_* m_pExiled;
	int m_nType;
};

//____________________________________________________________________________
//
// A basic land card that doesn't share a basic land type with a land the controller of pSource controls (Hiveheart Shaman)
struct NoSharedLandTypeComparer : public CardComparer
{
	NoSharedLandTypeComparer(const CCard* pSource) : m_pSource(pSource) {}

	virtual bool operator()(const CCard* pCard) const
	{
		CPlayer* pController = m_pSource->GetController();
		if (!pController)
			return false;
		CardType basicTypes = CardType::Plains | CardType::Island | CardType::Swamp | CardType::Mountain | CardType::Forest;
		CardType cardTypes = pCard->GetCardType() & basicTypes;
		const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
			if (battlefield.GetAt(i)->GetCardType().IsLand() && (battlefield.GetAt(i)->GetCardType() & cardTypes).Any())
				return false;
		return true;
	}

	virtual NoSharedLandTypeComparer* Clone() const
	{
		return new NoSharedLandTypeComparer(m_pSource);
	}

	const CCard* m_pSource;
};

//____________________________________________________________________________
//
// The controller of pSource has nCount or more creature cards in their graveyard (Reclusive Taxidermist)
struct CreatureCardsInGraveyardComparer : public CardComparer
{
	CreatureCardsInGraveyardComparer(const CCard* pSource, int nCount) : m_pSource(pSource), m_nCount(nCount) {}

	virtual bool operator()(const CCard* pCard) const
	{
		CPlayer* pController = m_pSource->GetController();
		if (!pController)
			return false;
		CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
		int n = 0;
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
			if (pGraveyard->GetAt(i)->GetCardType().IsCreature())
				++n;
		return n >= m_nCount;
	}

	virtual CreatureCardsInGraveyardComparer* Clone() const
	{
		return new CreatureCardsInGraveyardComparer(m_pSource, m_nCount);
	}

	const CCard* m_pSource;
	int m_nCount;
};

//____________________________________________________________________________
//
class CApprenticeSharpshooterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CApprenticeSharpshooterCard);

protected:
	bool BeforeTraining(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAscendantPackleaderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAscendantPackleaderCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeCounter(CAbilityAction* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CAvabruckCaretakerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CAvabruckCaretakerCard);

protected:
	bool SetFrontContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool SetBackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeTargetCounters(CAbilityAction* pAction);
	bool BeforeAllCounters(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CHollowhengeHuntmasterCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CHollowhengeHuntmasterCard);
};

//____________________________________________________________________________
//
class CBrambleWurmCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBrambleWurmCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);

	CCardFilter m_ThisCardFilter;
};

//____________________________________________________________________________
//
class CCemeteryProwlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCemeteryProwlerCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CCountedCardContainer_ m_Exiled;	// the cards exiled with this creature
};

//____________________________________________________________________________
//
class CCloakedCadetCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCloakedCadetCard);

protected:
	bool BeforeTraining(CAbilityAction* pAction);
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool BeforeDraw(CAbilityAction* pAction);

	int m_nTurn;	// the turn it last triggered
};

//____________________________________________________________________________
//
class CCultivatorColossusCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCultivatorColossusCard);

protected:
	bool BeforeLands(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDawnhartDiscipleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDawnhartDiscipleCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFlourishingHunterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFlourishingHunterCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHamletVanguardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHamletVanguardCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CWardSupport m_Ward;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CHiveheartShamanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHiveheartShamanCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool BeforeInsect(CAbilityAction* pAction);

	CCardFilter m_LandFilter;
};

//____________________________________________________________________________
//
class CHookhandMarinerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CHookhandMarinerCard);

protected:
	CCardFilter m_BlockerFilter;
	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CRiphookRaiderCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CRiphookRaiderCard);
};

//____________________________________________________________________________
//
class CHowlpackPiperCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CHowlpackPiperCard);

protected:
	bool BeforePutCreature(CAbilityAction* pAction);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetTransformContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const;
	bool BeforeLook(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CWildsongHowlerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CWildsongHowlerCard);
};

//____________________________________________________________________________
//
class CInfestationExpertCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CInfestationExpertCard);

protected:
	bool BeforeInsects(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CInfestedWerewolfCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CInfestedWerewolfCard);
};

//____________________________________________________________________________
//
class CMoldgrafMillipedeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMoldgrafMillipedeCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COakshadeStalkerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(COakshadeStalkerCard);

protected:
	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CMoonlitAmbusherCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CMoonlitAmbusherCard);
};

//____________________________________________________________________________
//
class CPacksongPupCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPacksongPupCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CReclusiveTaxidermistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CReclusiveTaxidermistCard);
};

//____________________________________________________________________________
//
class CRuralRecruitCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRuralRecruitCard);

protected:
	bool BeforeTraining(CAbilityAction* pAction);
	bool BeforeBoar(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSawbladeSlingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSawbladeSlingerCard);

protected:
	bool BeforeMode(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSporebackWolfCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSporebackWolfCard);

protected:
	CDuringYourTurnSupport m_DuringYourTurn;
};

//____________________________________________________________________________
//
class CSporeCrawlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSporeCrawlerCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CToxicScorpionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CToxicScorpionCard);

protected:
	bool BeforeDeathtouch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUlvenwaldOddityCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CUlvenwaldOddityCard);

protected:
	bool BeforeTransform(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUlvenwaldBehemothCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CUlvenwaldBehemothCard);
};

//____________________________________________________________________________
//
class CWeaverofBlossomsCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CWeaverofBlossomsCard);

protected:
	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CBlossomCladWerewolfCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBlossomCladWerewolfCard);
};

//____________________________________________________________________________
//
class CWolfkinOutcastCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CWolfkinOutcastCard);

protected:
	BOOL CanPayFull(BOOL bIncludeTricks);
	BOOL CanPayReduced(BOOL bIncludeTricks);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CWeddingCrasherCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CWeddingCrasherCard);
};

//____________________________________________________________________________
//
// A creature with mana value less than or equal to the number of Vampires the controller of pSource controls (Dominating Vampire)
struct ManaValueAtMostVampiresComparer : public CardComparer
{
	ManaValueAtMostVampiresComparer(const CCard* pSource) : m_pSource(pSource) {}

	virtual bool operator()(const CCard* pCard) const
	{
		CPlayer* pController = m_pSource->GetController();
		if (!pController)
			return false;
		int nVampires = 0;
		const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
			if (battlefield.GetAt(i)->GetCardType().IsCreature() && CreatureTypeComparer(CREATURE_TYPE(Vampire), false)(battlefield.GetAt(i)))
				++nVampires;
		return pCard->GetConvertedManaCost() <= nVampires;
	}

	virtual ManaValueAtMostVampiresComparer* Clone() const
	{
		return new ManaValueAtMostVampiresComparer(m_pSource);
	}

	const CCard* m_pSource;
};

//____________________________________________________________________________
//
// The controller of pSource controls another Wolf or Werewolf (Hungry Ridgewolf)
struct ControlsOtherWolfComparer : public CardComparer
{
	ControlsOtherWolfComparer(const CCard* pSource) : m_pSource(pSource) {}

	virtual bool operator()(const CCard* pCard) const
	{
		CPlayer* pController = m_pSource->GetController();
		if (!pController)
			return false;
		const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
		{
			const CCard* pOther = battlefield.GetAt(i);
			if (pOther != m_pSource && pOther->GetCardType().IsCreature() &&
				CreatureTypeComparer(CREATURE_TYPE2(Wolf, Werewolf), false)(pOther))
				return true;
		}
		return false;
	}

	virtual ControlsOtherWolfComparer* Clone() const
	{
		return new ControlsOtherWolfComparer(m_pSource);
	}

	const CCard* m_pSource;
};

//____________________________________________________________________________
//
class CAlluringSuitorCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CAlluringSuitorCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeTransform(CAbilityAction* pAction);
	bool SetTransformContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const;
	bool BeforeMana(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);

	mutable int m_nTurn;	// the turn the attack trigger last fired
};

//____________________________________________________________________________
//
class CDeadlyDancerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CDeadlyDancerCard);
};

//____________________________________________________________________________
//
class CBallistaWatcherCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBallistaWatcherCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeDamageCantBlock(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CBallistaWielderCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBallistaWielderCard);
};

//____________________________________________________________________________
//
class CBelligerentGuestCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBelligerentGuestCard);

protected:
	bool BeforeBlood(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBloodHypnotistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodHypnotistCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCantBlock(CAbilityAction* pAction);

	mutable int m_nTurn;	// the turn it last triggered
};

//____________________________________________________________________________
//
class CBloodPetalCelebrantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodPetalCelebrantCard);

protected:
	bool BeforeBlood(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCemeteryGatekeeperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCemeteryGatekeeperCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool SharesType(const CCard* pCard) const;
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool SetLandContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDamage(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
	CCard* m_pExiled;	// the card exiled by the enter trigger
};

//____________________________________________________________________________
//
class CCreepyPuppeteerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCreepyPuppeteerCard);

protected:
	bool BeforeChange(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDaybreakCombatantsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDaybreakCombatantsCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDominatingVampireCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDominatingVampireCard);

protected:
	bool BeforeControl(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFalkenrathCelebrantsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFalkenrathCelebrantsCard);

protected:
	bool BeforeBlood(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFearfulVillagerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CFearfulVillagerCard);

protected:
	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CFearsomeWerewolfCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CFearsomeWerewolfCard);
};

//____________________________________________________________________________
//
class CFrenziedDevilsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFrenziedDevilsCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHungryRidgewolfCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHungryRidgewolfCard);
};

//____________________________________________________________________________
//
class CIllTemperedLonerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CIllTemperedLonerCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const;
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);

	mutable int m_nDamage;	// the damage dealt (for the resolution)
	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CHowlpackAvengerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CHowlpackAvengerCard);
};

//____________________________________________________________________________
//
class CKessigFlamebreatherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKessigFlamebreatherCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKessigWolfriderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKessigWolfriderCard);

protected:
	bool BeforeWolf(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLambholtRaconteurCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CLambholtRaconteurCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CLambholtRavagerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CLambholtRavagerCard);
};

//____________________________________________________________________________
//
class CLightningWolfCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLightningWolfCard);

protected:
	bool BeforeFirstStrike(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CManaformHellkiteCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CManaformHellkiteCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDragon(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COliviasAttendantsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COliviasAttendantsCard);

protected:
	bool SetPlayerDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool SetCreatureDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, Damage damage) const;
	bool BeforeBlood(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPyreSpawnCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPyreSpawnCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRuneboundWolfCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRuneboundWolfCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVolatileArsonistCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CVolatileArsonistCard);

protected:
	bool BeforeDamagePermanent(CAbilityAction* pAction);
	bool BeforeDamagePlayer(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CDireStrainAnarchistCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CDireStrainAnarchistCard);
};

//____________________________________________________________________________
//
class CVoldarenEpicureCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVoldarenEpicureCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWearyPrisonerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CWearyPrisonerCard);

protected:
	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CWrathfulJailbreakerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CWrathfulJailbreakerCard);
};

//____________________________________________________________________________
//
// A creature the controller of pSource controls with at least nCount slime counters (Toxrill, the Corrosive)
struct SlimeCountersComparer : public CardComparer
{
	SlimeCountersComparer(int nCount) : m_nCount(nCount) {}

	virtual bool operator()(const CCard* pCard) const
	{
		const Counter* pCounter = pCard->GetCounterContainer()->GetCounter(_T("slime counter"));
		return pCounter && pCounter->GetCount() >= m_nCount;
	}

	virtual SlimeCountersComparer* Clone() const
	{
		return new SlimeCountersComparer(m_nCount);
	}

	int m_nCount;
};

//____________________________________________________________________________
//
// An opponent of the controller of pSource controls a Human (Malicious Invader)
struct OpponentControlsHumanComparer : public CardComparer
{
	OpponentControlsHumanComparer(const CCard* pSource) : m_pSource(pSource) {}

	virtual bool operator()(const CCard* pCard) const
	{
		CPlayer* pController = m_pSource->GetController();
		if (!pController)
			return false;
		CGame* pGame = m_pSource->GetGame();
		for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
		{
			CPlayer* pPlayer = pGame->GetPlayer(ip);
			if (pPlayer == pController)
				continue;
			const CCountedCardContainer& battlefield = pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
			for (int i = 0; i < battlefield.GetSize(); ++i)
				if (battlefield.GetAt(i)->GetCardType().IsCreature() && CreatureTypeComparer(CREATURE_TYPE(Human), false)(battlefield.GetAt(i)))
					return true;
		}
		return false;
	}

	virtual OpponentControlsHumanComparer* Clone() const
	{
		return new OpponentControlsHumanComparer(m_pSource);
	}

	const CCard* m_pSource;
};

//____________________________________________________________________________
//
class CArchghoulofThrabenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArchghoulofThrabenCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_ZombieCardFilter;
};

//____________________________________________________________________________
//
class CBloodcrazedSocialiteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodcrazedSocialiteCard);

protected:
	bool BeforeBlood(CAbilityAction* pAction);
	bool BeforeSacrifice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBloodswornSquireCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodswornSquireCard);

protected:
	bool BeforeIndestructible(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBloodswornKnightCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodswornKnightCard);
};

//____________________________________________________________________________
//
class CBloodvialPurveyorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodvialPurveyorCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeBlood(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCatapultFodderCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CCatapultFodderCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeTransform(CAbilityAction* pAction);
	bool BeforeLoseLife(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CCatapultCaptainCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CCatapultCaptainCard);
};

//____________________________________________________________________________
//
class CConcealingCurtainsCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CConcealingCurtainsCard);

protected:
	bool BeforeTransform(CAbilityAction* pAction);
	bool SetTransformContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const;
	bool BeforeReveal(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CRevealingEyeCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CRevealingEyeCard);
};

//____________________________________________________________________________
//
class CCourierBatCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CCourierBatCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDesperateFarmerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CDesperateFarmerCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeTransform(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDepravedHarvesterCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CDepravedHarvesterCard);
};

//____________________________________________________________________________
//
class CDiregrafScavengerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDiregrafScavengerCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDreadfeastDemonCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDreadfeastDemonCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_NonDemonFilter;
};

//____________________________________________________________________________
//
class CFalkenrathForebearCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CFalkenrathForebearCard);

protected:
	bool BeforeBlood(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFellStingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFellStingerCard);

protected:
	bool BeforeExploit(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGluttonousGuestCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGluttonousGuestCard);

protected:
	bool BeforeBlood(CAbilityAction* pAction);
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGrafReaverCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGrafReaverCard);

protected:
	bool BeforeExploit(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeDamage(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CHeadlessRiderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHeadlessRiderCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeZombie(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHenrikaDomnathiCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CHenrikaDomnathiCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforePump(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
	int m_nChosen;	// the modes already chosen (bits 0-2)
};

//____________________________________________________________________________
//
class CHenrikaInfernalSeerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CHenrikaInfernalSeerCard);
};

//____________________________________________________________________________
//
class CInnocentTravelerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CInnocentTravelerCard);

protected:
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeOffer(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void Transform();

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CMaliciousInvaderCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CMaliciousInvaderCard);
};

//____________________________________________________________________________
//
class CMindleechGhoulCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMindleechGhoulCard);

protected:
	bool BeforeExploit(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPersistentSpecimenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPersistentSpecimenCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRaggedRecluseCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CRaggedRecluseCard);

protected:
	bool SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeTransform(CAbilityAction* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COdiousWitchCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(COdiousWitchCard);
};

//____________________________________________________________________________
//
class CRestlessBloodseekerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CRestlessBloodseekerCard);

protected:
	bool SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeBlood(CAbilityAction* pAction);
	bool BeforeTransform(CAbilityAction* pAction);
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBloodsoakedRevelerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodsoakedRevelerCard);
};

//____________________________________________________________________________
//
class CRotTideGargantuaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRotTideGargantuaCard);

protected:
	bool BeforeExploit(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSkulkingKillerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkulkingKillerCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CToxrilltheCorrosiveCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CToxrilltheCorrosiveCard);

protected:
	bool BeforeSlime(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSlug(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_SlugFilter;
};

//____________________________________________________________________________
//
class CUndeadButlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUndeadButlerCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnhallowedPhalanxCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnhallowedPhalanxCard);
};

//____________________________________________________________________________
//
class CVoldarenBloodcasterCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CVoldarenBloodcasterCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeBlood(CAbilityAction* pAction);
	bool SetBloodContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeTransform(CAbilityAction* pAction);
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeBat(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBloodbatSummonerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodbatSummonerCard);
};

//____________________________________________________________________________
//
class CWeddingSecurityCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWeddingSecurityCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBindingGeistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBindingGeistCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpectralBindingCard : public CCard
{
	DECLARE_CARD_CSTOR(CSpectralBindingCard);
};

//____________________________________________________________________________
//
class CBiolumeEggCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBiolumeEggCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeUnblockable(CAbilityAction* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
	BOOL m_bReturnTransformed;	// it was sacrificed and returns transformed
};

//____________________________________________________________________________
//
class CBiolumeSerpentCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBiolumeSerpentCard);
};

//____________________________________________________________________________
//
class CCemeteryIlluminatorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CCemeteryIlluminatorCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CCobbledLancerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCobbledLancerCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_ThisCardFilter;
};

//____________________________________________________________________________
//
class CCruelWitnessCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CCruelWitnessCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDiverSkaabCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDiverSkaabCard);

protected:
	bool BeforeExploit(CAbilityAction* pAction);
	void OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void OnPlaceSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CreatureSelection;
	CSelectionSupport m_PlaceSelection;
};

//____________________________________________________________________________
//
class CDreadlightMonstrosityCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDreadlightMonstrosityCard);

protected:
	bool BeforeUnblockable(CAbilityAction* pAction);
	BOOL CanActivate(BOOL bIncludeTricks);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CDreamshackleGeistCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDreamshackleGeistCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CGeralfVisionaryStitcherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGeralfVisionaryStitcherCard);

protected:
	bool BeforeZombie(CAbilityAction* pAction);

	CCardFilter m_OtherNontokenFilter;
};

//____________________________________________________________________________
//
class CGutterSkulkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGutterSkulkerCard);

protected:
	bool BeforeUnblockable(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGutterShortcutCard : public CCard
{
	DECLARE_CARD_CSTOR(CGutterShortcutCard);
};

//____________________________________________________________________________
//
class CHullbreakerHorrorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHullbreakerHorrorCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLanternBearerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CLanternBearerCard);
};

//____________________________________________________________________________
//
class CLanternsLiftCard : public CCard
{
	DECLARE_CARD_CSTOR(CLanternsLiftCard);
};

//____________________________________________________________________________
//
class CMischievousCatgeistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMischievousCatgeistCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCatlikeCuriosityCard : public CCard
{
	DECLARE_CARD_CSTOR(CCatlikeCuriosityCard);
};

//____________________________________________________________________________
//
class COverchargedAmalgamCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(COverchargedAmalgamCard);

protected:
	bool BeforeExploit(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CPatchworkCrawlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPatchworkCrawlerCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRepositorySkaabCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRepositorySkaabCard);

protected:
	bool BeforeExploit(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScreamingSwarmCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CScreamingSwarmCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeMill(CAbilityAction* pAction);
	bool BeforeLibrary(CAbilityAction* pAction);

	mutable int m_nTurn;	// the turn the attack trigger last fired
};

//____________________________________________________________________________
//
class CSelhoffEntomberCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSelhoffEntomberCard);
};

//____________________________________________________________________________
//
class CSkywarpSkaabCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSkywarpSkaabCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSteelcladSpiritCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSteelcladSpiritCard);

protected:
	bool BeforeAttack(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStitchedAssistantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStitchedAssistantCard);

protected:
	bool BeforeExploit(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStormchaserDrakeCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CStormchaserDrakeCard);

protected:
	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWanderlightSpiritCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CWanderlightSpiritCard);
};

//____________________________________________________________________________
//
class CWhisperingWizardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWhisperingWizardCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeSpirit(CAbilityAction* pAction);

	mutable int m_nTurn;	// the turn it last triggered
};

//____________________________________________________________________________
//
class CWretchedThrongCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWretchedThrongCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_ThrongFilter;
};

//____________________________________________________________________________
//
class CAncientLumberknotCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAncientLumberknotCard);
};

//____________________________________________________________________________
//
class CAnjeMaidofDishonorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAnjeMaidofDishonorCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeBlood(CAbilityAction* pAction);
	bool BeforeDrain(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
	mutable int m_nTurn;	// the turn it last triggered
};

//____________________________________________________________________________
//
class CBloodServitorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodServitorCard);

protected:
	bool BeforeBlood(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBloodtitheHarvesterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodtitheHarvesterCard);

protected:
	bool BeforeBlood(CAbilityAction* pAction);
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBrineComberCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBrineComberCard);

protected:
	bool SetAuraContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforeSpirit(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBrineboundGiftCard : public CCard
{
	DECLARE_CARD_CSTOR(CBrineboundGiftCard);
};

//____________________________________________________________________________
//
class CChildofthePackCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CChildofthePackCard);

protected:
	bool BeforeWolf(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CSavagePackmateCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CSavagePackmateCard);
};

//____________________________________________________________________________
//
class CDorotheaVengefulVictimCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDorotheaVengefulVictimCard);

protected:
	bool BeforeSchedule(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDorotheasRetributionCard : public CCard
{
	DECLARE_CARD_CSTOR(CDorotheasRetributionCard);
};

//____________________________________________________________________________
//
class CEdgarCharmedGroomCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEdgarCharmedGroomCard);
};

//____________________________________________________________________________
//
class CEdgarMarkovsCoffinCard : public CCard
{
	DECLARE_CARD_CSTOR(CEdgarMarkovsCoffinCard);
};

//____________________________________________________________________________
//
class CForebodingStatueCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CForebodingStatueCard);

protected:
	bool BeforeOmen(CAbilityAction* pAction);
	bool SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeTransform(CAbilityAction* pAction);
	bool SetMainContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeMana(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	mutable int m_nTurn;	// the turn the main phase trigger last fired
};

//____________________________________________________________________________
//
class CForsakenThresherCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CForsakenThresherCard);
};

//____________________________________________________________________________
//
class CHalanaandAlenaPartnersCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHalanaandAlenaPartnersCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMarkovPurifierCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMarkovPurifierCard);

protected:
	bool SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMarkovWaltzerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMarkovWaltzerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COdricBloodCursedCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COdricBloodCursedCard);

protected:
	bool BeforeBlood(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COldRutsteinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COldRutsteinCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COliviaCrimsonBrideCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(COliviaCrimsonBrideCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRunoStromkirkCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CRunoStromkirkCard);

protected:
	bool BeforeTop(CAbilityAction* pAction);
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeLook(CAbilityAction* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeCopy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKrothussLordoftheDeepCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CKrothussLordoftheDeepCard);
};

//____________________________________________________________________________
//
class CSigardianPaladinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSigardianPaladinCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool BeforeSelfKeywords(CAbilityAction* pAction);
	bool BeforeKeywords(CAbilityAction* pAction);

	int m_nTurn;	// the turn the counter trigger last fired
};

//____________________________________________________________________________
//
class CSkullSkaabCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkullSkaabCard);

protected:
	bool BeforeExploit(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTorensFistoftheAngelsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTorensFistoftheAngelsCard);

protected:
	bool BeforeTraining(CAbilityAction* pAction);
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVilespawnSpiderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVilespawnSpiderCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	bool BeforeInsects(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWanderingMindCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CWanderingMindCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_NoncreatureNonlandFilter;
};

//____________________________________________________________________________
//
