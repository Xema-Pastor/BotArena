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

class CSncDualBase : public CNonbasicLandCard
{
protected:
	CSncDualBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2);
};

class CSncFamilyLandBase : public CNonbasicLandCard
{
protected:
	CSncFamilyLandBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landTypes);

	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_BasicFilter;
};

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

class CSncAuraBase : public CChgPwrTghAttrEnchantCard
{
protected:
	CSncAuraBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, int nPower, int nToughness, CreatureKeyword keyword);

	void AddEnchantedDiesTrigger(CAbility::ResolutionStartedCallback callback);
	void AddEnchantedDamageTrigger(CAbility::ResolutionStartedCallback callback);
	bool SetEnchantedDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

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

// Comparers (from CardStreetsOfNewCapenna.h and earlier modules)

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

// Comparers (from CardStreetsOfNewCapenna.h)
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
// The dual lands of DMU with two basic land types that enter tapped (as the cycling lands of Amonkhet: CDualLandCard)
class CDmuDualBase : public CDualLandCard
{
protected:
	CDmuDualBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landTypes, LPCTSTR strMana1, LPCTSTR strMana2);
};

//____________________________________________________________________________
//
class CContaminatedAquiferCard : public CDmuDualBase
{
	DECLARE_CARD_CSTOR(CContaminatedAquiferCard);
};

//____________________________________________________________________________
//
class CCrystalGrottoCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CCrystalGrottoCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGeothermalBogCard : public CDmuDualBase
{
	DECLARE_CARD_CSTOR(CGeothermalBogCard);
};

//____________________________________________________________________________
//
class CHauntedMireCard : public CDmuDualBase
{
	DECLARE_CARD_CSTOR(CHauntedMireCard);
};

//____________________________________________________________________________
//
class CIdyllicBeachfrontCard : public CDmuDualBase
{
	DECLARE_CARD_CSTOR(CIdyllicBeachfrontCard);
};

//____________________________________________________________________________
//
class CMoltenTributaryCard : public CDmuDualBase
{
	DECLARE_CARD_CSTOR(CMoltenTributaryCard);
};

//____________________________________________________________________________
//
class CPlazaofHeroesCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CPlazaofHeroesCard);

protected:
	BOOL HasLegendaryColor(CardType color) const;
	BOOL CanWhite(BOOL bIncludeTricks);
	BOOL CanBlue(BOOL bIncludeTricks);
	BOOL CanBlack(BOOL bIncludeTricks);
	BOOL CanRed(BOOL bIncludeTricks);
	BOOL CanGreen(BOOL bIncludeTricks);
	bool BeforeProtect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRadiantGroveCard : public CDmuDualBase
{
	DECLARE_CARD_CSTOR(CRadiantGroveCard);
};

//____________________________________________________________________________
//
class CSacredPeaksCard : public CDmuDualBase
{
	DECLARE_CARD_CSTOR(CSacredPeaksCard);
};

//____________________________________________________________________________
//
class CSunlitMarshCard : public CDmuDualBase
{
	DECLARE_CARD_CSTOR(CSunlitMarshCard);
};

//____________________________________________________________________________
//
class CTangledIsletCard : public CDmuDualBase
{
	DECLARE_CARD_CSTOR(CTangledIsletCard);
};

//____________________________________________________________________________
//
class CThranPortalCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CThranPortalCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	void OnTypeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	BOOL CanWhite(BOOL bIncludeTricks) { return m_nChosen == 0; }
	BOOL CanBlue(BOOL bIncludeTricks) { return m_nChosen == 1; }
	BOOL CanBlack(BOOL bIncludeTricks) { return m_nChosen == 2; }
	BOOL CanRed(BOOL bIncludeTricks) { return m_nChosen == 3; }
	BOOL CanGreen(BOOL bIncludeTricks) { return m_nChosen == 4; }

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
	CSelectionSupport m_Selection;
	int m_nChosen;		// the chosen basic land type (0 Plains, 1 Island, 2 Swamp, 3 Mountain, 4 Forest; -1 none)
};

//____________________________________________________________________________
//
class CWoodedRidgelineCard : public CDmuDualBase
{
	DECLARE_CARD_CSTOR(CWoodedRidgelineCard);
};

//____________________________________________________________________________
//
class CAjaniSleeperAgentCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CAjaniSleeperAgentCard);

