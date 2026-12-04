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

// "Whenever this creature deals combat damage to a player" with the damage in nValue1 and the player in nValue2 (as Gishath)
typedef
	TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
					   CWhenSelfDamageDealt::PlayerEventCallback, &CWhenSelfDamageDealt::SetPlayerEventCallback > AfrCombatDamageAbility;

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

// Comparers (from CardForgottenRealms.h and earlier modules)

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

//____________________________________________________________________________
//
// "This land enters tapped unless you control two or more other lands. {T}: Add {C1} or {C2}." (the slow lands, as the
// fast lands of Kaladesh)
class CSlowlandBase : public CNonbasicLandCard
{
protected:
	CSlowlandBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2);

	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CDesertedBeachCard : public CSlowlandBase
{
	DECLARE_CARD_CSTOR(CDesertedBeachCard);
};

//____________________________________________________________________________
//
class CHauntedRidgeCard : public CSlowlandBase
{
	DECLARE_CARD_CSTOR(CHauntedRidgeCard);
};

//____________________________________________________________________________
//
class COvergrownFarmlandCard : public CSlowlandBase
{
	DECLARE_CARD_CSTOR(COvergrownFarmlandCard);
};

//____________________________________________________________________________
//
class CRockfallValeCard : public CSlowlandBase
{
	DECLARE_CARD_CSTOR(CRockfallValeCard);
};

//____________________________________________________________________________
//
class CShipwreckMarshCard : public CSlowlandBase
{
	DECLARE_CARD_CSTOR(CShipwreckMarshCard);
};

//____________________________________________________________________________
//
class CArlinnthePacksHopeCard : public CDoubleFacedPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CArlinnthePacksHopeCard);

protected:
	bool BeforeAddMana(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
// Back face of Arlinn, the Pack's Hope (as Arlinn, Embraced by the Moon): its abilities are in CArlinnthePacksHopeCard
class CArlinntheMoonsFuryCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CArlinntheMoonsFuryCard);
};

//____________________________________________________________________________
//
class CTeferiWhoSlowstheSunsetCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CTeferiWhoSlowstheSunsetCard);

protected:
	bool BeforeTapUntap(CAbilityAction* pAction);
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWrennandSevenCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CWrennandSevenCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
	bool BeforePutLands(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// The spells with the chosen name (Curse of Silence)
struct ChosenNameComparer : public CardComparer
{
	ChosenNameComparer(const CString* pName) : m_pName(pName) {}

	virtual bool operator()(const CCard* pCard) const
	{
		return !m_pName->IsEmpty() && pCard->GetCardName(FALSE) == *m_pName;
	}

	virtual ChosenNameComparer* Clone() const
	{
		return new ChosenNameComparer(m_pName);
	}

	const CString* m_pName;
};

//____________________________________________________________________________
//
class CBorrowedTimeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBorrowedTimeCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CCandletrapCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CCandletrapCard);

protected:
	BOOL CanCoven(BOOL bIncludeTricks);
	bool BeforeExile(CAbilityAction* pAction);

	CCard* m_pEnchanted;	// the enchanted creature when the coven ability is activated (the Aura is sacrificed as a cost)
};

//____________________________________________________________________________
//
class CCatharsCallCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CCatharsCallCard);

protected:
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCurseofShakenFaithCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCurseofShakenFaithCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCurseofSilenceCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCurseofSilenceCard);

protected:
	bool BeforeChooseName(CAbilityAction* pAction);
	void OnNameSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeSacrifice(CAbilityAction* pAction);

	CSelectionSupport m_NameSelection;
	std::vector<CString> m_Names;
	CString m_strChosenName;
};

//____________________________________________________________________________
//
class CCurseofSurveillanceCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCurseofSurveillanceCard);

protected:
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGhoulishProcessionCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGhoulishProcessionCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeToken(CAbilityAction* pAction);

	mutable int m_nLastTurn;	// "This ability triggers only once each turn"
};

//____________________________________________________________________________
//
class CGraftedIdentityCard : public CCard
{
	DECLARE_CARD_CSTOR(CGraftedIdentityCard);
};

//____________________________________________________________________________
//
class CHowloftheHuntCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CHowloftheHuntCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLockedintheCemeteryCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CLockedintheCemeteryCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNecrosynthesisCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CNecrosynthesisCard);

protected:
	bool SetOtherDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
	bool SetEnchantedDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COminousRoostCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(COminousRoostCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSigardasSplendorCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSigardasSplendorCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeGainLife(CAbilityAction* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
	int_ m_nNotedLife;
};

//____________________________________________________________________________
//
class CTheMeathookMassacreCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheMeathookMassacreCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnnaturalGrowthCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CUnnaturalGrowthCard);

