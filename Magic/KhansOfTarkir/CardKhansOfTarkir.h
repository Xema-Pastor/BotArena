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

// Comparers (from CardCrimsonVow.h and earlier modules)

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

// Comparers (from CardCrimsonVow.h)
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
class CAbzanBannerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CAbzanBannerCard);
};

//____________________________________________________________________________
//
class CJeskaiBannerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CJeskaiBannerCard);
};

//____________________________________________________________________________
//
class CMarduBannerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMarduBannerCard);
};

//____________________________________________________________________________
//
class CSultaiBannerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSultaiBannerCard);
};

//____________________________________________________________________________
//
class CTemurBannerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTemurBannerCard);
};

//____________________________________________________________________________
//
class CFrontierBivouacCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CFrontierBivouacCard);
};

//____________________________________________________________________________
//
class CMysticMonasteryCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CMysticMonasteryCard);
};

//____________________________________________________________________________
//
class CNomadOutpostCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CNomadOutpostCard);
};

//____________________________________________________________________________
//
class COpulentPalaceCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(COpulentPalaceCard);
};

//____________________________________________________________________________
//
class CSandsteppeCitadelCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CSandsteppeCitadelCard);
};

//____________________________________________________________________________
//
class CAlabasterKirinCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAlabasterKirinCard);
};

//____________________________________________________________________________
//
class CBloodfellCavesCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CBloodfellCavesCard);
};

//____________________________________________________________________________
//
class CBlossomingSandsCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CBlossomingSandsCard);
};

//____________________________________________________________________________
//
class CDismalBackwaterCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CDismalBackwaterCard);
};

//____________________________________________________________________________
//
class CDutifulReturnCard : public CTargetMoveCardSpellCard
{
	DECLARE_CARD_CSTOR(CDutifulReturnCard);
};

//____________________________________________________________________________
//
class CKillShotCard : public CTargetMoveCardSpellCard
{
	DECLARE_CARD_CSTOR(CKillShotCard);
};

//____________________________________________________________________________
//
class CSummitProwlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSummitProwlerCard);
};

//____________________________________________________________________________
//
class CRuggedHighlandsCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CRuggedHighlandsCard);
};

//____________________________________________________________________________
//
class CTranquilCoveCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CTranquilCoveCard);
};

//____________________________________________________________________________
//
class CThrottleCard : public CCard
{
	DECLARE_CARD_CSTOR(CThrottleCard);
};

//____________________________________________________________________________
//
class CWeaveFateCard : public CCard
{
	DECLARE_CARD_CSTOR(CWeaveFateCard);
};

//____________________________________________________________________________
//
class CBraveTheSandsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBraveTheSandsCard);
};

//____________________________________________________________________________
//
class CRottingMastodonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRottingMastodonCard);
};

//____________________________________________________________________________
//
class CTormentingVoiceCard : public CCard
{
	DECLARE_CARD_CSTOR(CTormentingVoiceCard);

protected:
	CCardFilter m_CardFilter;
};

//____________________________________________________________________________
//
class CAwakenTheBearCard : public CChgPwrTghAttrSpellCard
{
	DECLARE_CARD_CSTOR(CAwakenTheBearCard);
};

//____________________________________________________________________________
//
class CSiegecraftCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CSiegecraftCard);
};

//____________________________________________________________________________
//
class CSuspensionFieldCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSuspensionFieldCard);

protected:
	CCountedCardContainer_ pExiled;

	bool BeforeResolution1(CAbilityAction* pAction);

	typedef
		TTriggeredAbility < CTriggeredAbility<>, CWhenSelfInplay, 
									CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, 
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeResolution2(TriggeredAbility::TriggeredActionType* pAction);
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
	bool SetTriggerContextAux(CTriggeredAbility<>::TriggerContextType& triggerContext, 
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeResolutionAux(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWaterwhirlCard : public CTargetMoveCardSpellCard
{
	DECLARE_CARD_CSTOR(CWaterwhirlCard);
};

//____________________________________________________________________________
//
class CDebilitatingInjuryCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CDebilitatingInjuryCard);
};

