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

class CSamuraiAloneSupport
{
public:
	CSamuraiAloneSupport(CCard* pCard) : m_pCard(pCard) {}

	void AddTrigger(CAbility::ResolutionStartedCallback callback, BOOL bOptional);
	bool SetAloneContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;

protected:
	CCard* m_pCard;
};

class CNeoAuraBase : public CEnchantCard
{
protected:
	CNeoAuraBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, int nPower, int nToughness,
		CreatureKeyword creatureKeyword, Characteristic characteristic);

	CPwrTghAttrEnchantment* m_pBonus;
};

class CNeoEmergenceBase : public CEnchantCard
{
protected:
	CNeoEmergenceBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, LPCTSTR strToken, UINT uTokenID);

	bool BeforeAnimate(CAbilityAction* pAction);
	bool BeforeRemove(CAbilityAction* pAction);

	CString m_strToken;
	UINT m_uTokenID;
	std::auto_ptr<CCardIsAlsoAModifier> m_apAnimate;
	CCard* m_pAnimated;
};

class CNeoSagaBase : public CInPlaySpellCard
{
protected:
	CNeoSagaBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, LPCTSTR strBackName);

	bool BeforeTransform(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	CString m_strBackName;
};

class CNeoMarchBase : public CCard
{
protected:
	CNeoMarchBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType color);

	void SetMarchSpell(CSpell* pSpell, int nExiled);
	int GetMarchX(CAbilityAction* pAction) const;

	CCardFilter m_ExileFilter;
	CSpell* m_pSpells[4];
};

// Comparers (from CardNeonDynasty.h and earlier modules)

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

// Comparers (from CardNeonDynasty.h)
//
// Modified (Kamigawa: Neon Dynasty, rule 700.9): a permanent with one or more counters, equipped or enchanted by an Aura its
// controller controls
struct ModifiedComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		CCard* pCard = const_cast<CCard*>(value);
		if (CardAnyCountersComparer()(pCard))
			return true;
		CPlayer* pController = pCard->GetController();
		CGame* pGame = pCard->GetGame();
		if (!pController || !pGame)
			return false;
		for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
		{
			CPlayer* pPlayer = pGame->GetPlayer(ip);
			CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
			for (int i = 0; i < pBattlefield->GetSize(); ++i)
			{
				CCard* pAttached = pBattlefield->GetAt(i);
				if (pAttached == pCard)
					continue;
				if (pAttached->GetEquippedOn() == pCard)
					return true;
				if (pPlayer == pController && (pAttached->GetCardType() & CardType::_Aura).Any() && pAttached->GetEnchantedOn() == pCard)
					return true;
			}
		}
		return false;
	}

	virtual ModifiedComparer* Clone() const
	{
		return new ModifiedComparer();
	}
};

// The creature enchanted by an Aura while a count of that Aura is at least N (Born to Drive: one +1/+1 bonus for each N, as
// Toxrill)
typedef int (*NeoAuraCountFunction)(const CCard* pAura);

struct NeoAuraCountComparer : public CardComparer
{
	NeoAuraCountComparer(CCard* pAura, int nCount, NeoAuraCountFunction pFunction)
		: m_pAura(pAura), m_nCount(nCount), m_pFunction(pFunction) {}

	virtual bool operator()(const CCard* value) const
	{
		CCard* pCard = const_cast<CCard*>(value);
		return pCard->GetCardType().IsCreature() && EnchantedByComparer(m_pAura)(pCard) && m_pFunction(m_pAura) >= m_nCount;
	}

	virtual NeoAuraCountComparer* Clone() const
	{
		return new NeoAuraCountComparer(m_pAura, m_nCount, m_pFunction);
	}

protected:
	CCard* m_pAura;
	int m_nCount;
	NeoAuraCountFunction m_pFunction;
};

// The card itself while its controller controls five or more modified creatures (Remnant of the Rising Star)
struct FiveModifiedCreaturesComparer : public CardComparer
{
	FiveModifiedCreaturesComparer(CCard* pCard) : m_pCard(pCard) {}

	virtual bool operator()(const CCard* value) const
	{
		if (value != m_pCard || !m_pCard->GetController())
			return false;
		int nCount = 0;
		CZone* pBattlefield = m_pCard->GetController()->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard->GetCardType().IsCreature() && ModifiedComparer()(pCard))
				++nCount;
		}
		return nCount >= 5;
	}

	virtual FiveModifiedCreaturesComparer* Clone() const
	{
		return new FiveModifiedCreaturesComparer(m_pCard);
	}

protected:
	CCard* m_pCard;
};

//
// The card itself while its controller controls at least N other modified creatures (Upriser Renegade)
struct OtherModifiedCountComparer : public CardComparer
{
	OtherModifiedCountComparer(CCard* pCard, int nCount) : m_pCard(pCard), m_nCount(nCount) {}

	virtual bool operator()(const CCard* value) const
	{
		if (value != m_pCard || !m_pCard->GetController())
			return false;
		int nCount = 0;
		CZone* pBattlefield = m_pCard->GetController()->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard != m_pCard && pCard->GetCardType().IsCreature() && ModifiedComparer()(pCard))
				++nCount;
		}
		return nCount >= m_nCount;
	}

	virtual OtherModifiedCountComparer* Clone() const
	{
		return new OtherModifiedCountComparer(m_pCard, m_nCount);
	}

protected:
	CCard* m_pCard;
	int m_nCount;
};