protected:
	bool BeforeDouble(CAbilityAction* pAction);
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CBrambleArmorCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBrambleArmorCard);

protected:
	bool BeforeAttach(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGeistflameReservoirCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGeistflameReservoirCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHedgewitchsMaskCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHedgewitchsMaskCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;

	CCardFilter m_CanBlockFilter;
};

//____________________________________________________________________________
//
class CJackoLanternCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CJackoLanternCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);

	CCardFilter m_ThisCardFilter;
};

//____________________________________________________________________________
//
class CMaskofGriselbrandCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMaskofGriselbrandCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMoonsilverKeyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMoonsilverKeyCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_SearchFilter;
};

//____________________________________________________________________________
//
class CMysteriousTomeCard : public CDoubleFacedInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMysteriousTomeCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// Back face of Mysterious Tome: its abilities are in CMysteriousTomeCard
class CChillingChronicleCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CChillingChronicleCard);
};

//____________________________________________________________________________
//
class CSilverBoltCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSilverBoltCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStuffedBearCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CStuffedBearCard);
};

//____________________________________________________________________________
//
class CTheCelestusCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheCelestusCard);

protected:
	bool BeforeToggle(CAbilityAction* pAction);
	bool BeforeGainLife(CAbilityAction* pAction);
	bool BeforeLoot(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CAbandonthePostCard : public CCard
{
	DECLARE_CARD_CSTOR(CAbandonthePostCard);

protected:
	CSpell* AddPostSpell(LPCTSTR strCost);
};

//____________________________________________________________________________
//
class CAngelfireIgnitionCard : public CCard
{
	DECLARE_CARD_CSTOR(CAngelfireIgnitionCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBurnDowntheHouseCard : public CCard
{
	DECLARE_CARD_CSTOR(CBurnDowntheHouseCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeDevils(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCantStayAwayCard : public CCard
{
	DECLARE_CARD_CSTOR(CCantStayAwayCard);

protected:
	CSpell* AddReturnSpell(LPCTSTR strCost);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCrawlfromtheCellarCard : public CCard
{
	DECLARE_CARD_CSTOR(CCrawlfromtheCellarCard);

protected:
	CSpell* AddCrawlSpell(LPCTSTR strCost);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCroakingCounterpartCard : public CCard
{
	DECLARE_CARD_CSTOR(CCroakingCounterpartCard);

protected:
	CSpell* AddCopySpell(LPCTSTR strCost);
	bool BeforeCopy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDiregrafRebirthCard : public CCard
{
	DECLARE_CARD_CSTOR(CDiregrafRebirthCard);

protected:
	CSpell* AddReturnSpell(LPCTSTR strCost);
};

//____________________________________________________________________________
//
class CDireStrainRampageCard : public CCard
{
	DECLARE_CARD_CSTOR(CDireStrainRampageCard);

protected:
	CSpell* AddRampageSpell(LPCTSTR strCost);
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDryadsRevivalCard : public CCard
{
	DECLARE_CARD_CSTOR(CDryadsRevivalCard);

protected:
	CSpell* AddReturnSpell(LPCTSTR strCost);
};

//____________________________________________________________________________
//
class CEatenAliveCard : public CCard
{
	DECLARE_CARD_CSTOR(CEatenAliveCard);
};

//____________________________________________________________________________
//
class CFoulPlayCard : public CCard
{
	DECLARE_CARD_CSTOR(CFoulPlayCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGhoulcallersHarvestCard : public CCard
{
	DECLARE_CARD_CSTOR(CGhoulcallersHarvestCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHallowedRespiteCard : public CCard
{
	DECLARE_CARD_CSTOR(CHallowedRespiteCard);

protected:
	CSpell* AddRespiteSpell(LPCTSTR strCost);
	bool BeforeFlicker(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHomesteadCourageCard : public CCard
{
	DECLARE_CARD_CSTOR(CHomesteadCourageCard);

protected:
	CSpell* AddCourageSpell(LPCTSTR strCost);
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHungryforMoreCard : public CCard
{
	DECLARE_CARD_CSTOR(CHungryforMoreCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJointheDanceCard : public CCard
{
	DECLARE_CARD_CSTOR(CJointheDanceCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLightUptheNightCard : public CCard
{
	DECLARE_CARD_CSTOR(CLightUptheNightCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNoWayOutCard : public CCard
{
	DECLARE_CARD_CSTOR(CNoWayOutCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPacksBetrayalCard : public CCard
{
	DECLARE_CARD_CSTOR(CPacksBetrayalCard);

protected:
	bool BeforeControl(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPathtotheFestivalCard : public CCard
{
	DECLARE_CARD_CSTOR(CPathtotheFestivalCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRiseoftheAntsCard : public CCard
{
	DECLARE_CARD_CSTOR(CRiseoftheAntsCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRiteofOblivionCard : public CCard
{
	DECLARE_CARD_CSTOR(CRiteofOblivionCard);

protected:
	CCardFilter m_NonlandFilter;
};

//____________________________________________________________________________
//
class CSeizetheStormCard : public CCard
{
	DECLARE_CARD_CSTOR(CSeizetheStormCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShadowbeastSightingCard : public CCard
{
	DECLARE_CARD_CSTOR(CShadowbeastSightingCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStormtheFestivalCard : public CCard
{
	DECLARE_CARD_CSTOR(CStormtheFestivalCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_PermanentFilter;
};

//____________________________________________________________________________
//
class CSunsetRevelryCard : public CCard
{
	DECLARE_CARD_CSTOR(CSunsetRevelryCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTappingattheWindowCard : public CCard
{
	DECLARE_CARD_CSTOR(CTappingattheWindowCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnnaturalMoonriseCard : public CCard
{
	DECLARE_CARD_CSTOR(CUnnaturalMoonriseCard);

protected:
	bool BeforeNight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVanquishtheHordeCard : public CCard
{
	DECLARE_CARD_CSTOR(CVanquishtheHordeCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CVivisectionCard : public CCard
{
	DECLARE_CARD_CSTOR(CVivisectionCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWaketoSlaughterCard : public CCard
{
	DECLARE_CARD_CSTOR(CWaketoSlaughterCard);

protected:
	CSpell* AddWakeSpell(LPCTSTR strCost);
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CCountedCardContainer m_Chosen;		// the target creature cards (while the opponent chooses)
};

//____________________________________________________________________________
//
class CWinterthornBlessingCard : public CCard
{
	DECLARE_CARD_CSTOR(CWinterthornBlessingCard);

protected:
	CSpell* AddBlessingSpell(LPCTSTR strCost);
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// A Spirit, a creature with disturb or an enchantment (Thraben Exorcism)
struct SpiritDisturbEnchantmentComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		if (pCard->GetCardType().IsEnchantment())
			return true;
		if (!pCard->GetCardType().IsCreature())
			return false;
		return CreatureTypeComparer(CREATURE_TYPE(Spirit), false)(pCard) || CDisturbSupport::Find(pCard) != NULL;
	}

	virtual SpiritDisturbEnchantmentComparer* Clone() const
	{
		return new SpiritDisturbEnchantmentComparer;
	}
};

//____________________________________________________________________________
//
class CArcaneInfusionCard : public CCard
{
	DECLARE_CARD_CSTOR(CArcaneInfusionCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBlessedDefianceCard : public CCard
{
	DECLARE_CARD_CSTOR(CBlessedDefianceCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeToken(CAbilityAction* pAction);

	CCard* m_pCreature;		// the creature of the delayed trigger ("when that creature dies this turn")
	int m_nTurn;
};

//____________________________________________________________________________
//
class CBloodlineCullingCard : public CCard
{
	DECLARE_CARD_CSTOR(CBloodlineCullingCard);

protected:
	bool BeforeShrinkTokens(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBloodPactCard : public CCard
{
	DECLARE_CARD_CSTOR(CBloodPactCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBurntheAccursedCard : public CCard
{
	DECLARE_CARD_CSTOR(CBurntheAccursedCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCatharticPyreCard : public CCard
{
	DECLARE_CARD_CSTOR(CCatharticPyreCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeRummage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CConsiderCard : public CCard
{
	DECLARE_CARD_CSTOR(CConsiderCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCorpseCobbleCard : public CCard
{
	DECLARE_CARD_CSTOR(CCorpseCobbleCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDefendtheCelestusCard : public CCard
{
	DECLARE_CARD_CSTOR(CDefendtheCelestusCard);

protected:
	bool BeforeThree(CAbilityAction* pAction);
	bool BeforeEach(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDefenestrateCard : public CCard
{
	DECLARE_CARD_CSTOR(CDefenestrateCard);
};

//____________________________________________________________________________
//
class CDuelforDominanceCard : public CCard
{
	DECLARE_CARD_CSTOR(CDuelforDominanceCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CElectricRevelationCard : public CCard
{
	DECLARE_CARD_CSTOR(CElectricRevelationCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFadingHopeCard : public CCard
{
	DECLARE_CARD_CSTOR(CFadingHopeCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFaithfulMendingCard : public CCard
{
	DECLARE_CARD_CSTOR(CFaithfulMendingCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFatefulAbsenceCard : public CCard
{
	DECLARE_CARD_CSTOR(CFatefulAbsenceCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFlareofFaithCard : public CCard
{
	DECLARE_CARD_CSTOR(CFlareofFaithCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFliptheSwitchCard : public CCard
{
	DECLARE_CARD_CSTOR(CFliptheSwitchCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGeistwaveCard : public CCard
{
	DECLARE_CARD_CSTOR(CGeistwaveCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInfernalGraspCard : public CCard
{
	DECLARE_CARD_CSTOR(CInfernalGraspCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLunarFrenzyCard : public CCard
{
	DECLARE_CARD_CSTOR(CLunarFrenzyCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMemoryDelugeCard : public CCard
{
	DECLARE_CARD_CSTOR(CMemoryDelugeCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	bool BeforeLookFlashback(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMightoftheOldWaysCard : public CCard
{
	DECLARE_CARD_CSTOR(CMightoftheOldWaysCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMoonragersSlashCard : public CCard
{
	DECLARE_CARD_CSTOR(CMoonragersSlashCard);

protected:
	BOOL CanCastAtDay(BOOL bIncludeTricks);
	BOOL CanCastAtNight(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CNeonatesRushCard : public CCard
{
	DECLARE_CARD_CSTOR(CNeonatesRushCard);

protected:
	BOOL WithoutVampire(BOOL bIncludeTricks);
	BOOL WithVampire(BOOL bIncludeTricks);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COliviasMidnightAmbushCard : public CCard
{
	DECLARE_CARD_CSTOR(COliviasMidnightAmbushCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COtherworldlyGazeCard : public CCard
{
	DECLARE_CARD_CSTOR(COtherworldlyGazeCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPlaywithFireCard : public CCard
{
	DECLARE_CARD_CSTOR(CPlaywithFireCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRazetheEffigyCard : public CCard
{
	DECLARE_CARD_CSTOR(CRazetheEffigyCard);
};

//____________________________________________________________________________
//
class CRevengeoftheDrownedCard : public CCard
{
	DECLARE_CARD_CSTOR(CRevengeoftheDrownedCard);

protected:
	bool BeforeTuck(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CRiteofHarmonyCard : public CCard
{
	DECLARE_CARD_CSTOR(CRiteofHarmonyCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	int m_nTurn;	// the turn of the delayed triggered ability
};

//____________________________________________________________________________
//
class CRitualofHopeCard : public CCard
{
	DECLARE_CARD_CSTOR(CRitualofHopeCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRottenReunionCard : public CCard
{
	DECLARE_CARD_CSTOR(CRottenReunionCard);

protected:
	CSpell* AddReunionSpell(LPCTSTR strCost);
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSacredFireCard : public CCard
{
	DECLARE_CARD_CSTOR(CSacredFireCard);

protected:
	CSpell* AddFireSpell(LPCTSTR strCost);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSecretsoftheKeyCard : public CCard
{
	DECLARE_CARD_CSTOR(CSecretsoftheKeyCard);

protected:
	bool BeforeInvestigate(CAbilityAction* pAction);
	bool BeforeInvestigateTwice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStartleCard : public CCard
{
	DECLARE_CARD_CSTOR(CStartleCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStolenVitalityCard : public CCard
{
	DECLARE_CARD_CSTOR(CStolenVitalityCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSungoldBarrageCard : public CCard
{
	DECLARE_CARD_CSTOR(CSungoldBarrageCard);
};

//____________________________________________________________________________
//
class CThrabenExorcismCard : public CCard
{
	DECLARE_CARD_CSTOR(CThrabenExorcismCard);
};

//____________________________________________________________________________
//
class CTurntheEarthCard : public CCard
{
	DECLARE_CARD_CSTOR(CTurntheEarthCard);

protected:
	CSpell* AddTurnSpell(LPCTSTR strCost);
	bool BeforeShuffle(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// The source card has at least N valor counters (Intrepid Adversary)
struct ValorCountersComparer : public CardComparer
{
	ValorCountersComparer(const CCard* pSource, int nCount) : m_pSource(pSource), m_nCount(nCount) {}

	virtual bool operator()(const CCard* pCard) const
	{
		CCard* pSource = const_cast<CCard*>(m_pSource);
		return pSource->GetCounterContainer()->GetCounter(_T("valor counter"))->GetCount() >= m_nCount;
	}

	virtual ValorCountersComparer* Clone() const
	{
		return new ValorCountersComparer(m_pSource, m_nCount);
	}

	const CCard* m_pSource;
	int m_nCount;
};

//____________________________________________________________________________
//
class CAdelineResplendentCatharCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAdelineResplendentCatharCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeTokens(CAbilityAction* pAction);

	mutable int m_nLastTurn;	// "whenever you attack": once each combat
};

//____________________________________________________________________________
//
class CAmbitiousFarmhandCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CAmbitiousFarmhandCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSearch(CAbilityAction* pAction);
	BOOL CanTransform(BOOL bIncludeTricks);
	bool BeforeTransform(CAbilityAction* pAction);

	CCardFilter m_PlainsFilter;
};

//____________________________________________________________________________
//
class CSeasonedCatharCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CSeasonedCatharCard);
};

//____________________________________________________________________________
//
class CBelovedBeggarCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBelovedBeggarCard);

protected:
	CDisturbSupport m_Disturb;
};

//____________________________________________________________________________
//
class CGenerousSoulCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CGenerousSoulCard);
};

//____________________________________________________________________________
//
class CBereavedSurvivorCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBereavedSurvivorCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeTransform(CAbilityAction* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDauntlessAvengerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CDauntlessAvengerCard);
};

//____________________________________________________________________________
//
class CBrutalCatharCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBrutalCatharCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetTransformContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const;
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CMoonrageBruteCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CMoonrageBruteCard);
};

//____________________________________________________________________________
//
class CCandlegroveWitchCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCandlegroveWitchCard);

protected:
	bool SetCovenContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeFlying(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCatharCommandoCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCatharCommandoCard);
};

//____________________________________________________________________________
//
class CCelestusSanctifierCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCelestusSanctifierCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CChaplainofAlmsCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CChaplainofAlmsCard);

protected:
	CWardSupport m_Ward;
	CDisturbSupport m_Disturb;
};

//____________________________________________________________________________
//
class CChapelShieldgeistCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CChapelShieldgeistCard);
};

//____________________________________________________________________________
//
class CClarionCatharsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CClarionCatharsCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDuelcraftTrainerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDuelcraftTrainerCard);

protected:
	bool SetCovenContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDoubleStrike(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGavonyDawnguardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGavonyDawnguardCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CWardSupport m_Ward;
	CDayNightSupport m_DayNight;
	CCardFilter m_CreatureFilter;
};

//____________________________________________________________________________
//
class CGavonySilversmithCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGavonySilversmithCard);
};

//____________________________________________________________________________
//
class CGavonyTrapperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGavonyTrapperCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIntrepidAdversaryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIntrepidAdversaryCard);

protected:
	bool BeforeValor(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLoyalGryffCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CLoyalGryffCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CLunarchVeteranCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CLunarchVeteranCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeGainLife(CAbilityAction* pAction);

	CDisturbSupport m_Disturb;
};

//____________________________________________________________________________
//
class CLuminousPhantomCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CLuminousPhantomCard);
};

//____________________________________________________________________________
//
class CMourningPatrolCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CMourningPatrolCard);

protected:
	CDisturbSupport m_Disturb;
};

//____________________________________________________________________________
//
class CMorningApparitionCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CMorningApparitionCard);
};

//____________________________________________________________________________
//
class COdricsOutriderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COdricsOutriderCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRitualGuardianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRitualGuardianCard);

protected:
	bool SetCovenContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeLifelink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSearchPartyCaptainCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSearchPartyCaptainCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CSigardianSaviorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSigardianSaviorCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_ReturnFilter;
};

//____________________________________________________________________________
//
class CSoulGuideGryffCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSoulGuideGryffCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSungoldSentinelCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSungoldSentinelCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnrulyMobCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnrulyMobCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CBirdAdmirerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBirdAdmirerCard);

protected:
	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CWingShredderCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CWingShredderCard);
};

//____________________________________________________________________________
//
class CBoundingWolfCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBoundingWolfCard);
};

//____________________________________________________________________________
//
class CBriarbridgeTrackerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBriarbridgeTrackerCard);

protected:
	bool BeforeInvestigate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBroodWeaverCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBroodWeaverCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBurlyBreakerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBurlyBreakerCard);

protected:
	void AddWardCost(CCost& cost, CCard* pWardCard, CPlayer* pPayer);

	CDayNightSupport m_DayNight;
	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CDireStrainDemolisherCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CDireStrainDemolisherCard);
};

//____________________________________________________________________________
//
class CCandlelitCavalryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCandlelitCavalryCard);

protected:
	bool SetCovenContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeTrample(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CContortionistTroupeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CContortionistTroupeCard);

protected:
	BOOL Never(BOOL bIncludeTricks) { return FALSE; }
	bool BeforeResolution(CAbilityAction* pAction);
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetCovenContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
	int m_nX;
};

//____________________________________________________________________________
//
class CDawnhartMentorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDawnhartMentorCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
	BOOL CanCoven(BOOL bIncludeTricks);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDawnhartRejuvenatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDawnhartRejuvenatorCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDeathbonnetSproutCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CDeathbonnetSproutCard);

protected:
	bool SetFrontUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeMill(CAbilityAction* pAction);
	bool SetBackUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CDeathbonnetHulkCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CDeathbonnetHulkCard);
};

//____________________________________________________________________________
//
class CEccentricFarmerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEccentricFarmerCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHarvesttideSentryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHarvesttideSentryCard);

protected:
	bool SetCovenContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeEvasion(CAbilityAction* pAction);

	CCardFilter m_CanBlockFilter;
};

//____________________________________________________________________________
//
class CHoundTamerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CHoundTamerCard);

protected:
	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CUntamedPupCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CUntamedPupCard);
};

//____________________________________________________________________________
//
class COutlandLiberatorCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(COutlandLiberatorCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeDestroy(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CFrenziedTrapbreakerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CFrenziedTrapbreakerCard);
};

//____________________________________________________________________________
//
class CPestilentWolfCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPestilentWolfCard);

protected:
	bool BeforeDeathtouch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPrimalAdversaryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPrimalAdversaryCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSaryththeVipersFangCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSaryththeVipersFangCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSnarlingWolfCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSnarlingWolfCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTimberlandGuideCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTimberlandGuideCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTirelessHaulerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CTirelessHaulerCard);

protected:
	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CDireStrainBrawlerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CDireStrainBrawlerCard);
};

//____________________________________________________________________________
//
class CTovolarsHuntmasterCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CTovolarsHuntmasterCard);

protected:
	bool BeforeWolves(CAbilityAction* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeFight(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CTovolarsPackleaderCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CTovolarsPackleaderCard);
};

//____________________________________________________________________________
//
class CWillowGeistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWillowGeistCard);

protected:
	bool SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeGainLife(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nStackSize;
	mutable int m_nTopActionID;
	mutable int m_nNode;
	mutable int m_nLastPower;	// the power of this creature when it died
};

//____________________________________________________________________________
//
class CArdentElementalistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArdentElementalistCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBloodthirstyAdversaryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodthirstyAdversaryCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBrimstoneVandalCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBrimstoneVandalCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CFalkenrathPerforatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFalkenrathPerforatorCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFalkenrathPitFighterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFalkenrathPitFighterCard);

protected:
	BOOL CanDraw(BOOL bIncludeTricks);
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_VampireFilter;
};

//____________________________________________________________________________
//
class CFamishedForagersCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFamishedForagersCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeMana(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFangbladeBrigandCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CFangbladeBrigandCard);

protected:
	bool BeforeFirstStrike(CAbilityAction* pAction);
	bool BeforePumpAll(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CFangbladeEvisceratorCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CFangbladeEvisceratorCard);
};

//____________________________________________________________________________
//
class CFestivalCrasherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFestivalCrasherCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFlameChannelerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CFlameChannelerCard);

protected:
	bool SetPlayerDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool SetCreatureDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const;
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEmbodimentofFlameCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CEmbodimentofFlameCard);
};

//____________________________________________________________________________
//
class CHarvesttideInfiltratorCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CHarvesttideInfiltratorCard);

protected:
	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CHarvesttideAssailantCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CHarvesttideAssailantCard);
};

//____________________________________________________________________________
//
class CLambholtHarrierCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLambholtHarrierCard);
};

//____________________________________________________________________________
//
class CMoonveilRegentCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMoonveilRegentCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDiscard(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMountedDreadknightCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMountedDreadknightCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CObsessiveAstronomerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CObsessiveAstronomerCard);

protected:
	bool BeforeRummage(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CPurifyingDragonCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CPurifyingDragonCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRecklessStormseekerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CRecklessStormseekerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CStormChargedSlasherCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CStormChargedSlasherCard);
};

//____________________________________________________________________________
//
class CSmolderingEggCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CSmolderingEggCard);

protected:
	bool SetFrontCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeEmber(CAbilityAction* pAction);
	bool SetBackCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAshmouthDragonCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CAshmouthDragonCard);
};

//____________________________________________________________________________
//
class CSpellrunePainterCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CSpellrunePainterCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CSpellruneHowlerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CSpellruneHowlerCard);
};

//____________________________________________________________________________
//
class CSunstreakPhoenixCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSunstreakPhoenixCard);

protected:
	bool SetGraveyardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CTavernRuffianCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CTavernRuffianCard);

protected:
	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CTavernSmasherCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CTavernSmasherCard);
};

//____________________________________________________________________________
//
class CVillageWatchCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CVillageWatchCard);

protected:
	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CVillageReaversCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CVillageReaversCard);
};

//____________________________________________________________________________
//
class CVoldarenAmbusherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVoldarenAmbusherCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVoldarenStingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVoldarenStingerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CArrogantOutlawCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArrogantOutlawCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBanebladeScoundrelCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBanebladeScoundrelCard);

protected:
	bool SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCreatureCard* pCreature, CCreatureCard* pBlocker, int nCount, int nIndex) const;
	bool BeforeShrink(CAbilityAction* pAction);
	bool SetBlockerDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeLoseLife(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
	mutable std::vector<const CCard*> m_Blockers;	// the creatures that blocked it this turn
	mutable int m_nBlockTurn;
};

//____________________________________________________________________________
//
class CBaneclawMarauderCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBaneclawMarauderCard);
};

//____________________________________________________________________________
//
class CBatWhispererCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBatWhispererCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBloodtitheCollectorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodtitheCollectorCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChampionofthePerishedCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChampionofthePerishedCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCovertCutpurseCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CCovertCutpurseCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDestroy(CAbilityAction* pAction);

	CDisturbSupport m_Disturb;
};

//____________________________________________________________________________
//
class CCovetousGeistCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CCovetousGeistCard);
};

//____________________________________________________________________________
//
class CDiregrafHordeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDiregrafHordeCard);

protected:
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > EnterAbility;

	bool BeforeTokens(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDreadhoundCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDreadhoundCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	bool SetCreatureContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeLoseLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEcstaticAwakenerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CEcstaticAwakenerCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CAwokenDemonCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CAwokenDemonCard);
};

//____________________________________________________________________________
//
class CGraveyardTrespasserCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CGraveyardTrespasserCard);

protected:
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > EnterAbility;
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
								 CWhenSelfAttackedBlocked::AttackEventCallback,
								 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > AttackAbility;

	void AddExileTriggers(BOOL bBackFace);
	bool SetFrontEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetBackEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetFrontAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool SetBackAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeExile(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CGraveyardGluttonCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CGraveyardGluttonCard);
};

//____________________________________________________________________________
//
class CHobblingZombieCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHobblingZombieCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJadarGhoulcallerofNephaliaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJadarGhoulcallerofNephaliaCard);

protected:
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJerrenCorruptedBishopCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CJerrenCorruptedBishopCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetHumanDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeHuman(CAbilityAction* pAction);
	bool BeforeLifelink(CAbilityAction* pAction);
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeTransform(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class COrmendahltheCorrupterCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(COrmendahltheCorrupterCard);
};

//____________________________________________________________________________
//
class CLordoftheForsakenCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CLordoftheForsakenCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CMorbidOpportunistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMorbidOpportunistCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nLastTurn;	// "This ability triggers only once each turn"
};

//____________________________________________________________________________
//
class CMorkrutBehemothCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMorkrutBehemothCard);
};

//____________________________________________________________________________
//
class CNoviceOccultistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNoviceOccultistCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShadyTravelerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CShadyTravelerCard);

protected:
	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CStalkingPredatorCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CStalkingPredatorCard);
};

//____________________________________________________________________________
//
class CSiegeZombieCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSiegeZombieCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);

	CCardFilter m_UntappedCreatureFilter;
};

//____________________________________________________________________________
//
class CSlaughterSpecialistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSlaughterSpecialistCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStromkirkBloodthiefCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStromkirkBloodthiefCard);

protected:
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTaintedAdversaryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTaintedAdversaryCard);

protected:
	bool BeforeZombies(CAbilityAction* pAction);
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CBaithookAnglerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBaithookAnglerCard);

protected:
	CDisturbSupport m_Disturb;
};

//____________________________________________________________________________
//
class CHookHauntDrifterCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CHookHauntDrifterCard);
};

//____________________________________________________________________________
//
class CComponentCollectorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CComponentCollectorCard);

protected:
	bool BeforeTapUntap(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CCovetousCastawayCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CCovetousCastawayCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeShuffle(CAbilityAction* pAction);

	CDisturbSupport m_Disturb;
};

//____________________________________________________________________________
//
class CGhostlyCastigatorCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CGhostlyCastigatorCard);
};

//____________________________________________________________________________
//
class CDrownyardAmalgamCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDrownyardAmalgamCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	bool BeforeUnblockable(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFalconAbominationCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CFalconAbominationCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFirmamentSageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFirmamentSageCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CGaledrifterCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CGaledrifterCard);

protected:
	CDisturbSupport m_Disturb;
};

//____________________________________________________________________________
//
class CWaildrifterCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CWaildrifterCard);
};