//______________________________________________________________________________
//
class CDisownedAncestorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDisownedAncestorCard);
};

//____________________________________________________________________________
//
class CAbzanBattlePriestCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAbzanBattlePriestCard);
};

//____________________________________________________________________________
//
class CAbzanFalconerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAbzanFalconerCard);
};

//____________________________________________________________________________
//
class CAinokBondKinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAinokBondKinCard);
};

//____________________________________________________________________________
//
class CDazzlingRampartsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDazzlingRampartsCard);
};

//____________________________________________________________________________
//
class CDefiantStrikeCard : public CCard
{
	DECLARE_CARD_CSTOR(CDefiantStrikeCard);
};

//____________________________________________________________________________
//
class CFirehoofCavalryCard : public CPumpCreatureCard
{
	DECLARE_CARD_CSTOR(CFirehoofCavalryCard);
};

//_____________________________________________________________________________
//
class CMarduHatebladeCard: public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMarduHatebladeCard);
};

//____________________________________________________________________________
//
class CMasterOfPearlsCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CMasterOfPearlsCard);
};

//____________________________________________________________________________
//
class CSageEyeHarrierCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CSageEyeHarrierCard);
};

//____________________________________________________________________________
//
class CSaltRoadPatrolCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSaltRoadPatrolCard);
};

//____________________________________________________________________________
//
class CTakeUpArmsCard : public CCard
{
	DECLARE_CARD_CSTOR(CTakeUpArmsCard);
};

//____________________________________________________________________________
//
class CVenerableLammasuCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CVenerableLammasuCard);
};

//____________________________________________________________________________
//
class CWarBehemothCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CWarBehemothCard);
};

//____________________________________________________________________________
//
class CAinokTrackerCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CAinokTrackerCard);
};

//____________________________________________________________________________
//
class CBloodfireMentorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodfireMentorCard);
};

//____________________________________________________________________________
//
class CCanyonLurkersCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CCanyonLurkersCard);
};

//____________________________________________________________________________
//
class CHordelingOutburstCard : public CCard
{
	DECLARE_CARD_CSTOR(CHordelingOutburstCard);
};

//____________________________________________________________________________
//
class CLeapingMasterCard : public CPumpCreatureCard
{
	DECLARE_CARD_CSTOR(CLeapingMasterCard);
};

//____________________________________________________________________________
//
class CMarduBlazebringerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMarduBlazebringerCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CValleyDasherCard : public CHasteCreatureCard
{
	DECLARE_CARD_CSTOR(CValleyDasherCard);
};

//____________________________________________________________________________
//
class CAlpineGrizzlyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAlpineGrizzlyCard);
};

//____________________________________________________________________________
//
class CArchersParapetCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArchersParapetCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//_____________________________________________________________________________
//
class CDragonscaleBoonCard : public CChgPwrTghAttrSpellCard
{
	DECLARE_CARD_CSTOR(CDragonscaleBoonCard);
};

//____________________________________________________________________________
//
class CHighlandGameCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHighlandGameCard);
};

//____________________________________________________________________________
//
class CKinTreeWardenCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CKinTreeWardenCard);
};

//____________________________________________________________________________
//
class CLongshotSquadCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLongshotSquadCard);
};

//____________________________________________________________________________
//
class CRattleclawMysticCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CRattleclawMysticCard);
};

//____________________________________________________________________________
//
class CSaguArcherCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CSaguArcherCard);
};

//____________________________________________________________________________
//
class CScoutTheBordersCard : public CCard 
{
	DECLARE_CARD_CSTOR(CScoutTheBordersCard);

protected:
	CCardFilter m_CardFilter;
};

//____________________________________________________________________________
//
class CTemurChargerCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CTemurChargerCard);
};

//____________________________________________________________________________
//
class CTuskedColossodonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTuskedColossodonCard);
};

//____________________________________________________________________________
//
class CTuskguardCaptainCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTuskguardCaptainCard);
};