protected:
	bool BeforeNormalCast(CAbilityAction* pAction);
	bool BeforeCompleatedCast(CAbilityAction* pAction);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReveal(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeCounters(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
	mutable BOOL m_bCompleated;		// cast paying 2 life for {G/W/P}
};

//____________________________________________________________________________
//
class CJayaFieryNegotiatorCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CJayaFieryNegotiatorCard);

protected:
	bool BeforeMonk(CAbilityAction* pAction);
	bool BeforeChoose(CAbilityAction* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDamage(CAbilityAction* pAction);

	CCard* m_pChosen;
	int m_nTurn;
};

//____________________________________________________________________________
//
class CKarnLivingLegacyCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CKarnLivingLegacyCard);

protected:
	bool BeforePowerstone(CAbilityAction* pAction);
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// A permanent card that isn't a Saga (The World Spell)
struct NonSagaPermanentComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		return (value->GetCardType() & CardType::_Permanent).Any() && CSagaSupport::Find(value) == NULL;
	}

	virtual NonSagaPermanentComparer* Clone() const
	{
		return new NonSagaPermanentComparer();
	}
};

//____________________________________________________________________________
//
class CBraidssFrightfulReturnCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBraidssFrightfulReturnCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSagaSupport m_Saga;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CCitizensArrestCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCitizensArrestCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CCombatResearchCard : public CSncAuraBase
{
	DECLARE_CARD_CSTOR(CCombatResearchCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLeylineBindingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CLeylineBindingCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CLoveSongofNightandDayCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CLoveSongofNightandDayCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

//____________________________________________________________________________
//
class CPrayerofBindingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CPrayerofBindingCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CStrongholdArenaCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CStrongholdArenaCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeGain(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeReveal(CAbilityAction* pAction);

	CManaCost m_KickerG;
	CManaCost m_KickerW;
	mutable int m_nTurn;
	mutable CNode* m_pNode;
};

//____________________________________________________________________________
//
class CTemporaryLockdownCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTemporaryLockdownCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CTheCrueltyofGixCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheCrueltyofGixCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSagaSupport m_Saga;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CTheElderDragonWarCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheElderDragonWarCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

//____________________________________________________________________________
//
class CThePhasingofZhalfirCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CThePhasingofZhalfirCard);

protected:
	bool BeforePhase(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);
	bool BeforeRelease(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	CCountedCardContainer_ m_Phased;
};

//____________________________________________________________________________
//
class CTheWeatherseedTreatyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheWeatherseedTreatyCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

//____________________________________________________________________________
//
class CTheWorldSpellCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheWorldSpellCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	CCardFilter m_PermanentFilter;
};

//____________________________________________________________________________
//
class CUrzaAssemblestheTitansCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CUrzaAssemblestheTitansCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	CCardFilter m_PlaneswalkerFilter;
};

//____________________________________________________________________________
//
class CVesuvanDuplimancyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CVesuvanDuplimancyCard);

protected:
	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforeCopy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CYotiaDeclaresWarCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CYotiaDeclaresWarCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CGoldenArgosyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGoldenArgosyCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeExile(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CHerosHeirloomCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHerosHeirloomCard);
};

//____________________________________________________________________________
//
class CInscribedTabletCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CInscribedTabletCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJodahsCodexCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CJodahsCodexCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CKarnsSylexCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CKarnsSylexCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRelicofLegendsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRelicofLegendsCard);

protected:
	CCardFilter m_LegendaryFilter;
};

//____________________________________________________________________________
//
class CTimelessLotusCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTimelessLotusCard);
};

//____________________________________________________________________________
//
class CVanquishersAxeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CVanquishersAxeCard);
};