//____________________________________________________________________________
//
class CLarderZombieCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLarderZombieCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);

	CCardFilter m_UntappedCreatureFilter;
};

//____________________________________________________________________________
//
class CMalevolentHermitCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CMalevolentHermitCard);

protected:
	CDisturbSupport m_Disturb;
};

//____________________________________________________________________________
//
class CBenevolentGeistCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBenevolentGeistCard);
};

//____________________________________________________________________________
//
class CNebelgastIntruderCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CNebelgastIntruderCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COrganHoarderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COrganHoarderCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COverwhelmedArchivistCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(COverwhelmedArchivistCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeLoot(CAbilityAction* pAction);

	CDisturbSupport m_Disturb;
};

//____________________________________________________________________________
//
class CArchiveHauntCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CArchiveHauntCard);
};

//____________________________________________________________________________
//
class CPatricianGeistCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CPatricianGeistCard);
};

//____________________________________________________________________________
//
class CPhantomCarriageCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CPhantomCarriageCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_SearchFilter;
};

//____________________________________________________________________________
//
class CShipwreckSiftersCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShipwreckSiftersCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
	bool SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSkaabWranglerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkaabWranglerCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);

	CCardFilter m_UntappedCreatureFilter;
};

//____________________________________________________________________________
//
class CSpectralAdversaryCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSpectralAdversaryCard);