//____________________________________________________________________________
//
class CWoollyLoxodonCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CWoollyLoxodonCard);
};

//____________________________________________________________________________
//
class CBitterRevelationCard : public CCard
{
	DECLARE_CARD_CSTOR(CBitterRevelationCard);
};

//____________________________________________________________________________
//
class CGurmagSwiftwingCard : public CHasteCreatureCard
{
	DECLARE_CARD_CSTOR(CGurmagSwiftwingCard);
};

//____________________________________________________________________________
//
class CKrumarBondKinCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CKrumarBondKinCard);
};

//____________________________________________________________________________
//
class CMerEkNightbladeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMerEkNightbladeCard);
};

//____________________________________________________________________________
//
class CMoltingSnakeskinCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CMoltingSnakeskinCard);

protected:
	counted_ptr<CAbility> CreateAdditionalAbility(CCard* pCard);
};

//____________________________________________________________________________
//
class CChiefOfTheEdgeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChiefOfTheEdgeCard);
};

//____________________________________________________________________________
//
class CChiefOfTheScaleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChiefOfTheScaleCard);
};

//____________________________________________________________________________
//
class CUtterEndCard : public CTargetMoveCardSpellCard
{
	DECLARE_CARD_CSTOR(CUtterEndCard);
};

//____________________________________________________________________________
//
class CBlindingSprayCard : public CCard
{
	DECLARE_CARD_CSTOR(CBlindingSprayCard);
};

//____________________________________________________________________________
//
class CDisdainfulStrokeCard : public CCounterSpellCard 
{
	DECLARE_CARD_CSTOR(CDisdainfulStrokeCard);
};

//____________________________________________________________________________
//
class CEmbodimentOfSpringCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEmbodimentOfSpringCard);
};

//____________________________________________________________________________
//
class CGlacialStalkerCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CGlacialStalkerCard);
};

//____________________________________________________________________________
//
class CMonasteryFlockCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CMonasteryFlockCard);
};

//____________________________________________________________________________
//
class CMysticOfTheHiddenWayCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CMysticOfTheHiddenWayCard);
};

//____________________________________________________________________________
//
class CMistfireWeaverCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CMistfireWeaverCard);
};

//____________________________________________________________________________
//
class CScaldkinCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CScaldkinCard);
};

//____________________________________________________________________________
//
class CScionOfGlaciersCard : public CPumpCreatureCard
{
	DECLARE_CARD_CSTOR(CScionOfGlaciersCard);
};

//____________________________________________________________________________
//
class CWetlandSambarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWetlandSambarCard);
};

//____________________________________________________________________________
//
class CRuthlessRipperCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CRuthlessRipperCard);
};

//____________________________________________________________________________
//
class CKinTreeInvocationCard : public CCard
{
	DECLARE_CARD_CSTOR(CKinTreeInvocationCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CRakshasaDeathdealerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRakshasaDeathdealerCard);
};

//____________________________________________________________________________
//
class CHighspireMantisCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CHighspireMantisCard);
};

//____________________________________________________________________________
//
class CIcefeatherAvenCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CIcefeatherAvenCard);
};

//____________________________________________________________________________
//
class CSaguMaulerCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CSaguMaulerCard);
};

//____________________________________________________________________________
//
class CWindScarredCragCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CWindScarredCragCard);
};

//____________________________________________________________________________
//
class CWitnessOfTheAgesCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CWitnessOfTheAgesCard);
};

//____________________________________________________________________________
//
class CAbzanAscendancyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CAbzanAscendancyCard);
};

//____________________________________________________________________________
//
class CAbzanCharmCard : public CCard
{
	DECLARE_CARD_CSTOR(CAbzanCharmCard);
};

//____________________________________________________________________________
//
class CAbzanGuideCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CAbzanGuideCard);
};