//____________________________________________________________________________
//
// SNC dual lands: "This land enters tapped. {T}: Add {C1} or {C2}. {2}{C1}{C2}, {T}, Sacrifice this land: Draw a card."
class CSncDualBase : public CNonbasicLandCard
{
protected:
	CSncDualBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2);
};

// SNC family lands: "When this land enters, sacrifice it. When you do, search your library for a basic <type 1>, <type 2>, or
// <type 3> card, put it onto the battlefield tapped, then shuffle and you gain 1 life."
class CSncFamilyLandBase : public CNonbasicLandCard
{
protected:
	CSncFamilyLandBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landTypes);

	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_BasicFilter;
};

//____________________________________________________________________________
//
class CBotanicalPlazaCard : public CSncDualBase
{
	DECLARE_CARD_CSTOR(CBotanicalPlazaCard);
};

class CRacersRingCard : public CSncDualBase
{
	DECLARE_CARD_CSTOR(CRacersRingCard);
};

class CSkybridgeTowersCard : public CSncDualBase
{
	DECLARE_CARD_CSTOR(CSkybridgeTowersCard);
};

class CTramwayStationCard : public CSncDualBase
{
	DECLARE_CARD_CSTOR(CTramwayStationCard);
};

class CWaterfrontDistrictCard : public CSncDualBase
{
	DECLARE_CARD_CSTOR(CWaterfrontDistrictCard);
};

//____________________________________________________________________________
//
class CBrokersHideoutCard : public CSncFamilyLandBase
{
	DECLARE_CARD_CSTOR(CBrokersHideoutCard);
};

class CCabarettiCourtyardCard : public CSncFamilyLandBase
{
	DECLARE_CARD_CSTOR(CCabarettiCourtyardCard);
};

class CMaestrosTheaterCard : public CSncFamilyLandBase
{
	DECLARE_CARD_CSTOR(CMaestrosTheaterCard);
};

class CObscuraStorefrontCard : public CSncFamilyLandBase
{
	DECLARE_CARD_CSTOR(CObscuraStorefrontCard);
};

class CRiveteersOverlookCard : public CSncFamilyLandBase
{
	DECLARE_CARD_CSTOR(CRiveteersOverlookCard);
};

//____________________________________________________________________________
//
class CJetmirsGardenCard : public CTriomeBase
{
	DECLARE_CARD_CSTOR(CJetmirsGardenCard);
};

class CRaffinesTowerCard : public CTriomeBase
{
	DECLARE_CARD_CSTOR(CRaffinesTowerCard);
};

class CSparasHeadquartersCard : public CTriomeBase
{
	DECLARE_CARD_CSTOR(CSparasHeadquartersCard);
};

class CXandersLoungeCard : public CTriomeBase
{
	DECLARE_CARD_CSTOR(CXandersLoungeCard);
};

class CZiatorasProvingGroundCard : public CTriomeBase
{
	DECLARE_CARD_CSTOR(CZiatorasProvingGroundCard);
};

//____________________________________________________________________________
//
class CElspethResplendentCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CElspethResplendentCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeLook(CAbilityAction* pAction);
	bool BeforeAngels(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
	CCardFilter m_PermanentFilter;
};

//____________________________________________________________________________
//
class CObNixilistheAdversaryCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CObNixilistheAdversaryCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeDevil(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CVivienontheHuntCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CVivienontheHuntCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
	bool BeforeMill(CAbilityAction* pAction);
	bool BeforeRhino(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// The source card has at least N counters of a kind (Obscura Ascendancy: "as long as there are five or more soul counters")
struct SourceCounterAtLeastComparer : public CardComparer
{
	SourceCounterAtLeastComparer(CCard* pSource, LPCTSTR strCounter, int nCount)
		: m_pSource(pSource), m_strCounter(strCounter), m_nCount(nCount) {}

	virtual bool operator()(const CCard* value) const
	{
		const Counter* pCounter = m_pSource->GetCounterContainer()->GetCounter(m_strCounter);
		return pCounter && pCounter->GetCount() >= m_nCount;
	}

	virtual SourceCounterAtLeastComparer* Clone() const
	{
		return new SourceCounterAtLeastComparer(m_pSource, m_strCounter, m_nCount);
	}

protected:
	CCard* m_pSource;
	CString m_strCounter;
	int m_nCount;
};

// A creature whose controller isn't the controller of the creature enchanted by the Aura (Public Enemy)
struct NotEnchantedControllerComparer : public CardComparer
{
	NotEnchantedControllerComparer(CCard* pAura) : m_pAura(pAura) {}

	virtual bool operator()(const CCard* value) const
	{
		CCard* pEnchanted = m_pAura->GetEnchantedOn();
		return pEnchanted && value->GetCardType().IsCreature() && value->GetController() != pEnchanted->GetController();
	}

	virtual NotEnchantedControllerComparer* Clone() const
	{
		return new NotEnchantedControllerComparer(m_pAura);
	}

protected:
	CCard* m_pAura;
};

// A creature attacking alone (no other creature of its controller is attacking)
struct AttackingAloneComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(value);
		if (!pCreature || !pCreature->IsAttacking() || !value->GetController())
			return false;
		CZone* pBattlefield = value->GetController()->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCreatureCard* pOther = dynamic_cast<CCreatureCard*>(pBattlefield->GetAt(i));
			if (pOther && pOther != pCreature && pOther->IsAttacking())
				return false;
		}
		return true;
	}

	virtual AttackingAloneComparer* Clone() const
	{
		return new AttackingAloneComparer();
	}
};