protected:
	bool BeforePhase(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSuspiciousStowawayCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CSuspiciousStowawayCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CSeafaringWerewolfCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CSeafaringWerewolfCard);
};

//____________________________________________________________________________
//
class CTriskaidekaphileCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTriskaidekaphileCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredLoseGameAbility, CWhenNodeChanged > WinAbility;

	bool SetWinContext(CTriggeredLoseGameAbility::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeWin(WinAbility::TriggeredActionType* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnblinkingObserverCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnblinkingObserverCard);
};

//____________________________________________________________________________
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
class CBladestitchedSkaabCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBladestitchedSkaabCard);
};

//____________________________________________________________________________
//
class CCrossroadsCandleguideCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCrossroadsCandleguideCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDawnhartWardensCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDawnhartWardensCard);

protected:
	bool SetCovenContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDennickPiousApprenticeCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CDennickPiousApprenticeCard);

protected:
	bool SetCreatureCardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeInvestigate(CAbilityAction* pAction);

	CDisturbSupport m_Disturb;
	mutable int m_nLastTurn;	// "This ability triggers only once each turn"
};

//____________________________________________________________________________
//
class CDennickPiousApparitionCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CDennickPiousApparitionCard);
};

//____________________________________________________________________________
//
class CDevotedGrafkeeperCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CDevotedGrafkeeperCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeMill(CAbilityAction* pAction);
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeTap(CAbilityAction* pAction);

	CDisturbSupport m_Disturb;
};