//____________________________________________________________________________
//
class CFeedTheClanCard : public CCard
{
	DECLARE_CARD_CSTOR(CFeedTheClanCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//_____________________________________________________________________________
//
class CForceAwayCard : public CCard
{
	DECLARE_CARD_CSTOR(CForceAwayCard);
protected:	
	CSelectionSupport m_DrawSelection;
	CSelectionSupport m_DiscardSelection;
	bool BeforeResolution(CAbilityAction* pAction);
	void OnDrawSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void OnDiscardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
};

//_____________________________________________________________________________
//
class CMurderousCutCard : public CTargetMoveCardSpellCard
{
	DECLARE_CARD_CSTOR(CMurderousCutCard);
};

//____________________________________________________________________________
//
class CBecomeImmenseCard : public CChgPwrTghAttrSpellCard
{
	DECLARE_CARD_CSTOR(CBecomeImmenseCard);
};

//____________________________________________________________________________
//
class CDigThroughTimeCard : public CCard
{
	DECLARE_CARD_CSTOR(CDigThroughTimeCard);
};

//____________________________________________________________________________
//
class CHootingMandrillsCard: public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHootingMandrillsCard);
};

//____________________________________________________________________________
//
class CSultaiScavengerCard: public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSultaiScavengerCard);
};

//____________________________________________________________________________
//
class CShamblingAttendantsCard: public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShamblingAttendantsCard);
};

//____________________________________________________________________________
//
class CTreasureCruiseCard : public CCard
{
	DECLARE_CARD_CSTOR(CTreasureCruiseCard);
};

//____________________________________________________________________________
//
class CSetAdriftCard : public CTargetMoveCardSpellCard
{
	DECLARE_CARD_CSTOR(CSetAdriftCard);
};

//____________________________________________________________________________
//
class CBloodfireExpertCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodfireExpertCard);
};

//____________________________________________________________________________
//
class CDragonStyleTwinsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDragonStyleTwinsCard);
};

//____________________________________________________________________________
//
class CJeskaiStudentCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJeskaiStudentCard);
};

//____________________________________________________________________________
//
class CJeskaiWindscoutCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CJeskaiWindscoutCard);
};

//____________________________________________________________________________
//
class CMonasterySwiftspearCard : public CHasteCreatureCard
{
	DECLARE_CARD_CSTOR(CMonasterySwiftspearCard);
};

//____________________________________________________________________________
//
class CPearlLakeAncientCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPearlLakeAncientCard);
};

//____________________________________________________________________________
//
class CRiverwheelAerialistsCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CRiverwheelAerialistsCard);
};

//____________________________________________________________________________
//
class CWhirlwindAdeptCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWhirlwindAdeptCard);
};

//____________________________________________________________________________
//
class CSeekerOfTheWayCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSeekerOfTheWayCard);
};

//____________________________________________________________________________
//
class CJeskaiElderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJeskaiElderCard);
};

//____________________________________________________________________________
//
class CMantisRiderCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMantisRiderCard);
};

//____________________________________________________________________________
//
class CAnkleShankerCard : public CHasteCreatureCard
{
	DECLARE_CARD_CSTOR(CAnkleShankerCard);	
};

//____________________________________________________________________________
//
class CBearsCompanionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBearsCompanionCard);
};

//____________________________________________________________________________
//
class CButcherOfTheHordeCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CButcherOfTheHordeCard);

protected:
	CCardFilter m_CardFilter;
};

//______________________________________________________________________________
//
class CJeskaiCharmCard : public CCard
{
	DECLARE_CARD_CSTOR(CJeskaiCharmCard);
};

//____________________________________________________________________________
//
class CMarduCharmCard : public CCard
{
	DECLARE_CARD_CSTOR(CMarduCharmCard);
private:
	void OnResolutionCompleted(const CAbilityAction* pAbilityAction, BOOL bResult);
	ListenerPtr<ResolutionCompletedEventSource::Listener> m_cpEventListener;
	CCardFilter	m_CardFilter1;
	CCardFilter m_CardFilter2;
};

//____________________________________________________________________________
//
class CSultaiCharmCard : public CCard
{
	DECLARE_CARD_CSTOR(CSultaiCharmCard);
};