//____________________________________________________________________________
//
// Hideaway N (as Lorwyn): the trigger that exiles a card face down, the cleanup when the permanent leaves the battlefield, and
// "you may play the exiled card without paying its mana cost" as an activated ability (the card adds the condition with
// AddPlayableIf).
class CSncHideawaySupport
{
public:
	CSncHideawaySupport(CCard* pCard);

	void AddHideaway(int nCount);
	CAbility* AddPlayAbility(LPCTSTR strCost);

protected:
	CCard* m_pCard;
	CCardFlagModifier m_CardFlagModifier1;
	CCardFlagModifier m_CardFlagModifier2;
	CCardFilter m_CardFilter;
};

// SNC Auras with "When enchanted creature dies" and "enchanted creature deals combat damage to a player" triggers
class CSncAuraBase : public CChgPwrTghAttrEnchantCard
{
protected:
	CSncAuraBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, int nPower, int nToughness, CreatureKeyword keyword);

	void AddEnchantedDiesTrigger(CAbility::ResolutionStartedCallback callback);
	void AddEnchantedDamageTrigger(CAbility::ResolutionStartedCallback callback);
	bool SetEnchantedDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

//____________________________________________________________________________
//
class CBrokersAscendancyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBrokersAscendancyCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCabarettiAscendancyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCabarettiAscendancyCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CCemeteryTamperingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCemeteryTamperingCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	BOOL CanPlay(BOOL bIncludeTricks);

	CSncHideawaySupport m_Hideaway;
};

//____________________________________________________________________________
//
class CFightRiggingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CFightRiggingCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	BOOL CanPlay(BOOL bIncludeTricks);

	CSncHideawaySupport m_Hideaway;
};

//____________________________________________________________________________
//
class CHoldforRansomCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CHoldforRansomCard);

protected:
	counted_ptr<CAbility> CreateRansomAbility(CCard* pCard);
	bool BeforeRansom(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMostWantedCard : public CSncAuraBase
{
	DECLARE_CARD_CSTOR(CMostWantedCard);

protected:
	bool BeforeTreasures(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CObscuraAscendancyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CObscuraAscendancyCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeSpirit(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPublicEnemyCard : public CSncAuraBase
{
	DECLARE_CARD_CSTOR(CPublicEnemyCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRabbleRousingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRabbleRousingCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeCitizens(CAbilityAction* pAction);
	BOOL CanPlay(BOOL bIncludeTricks);

	CSncHideawaySupport m_Hideaway;
	mutable int m_nTurn;
	mutable int m_nNode;
};

//____________________________________________________________________________
//
class CRaffinesGuidanceCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CRaffinesGuidanceCard);
};

//____________________________________________________________________________
//
class CRiveteersAscendancyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRiveteersAscendancyCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CSecurityBypassCard : public CSncAuraBase
{
	DECLARE_CARD_CSTOR(CSecurityBypassCard);

protected:
	bool BeforeConnive(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSleepwiththeFishesCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CSleepwiththeFishesCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStickyFingersCard : public CSncAuraBase
{
	DECLARE_CARD_CSTOR(CStickyFingersCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStimulusPackageCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CStimulusPackageCard);

protected:
	bool BeforeTreasures(CAbilityAction* pAction);
	bool BeforeCitizen(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWidespreadThievingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CWidespreadThievingCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);

	CSncHideawaySupport m_Hideaway;
};

//____________________________________________________________________________
//
class CWiretappingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CWiretappingCard);

protected:
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeDraw(CAbilityAction* pAction);
	BOOL CanPlay(BOOL bIncludeTricks);

	CSncHideawaySupport m_Hideaway;
	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CArcSpitterCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CArcSpitterCard);

protected:
	bool BeforeEquip(CAbilityAction* pAction);
	counted_ptr<CAbility> CreateSpitterAbility(CCard* pCard);
};

//____________________________________________________________________________
//
class CBootleggersStashCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBootleggersStashCard);

protected:
	counted_ptr<CAbility> CreateTreasureAbility(CCard* pCard);
};

//____________________________________________________________________________
//
class CBrassKnucklesCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBrassKnucklesCard);

protected:
	bool BeforeCopy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCementShoesCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCementShoesCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCeremonialGroundbreakerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCeremonialGroundbreakerCard);
};

//____________________________________________________________________________
//
class CCitizensCrowbarCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCitizensCrowbarCard);

protected:
	bool BeforeCitizen(CAbilityAction* pAction);
	bool BeforeEquip(CAbilityAction* pAction);
	counted_ptr<CAbility> CreateCrowbarAbility(CCard* pCard);

	CCardFilter m_SelfFilter;
};

//____________________________________________________________________________
//
class CCouriersBriefcaseCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCouriersBriefcaseCard);

protected:
	bool BeforeCitizen(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGildedPinionsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGildedPinionsCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGlitteringStockpileCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGlitteringStockpileCard);

protected:
	bool BeforeStash(CAbilityAction* pAction);
	bool BeforeWhite(CAbilityAction* pAction);
	bool BeforeBlue(CAbilityAction* pAction);
	bool BeforeBlack(CAbilityAction* pAction);
	bool BeforeRed(CAbilityAction* pAction);
	bool BeforeGreen(CAbilityAction* pAction);
	void AddStashMana(CPlayer* pPlayer, LPCTSTR strMana);
};