//____________________________________________________________________________
//
class CWeatherlightCompleatedCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CWeatherlightCompleatedCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAggressiveSabotageCard : public CCard
{
	DECLARE_CARD_CSTOR(CAggressiveSabotageCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CChaoticTransformationCard : public CCard
{
	DECLARE_CARD_CSTOR(CChaoticTransformationCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChokingMiasmaCard : public CCard
{
	DECLARE_CARD_CSTOR(CChokingMiasmaCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
	void ShrinkAll();
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CManaCost m_Kicker;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CCosmicEpiphanyCard : public CCard
{
	DECLARE_CARD_CSTOR(CCosmicEpiphanyCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDragtotheBottomCard : public CCard
{
	DECLARE_CARD_CSTOR(CDragtotheBottomCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHerdMigrationCard : public CCard
{
	DECLARE_CARD_CSTOR(CHerdMigrationCard);

protected:
	bool BeforeBeasts(CAbilityAction* pAction);
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CImpedeMomentumCard : public CCard
{
	DECLARE_CARD_CSTOR(CImpedeMomentumCard);

protected:
	bool BeforeStun(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInThralltothePitCard : public CCard
{
	DECLARE_CARD_CSTOR(CInThralltothePitCard);

protected:
	bool BeforeControl(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CJayasFirenadoCard : public CCard
{
	DECLARE_CARD_CSTOR(CJayasFirenadoCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPhyrexianEspionageCard : public CCard
{
	DECLARE_CARD_CSTOR(CPhyrexianEspionageCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CPilferCard : public CCard
{
	DECLARE_CARD_CSTOR(CPilferCard);

protected:
	CCardFilter m_NonlandFilter;
};

//____________________________________________________________________________
//
class CRunicShotCard : public CCard
{
	DECLARE_CARD_CSTOR(CRunicShotCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CScouttheWildernessCard : public CCard
{
	DECLARE_CARD_CSTOR(CScouttheWildernessCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CSheoldredsRestorationCard : public CCard
{
	DECLARE_CARD_CSTOR(CSheoldredsRestorationCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CSilverScrutinyCard : public CCard
{
	DECLARE_CARD_CSTOR(CSilverScrutinyCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CSpell* m_pFlashSpells[4];		// the versions with flash and a fixed X (0 to 3)
};

//____________________________________________________________________________
//
class CSlimefootsSurveyCard : public CCard
{
	DECLARE_CARD_CSTOR(CSlimefootsSurveyCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_LandFilter;
};

//____________________________________________________________________________
//
class CSmashtoDustCard : public CCard
{
	DECLARE_CARD_CSTOR(CSmashtoDustCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTemporalFirestormCard : public CCard
{
	DECLARE_CARD_CSTOR(CTemporalFirestormCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	void DealDamage();
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CManaCost m_KickerW;
	CManaCost m_KickerU;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CThreatsUndetectedCard : public CCard
{
	DECLARE_CARD_CSTOR(CThreatsUndetectedCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	std::vector<CCard*> m_Found;
};

//____________________________________________________________________________
//
class CTolarianGeyserCard : public CCard
{
	DECLARE_CARD_CSTOR(CTolarianGeyserCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CUrborgRepossessionCard : public CCard
{
	DECLARE_CARD_CSTOR(CUrborgRepossessionCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeReturnKicked(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// A creature whose total power and toughness is N or less (Cut Down)
struct TotalPowerToughnessAtMostComparer : public CardComparer
{
	TotalPowerToughnessAtMostComparer(int nMax) : m_nMax(nMax) {}

	virtual bool operator()(const CCard* value) const
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(value);
		return pCreature && value->GetCardType().IsCreature() &&
			GET_INTEGER(pCreature->GetPower()) + GET_INTEGER(pCreature->GetToughness()) <= m_nMax;
	}

	virtual TotalPowerToughnessAtMostComparer* Clone() const
	{
		return new TotalPowerToughnessAtMostComparer(m_nMax);
	}

	int m_nMax;
};

//____________________________________________________________________________
//
class CArtilleryBlastCard : public CCard
{
	DECLARE_CARD_CSTOR(CArtilleryBlastCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBattleRageBlessingCard : public CCard
{
	DECLARE_CARD_CSTOR(CBattleRageBlessingCard);

protected:
	bool BeforeBless(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBiteDownCard : public CCard
{
	DECLARE_CARD_CSTOR(CBiteDownCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CColossalGrowthCard : public CCard
{
	DECLARE_CARD_CSTOR(CColossalGrowthCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CCutDownCard : public CCard
{
	DECLARE_CARD_CSTOR(CCutDownCard);
};

//____________________________________________________________________________
//
class CDestroyEvilCard : public CCard
{
	DECLARE_CARD_CSTOR(CDestroyEvilCard);
};

//____________________________________________________________________________
//
class CErtaisScornCard : public CCard
{
	DECLARE_CARD_CSTOR(CErtaisScornCard);

protected:
	BOOL CanReduce(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CExtinguishtheLightCard : public CCard
{
	DECLARE_CARD_CSTOR(CExtinguishtheLightCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFiresofVictoryCard : public CCard
{
	DECLARE_CARD_CSTOR(CFiresofVictoryCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CFlowstoneInfusionCard : public CCard
{
	DECLARE_CARD_CSTOR(CFlowstoneInfusionCard);
};

//____________________________________________________________________________
//
class CFuriousBellowCard : public CCard
{
	DECLARE_CARD_CSTOR(CFuriousBellowCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHeroicChargeCard : public CCard
{
	DECLARE_CARD_CSTOR(CHeroicChargeCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CHurloonBattleHymnCard : public CCard
{
	DECLARE_CARD_CSTOR(CHurloonBattleHymnCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CJoinForcesCard : public CCard
{
	DECLARE_CARD_CSTOR(CJoinForcesCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJointExplorationCard : public CCard
{
	DECLARE_CARD_CSTOR(CJointExplorationCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CProtecttheNegotiatorsCard : public CCard
{
	DECLARE_CARD_CSTOR(CProtecttheNegotiatorsCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	BOOL HasCreatures(int nCount) const;
	BOOL Can0(BOOL b) { return HasCreatures(0); }
	BOOL Can1(BOOL b) { return HasCreatures(1); }
	BOOL Can2(BOOL b) { return HasCreatures(2); }
	BOOL Can3(BOOL b) { return HasCreatures(3); }
	BOOL Can4(BOOL b) { return HasCreatures(4); }
	BOOL Can5(BOOL b) { return HasCreatures(5); }
	BOOL Can6(BOOL b) { return HasCreatures(6); }
	BOOL Can7(BOOL b) { return HasCreatures(7); }
	BOOL Can8(BOOL b) { return HasCreatures(8); }

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CRonasVortexCard : public CCard
{
	DECLARE_CARD_CSTOR(CRonasVortexCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CShadowProphecyCard : public CCard
{
	DECLARE_CARD_CSTOR(CShadowProphecyCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShoreUpCard : public CCard
{
	DECLARE_CARD_CSTOR(CShoreUpCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStallforTimeCard : public CCard
{
	DECLARE_CARD_CSTOR(CStallforTimeCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CStrengthoftheCoalitionCard : public CCard
{
	DECLARE_CARD_CSTOR(CStrengthoftheCoalitionCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CTailSwipeCard : public CCard
{
	DECLARE_CARD_CSTOR(CTailSwipeCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTakeUptheShieldCard : public CCard
{
	DECLARE_CARD_CSTOR(CTakeUptheShieldCard);

protected:
	bool BeforeShield(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTearAsunderCard : public CCard
{
	DECLARE_CARD_CSTOR(CTearAsunderCard);
};

//____________________________________________________________________________
//
class CTimelyInterferenceCard : public CCard
{
	DECLARE_CARD_CSTOR(CTimelyInterferenceCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CTributetoUrborgCard : public CCard
{
	DECLARE_CARD_CSTOR(CTributetoUrborgCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CTwinfernoCard : public CCard
{
	DECLARE_CARD_CSTOR(CTwinfernoCard);

protected:
	bool BeforeCopy(CAbilityAction* pAction);
	bool BeforeDoubleStrike(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWarhostsFrenzyCard : public CCard
{
	DECLARE_CARD_CSTOR(CWarhostsFrenzyCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	CManaCost m_Kicker;
	int m_nKickedTurn;
};

//____________________________________________________________________________
//
// Enlist (Dominaria United): an optional choice when this creature attacks. Partial: it is done as an attack trigger, not as the
// creature is declared as an attacker.
class CDmuEnlistSupport
{
public:
	CDmuEnlistSupport(CCreatureCard* pCard);

	// Adds the enlist attack trigger; nScry: "whenever this creature enlists a creature, scry N" (Guardian of New Benalia)
	void AddEnlist(int nScry = 0);

protected:
	bool BeforeEnlist(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CCreatureCard* m_pCard;
	int m_nScry;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CArchangelofWrathCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CArchangelofWrathCard);

protected:
	int CountKicks() const;
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetKickedTwiceContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDamage(CAbilityAction* pAction);

	CManaCost m_KickerB;
	CManaCost m_KickerR;
};

//____________________________________________________________________________
//
class CArgivianCavalierCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArgivianCavalierCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);

	CDmuEnlistSupport m_Enlist;
};

//____________________________________________________________________________
//
class CArgivianPhalanxCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArgivianPhalanxCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CBenalishFaithbonderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBenalishFaithbonderCard);

protected:
	CDmuEnlistSupport m_Enlist;
};

//____________________________________________________________________________
//
class CBenalishSleeperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBenalishSleeperCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSacrifice(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CCharismaticVanguardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCharismaticVanguardCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCleavingSkyriderCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CCleavingSkyriderCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDamage(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CClockworkDrawbridgeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CClockworkDrawbridgeCard);
};

//____________________________________________________________________________
//
class CCoalitionSkyknightCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CCoalitionSkyknightCard);

protected:
	CDmuEnlistSupport m_Enlist;
};

//____________________________________________________________________________
//
class CDanithaBenaliasHopeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDanithaBenaliasHopeCard);

protected:
	bool BeforeAttach(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CDefilerofFaithCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDefilerofFaithCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGuardianofNewBenaliaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGuardianofNewBenaliaCard);

protected:
	bool BeforeIndestructible(CAbilityAction* pAction);

	CDmuEnlistSupport m_Enlist;
};

//____________________________________________________________________________
//
class CJuniperOrderRootweaverCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJuniperOrderRootweaverCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CKnightofDawnsLightCard : public CPumpCreatureCard
{
	DECLARE_CARD_CSTOR(CKnightofDawnsLightCard);
};

//____________________________________________________________________________
//
class CMesaCavalierCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMesaCavalierCard);

protected:
	bool BeforeGain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPhyrexianMissionaryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPhyrexianMissionaryCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CResoluteReinforcementsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CResoluteReinforcementsCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSamiteHerbalistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSamiteHerbalistCard);

protected:
	bool BeforeGain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSerraRedeemerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSerraRedeemerCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShalaisAcolyteCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CShalaisAcolyteCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CManaCost m_Kicker;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CValiantVeteranCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CValiantVeteranCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);

	CCardFilter m_SelfFilter;
};

//____________________________________________________________________________
//
class CWingmantleChaplainCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWingmantleChaplainCard);

protected:
	bool BeforeBirds(CAbilityAction* pAction);
	bool SetDefenderContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeBird(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// Domain: power and/or toughness equal to nMultiplier times the number of basic land types among lands you control (as
// CDevotionStatSupport: base power and toughness updated each time a permanent enters or leaves the battlefield)
class CDmuDomainStatSupport
{
public:
	CDmuDomainStatSupport(CCreatureCard* pCard, int nMultiplier, BOOL bPower, BOOL bToughness);

	void Update() const;

protected:
	bool SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	CCreatureCard* m_pCard;
	int m_nMultiplier;
	BOOL m_bPower;
	BOOL m_bToughness;
	mutable CPowerModifier m_PowerModifier;
	mutable CLifeModifier m_LifeModifier;
	mutable BOOL m_bApplied;
};

//____________________________________________________________________________
//
class CBarkweaveCrusherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBarkweaveCrusherCard);

protected:
	CDmuEnlistSupport m_Enlist;
};

//____________________________________________________________________________
//
class CBogBadgerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBogBadgerCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeMenace(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CBriarHydraCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBriarHydraCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDeathbloomGardenerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDeathbloomGardenerCard);
};

//____________________________________________________________________________
//
class CDefilerofVigorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDefilerofVigorCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CElfhameWurmCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CElfhameWurmCard);
};

//____________________________________________________________________________
//
class CElvishHydromancerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CElvishHydromancerCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCopy(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CFloriferousVinewallCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFloriferousVinewallCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHexbaneTortoiseCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHexbaneTortoiseCard);

protected:
	CWardSupport m_Ward;
	CDmuEnlistSupport m_Enlist;
};

//____________________________________________________________________________
//
class CLeafCrownedVisionaryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLeafCrownedVisionaryCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLinebreakerBalothCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLinebreakerBalothCard);

protected:
	CCardFilter m_BlockerFilter;
	CDmuEnlistSupport m_Enlist;
};

//____________________________________________________________________________
//
class CLlanowarGreenwidowCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLlanowarGreenwidowCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CLlanowarLoamspeakerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLlanowarLoamspeakerCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLlanowarStalkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLlanowarStalkerCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMagnigothSentryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMagnigothSentryCard);
};

//____________________________________________________________________________
//
class CMossbeardAncientCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMossbeardAncientCard);

protected:
	bool BeforeGain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNishobaBrawlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNishobaBrawlerCard);

protected:
	CDmuDomainStatSupport m_Domain;
};

//____________________________________________________________________________
//
class CQuirionBeastcallerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CQuirionBeastcallerCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool BeforeDistribute(CAbilityAction* pAction);

	int m_nCounters;
};

//____________________________________________________________________________
//
class CSilverbackElderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSilverbackElderCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CCardFilter m_LandFilter;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSunbathingRootwallaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSunbathingRootwallaCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTerritorialMaroCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTerritorialMaroCard);

protected:
	CDmuDomainStatSupport m_Domain;
};

//____________________________________________________________________________
//
class CUrborgLhurgoyfCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUrborgLhurgoyfCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CManaCost m_KickerU;
	CManaCost m_KickerB;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CVineshaperProdigyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVineshaperProdigyCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeLook(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CYavimayaIconoclastCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CYavimayaIconoclastCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforePump(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CYavimayaSojournerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CYavimayaSojournerCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CBalduvianBerserkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBalduvianBerserkerCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CDmuEnlistSupport m_Enlist;
};

//____________________________________________________________________________
//
class CCoalitionWarbruteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCoalitionWarbruteCard);

protected:
	CDmuEnlistSupport m_Enlist;
};

//____________________________________________________________________________
//
class CDefilerofInstinctCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDefilerofInstinctCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CElectrostaticInfantryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CElectrostaticInfantryCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFlowstoneKavuCard : public CPumpCreatureCard
{
	DECLARE_CARD_CSTOR(CFlowstoneKavuCard);
};

//____________________________________________________________________________
//
class CGhituAmplifierCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGhituAmplifierCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeBounce(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CGoblinPickerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGoblinPickerCard);
};

//____________________________________________________________________________
//
class CHurlerCyclopsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHurlerCyclopsCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CKeldonStrikeTeamCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKeldonStrikeTeamCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeTokens(CAbilityAction* pAction);
	bool SetSelfEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetOtherEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	CManaCost m_Kicker;
	mutable int m_nEnteredTurn;
};

//____________________________________________________________________________
//
class CMeriasOutriderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMeriasOutriderCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMoltenMonstrosityCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMoltenMonstrosityCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CPhoenixChickCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CPhoenixChickCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRadhasFirebrandCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRadhasFirebrandCard);

protected:
	bool BeforeCantBlock(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CRagefireHellkiteCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CRagefireHellkiteCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CRundveltHordemasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRundveltHordemasterCard);
};

//____________________________________________________________________________
//
class CShivanDevastatorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CShivanDevastatorCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CSproutingGoblinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSproutingGoblinCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSearch(CAbilityAction* pAction);

	CManaCost m_Kicker;
	CCardFilter m_LandFilter;
};

//____________________________________________________________________________
//
class CSqueeDubiousMonarchCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSqueeDubiousMonarchCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);

	CCardFilter m_OtherCardFilter;
};

//____________________________________________________________________________
//
class CViashinoBranchriderCard : public CPumpCreatureCard
{
	DECLARE_CARD_CSTOR(CViashinoBranchriderCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CManaCost m_Kicker;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CYavimayaSteelcrusherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CYavimayaSteelcrusherCard);

protected:
	CDmuEnlistSupport m_Enlist;
};

//____________________________________________________________________________
//
// Power and toughness equal to the greatest mana value among cards in your graveyard (Monstrous War-Leech; as
// CDmuDomainStatSupport, updated each time a card enters or leaves a graveyard and when the creature enters)
class CDmuGraveyardManaValueSupport
{
public:
	CDmuGraveyardManaValueSupport(CCreatureCard* pCard);

	void Update() const;

protected:
	bool SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	CCreatureCard* m_pCard;
	mutable CPowerModifier m_PowerModifier;
	mutable CLifeModifier m_LifeModifier;
	mutable BOOL m_bApplied;
};

//____________________________________________________________________________
//
class CBalduvianAtrocityCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBalduvianAtrocityCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CBattleflySwarmCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CBattleflySwarmCard);

protected:
	bool BeforeDeathtouch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBlightPileCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBlightPileCard);

protected:
	bool BeforeLoseLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBraidsArisenNightmareCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBraidsArisenNightmareCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CCultConscriptCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCultConscriptCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	BOOL CanReturn(BOOL bIncludeTricks);
	bool BeforeReturn(CAbilityAction* pAction);

	mutable int m_nDiedTurn;
};

//____________________________________________________________________________
//
class CDefilerofFleshCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDefilerofFleshCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEerieSoultenderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEerieSoultenderCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_SelfFilter;
};

//____________________________________________________________________________
//
class CEvolvedSleeperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEvolvedSleeperCard);

protected:
	bool BeforeCleric(CAbilityAction* pAction);
	bool BeforePhyrexian(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGibberingBarricadeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGibberingBarricadeCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKnightofDusksShadowCard : public CPumpCreatureCard
{
	DECLARE_CARD_CSTOR(CKnightofDusksShadowCard);
};

//____________________________________________________________________________
//
class CMonstrousWarLeechCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMonstrousWarLeechCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CManaCost m_Kicker;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
	CDmuGraveyardManaValueSupport m_Stats;
};

//____________________________________________________________________________
//
class CPhyrexianVivisectorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPhyrexianVivisectorCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPhyrexianWarhorseCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPhyrexianWarhorseCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeToken(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);

	CManaCost m_Kicker;
	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CSengirConnoisseurCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSengirConnoisseurCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CShadowRitePriestCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShadowRitePriestCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_OtherClericFilter;
	CCardFilter m_BlackCreatureFilter;
};

//____________________________________________________________________________
//
class CSheoldredtheApocalypseCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSheoldredtheApocalypseCard);

protected:
	bool BeforeGain(CAbilityAction* pAction);
	bool SetOpponentDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
		CPlayer* pByPlayer) const;
	bool BeforeLose(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSplatterGoblinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSplatterGoblinCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTatteredApparitionCard : public CPumpCreatureCard
{
	DECLARE_CARD_CSTOR(CTatteredApparitionCard);
};

//____________________________________________________________________________
//
class CTheRavenManCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTheRavenManCard);

protected:
	bool SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
		CPlayer* pByPlayer) const;
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeToken(CAbilityAction* pAction);
	bool BeforeDiscard(CAbilityAction* pAction);

	mutable int m_nDiscardTurn;
};

//____________________________________________________________________________
//
class CToxicAbominationCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CToxicAbominationCard);

protected:
	bool BeforeLoseLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTyrannicalPitlordCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTyrannicalPitlordCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeSacrifice(CAbilityAction* pAction);
	void RemoveBonus();

	CCard* m_pChosen;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CWrithingNecromassCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWrithingNecromassCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CAcademyWallCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAcademyWallCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeLoot(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CAetherChannelerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAetherChannelerCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CBattlewingMysticCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CBattlewingMysticCard);

protected:
	bool SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	CManaCost m_Kicker;
};

//____________________________________________________________________________
//
class CCoralColonyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCoralColonyCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDefilerofDreamsCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDefilerofDreamsCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDjinnoftheFountainCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDjinnoftheFountainCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CFrostfistStriderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFrostfistStriderCard);

protected:
	bool BeforeStun(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CHaughtyDjinnCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CHaughtyDjinnCard);
};

//____________________________________________________________________________
//
class CHauntingFigmentCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHauntingFigmentCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

//____________________________________________________________________________
//
class CMicromancerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMicromancerCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_SpellFilter;
};

//____________________________________________________________________________
//
class CPixieIllusionistCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CPixieIllusionistCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CManaCost m_Kicker;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CSoaringDrakeCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSoaringDrakeCard);
};

//____________________________________________________________________________
//
class CSphinxofClearSkiesCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSphinxofClearSkiesCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CWardSupport m_Ward;
	CSelectionSupport m_Selection;
	std::vector<CCard*> m_Revealed;
	std::vector<CCard*> m_Pile1;
	std::vector<CCard*> m_Pile2;
};

//____________________________________________________________________________
//
class CTalasLookoutCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTalasLookoutCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTidepoolTurtleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTidepoolTurtleCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTolarianTerrorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTolarianTerrorCard);

protected:
	CWardSupport m_Ward;
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CVodalianHexcatcherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVodalianHexcatcherCard);

protected:
	CCardFilter m_MerfolkFilter;
};

//____________________________________________________________________________
//
class CVodalianMindsingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVodalianMindsingerCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeControl(CAbilityAction* pAction);
	bool BeforeReturnControl(CAbilityAction* pAction);

	CManaCost m_KickerR;
	CManaCost m_KickerG;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
	CCard* m_pStolen;
};

//____________________________________________________________________________
//
class CVodaSeaScavengerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVodaSeaScavengerCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVolsheTideturnerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVolsheTideturnerCard);
};

//____________________________________________________________________________
//
// The card type chosen by Stenn, Paranoid Partisan (0: none; 1 artifact, 2 enchantment, 3 instant, 4 sorcery, 5 planeswalker)
struct DmuChosenTypeComparer : public CardComparer
{
	DmuChosenTypeComparer(const int* pChosen)
		: m_pChosen(pChosen)
	{}

	virtual bool operator()(const CCard* value) const
	{
		CardType cardType = value->GetCardType();
		switch (*m_pChosen)
		{
		case 1: return cardType.IsArtifact();
		case 2: return cardType.IsEnchantment();
		case 3: return (cardType & CardType::Instant).Any();
		case 4: return (cardType & CardType::Sorcery).Any();
		case 5: return cardType.IsPlaneswalker();
		}
		return false;
	}

	virtual DmuChosenTypeComparer* Clone() const
	{
		return new DmuChosenTypeComparer(m_pChosen);
	}

	const int* m_pChosen;
};

//____________________________________________________________________________
//
class CAronBenaliasRuinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAronBenaliasRuinCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CAstorBearerofBladesCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAstorBearerofBladesCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_EquipmentVehicleFilter;
};

//____________________________________________________________________________
//
class CAutomaticLibrarianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAutomaticLibrarianCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBairdArgivianRecruiterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBairdArgivianRecruiterCard);

protected:
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBalmorBattlemageCaptainCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CBalmorBattlemageCaptainCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBortukBonerattleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBortukBonerattleCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CElasilKorSadisticPilgrimCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CElasilKorSadisticPilgrimCard);

protected:
	bool SetOtherContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeGain(CAbilityAction* pAction);
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CErtaiResurrectedCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CErtaiResurrectedCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGarnaBloodfistofKeldCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGarnaBloodfistofKeldCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeEffect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKingDarienXLVIIICard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKingDarienXLVIIICard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
	bool BeforeProtect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLagomosHandofHatredCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLagomosHandofHatredCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	BOOL CanSearch(BOOL bIncludeTricks);
	bool BeforeSearch(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDeaths;
};

//____________________________________________________________________________
//
class CMeriaScholarofAntiquityCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMeriaScholarofAntiquityCard);

protected:
	CCardFilter m_ArtifactFilter;
};

//____________________________________________________________________________
//
class CNaelAvizoaAeronautCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CNaelAvizoaAeronautCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNemataPrimevalWardenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNemataPrimevalWardenCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_SaprolingFilter;
};

//____________________________________________________________________________
//
class CQueenAllenalofRuadachCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CQueenAllenalofRuadachCard);
};

//____________________________________________________________________________
//
class CRadhaCoalitionWarlordCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRadhaCoalitionWarlordCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRaffWeatherlightStalwartCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRaffWeatherlightStalwartCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforePump(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CRatadrabikofUrborgCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRatadrabikofUrborgCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCopy(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CRonaSheoldredsFaithfulCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRonaSheoldredsFaithfulCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRulikMonsWarrenChiefCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRulikMonsWarrenChiefCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSalvagedManaworkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSalvagedManaworkerCard);
};

//____________________________________________________________________________
//
class CShieldWallSentinelCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShieldWallSentinelCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_DefenderFilter;
};

//____________________________________________________________________________
//
class CSolKanartheTaintedCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSolKanartheTaintedCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	mutable int m_nChosenModes;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSoulofWindgraceCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSoulofWindgraceCard);

protected:
	bool BeforeLand(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeGain(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeIndestructible(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CStennParanoidPartisanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStennParanoidPartisanCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeFlicker(CAbilityAction* pAction);

	int m_nChosenType;
	CEnchantment* m_pReduction;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CTatyovaStewardofTidesCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTatyovaStewardofTidesCard);

protected:
	bool SetLandContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CToriDAvenantFuryRiderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CToriDAvenantFuryRiderCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTuraKennerudSkyknightCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTuraKennerudSkyknightCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUurgSpawnofTurgCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUurgSpawnofTurgCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
	bool BeforeGain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVoharVodalianDesecratorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVoharVodalianDesecratorCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWalkingBulwarkCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWalkingBulwarkCard);

protected:
	bool BeforeAttack(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CZarOjanenScionofEfravaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CZarOjanenScionofEfravaCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CZurEternalSchemerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CZurEternalSchemerCard);
};

//____________________________________________________________________________
//
class CJhoiraAgelessInnovatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJhoiraAgelessInnovatorCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