//____________________________________________________________________________
//
class CTemurCharmCard : public CCard
{
	DECLARE_CARD_CSTOR(CTemurCharmCard);
protected:
	class CHuntTheHunterSpell : public CDoubleTargetSpell	
	{
	DEFINE_CREATE_TO_CPTR_ONLY;

	protected:
		CHuntTheHunterSpell(CCard* pCard, AbilityType abilityType, LPCTSTR strManaCost);
		virtual ~CHuntTheHunterSpell() {}

		OVERRIDE(void, ResolveGroup)(const CCountedCardContainer& pContainer1, const CCountedCardContainer& pContainer2, const CPlayerContainer& pPContainer1, const CPlayerContainer& pPContainer2);
	};
};

//____________________________________________________________________________
//
class CSwiftKickCard : public CCard
{
	DECLARE_CARD_CSTOR(CSwiftKickCard);

protected:
	class CHuntTheHunterSpell : public CDoubleTargetSpell	
	{
	DEFINE_CREATE_TO_CPTR_ONLY;

	protected:
		CHuntTheHunterSpell(CCard* pCard, AbilityType abilityType, LPCTSTR strManaCost);
		virtual ~CHuntTheHunterSpell() {}

		OVERRIDE(void, ResolveGroup)(const CCountedCardContainer& pContainer1, const CCountedCardContainer& pContainer2, const CPlayerContainer& pPContainer1, const CPlayerContainer& pPContainer2);
	};
};

//____________________________________________________________________________
//
class CMarduRoughriderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMarduRoughriderCard);
};

//____________________________________________________________________________
//
class CSageOfTheInwardEyeCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSageOfTheInwardEyeCard);
};

//____________________________________________________________________________
//
class CSavageKnucklebladeCard : public CPumpCreatureCard
{
	DECLARE_CARD_CSTOR(CSavageKnucklebladeCard);
};

//____________________________________________________________________________
//
class CSnowhornRiderCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CSnowhornRiderCard);
};

//____________________________________________________________________________
//
class CSultaiSoothsayerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSultaiSoothsayerCard);
};

//____________________________________________________________________________
//
class CTemurAscendancyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTemurAscendancyCard);
};

//____________________________________________________________________________
//
class CWardenOfTheEyeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWardenOfTheEyeCard);
};

//____________________________________________________________________________
//
class CEndHostilitiesCard : public CCard
{
	DECLARE_CARD_CSTOR(CEndHostilitiesCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CFeatOfResistanceCard : public CCard
{
	DECLARE_CARD_CSTOR(CFeatOfResistanceCard);
};

//____________________________________________________________________________
//
class CHeraldOfAnafenzaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHeraldOfAnafenzaCard);
};

//____________________________________________________________________________
//
class CHighSentinelsOfArashinCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CHighSentinelsOfArashinCard);
};

//____________________________________________________________________________
//
class CMarduHordechiefCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMarduHordechiefCard);
protected:
	typedef
		TTriggeredAbility< CTriggeredCreateTokenAbility, CWhenSelfInplay,
			CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;
	
	bool SetTriggerContext(CTriggeredCreateTokenAbility::TriggerContextType& triggerContext, 
						CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CTimelyHordemateCard: public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTimelyHordemateCard);
protected:
	typedef
		TTriggeredTargetAbility< CTriggeredMoveCardAbility, CWhenSelfInplay,
			CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;
	bool SetTriggerContext(CTriggeredMoveCardAbility::TriggerContextType& triggerContext, 
						CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CWingmateRocCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CWingmateRocCard);