//____________________________________________________________________________
//
class CHaloFountainCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHaloFountainCard);

protected:
	bool BeforeWin(CAbilityAction* pAction);

	CCardFilter m_TappedCreatureFilter;
};

//____________________________________________________________________________
//
class CJackhammerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CJackhammerCard);
};

//____________________________________________________________________________
//
class COminousParcelCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(COminousParcelCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CQuickDrawDaggerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CQuickDrawDaggerCard);

protected:
	bool BeforeAttach(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// Casualty N: a second version of the spell with the additional cost "sacrifice a creature with power N or greater"; the card
// checks IsCasualty at resolution and applies the effect twice (the copy). Partial: the copy isn't a spell on the stack; for the
// spells with targets, the Casualty version can choose a second target for the copy.
class CSncCasualtySupport
{
public:
	CSncCasualtySupport(int nPower);

	void SetCasualtySpell(CSpell* pSpell);
	BOOL IsCasualty(CAbilityAction* pAction) const;

protected:
	int m_nPower;
	CSpell* m_pSpell;
	CCardFilter m_CreatureFilter;
};

//____________________________________________________________________________
//
class CBuyYourSilenceCard : public CCard
{
	DECLARE_CARD_CSTOR(CBuyYourSilenceCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCorpseExplosionCard : public CCard
{
	DECLARE_CARD_CSTOR(CCorpseExplosionCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CCardFilter m_CreatureCardFilter;
};

//____________________________________________________________________________
//
class CCutoftheProfitsCard : public CCard
{
	DECLARE_CARD_CSTOR(CCutoftheProfitsCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CSncCasualtySupport m_Casualty;
};

//____________________________________________________________________________
//
class CCutYourLossesCard : public CCard
{
	DECLARE_CARD_CSTOR(CCutYourLossesCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);

	CSncCasualtySupport m_Casualty;
};

//____________________________________________________________________________
//
class CDepopulateCard : public CCard
{
	DECLARE_CARD_CSTOR(CDepopulateCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExtracttheTruthCard : public CCard
{
	DECLARE_CARD_CSTOR(CExtracttheTruthCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_DiscardFilter;
	CCardFilter m_EnchantmentFilter;
};

//____________________________________________________________________________
//
class CFatalGrudgeCard : public CCard
{
	DECLARE_CARD_CSTOR(CFatalGrudgeCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_NonlandFilter;
	CCardFilter m_SharedTypeFilter;
};

//____________________________________________________________________________
//
class CGraveyardShiftCard : public CCard
{
	DECLARE_CARD_CSTOR(CGraveyardShiftCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	BOOL CanFlash(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CGrislySigilCard : public CCard
{
	DECLARE_CARD_CSTOR(CGrislySigilCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	void DamageAndGain(CCard* pTarget, CPlayer* pController);

	CSncCasualtySupport m_Casualty;
};

//____________________________________________________________________________
//
class CHostileTakeoverCard : public CCard
{
	DECLARE_CARD_CSTOR(CHostileTakeoverCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIllicitShipmentCard : public CCard
{
	DECLARE_CARD_CSTOR(CIllicitShipmentCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CSncCasualtySupport m_Casualty;
};

//____________________________________________________________________________
//
class CIncandescentAriaCard : public CCard
{
	DECLARE_CARD_CSTOR(CIncandescentAriaCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIncriminateCard : public CCard
{
	DECLARE_CARD_CSTOR(CIncriminateCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CInvoluntaryEmploymentCard : public CCard
{
	DECLARE_CARD_CSTOR(CInvoluntaryEmploymentCard);

protected:
	bool BeforeControl(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJointheMaestrosCard : public CCard
{
	DECLARE_CARD_CSTOR(CJointheMaestrosCard);

protected:
	bool BeforeOgre(CAbilityAction* pAction);

	CSncCasualtySupport m_Casualty;
};

//____________________________________________________________________________
//
class CLightEmUpCard : public CCard
{
	DECLARE_CARD_CSTOR(CLightEmUpCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CSncCasualtySupport m_Casualty;
};

//____________________________________________________________________________
//
class CPatchUpCard : public CCard
{
	DECLARE_CARD_CSTOR(CPatchUpCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CReadytoRumbleCard : public CCard
{
	DECLARE_CARD_CSTOR(CReadytoRumbleCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRoguesGalleryCard : public CCard
{
	DECLARE_CARD_CSTOR(CRoguesGalleryCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_WhiteFilter;
	CCardFilter m_BlueFilter;
	CCardFilter m_BlackFilter;
	CCardFilter m_RedFilter;
	CCardFilter m_GreenFilter;
};

//____________________________________________________________________________
//
class CRooftopNuisanceCard : public CCard
{
	DECLARE_CARD_CSTOR(CRooftopNuisanceCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);

	CSncCasualtySupport m_Casualty;
};

//____________________________________________________________________________
//
class CStrangleCard : public CCard
{
	DECLARE_CARD_CSTOR(CStrangleCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStructuralAssaultCard : public CCard
{
	DECLARE_CARD_CSTOR(CStructuralAssaultCard);

protected:
	bool SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDestroy(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nCount;
};

//____________________________________________________________________________
//
class CTaketotheStreetsCard : public CCard
{
	DECLARE_CARD_CSTOR(CTaketotheStreetsCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWhackCard : public CCard
{
	DECLARE_CARD_CSTOR(CWhackCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// "The owner puts it on their choice of the top or bottom of their library" (Run Out of Town, Endless Detour)
class CSncTopOrBottomSupport
{
public:
	CSncTopOrBottomSupport(CCard* pSource);

	void Request(CCard* pCard);

protected:
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CCard* m_pSource;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CALittleChatCard : public CCard
{
	DECLARE_CARD_CSTOR(CALittleChatCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CSncCasualtySupport m_Casualty;
};

//____________________________________________________________________________
//
class CAnOfferYouCantRefuseCard : public CCard
{
	DECLARE_CARD_CSTOR(CAnOfferYouCantRefuseCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAntagonizeCard : public CCard
{
	DECLARE_CARD_CSTOR(CAntagonizeCard);
};

//____________________________________________________________________________
//
class CBigScoreCard : public CCard
{
	DECLARE_CARD_CSTOR(CBigScoreCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBoonofSafetyCard : public CCard
{
	DECLARE_CARD_CSTOR(CBoonofSafetyCard);

protected:
	bool BeforeShield(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBouncersBeatdownCard : public CCard
{
	DECLARE_CARD_CSTOR(CBouncersBeatdownCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBrokersCharmCard : public CCard
{
	DECLARE_CARD_CSTOR(CBrokersCharmCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCabarettiCharmCard : public CCard
{
	DECLARE_CARD_CSTOR(CCabarettiCharmCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeCitizens(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCallInaProfessionalCard : public CCard
{
	DECLARE_CARD_CSTOR(CCallInaProfessionalCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCasetheJointCard : public CCard
{
	DECLARE_CARD_CSTOR(CCasetheJointCard);
};

//____________________________________________________________________________
//
class CDaringEscapeCard : public CCard
{
	DECLARE_CARD_CSTOR(CDaringEscapeCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDealGoneBadCard : public CCard
{
	DECLARE_CARD_CSTOR(CDealGoneBadCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDemonsDueCard : public CCard
{
	DECLARE_CARD_CSTOR(CDemonsDueCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDigUptheBodyCard : public CCard
{
	DECLARE_CARD_CSTOR(CDigUptheBodyCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);

	CSncCasualtySupport m_Casualty;
	CCardFilter m_CreatureCardFilter;
};

//____________________________________________________________________________
//
class CEndlessDetourCard : public CCard
{
	DECLARE_CARD_CSTOR(CEndlessDetourCard);

protected:
	bool BeforeMove(CAbilityAction* pAction);

	CSncTopOrBottomSupport m_TopOrBottom;
};

//____________________________________________________________________________
//
class CEventheScoreCard : public CCard
{
	DECLARE_CARD_CSTOR(CEventheScoreCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	BOOL CanReduce(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CExoticPetsCard : public CCard
{
	DECLARE_CARD_CSTOR(CExoticPetsCard);

protected:
	bool BeforeFish(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFakeYourOwnDeathCard : public CCard
{
	DECLARE_CARD_CSTOR(CFakeYourOwnDeathCard);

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
class CFortheFamilyCard : public CCard
{
	DECLARE_CARD_CSTOR(CFortheFamilyCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKnockoutBlowCard : public CCard
{
	DECLARE_CARD_CSTOR(CKnockoutBlowCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLuxuriousLibationCard : public CCard
{
	DECLARE_CARD_CSTOR(CLuxuriousLibationCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMaestrosCharmCard : public CCard
{
	DECLARE_CARD_CSTOR(CMaestrosCharmCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	bool BeforeDrain(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMakeDisappearCard : public CCard
{
	DECLARE_CARD_CSTOR(CMakeDisappearCard);
};

//____________________________________________________________________________
//
class CObscuraCharmCard : public CCard
{
	DECLARE_CARD_CSTOR(CObscuraCharmCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COutoftheWayCard : public CCard
{
	DECLARE_CARD_CSTOR(COutoftheWayCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPrizefightCard : public CCard
{
	DECLARE_CARD_CSTOR(CPrizefightCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRefusetoYieldCard : public CCard
{
	DECLARE_CARD_CSTOR(CRefusetoYieldCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRevelationofPowerCard : public CCard
{
	DECLARE_CARD_CSTOR(CRevelationofPowerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRiveteersCharmCard : public CCard
{
	DECLARE_CARD_CSTOR(CRiveteersCharmCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
	bool BeforeExile(CAbilityAction* pAction);

	CCardFilter m_GreatestFilter;
};

//____________________________________________________________________________
//
class CRunOutofTownCard : public CCard
{
	DECLARE_CARD_CSTOR(CRunOutofTownCard);

protected:
	bool BeforeMove(CAbilityAction* pAction);

	CSncTopOrBottomSupport m_TopOrBottom;
};

//____________________________________________________________________________
//
class CSlipOuttheBackCard : public CCard
{
	DECLARE_CARD_CSTOR(CSlipOuttheBackCard);

protected:
	bool BeforePhase(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTaintedIndulgenceCard : public CCard
{
	DECLARE_CARD_CSTOR(CTaintedIndulgenceCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTorchBreathCard : public CCard
{
	DECLARE_CARD_CSTOR(CTorchBreathCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CSpell* m_pCheaperSpell;
};

//____________________________________________________________________________
//
class CUnleashtheInfernoCard : public CCard
{
	DECLARE_CARD_CSTOR(CUnleashtheInfernoCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CVoidRendCard : public CCard
{
	DECLARE_CARD_CSTOR(CVoidRendCard);
};

//____________________________________________________________________________
//
class CWarmWelcomeCard : public CCard
{
	DECLARE_CARD_CSTOR(CWarmWelcomeCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_CreatureCardFilter;
};

//____________________________________________________________________________
//
class CAngelicObserverCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAngelicObserverCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CBackupAgentCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBackupAgentCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBallroomBrawlersCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBallroomBrawlersCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CBrokersInitiateCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBrokersInitiateCard);

protected:
	bool BeforeGrow(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCelebrityFencerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCelebrityFencerCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDapperShieldmateCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDapperShieldmateCard);

protected:
	CDuringYourTurnSupport m_DuringYourTurn;
};

//____________________________________________________________________________
//
class CExtractionSpecialistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CExtractionSpecialistCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeRelease(CAbilityAction* pAction);

	CCard* m_pReturned;
	CCreatureKeywordModifier m_Restriction;
};

//____________________________________________________________________________
//
class CGatheringThrongCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGatheringThrongCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_NameFilter;
};

//____________________________________________________________________________
//
class CGiadaFontofHopeCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGiadaFontofHopeCard);

protected:
	bool SetAngelContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

//____________________________________________________________________________
//
class CIlluminatorVirtuosoCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIlluminatorVirtuosoCard);

protected:
	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforeConnive(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInspiringOverseerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CInspiringOverseerCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMagesAttendantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMagesAttendantCard);

protected:
	bool BeforeWizard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRaffinesInformantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRaffinesInformantCard);

protected:
	bool BeforeConnive(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRumorGathererCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRumorGathererCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);

	int m_nTurn;
	int m_nCount;
};

//____________________________________________________________________________
//
class CSanctuaryWardenCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSanctuaryWardenCard);

protected:
	bool BeforeRemove(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	std::vector<std::pair<CCard*, CString>> m_Choices;
};

//____________________________________________________________________________
//
class CSkyCrierCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSkyCrierCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpeakeasyServerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSpeakeasyServerCard);

protected:
	bool BeforeGain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSwoopingProtectorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSwoopingProtectorCard);
};

//____________________________________________________________________________
//
// Blitz: a second spell with the blitz cost (as the kicker {X} of Thieving Skydiver); if the creature enters cast that way, it
// gains haste, it's sacrificed at the beginning of the next end step (End Step Sacrifice Effect) and it has "When this creature
// dies, draw a card".
class CSncBlitzSupport
{
public:
	CSncBlitzSupport(CCreatureCard* pCard);

	void AddBlitz(LPCTSTR strCost);
	// Only the blitz spell (another one, e.g. castable from the graveyard); AddBlitz must be called once for the triggers
	CSpell* AddBlitzSpell(LPCTSTR strCost);
	BOOL IsBlitzed() const { return m_bBlitzed; }

protected:
	bool OnNormalCast(CAbilityAction* pAction);
	bool OnBlitzCast(CAbilityAction* pAction);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool OnDraw(CAbilityAction* pAction);

	CCreatureCard* m_pCard;
	mutable BOOL m_bPending;
	mutable BOOL m_bBlitzed;
};

// The controller of the card controls fewer than seven lands (Topiary Stomper)
struct FewerThanSevenLandsComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		if (!value->GetController())
			return true;
		return CCardFilter::GetFilter(_T("lands"))->CountIncluded(
			value->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) < 7;
	}

	virtual FewerThanSevenLandsComparer* Clone() const
	{
		return new FewerThanSevenLandsComparer();
	}
};

//____________________________________________________________________________
//
class CAttendedSocialiteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAttendedSocialiteCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCabarettiInitiateCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCabarettiInitiateCard);

protected:
	bool BeforeDoubleStrike(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCaldaiaStrongarmCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCaldaiaStrongarmCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);

	CSncBlitzSupport m_Blitz;
};

//____________________________________________________________________________
//
class CCivicGardenerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCivicGardenerCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCleanupCrewCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCleanupCrewCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CElegantEntourageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CElegantEntourageCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFreelanceMuscleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFreelanceMuscleCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGalaGreetersCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGalaGreetersCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	int m_nTurn;
	int m_nChosen;
};

//____________________________________________________________________________
//
class CGlittermongerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGlittermongerCard);
};

//____________________________________________________________________________
//
class CHighRiseSawjackCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHighRiseSawjackCard);

protected:
	bool SetBlockContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCreatureCard* pCreature1, CCreatureCard* pCreature2, int nValue1, int nValue2) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJewelThiefCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJewelThiefCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRhoxPummelerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRhoxPummelerCard);
};

//____________________________________________________________________________
//
class CRiveteersDecoyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRiveteersDecoyCard);

protected:
	CSncBlitzSupport m_Blitz;
};

//____________________________________________________________________________
//
class CSocialClimberCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSocialClimberCard);

protected:
	bool BeforeGain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTitanofIndustryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTitanofIndustryCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CTopiaryStomperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTopiaryStomperCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVenomConnoisseurCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVenomConnoisseurCard);

protected:
	bool BeforeDeathtouch(CAbilityAction* pAction);

	int m_nTurn;
	int m_nCount;
};

//____________________________________________________________________________
//
class CVoiceoftheVerminCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVoiceoftheVerminCard);

protected:
	bool BeforeBase(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWorkshopWarchiefCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWorkshopWarchiefCard);

protected:
	bool BeforeGain(CAbilityAction* pAction);
	bool BeforeRhino(CAbilityAction* pAction);

	CSncBlitzSupport m_Blitz;
};

//____________________________________________________________________________
//
class CDevilishValetCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDevilishValetCard);

protected:
	bool BeforeDouble(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExhibitionMagicianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CExhibitionMagicianCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CGoldhoundCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGoldhoundCard);
};

//____________________________________________________________________________
//
class CJaxistheTroublemakerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJaxistheTroublemakerCard);

protected:
	bool BeforeCopy(CAbilityAction* pAction);

	CSncBlitzSupport m_Blitz;
};

//____________________________________________________________________________
//
class CMayhemPatrolCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMayhemPatrolCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CSncBlitzSupport m_Blitz;
};

//____________________________________________________________________________
//
class CPlasmaJockeyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPlasmaJockeyCard);

protected:
	bool BeforeCantBlock(CAbilityAction* pAction);

	CSncBlitzSupport m_Blitz;
};

//____________________________________________________________________________
//
class CProfessionalFaceBreakerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CProfessionalFaceBreakerCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeTreasure(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable CNode* m_pNode;
};

//____________________________________________________________________________
//
class CPugnaciousPugilistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPugnaciousPugilistCard);

protected:
	bool BeforeDevil(CAbilityAction* pAction);

	CSncBlitzSupport m_Blitz;
};

//____________________________________________________________________________
//
class CPyreSledgeArsonistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPyreSledgeArsonistCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDamage(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nCount;
};

//____________________________________________________________________________
//
class CRiveteersInitiateCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRiveteersInitiateCard);

protected:
	bool BeforeDeathtouch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRiveteersRequisitionerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRiveteersRequisitionerCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);

	CSncBlitzSupport m_Blitz;
};

//____________________________________________________________________________
//
class CSizzlingSoloistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSizzlingSoloistCard);

protected:
	bool BeforeCantBlock(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWittyRoastmasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWittyRoastmasterCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWreckingCrewCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWreckingCrewCard);
};

//____________________________________________________________________________
//
class CBodyLaundererCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBodyLaundererCard);

protected:
	bool BeforeConnive(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCorruptCourtOfficialCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCorruptCourtOfficialCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCrookedCustodianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCrookedCustodianCard);
};

//____________________________________________________________________________
//
class CCutthroatContenderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCutthroatContenderCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDuskManglerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDuskManglerCard);

protected:
	bool BeforeTorment(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGirderGoonsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGirderGoonsCard);

protected:
	bool BeforeRogue(CAbilityAction* pAction);

	CSncBlitzSupport m_Blitz;
};

//____________________________________________________________________________
//
class CMaestrosInitiateCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMaestrosInitiateCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_SelfFilter;
};

//____________________________________________________________________________
//
class CMidnightAssassinCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMidnightAssassinCard);
};

//____________________________________________________________________________
//
class CNightClubberCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNightClubberCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);

	CSncBlitzSupport m_Blitz;
};

//____________________________________________________________________________
//
class CRaffinesSilencerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRaffinesSilencerCard);

protected:
	bool BeforeConnive(CAbilityAction* pAction);
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRevelRuinerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRevelRuinerCard);

protected:
	bool BeforeConnive(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSanguineSpyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSanguineSpyCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CShadowofMortalityCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShadowofMortalityCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CShakedownHeavyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShakedownHeavyCard);

protected:
	bool BeforeOffer(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CTavernSwindlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTavernSwindlerCard);

protected:
	bool BeforeFlip(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTenaciousUnderdogCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTenaciousUnderdogCard);

protected:
	CSncBlitzSupport m_Blitz;
};

//____________________________________________________________________________
//
class CVampireScrivenerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CVampireScrivenerCard);

protected:
	bool SetGainContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool SetLoseContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// There are two or more counters among the creatures the controller of the card controls (Backstreet Bruiser)
struct TwoCountersAmongCreaturesComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		if (!value->GetController())
			return false;
		int nCount = 0;
		CZone* pBattlefield = value->GetController()->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (!pCard->GetCardType().IsCreature())
				continue;
			pCard->GetCounterContainer()->ForEachCounter([&nCount](Counter* pCounter)
			{
				if (pCounter->GetCount() > 0)
					nCount += pCounter->GetCount();
			});
		}
		return nCount >= 2;
	}

	virtual TwoCountersAmongCreaturesComparer* Clone() const
	{
		return new TwoCountersAmongCreaturesComparer();
	}
};

//____________________________________________________________________________
//
class CAllSeeingArbiterCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAllSeeingArbiterCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBackstreetBruiserCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBackstreetBruiserCard);
};

//____________________________________________________________________________
//
class CBrokersVeteranCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBrokersVeteranCard);

protected:
	bool BeforeShield(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEchoInspectorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CEchoInspectorCard);

protected:
	bool BeforeConnive(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExpendableLackeyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CExpendableLackeyCard);

protected:
	CCardFilter m_SelfFilter;
};

//____________________________________________________________________________
//
class CFaerieVandalCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CFaerieVandalCard);

protected:
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeCounter(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDraws;
};

//____________________________________________________________________________
//
class CHypnoticGrifterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHypnoticGrifterCard);

protected:
	bool BeforeConnive(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLedgerShredderCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CLedgerShredderCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeConnive(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CObscuraInitiateCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CObscuraInitiateCard);

protected:
	bool BeforeLifelink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPsionicSnoopCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPsionicSnoopCard);

protected:
	bool BeforeConnive(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPsychicPickpocketCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPsychicPickpocketCard);

protected:
	bool BeforeConnive(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CReservoirKrakenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CReservoirKrakenCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeOffer(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CWardSupport m_Ward;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSewerCrocodileCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSewerCrocodileCard);

protected:
	bool BeforeUnblockable(CAbilityAction* pAction);
	BOOL CanReduce(BOOL bIncludeTricks);
	BOOL CantReduce(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CWingshieldAgentCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWingshieldAgentCard);

protected:
	bool BeforeFlying(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// There are five or more mana values among the cards in the graveyard of the controller of the card
struct FiveManaValuesComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		if (!value->GetController())
			return false;
		std::set<int> values;
		CZone* pGraveyard = value->GetController()->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
			values.insert((int)pGraveyard->GetAt(i)->GetConvertedManaCost());
		return values.size() >= 5;
	}

	virtual FiveManaValuesComparer* Clone() const
	{
		return new FiveManaValuesComparer();
	}
};

//____________________________________________________________________________
//
class CAvenHeartstabberCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAvenHeartstabberCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBlackMarketTycoonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBlackMarketTycoonCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBodyDropperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBodyDropperCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeMenace(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CBrazenUpstartCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBrazenUpstartCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_CreatureCardFilter;
};

//____________________________________________________________________________
//
class CCelestialRegulatorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CCelestialRegulatorCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChromeCatCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChromeCatCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCivilServantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCivilServantCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CCormelaGlamourThiefCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCormelaGlamourThiefCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCorpseAppraiserCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCorpseAppraiserCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCrewCaptainCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCrewCaptainCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

//____________________________________________________________________________
//
class CDarlingoftheMassesCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDarlingoftheMassesCard);

protected:
	bool BeforeCitizen(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDisciplinedDuelistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDisciplinedDuelistCard);
};

//____________________________________________________________________________
//
class CFleetfootDancerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFleetfootDancerCard);
};

//____________________________________________________________________________
//
class CForgeBossCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CForgeBossCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDamage(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CGlamorousOutlawCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGlamorousOutlawCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHaloScarabCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHaloScarabCard);

protected:
	CCardFilter m_SelfFilter;
};

//____________________________________________________________________________
//
class CJetmirNexusofRevelsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJetmirNexusofRevelsCard);
};

//____________________________________________________________________________
//
class CJetmirsFixerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJetmirsFixerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLagrellatheMagpieCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLagrellatheMagpieCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CLordXandertheCollectorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLordXandertheCollectorCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
	bool BeforeMill(CAbilityAction* pAction);
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_NonlandFilter;
};

//____________________________________________________________________________
//
class CMaestrosDiabolistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMaestrosDiabolistCard);

protected:
	bool BeforeDevil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMaskedBanditsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMaskedBanditsCard);
};

//____________________________________________________________________________
//
class CMetropolisAngelCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMetropolisAngelCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMrOrfeotheBoulderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMrOrfeotheBoulderCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDouble(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNimbleLarcenistCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CNimbleLarcenistCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CObscuraInterceptorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CObscuraInterceptorCard);

protected:
	bool BeforeConnive(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COgnistheDragonsLashCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COgnistheDragonsLashCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CParagonofModernityCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CParagonofModernityCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CParkHeightsPegasusCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CParkHeightsPegasusCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nCount;
};

//____________________________________________________________________________
//
class CQuezaAugurofAgoniesCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CQuezaAugurofAgoniesCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRaffineSchemingSeerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CRaffineSchemingSeerCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeConnive(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CRakishRevelersCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRakishRevelersCard);

protected:
	bool BeforeCitizen(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRigoStreetwiseMentorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRigoStreetwiseMentorCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRoccoCabarettiCatererCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRoccoCabarettiCatererCard);

protected:
	BOOL Never(BOOL bIncludeTricks) { return FALSE; }
	bool BeforeCast(CAbilityAction* pAction);
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSearch(CAbilityAction* pAction);

	int m_nX;
	CCardFilter m_SearchFilter;
};

//____________________________________________________________________________
//
class CScuttlingButlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScuttlingButlerCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDoubleStrike(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSecurityRhoxCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSecurityRhoxCard);
};

//____________________________________________________________________________
//
class CShatteredSeraphCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CShatteredSeraphCard);

protected:
	bool BeforeGain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSnoopingNewsieCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSnoopingNewsieCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSoulofEmancipationCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSoulofEmancipationCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSparasAdjudicatorsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSparasAdjudicatorsCard);

protected:
	bool BeforeRestrict(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSuspiciousBookcaseCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSuspiciousBookcaseCard);

protected:
	bool BeforeUnblockable(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSyndicateInfiltratorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSyndicateInfiltratorCard);
};

//____________________________________________________________________________
//
class CToluzCleverConductorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CToluzCleverConductorCard);

protected:
	bool BeforeConnive(CAbilityAction* pAction);
	bool SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CZiatorasEnvoyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CZiatorasEnvoyCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CSncBlitzSupport m_Blitz;
};

//____________________________________________________________________________
//
class CZiatoratheIncineratorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CZiatoratheIncineratorCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CCapennaExpressCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCapennaExpressCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CGetawayCarCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGetawayCarCard);

protected:
	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CHoardHaulerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHoardHaulerCard);

protected:
	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CMysteriousLimousineCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMysteriousLimousineCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCrewSupport m_Crew;
	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