//____________________________________________________________________________
//
class CDepartedSoulkeeperCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CDepartedSoulkeeperCard);
};

//____________________________________________________________________________
//
class CFleshtakerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFleshtakerCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeGainLife(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CGrizzlyGhoulCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGrizzlyGhoulCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
	mutable int m_nTurn;	// the creatures that died this turn
	mutable int m_nDied;
};

//____________________________________________________________________________
//
class CKatildaDawnhartPrimeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKatildaDawnhartPrimeCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKessigNaturalistCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CKessigNaturalistCard);

protected:
	bool BeforeMana(CAbilityAction* pAction);
	void OnManaSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CDayNightSupport m_DayNight;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CLordoftheUlvenwaldCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CLordoftheUlvenwaldCard);
};

//____________________________________________________________________________
//
class CLiesaForgottenArchangelCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CLiesaForgottenArchangelCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COldStickfingersCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COldStickfingersCard);

protected:
	BOOL Never(BOOL bIncludeTricks) { return FALSE; }
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRootcoilCreeperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRootcoilCreeperCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSigardaChampionofLightCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSigardaChampionofLightCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_HumanFilter;
};

//____________________________________________________________________________
//
class CSlogurktheOverslimeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSlogurktheOverslimeCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeBounce(CAbilityAction* pAction);
	bool BeforeReturnLands(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStormSkreelixCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CStormSkreelixCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSunriseCavalierCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSunriseCavalierCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CTovolarDireOverlordCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CTovolarDireOverlordCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeDraw(CAbilityAction* pAction);
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeNight(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CTovolartheMidnightScourgeCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CTovolartheMidnightScourgeCard);
};

//____________________________________________________________________________
//
class CVadrikAstralArchmageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVadrikAstralArchmageCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	CDayNightSupport m_DayNight;
};

//____________________________________________________________________________
//
class CVampireSocialiteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVampireSocialiteCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounters(CAbilityAction* pAction);
	bool SetOtherEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

//____________________________________________________________________________
//