protected:
	typedef
		TTriggeredAbility< CTriggeredCreateTokenAbility, CWhenSelfInplay,
			CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;
	
	bool SetTriggerContext(CTriggeredCreateTokenAbility::TriggerContextType& triggerContext, 
						CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeResolution1(CAbilityAction* pAction) const;
	bool BeforeResolution2(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CArrowStormCard : public CCard
{
	DECLARE_CARD_CSTOR(CArrowStormCard);
protected:
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CMarduHeartPiercerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMarduHeartPiercerCard);
protected:
	typedef
		TTriggeredTargetAbility< CTriggeredModifyLifeAbility, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;
	
	bool SetTriggerContext(CTriggeredModifyLifeAbility::TriggerContextType& triggerContext, 
						   CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CMarduWarshriekerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMarduWarshriekerCard);
protected:
	typedef
		TTriggeredAbility<CTriggeredAbility<>, CWhenSelfInplay, 
						  CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback> TriggeredAbility;
	
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext, 
						   CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CWarNameAspirantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWarNameAspirantCard);
protected:
	CCardFilter m_CardFilter;
	typedef
		TTriggeredAbility<CTriggeredModifyCardAbility, CWhenSelfInplay, 
						  CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback> TriggeredAbility;
	
	bool SetTriggerContext(CTriggeredModifyCardAbility::TriggerContextType& triggerContext, 
						   CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CBellowingSaddlebruteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBellowingSaddlebruteCard);
protected:
	typedef
		TTriggeredAbility<CTriggeredModifyLifeAbility, CWhenSelfInplay, 
						  CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback> TriggeredAbility;
	
	bool SetTriggerContext(CTriggeredModifyLifeAbility::TriggerContextType& triggerContext, 
						   CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CBloodsoakedChampionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodsoakedChampionCard);	
protected:
    BOOL CanPlay(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CMarduSkullhunterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMarduSkullhunterCard);
protected:
	typedef
		TTriggeredTargetAbility< CTriggeredDiscardCardAbility, CWhenSelfInplay, 
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;
	bool SetTriggerContext(CTriggeredDiscardCardAbility::TriggerContextType& triggerContext, 
						   CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CRushOfBattleCard : public CCard
{
	DECLARE_CARD_CSTOR(CRushOfBattleCard);
protected:
	CCardFilter m_CardFilter;
};

//____________________________________________________________________________
//
class CWatcherOfTheRoostCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CWatcherOfTheRoostCard);
};

//____________________________________________________________________________
//
class CDeadDropCard : public CCard
{
	DECLARE_CARD_CSTOR(CDeadDropCard);
protected:
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CEmptyThePitsCard : public CCard 
{
	DECLARE_CARD_CSTOR(CEmptyThePitsCard);
protected:
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CGrimHaruspexCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CGrimHaruspexCard);

protected:
	bool SetTriggerContext(CTriggeredDrawCardAbility::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

//____________________________________________________________________________
//
class CKheruBloodsuckerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKheruBloodsuckerCard);
protected:
	CCardFilter m_CardFilter;
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKheruDreadmawCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKheruDreadmawCard);
protected:
	CCardFilter m_CardFilter;
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//______________________________________________________________________________
//
class CNecropolisFiendCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CNecropolisFiendCard);
protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRaidersSpoilsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRaidersSpoilsCard);
};

//____________________________________________________________________________
//
class CRakshasasSecretCard : public CCard
{
	DECLARE_CARD_CSTOR(CRakshasasSecretCard);

protected:
	void OnResolutionCompleted(const CAbilityAction* pAbilityAction, BOOL bResult);
	ListenerPtr<ResolutionCompletedEventSource::Listener>	m_cpEventListener;
};

//____________________________________________________________________________
//
/*class CRetributionOfTheAncientsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRetributionOfTheAncientsCard);
protected:
	bool BeforeResolution(CAbilityAction* pAction);
};*/

//____________________________________________________________________________
//
class CRiteOfTheSerpentCard : public CCard
{
	DECLARE_CARD_CSTOR(CRiteOfTheSerpentCard);

protected:	
	CCardFilter m_CardFilter;
	void OnResolutionCompleted(const CAbilityAction* pAbilityAction, BOOL bResult);
	ListenerPtr<ResolutionCompletedEventSource::Listener> m_cpEventListener;
};

//____________________________________________________________________________
//
class CSidisisPetCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CSidisisPetCard);
};

//____________________________________________________________________________
//
class CSwarmOfBloodfliesCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSwarmOfBloodfliesCard);
};

//____________________________________________________________________________
//
class CUnyieldingKrumarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnyieldingKrumarCard);
};

//____________________________________________________________________________
//
class CAshcloudPhoenixCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CAshcloudPhoenixCard);
protected:	
	typedef
		TTriggeredAbility< CTriggeredModifyLifeAbility, CSpecialTrigger > TriggeredAbility;
	bool BeforeResolution(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CBarrageOfBouldersCard : public CGlobalChgLifeSpellCard
{
	DECLARE_CARD_CSTOR(CBarrageOfBouldersCard);
protected:
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//_____________________________________________________________________________
//
class CBringLowCard : public CCard
{
	DECLARE_CARD_CSTOR(CBringLowCard);
protected:
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//_____________________________________________________________________________
//
class CBurnAwayCard : public CCard
{
	DECLARE_CARD_CSTOR(CBurnAwayCard);
protected:
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//____________________________________________________________________________
//
class CCratersClawsCard : public CCard
{
	DECLARE_CARD_CSTOR(CCratersClawsCard);
protected:
	bool BeforeResolution(CAbilityAction* pAction) const;
};

//_____________________________________________________________________________
//
class CJungleHollowCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CJungleHollowCard);
};

//____________________________________________________________________________
//
class CScouredBarrensCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CScouredBarrensCard);
};

//____________________________________________________________________________
//
class CSwiftwaterCliffsCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CSwiftwaterCliffsCard);
};

//____________________________________________________________________________
//
class CThornwoodFallsCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CThornwoodFallsCard);
};

//____________________________________________________________________________
//
class CGoblinslideCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGoblinslideCard);
};

//____________________________________________________________________________
//
class CTomboftheSpiritDragonCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CTomboftheSpiritDragonCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSarkhantheDragonspeakerCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CSarkhantheDragonspeakerCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	ListenerPtr<ResolutionCompletedEventSource::Listener>	m_cpEventListener;
	void OnResolutionCompleted(const CAbilityAction* pAbilityAction, BOOL bResult);
};

//____________________________________________________________________________
//
class CSorinSolemnVisitorCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CSorinSolemnVisitorCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeVampire(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDragonGripCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CDragonGripCard);
};

//____________________________________________________________________________
//
class CHardenedScalesCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHardenedScalesCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);

	static bool s_bAdding;	// the extra counter is being put (it doesn't trigger any Hardened Scales again)
};

//____________________________________________________________________________
//
class CJeskaiAscendancyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CJeskaiAscendancyCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMarduAscendancyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMarduAscendancyCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeGoblin(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CQuietContemplationCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CQuietContemplationCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRetributionoftheAncientsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRetributionoftheAncientsCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);

	std::vector<CAbility*> m_Abilities;	// the ability for each X (1 to 5)
};

//____________________________________________________________________________
//
class CSecretPlansCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSecretPlansCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSingingBellStrikeCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CSingingBellStrikeCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
	counted_ptr<CAbility> CreateUntapAbility(CCard* pCard);
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSultaiAscendancyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSultaiAscendancyCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTrailofMysteryCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTrailofMysteryCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool SetFaceUpContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAltaroftheBroodCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CAltaroftheBroodCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBribersPurseCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBribersPurseCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeCantAttack(CAbilityAction* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CCranialArchiveCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCranialArchiveCard);

protected:
	bool BeforeShuffle(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDragonThroneofTarkirCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDragonThroneofTarkirCard);

protected:
	bool BeforeEquip(CAbilityAction* pAction);
	counted_ptr<CAbility> CreateThroneAbility(CCard* pCard);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGhostfireBladeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGhostfireBladeCard);
};

//____________________________________________________________________________
//
class CDeathFrenzyCard : public CCard
{
	DECLARE_CARD_CSTOR(CDeathFrenzyCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeGainLife(CAbilityAction* pAction);

	int m_nTurn;				// the turn it resolved
	CPlayer* m_pController;		// its controller then
};

//____________________________________________________________________________
//
class CDuneblastCard : public CCard
{
	DECLARE_CARD_CSTOR(CDuneblastCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CIncrementalGrowthCard : public CCard
{
	DECLARE_CARD_CSTOR(CIncrementalGrowthCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMastertheWayCard : public CCard
{
	DECLARE_CARD_CSTOR(CMastertheWayCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRoarofChallengeCard : public CCard
{
	DECLARE_CARD_CSTOR(CRoarofChallengeCard);

protected:
	bool BeforeLure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSavagePunchCard : public CCard
{
	DECLARE_CARD_CSTOR(CSavagePunchCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSeetheUnwrittenCard : public CCard
{
	DECLARE_CARD_CSTOR(CSeetheUnwrittenCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTaigamsSchemingCard : public CCard
{
	DECLARE_CARD_CSTOR(CTaigamsSchemingCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCracklingDoomCard : public CCard
{
	DECLARE_CARD_CSTOR(CCracklingDoomCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFlyingCraneTechniqueCard : public CCard
{
	DECLARE_CARD_CSTOR(CFlyingCraneTechniqueCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIcyBlastCard : public CCard
{
	DECLARE_CARD_CSTOR(CIcyBlastCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMindswipeCard : public CCounterSpellCard
{
	DECLARE_CARD_CSTOR(CMindswipeCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStubbornDenialCard : public CCard
{
	DECLARE_CARD_CSTOR(CStubbornDenialCard);

protected:
	BOOL IsNotFerocious(BOOL bIncludeTricks);
	BOOL IsFerocious(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CTrapEssenceCard : public CCard
{
	DECLARE_CARD_CSTOR(CTrapEssenceCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	void OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_CreatureSelection;
};

//____________________________________________________________________________
//
class CWinterflameCard : public CCard
{
	DECLARE_CARD_CSTOR(CWinterflameCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeBoth(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHeiroftheWildsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHeiroftheWildsCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHoodedHydraCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CHoodedHydraCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeSnakes(CAbilityAction* pAction);
	bool BeforeFaceUp(CTriggeredAbility<>::TriggeredActionType* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CMeanderingTowershellCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMeanderingTowershellCard);
};

//____________________________________________________________________________
//
class CPineWalkerCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CPineWalkerCard);

protected:
	bool SetFaceUpContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const;
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSmokeTellerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSmokeTellerCard);
};

//____________________________________________________________________________
//
class CSultaiFlayerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSultaiFlayerCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHordeAmbusherCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CHordeAmbusherCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeCantBlock(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJeeringInstigatorCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CJeeringInstigatorCard);

protected:
	bool SetFaceUpContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const;
	bool BeforeControl(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDragonsEyeSavantsCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CDragonsEyeSavantsCard);
};

//____________________________________________________________________________
//
class CKheruSpellsnatcherCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CKheruSpellsnatcherCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CThousandWindsCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CThousandWindsCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAnafenzatheForemostCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAnafenzatheForemostCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CArmamentCorpsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArmamentCorpsCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEfreetWeaponmasterCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CEfreetWeaponmasterCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIvorytuskFortressCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIvorytuskFortressCard);

protected:
	bool SetUntapContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
};

//____________________________________________________________________________
//
class CPonybackBrigadeCard : public CMorphCreatureCard
{
	DECLARE_CARD_CSTOR(CPonybackBrigadeCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeGoblins(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSiegeRhinoCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSiegeRhinoCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CZurgoHelmsmasherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CZurgoHelmsmasherCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pToCreature, Damage damage) const;
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);

	CDuringYourTurnSupport m_DuringYourTurn;
	mutable int m_nTurn;								// the turn of the damaged creatures
	mutable std::vector<const CCard*> m_Damaged;		// the creatures dealt damage by Zurgo this turn
};

//____________________________________________________________________________
//
