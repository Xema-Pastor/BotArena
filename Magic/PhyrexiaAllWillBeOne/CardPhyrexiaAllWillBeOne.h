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
	void ProliferateOnce(CPlayer* pController);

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

class CDmuDualBase : public CDualLandCard
{
protected:
	CDmuDualBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landTypes, LPCTSTR strMana1, LPCTSTR strMana2);
};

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

class CBroUnearthSupport
{
public:
	CBroUnearthSupport(CCard* pCard);

	CAbility* AddUnearth(LPCTSTR strCost);

protected:
	bool BeforeUnearth(CAbilityAction* pAction);

	CCard* m_pCard;
};

// Comparers (from CardBrothersWar.h and earlier modules)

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

// Comparers (from CardDominariaUnited.h)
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

// Comparers (from CardBrothersWar.h)
//
// The permanent is controlled by the controller of a card (Mishra's Domination)
struct BroSameControllerComparer : public CardComparer
{
	BroSameControllerComparer(const CCard* pCard)
		: m_pCard(pCard)
	{}

	virtual bool operator()(const CCard* value) const
	{
		return value->GetController() == m_pCard->GetController();
	}

	virtual BroSameControllerComparer* Clone() const
	{
		return new BroSameControllerComparer(m_pCard);
	}

	const CCard* m_pCard;
};

//
// A creature with mana value less than or equal to the number of Plains the controller of a card controls (Lay Down Arms)
struct BroPlainsManaValueComparer : public CardComparer
{
	BroPlainsManaValueComparer(const CCard* pCard)
		: m_pCard(pCard)
	{}

	virtual bool operator()(const CCard* value) const
	{
		CPlayer* pController = m_pCard->GetController();
		if (!pController || !value->GetCardType().IsCreature())
			return false;
		int nPlains = CCardFilter::GetFilter(_T("Plains"))->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
		return (int)value->GetConvertedManaCost() <= nPlains;
	}

	virtual BroPlainsManaValueComparer* Clone() const
	{
		return new BroPlainsManaValueComparer(m_pCard);
	}

	const CCard* m_pCard;
};

// A creature with the greatest power among creatures its controller controls (Gix's Command)
struct BroGreatestPowerComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(value);
		if (!pCreature || !value->GetCardType().IsCreature() || !value->GetController())
			return false;
		CZone* pBattlefield = value->GetController()->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			const CCreatureCard* pOther = dynamic_cast<const CCreatureCard*>(pBattlefield->GetAt(i));
			if (pOther && pOther->GetCardType().IsCreature() && pCreature->GetPower() < pOther->GetPower())
				return false;
		}
		return true;
	}

	virtual BroGreatestPowerComparer* Clone() const
	{
		return new BroGreatestPowerComparer();
	}
};

//
// A card with mana value less than or equal to the last known power of a creature (Gurgling Anointer)
struct BroLastPowerManaValueComparer : public CardComparer
{
	BroLastPowerManaValueComparer(const CCreatureCard* pCreature)
		: m_pCreature(pCreature)
	{}

	virtual bool operator()(const CCard* value) const
	{
		return (int)value->GetConvertedManaCost() <= GET_INTEGER(m_pCreature->GetLastKnownPower());
	}

	virtual BroLastPowerManaValueComparer* Clone() const
	{
		return new BroLastPowerManaValueComparer(m_pCreature);
	}

	const CCreatureCard* m_pCreature;
};

//____________________________________________________________________________
//
// For Mirrodin! (Phyrexia: All Will Be One): "When this Equipment enters, create a 2/1 red Rebel creature token, then attach this to
// it." (as Living weapon). Member COneForMirrodinSupport m_ForMirrodin (m_ForMirrodin(this)) and m_ForMirrodin.AddForMirrodin() in the
// constructor, after the equip ability.
class COneForMirrodinSupport
{
public:
	COneForMirrodinSupport(CCard* pCard);

	void AddForMirrodin();

protected:
	bool BeforeRebel(CAbilityAction* pAction);

	CCard* m_pCard;
};

//____________________________________________________________________________
//
// Compleated (Phyrexia: All Will Be One, as Ajani, Sleeper Agent in Dominaria United): a planeswalker with a Phyrexian hybrid symbol
// {C1/C2/P} or {C/P}. Member COneCompleatedSupport m_Compleated (m_Compleated(this)) and m_Compleated.AddCompleated(cost with C2 (NULL for
// {C/P}), cost paying life for one symbol[, cost paying life for two symbols]) in the constructor (the cost of the card is the cost
// paying every symbol with mana): one version of the spell for each way of paying; the planeswalker enters with two fewer loyalty
// counters for each symbol paid with life.
class COneCompleatedSupport
{
public:
	COneCompleatedSupport(CCard* pCard);

	void AddCompleated(LPCTSTR strSecondColorCost, LPCTSTR strLifeCost, LPCTSTR strTwoLifeCost = NULL);

protected:
	void AddLifeVersion(LPCTSTR strCost, int nSymbols);
	bool BeforeNormalCast(CAbilityAction* pAction);
	bool BeforeLifeCast(CAbilityAction* pAction);
	bool BeforeTwoLifeCast(CAbilityAction* pAction);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	CCard* m_pCard;
	mutable int m_nLifeSymbols;
};

//____________________________________________________________________________
//
class CMirrexCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CMirrexCard);

protected:
	BOOL EnteredThisTurn(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
// The Spheres that enter tapped: "{T}: Add {C}. {1}{C}, {T}, Sacrifice this land: Draw a card."
class COneSphereLandBase : public CNonbasicLandCard
{
protected:
	COneSphereLandBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana);
};

//____________________________________________________________________________
//
class CTheAutonomousFurnaceCard : public COneSphereLandBase
{
	DECLARE_CARD_CSTOR(CTheAutonomousFurnaceCard);
};

//____________________________________________________________________________
//
class CTheDrossPitsCard : public COneSphereLandBase
{
	DECLARE_CARD_CSTOR(CTheDrossPitsCard);
};

//____________________________________________________________________________
//
class CTheFairBasilicaCard : public COneSphereLandBase
{
	DECLARE_CARD_CSTOR(CTheFairBasilicaCard);
};

//____________________________________________________________________________
//
class CTheHunterMazeCard : public COneSphereLandBase
{
	DECLARE_CARD_CSTOR(CTheHunterMazeCard);
};

//____________________________________________________________________________
//
class CTheSurgicalBayCard : public COneSphereLandBase
{
	DECLARE_CARD_CSTOR(CTheSurgicalBayCard);
};

//____________________________________________________________________________
//
class CTheMonumentalFacadeCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CTheMonumentalFacadeCard);
};

//____________________________________________________________________________
//
class CTheMycosynthGardensCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CTheMycosynthGardensCard);
};

//____________________________________________________________________________
//
class CTheSeedcoreCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CTheSeedcoreCard);

protected:
	BOOL IsCorrupted(BOOL bIncludeTricks);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// A card with mana value less than the loyalty of a planeswalker (Nahiri, the Unforgiving)
struct OneLoyaltyManaValueComparer : public CardComparer
{
	OneLoyaltyManaValueComparer(const CPlaneswalkerCard* pPlaneswalker)
		: m_pPlaneswalker(pPlaneswalker)
	{}

	virtual bool operator()(const CCard* value) const
	{
		return (int)value->GetConvertedManaCost() < m_pPlaneswalker->GetLoyaltyCounter()->GetCount();
	}

	virtual OneLoyaltyManaValueComparer* Clone() const
	{
		return new OneLoyaltyManaValueComparer(m_pPlaneswalker);
	}

	const CPlaneswalkerCard* m_pPlaneswalker;
};

//____________________________________________________________________________
//
class CJacethePerfectedMindCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CJacethePerfectedMindCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
	bool BeforeMill(CAbilityAction* pAction);
	bool BeforeMillX(CAbilityAction* pAction);

	COneCompleatedSupport m_Compleated;
};

//____________________________________________________________________________
//
class CKaitoDancingShadowCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CKaitoDancingShadowCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeReturn(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeCantAttack(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeDrone(CAbilityAction* pAction);

	mutable int m_nTurn;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CKayaIntangibleSlayerCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CKayaIntangibleSlayerCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKothFireofResistanceCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CKothFireofResistanceCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);

	CCardFilter m_MountainFilter;
};

//____________________________________________________________________________
//
class CLukkaBoundtoRuinCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CLukkaBoundtoRuinCard);

protected:
	bool BeforeMana(CAbilityAction* pAction);
	bool BeforeBeast(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);

	COneCompleatedSupport m_Compleated;
};

//____________________________________________________________________________
//
class CNahiritheUnforgivingCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CNahiritheUnforgivingCard);

protected:
	bool BeforeMustAttack(CAbilityAction* pAction);
	bool BeforeRummage(CAbilityAction* pAction);
	bool BeforeCopy(CAbilityAction* pAction);

	COneCompleatedSupport m_Compleated;
};

//____________________________________________________________________________
//
class CNissaAscendedAnimistCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CNissaAscendedAnimistCard);

protected:
	bool BeforeHorror(CAbilityAction* pAction);
	bool BeforeDestroy(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);

	COneCompleatedSupport m_Compleated;
};

//____________________________________________________________________________
//
class CTheEternalWandererCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CTheEternalWandererCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeSamurai(CAbilityAction* pAction);
	bool BeforeSacrifice(CAbilityAction* pAction);
	void RequestPlayer(CPlayer* pController, int nPlayer);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CTyvarJubilantBrawlerCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CTyvarJubilantBrawlerCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
	bool BeforeMill(CAbilityAction* pAction);

	CCardFilter m_ReturnFilter;
};

//____________________________________________________________________________
//
class CVraskaBetrayalsStingCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CVraskaBetrayalsStingCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforePoison(CAbilityAction* pAction);

	COneCompleatedSupport m_Compleated;
	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CAllWillBeOneCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CAllWillBeOneCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR strName, int nOld, int nNew);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGoliathHatcheryCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGoliathHatcheryCard);

protected:
	bool BeforeBeasts(CAbilityAction* pAction);
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMazesMantleCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CMazesMantleCard);

protected:
	bool BeforeHexproof(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMesmerizingDoseCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CMesmerizingDoseCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CNecrogenCommunionCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CNecrogenCommunionCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COssificationCard : public CEnchantCard
{
	DECLARE_CARD_CSTOR(COssificationCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CPlanarDisruptionCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CPlanarDisruptionCard);

protected:
	CCardFilter m_CardFilter;
};

//____________________________________________________________________________
//
class CSkrelvsHiveCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSkrelvsHiveCard);

protected:
	bool BeforeMite(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CZealotsConvictionCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CZealotsConvictionCard);
};

//____________________________________________________________________________
//
// The source card has at least N counters of a kind (Mindsplice Apparatus: a cost reduction for each oil counter)
struct OneSourceCounterAtLeastComparer : public CardComparer
{
	OneSourceCounterAtLeastComparer(const CCard* pSource, LPCTSTR strCounter, int nCount)
		: m_pSource(pSource), m_strCounter(strCounter), m_nCount(nCount)
	{}

	virtual bool operator()(const CCard* value) const
	{
		const Counter* pCounter = m_pSource->GetCounterContainer()->GetCounter(m_strCounter);
		return (pCounter ? pCounter->GetCount() : 0) >= m_nCount;
	}

	virtual OneSourceCounterAtLeastComparer* Clone() const
	{
		return new OneSourceCounterAtLeastComparer(m_pSource, m_strCounter, m_nCount);
	}

	const CCard* m_pSource;
	CString m_strCounter;
	int m_nCount;
};

//____________________________________________________________________________
//
class CBarbedBatterfistCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBarbedBatterfistCard);

protected:
	COneForMirrodinSupport m_ForMirrodin;
};

//____________________________________________________________________________
//
// The Skullbombs: "{1}, Sacrifice this artifact: Draw a card." and a second ability (the card adds it; it draws a card)
class COneSkullbombBase : public CInPlaySpellCard
{
protected:
	COneSkullbombBase(CGame* pGame, LPCTSTR strCardName, UINT nID);

	CActivatedAbility<CTargetSpell>* AddSecondAbility(LPCTSTR strCost, CardComparer* pComparer, Characteristic characteristic,
		LPCTSTR strText);
};

//____________________________________________________________________________
//
class CBasilicaSkullbombCard : public COneSkullbombBase
{
	DECLARE_CARD_CSTOR(CBasilicaSkullbombCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBladeholdWarWhipCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBladeholdWarWhipCard);

protected:
	COneForMirrodinSupport m_ForMirrodin;
};

//____________________________________________________________________________
//
class CBladeofSharedSoulsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBladeofSharedSoulsCard);

protected:
	COneForMirrodinSupport m_ForMirrodin;
};

//____________________________________________________________________________
//
class CChurningReservoirCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CChurningReservoirCard);

protected:
	bool BeforeOil(CAbilityAction* pAction);
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR strName, int nOld, int nNew);
	BOOL OilRemovedThisTurn(BOOL bIncludeTricks);

	int m_nOilTurn;
};

//____________________________________________________________________________
//
class CConduitofWorldsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CConduitofWorldsCard);
};

//____________________________________________________________________________
//
class CDragonwingGliderCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDragonwingGliderCard);

protected:
	COneForMirrodinSupport m_ForMirrodin;
};

//____________________________________________________________________________
//
class CDrossSkullbombCard : public COneSkullbombBase
{
	DECLARE_CARD_CSTOR(CDrossSkullbombCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEncroachingMycosynthCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CEncroachingMycosynthCard);
};

//____________________________________________________________________________
//
class CEyeofMalcatorCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CEyeofMalcatorCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
	bool SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFontofProgressCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CFontofProgressCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFurnaceSkullbombCard : public COneSkullbombBase
{
	DECLARE_CARD_CSTOR(CFurnaceSkullbombCard);

protected:
	bool BeforeOil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGoldwardensHelmCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGoldwardensHelmCard);

protected:
	COneForMirrodinSupport m_ForMirrodin;
};

//____________________________________________________________________________
//
class CHexgoldHalberdCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHexgoldHalberdCard);

protected:
	COneForMirrodinSupport m_ForMirrodin;
	CDuringYourTurnSupport m_DuringYourTurn;
};

//____________________________________________________________________________
//
class CHexgoldHoverwingsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHexgoldHoverwingsCard);

protected:
	COneForMirrodinSupport m_ForMirrodin;
};

//____________________________________________________________________________
//
class CIchormoonGauntletCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CIchormoonGauntletCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	std::vector<CString> m_Counters;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CIncubationSacCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CIncubationSacCard);
};

//____________________________________________________________________________
//
class CInfestedFleshcutterCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CInfestedFleshcutterCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeMite(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMazeSkullbombCard : public COneSkullbombBase
{
	DECLARE_CARD_CSTOR(CMazeSkullbombCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMeldwebStriderCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMeldwebStriderCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CMindspliceApparatusCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMindspliceApparatusCard);

protected:
	bool BeforeOil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMirranBardicheCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMirranBardicheCard);

protected:
	COneForMirrodinSupport m_ForMirrodin;
};

//____________________________________________________________________________
//
class CMonumenttoPerfectionCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMonumenttoPerfectionCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_LandFilter;
};

//____________________________________________________________________________
//
class CNornsWellspringCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CNornsWellspringCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPhyrexianAtlasCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CPhyrexianAtlasCard);

protected:
	bool SetTapContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeLoseLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CProstheticInjectorCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CProstheticInjectorCard);
};

//____________________________________________________________________________
//
class CRibskiffCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRibskiffCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CStaffofCompleationCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CStaffofCompleationCard);

protected:
	bool BeforeProliferate(CAbilityAction* pAction);
	bool BeforeUntap(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CSurgicalSkullbombCard : public COneSkullbombBase
{
	DECLARE_CARD_CSTOR(CSurgicalSkullbombCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSwordofForgeandFrontierCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSwordofForgeandFrontierCard);

protected:
	bool BeforeLand(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSylvokBattleChairCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSylvokBattleChairCard);

protected:
	COneForMirrodinSupport m_ForMirrodin;
};

//____________________________________________________________________________
//
class CTabletofCompleationCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTabletofCompleationCard);

protected:
	BOOL HasTwoOil(BOOL bIncludeTricks);
	BOOL HasFiveOil(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CTamiyosImmobilizerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTamiyosImmobilizerCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTamiyosLogbookCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTamiyosLogbookCard);

protected:
	int GetReduction() const;
	BOOL Reduction0(BOOL bIncludeTricks);
	BOOL Reduction1(BOOL bIncludeTricks);
	BOOL Reduction2(BOOL bIncludeTricks);
	BOOL Reduction3(BOOL bIncludeTricks);
	BOOL Reduction4(BOOL bIncludeTricks);
	BOOL Reduction5(BOOL bIncludeTricks);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheFiligreeSylexCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheFiligreeSylexCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUrabrasksForgeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CUrabrasksForgeCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeHorror(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVatofRebirthCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CVatofRebirthCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeOil(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVeilofAssimilationCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CVeilofAssimilationCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVulshokSplitterCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CVulshokSplitterCard);

protected:
	COneForMirrodinSupport m_ForMirrodin;
};

//____________________________________________________________________________
//
class CAgainstAllOddsCard : public CCard
{
	DECLARE_CARD_CSTOR(CAgainstAllOddsCard);

protected:
	void Flicker(CCard* pCard, CPlayer* pController);
	void Reanimate(CCard* pCard, CPlayer* pController);
	bool BeforeFlicker(CAbilityAction* pAction);
	bool BeforeReanimate(CAbilityAction* pAction);
	bool BeforeBoth(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAnnihilatingGlareCard : public CCard
{
	DECLARE_CARD_CSTOR(CAnnihilatingGlareCard);

protected:
	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CAwakentheSleeperCard : public CCard
{
	DECLARE_CARD_CSTOR(CAwakentheSleeperCard);
};

//____________________________________________________________________________
//
class CBlueSunsTwilightCard : public CCard
{
	DECLARE_CARD_CSTOR(CBlueSunsTwilightCard);

protected:
	bool BeforeControl(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCarnivorousCanopyCard : public CCard
{
	DECLARE_CARD_CSTOR(CCarnivorousCanopyCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CDistortedCuriosityCard : public CCard
{
	DECLARE_CARD_CSTOR(CDistortedCuriosityCard);

protected:
	BOOL IsCorrupted(BOOL bIncludeTricks);
	BOOL IsNotCorrupted(BOOL bIncludeTricks);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDrowninIchorCard : public CCard
{
	DECLARE_CARD_CSTOR(CDrowninIchorCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CExpandtheSphereCard : public CCard
{
	DECLARE_CARD_CSTOR(CExpandtheSphereCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CFeedtheInfectionCard : public CCard
{
	DECLARE_CARD_CSTOR(CFeedtheInfectionCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGleefulDemolitionCard : public CCard
{
	DECLARE_CARD_CSTOR(CGleefulDemolitionCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGreenSunsTwilightCard : public CCard
{
	DECLARE_CARD_CSTOR(CGreenSunsTwilightCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
	void RequestCard(CPlayer* pController, int nStep);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	std::vector<CCard*> m_Revealed;
	BOOL m_bBattlefield;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CHazardousBlastCard : public CCard
{
	DECLARE_CARD_CSTOR(CHazardousBlastCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInfectiousInquiryCard : public CCard
{
	DECLARE_CARD_CSTOR(CInfectiousInquiryCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMoltenRebukeCard : public CCard
{
	DECLARE_CARD_CSTOR(CMoltenRebukeCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeBoth(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNahirisSacrificeCard : public CCard
{
	DECLARE_CARD_CSTOR(CNahirisSacrificeCard);

protected:
	CCardFilter m_SacrificeFilters[8];
};

//____________________________________________________________________________
//
class CNoxiousAssaultCard : public CCard
{
	DECLARE_CARD_CSTOR(CNoxiousAssaultCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool SetBlockContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pBlocker) const;
	bool BeforePoison(CAbilityAction* pAction);

	int m_nTurn;
};

//____________________________________________________________________________
//
class CRedSunsTwilightCard : public CCard
{
	DECLARE_CARD_CSTOR(CRedSunsTwilightCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRuthlessPredationCard : public CCard
{
	DECLARE_CARD_CSTOR(CRuthlessPredationCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThirstingRootsCard : public CCard
{
	DECLARE_CARD_CSTOR(CThirstingRootsCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool BeforeProliferate(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CUnnaturalRestorationCard : public CCard
{
	DECLARE_CARD_CSTOR(CUnnaturalRestorationCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CVatEmergenceCard : public CCard
{
	DECLARE_CARD_CSTOR(CVatEmergenceCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CViralSpawningCard : public CCard
{
	DECLARE_CARD_CSTOR(CViralSpawningCard);

protected:
	BOOL IsCorrupted(BOOL bIncludeTricks);
	bool BeforeBeast(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVivisurgeonsInsightCard : public CCard
{
	DECLARE_CARD_CSTOR(CVivisurgeonsInsightCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CWhiteSunsTwilightCard : public CCard
{
	DECLARE_CARD_CSTOR(CWhiteSunsTwilightCard);

protected:
	bool BeforeMites(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAnointwithAfflictionCard : public CCard
{
	DECLARE_CARD_CSTOR(CAnointwithAfflictionCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAspirantsAscentCard : public CCard
{
	DECLARE_CARD_CSTOR(CAspirantsAscentCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBlackSunsTwilightCard : public CCard
{
	DECLARE_CARD_CSTOR(CBlackSunsTwilightCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBlazingCrescendoCard : public CCard
{
	DECLARE_CARD_CSTOR(CBlazingCrescendoCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBringtheEndingCard : public CCard
{
	DECLARE_CARD_CSTOR(CBringtheEndingCard);

protected:
	BOOL IsCorrupted(BOOL bIncludeTricks);
	BOOL IsNotCorrupted(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CChargeoftheMitesCard : public CCard
{
	DECLARE_CARD_CSTOR(CChargeoftheMitesCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeMites(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCompleatDevotionCard : public CCard
{
	DECLARE_CARD_CSTOR(CCompleatDevotionCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExperimentalAuguryCard : public CCard
{
	DECLARE_CARD_CSTOR(CExperimentalAuguryCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CFreefromFleshCard : public CCard
{
	DECLARE_CARD_CSTOR(CFreefromFleshCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHexgoldSlashCard : public CCard
{
	DECLARE_CARD_CSTOR(CHexgoldSlashCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInfectiousBiteCard : public CCard
{
	DECLARE_CARD_CSTOR(CInfectiousBiteCard);

protected:
	bool BeforeBite(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMinorMisstepCard : public CCard
{
	DECLARE_CARD_CSTOR(CMinorMisstepCard);
};

//____________________________________________________________________________
//
class COfferImmortalityCard : public CCard
{
	DECLARE_CARD_CSTOR(COfferImmortalityCard);

protected:
	bool BeforeKeywords(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPlatedOnslaughtCard : public CCard
{
	DECLARE_CARD_CSTOR(CPlatedOnslaughtCard);

protected:
	int CountArtifacts() const;
	BOOL Reduction0(BOOL bIncludeTricks);
	BOOL Reduction1(BOOL bIncludeTricks);
	BOOL Reduction2(BOOL bIncludeTricks);
	BOOL Reduction3(BOOL bIncludeTricks);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CProloguetoPhyresisCard : public CCard
{
	DECLARE_CARD_CSTOR(CProloguetoPhyresisCard);

protected:
	bool BeforePoison(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRebelSalvoCard : public CCard
{
	DECLARE_CARD_CSTOR(CRebelSalvoCard);

protected:
	int CountEquipment() const;
	BOOL Reduction0(BOOL bIncludeTricks);
	BOOL Reduction1(BOOL bIncludeTricks);
	BOOL Reduction2(BOOL bIncludeTricks);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRejectImperfectionCard : public CCard
{
	DECLARE_CARD_CSTOR(CRejectImperfectionCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CResistanceReunitedCard : public CCard
{
	DECLARE_CARD_CSTOR(CResistanceReunitedCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSerumSnareCard : public CCard
{
	DECLARE_CARD_CSTOR(CSerumSnareCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CSheoldredsEdictCard : public CCard
{
	DECLARE_CARD_CSTOR(CSheoldredsEdictCard);

protected:
	void EachOpponentSacrifices(CPlayer* pController, const CCardFilter* pFilter);
	bool BeforeNontoken(CAbilityAction* pAction);
	bool BeforeToken(CAbilityAction* pAction);
	bool BeforePlaneswalker(CAbilityAction* pAction);

	CCardFilter m_NontokenFilter;
	CCardFilter m_TokenFilter;
};

//____________________________________________________________________________
//
class CTyvarsStandCard : public CCard
{
	DECLARE_CARD_CSTOR(CTyvarsStandCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVanishintoEternityCard : public CCard
{
	DECLARE_CARD_CSTOR(CVanishintoEternityCard);
};

//____________________________________________________________________________
//
class CVraskasFallCard : public CCard
{
	DECLARE_CARD_CSTOR(CVraskasFallCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWhisperoftheDrossCard : public CCard
{
	DECLARE_CARD_CSTOR(CWhisperoftheDrossCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CAnnexSentryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAnnexSentryCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CApostleofInvasionCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CApostleofInvasionCard);
};

//____________________________________________________________________________
//
class CBasilicaShepherdCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CBasilicaShepherdCard);

protected:
	bool BeforeMites(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBladedAmbassadorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBladedAmbassadorCard);

protected:
	bool BeforeIndestructible(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCrawlingChorusCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCrawlingChorusCard);

protected:
	bool BeforeMite(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDuelistofDeepFaithCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDuelistofDeepFaithCard);

protected:
	CDuringYourTurnSupport m_DuringYourTurn;
};

//____________________________________________________________________________
//
class CFlensingRaptorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CFlensingRaptorCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIncisorGliderCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CIncisorGliderCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIndoctrinationAttendantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIndoctrinationAttendantCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_OtherPermanentFilter;
};

//____________________________________________________________________________
//
class CJawboneDuelistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJawboneDuelistCard);
};

//____________________________________________________________________________
//
class CKembaKhaEnduringCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKembaKhaEnduringCard);

protected:
	bool SetCatContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeAttach(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLeoninLightbringerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLeoninLightbringerCard);

protected:
	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CMandibleJusticiarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMandibleJusticiarCard);

protected:
	bool SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMiteOverseerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMiteOverseerCard);

protected:
	CDuringYourTurnSupport m_DuringYourTurn;
};

//____________________________________________________________________________
//
class CMondrakGloryDominusCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMondrakGloryDominusCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class COrthodoxyEnforcerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COrthodoxyEnforcerCard);
};

//____________________________________________________________________________
//
class CPorcelainZealotCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPorcelainZealotCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSinewDancerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSinewDancerCard);

protected:
	BOOL IsCorrupted(BOOL bIncludeTricks);
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSkrelvDefectorMiteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkrelvDefectorMiteCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CCardFilter m_BlockerFilters[5];
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSwoopingLookoutCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSwoopingLookoutCard);
};

//____________________________________________________________________________
//
class CAdaptiveSporesingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAdaptiveSporesingerCard);

protected:
	bool BeforeMode(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CArmoredScrapgorgerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArmoredScrapgorgerCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBloatedContaminatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBloatedContaminatorCard);

protected:
	bool BeforeProliferate(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CBranchblightStalkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBranchblightStalkerCard);
};

//____________________________________________________________________________
//
class CCankerbloomCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCankerbloomCard);

protected:
	bool BeforeProliferate(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CContagiousVorracCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CContagiousVorracCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CCopperLonglegsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCopperLonglegsCard);

protected:
	bool BeforeProliferate(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CEvolvedSpinodermCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEvolvedSpinodermCard);

protected:
	bool BeforeRemove(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEvolvingAdaptiveCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEvolvingAdaptiveCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeOil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIchorspitBasiliskCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIchorspitBasiliskCard);
};

//____________________________________________________________________________
//
class CLatticeBladeMantisCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLatticeBladeMantisCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COilGorgerTrollCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COilGorgerTrollCard);

protected:
	bool BeforeGain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPaladinofPredationCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPaladinofPredationCard);

protected:
	CCardFilter m_BlockerFilter;
};

//____________________________________________________________________________
//
class CPlagueNurseCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPlagueNurseCard);

protected:
	bool BeforeToxic(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPredationStewardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPredationStewardCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRustvineCultivatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRustvineCultivatorCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSkyscytheEngulferCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkyscytheEngulferCard);

protected:
	CCardFilter m_BlockerFilter;
};

//____________________________________________________________________________
//
class CThrunBreakerofSilenceCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThrunBreakerofSilenceCard);

protected:
	CHexproofFromSupport m_HexproofFrom;
	CDuringYourTurnSupport m_DuringYourTurn;
};

//____________________________________________________________________________
//
class CTyrranaxAtrocityCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTyrranaxAtrocityCard);
};

//____________________________________________________________________________
//
class CTyrranaxRexCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTyrranaxRexCard);

protected:
	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CVeneratedRotpriestCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVeneratedRotpriestCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
						   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > CardTriggeredAbility;

	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforePoison(CAbilityAction* pAction);

	mutable const void* m_pLastAction;
};

//____________________________________________________________________________
//
class CVenomousBrutalizerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVenomousBrutalizerCard);

protected:
	bool BeforeProliferate(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CZopandrelHungerDominusCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CZopandrelHungerDominusCard);

protected:
	bool BeforeDouble(CAbilityAction* pAction);
	bool BeforeCounter(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CAxiomEngraverCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAxiomEngraverCard);
};

//____________________________________________________________________________
//
class CBladegraftAspirantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBladegraftAspirantCard);
};

//____________________________________________________________________________
//
class CCacophonyScampCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCacophonyScampCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CChimneyRabbleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChimneyRabbleCard);

protected:
	bool BeforeGoblin(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExuberantFuselingCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CExuberantFuselingCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeOil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CForgehammerCenturionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CForgehammerCenturionCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeOil(CAbilityAction* pAction);
	bool BeforeCantBlock(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFurnacePunisherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFurnacePunisherCard);

protected:
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFurnaceStriderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFurnaceStriderCard);

protected:
	bool BeforeHaste(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKuldothaCacklerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKuldothaCacklerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMagmaticSprinterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMagmaticSprinterCard);

protected:
	bool BeforeOil(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COxiddaFinisherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COxiddaFinisherCard);

protected:
	int CountEquipment() const;
	BOOL Reduction0(BOOL bIncludeTricks);
	BOOL Reduction1(BOOL bIncludeTricks);
	BOOL Reduction2(BOOL bIncludeTricks);
	BOOL Reduction3(BOOL bIncludeTricks);
	BOOL Reduction4(BOOL bIncludeTricks);
	BOOL Reduction5(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CResistanceSkywardenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CResistanceSkywardenCard);
};

//____________________________________________________________________________
//
class CRhukHexgoldNabberCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRhukHexgoldNabberCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeAttach(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSawbladeScampCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSawbladeScampCard);

protected:
	bool BeforeOil(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShrapnelSlingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShrapnelSlingerCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSlobadIronGoblinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSlobadIronGoblinCard);

protected:
	bool BeforeMana(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUrabrasksAnointerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUrabrasksAnointerCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVindictiveFlamestokerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVindictiveFlamestokerCard);

protected:
	int GetReduction() const;
	BOOL Reduction0(BOOL bIncludeTricks);
	BOOL Reduction1(BOOL bIncludeTricks);
	BOOL Reduction2(BOOL bIncludeTricks);
	BOOL Reduction3(BOOL bIncludeTricks);
	BOOL Reduction4(BOOL bIncludeTricks);
	BOOL Reduction5(BOOL bIncludeTricks);
	BOOL Reduction6(BOOL bIncludeTricks);
	bool BeforeOil(CAbilityAction* pAction);
	bool BeforeWheel(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAmbulatoryEdificeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAmbulatoryEdificeCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CArchfiendoftheDrossCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CArchfiendoftheDrossCard);

protected:
	bool BeforeRemove(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeLoseLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBiliousSkulldwellerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBiliousSkulldwellerCard);
};

//____________________________________________________________________________
//
class CBlightbellyRatCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBlightbellyRatCard);

protected:
	bool BeforeProliferate(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CBonepickerSkirgeCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CBonepickerSkirgeCard);
};

//____________________________________________________________________________
//
class CChitteringSkitterlingCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChitteringSkitterlingCard);

protected:
	BOOL IsCorrupted(BOOL bIncludeTricks);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CCruelGrimnarchCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCruelGrimnarchCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCutthroatCenturionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCutthroatCenturionCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CFleshlessGladiatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFleshlessGladiatorCard);

protected:
	BOOL IsCorrupted(BOOL bIncludeTricks);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGethThaneofContractsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGethThaneofContractsCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGulpingScraptrapCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGulpingScraptrapCard);

protected:
	bool BeforeProliferate(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CKarumonixtheRatKingCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKarumonixtheRatKingCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_RatFilter;
};

//____________________________________________________________________________
//
class CKinzuoftheBleakCovenCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CKinzuoftheBleakCovenCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCopy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNecrosquitoCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CNecrosquitoCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeOil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNimraiserPaladinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNimraiserPaladinCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPestilentSyphonerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CPestilentSyphonerCard);
};

//____________________________________________________________________________
//
class CRavenousNecrotitanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRavenousNecrotitanCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSacrifice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSchemingAspirantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSchemingAspirantCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSheoldredsHeadcleaverCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSheoldredsHeadcleaverCard);
};

//____________________________________________________________________________
//
class CStingingHivemasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStingingHivemasterCard);

protected:
	bool BeforeMite(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTestamentBearerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTestamentBearerCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVraanExecutionerThaneCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVraanExecutionerThaneCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDrain(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CAtmosphereSurgeonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAtmosphereSurgeonCard);

protected:
	bool BeforeOil(CAbilityAction* pAction);
	bool BeforeFlying(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChromeProwlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChromeProwlerCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEscapedExperimentCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEscapedExperimentCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGitaxianAnatomistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGitaxianAnatomistCard);

protected:
	bool BeforeProliferate(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CGitaxianRaptorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGitaxianRaptorCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGlistenerSeerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGlistenerSeerCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIchorSynthesizerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIchorSynthesizerCard);

protected:
	bool BeforeOil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMalcatorsWatcherCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMalcatorsWatcherCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMeldwebCuratorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMeldwebCuratorCard);

protected:
	bool BeforeTop(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMercurialSpelldancerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMercurialSpelldancerCard);

protected:
	bool BeforeOil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CQuicksilverFisherCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CQuicksilverFisherCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSerumSovereignCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSerumSovereignCard);

protected:
	bool BeforeOil(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTekuthalInquiryDominusCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTekuthalInquiryDominusCard);
};

//____________________________________________________________________________
//
class CTransplantTheoristCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTransplantTheoristCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
	bool BeforeBottom(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTrawlerDrakeCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTrawlerDrakeCard);

protected:
	bool BeforeOil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnctusGrandMetatectCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnctusGrandMetatectCard);

protected:
	counted_ptr<CAbility> CreateLootAbility(CCard* pCard);
	bool BeforeLoot(CAbilityAction* pAction);
	bool BeforeArtifact(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnctussRetrofitterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnctussRetrofitterCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);
	bool BeforeRemove(CAbilityAction* pAction);

	std::auto_ptr<CCardIsAlsoAModifier> m_apAnimate;	// the animation, while this creature remains on the battlefield
	CCard* m_pAnimated;
};

//____________________________________________________________________________
//
class CWatchfulBlisterzoaCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CWatchfulBlisterzoaCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR strName, int nOld, int nNew);
	bool BeforeDraw(CAbilityAction* pAction);

	int m_nOil;
};

//____________________________________________________________________________
//
class CArgentumMasticoreCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArgentumMasticoreCard);

protected:
	bool BeforeUpkeep(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CCardFilter m_MulticolorFilter;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CAtraxaGrandUnifierCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAtraxaGrandUnifierCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
	void AskNextType(CPlayer* pPlayer, int nType, int nRemaining);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	static CardType GetRevealType(int nType);
	static LPCTSTR GetRevealTypeName(int nType);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CAtraxasSkitterfangCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAtraxasSkitterfangCard);

protected:
	bool HasOilContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeKeyword(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CCephalopodSentryCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CCephalopodSentryCard);
};

//____________________________________________________________________________
//
class CCharforgerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCharforgerCard);

protected:
	bool BeforeGoblin(CAbilityAction* pAction);
	bool BeforeOil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCinderslashRavagerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCinderslashRavagerCard);

protected:
	static int CountYourOilPermanents(CCard* pCard);
	bool BeforeDamage(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CDuneMoverCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDuneMoverCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEzuriStalkerOfSpheresCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEzuriStalkerOfSpheresCard);

protected:
	bool BeforeProliferate(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CGlissaSunslayerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGlissaSunslayerCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CIchorplateGolemCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIchorplateGolemCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeOil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJorKadeenFirstGoldwardenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJorKadeenFirstGoldwardenCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKethekCrucibleGoliathCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKethekCrucibleGoliathCard);

protected:
	bool HasOtherCreature(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeSacrifice(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CMalcatorPurityOverseerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMalcatorPurityOverseerCard);

protected:
	bool SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool HasThreeArtifacts(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeGolem(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nArtifacts;
};

//____________________________________________________________________________
//
class CMiglozMazeCrusherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMiglozMazeCrusherCard);

protected:
	bool BeforeEvasion(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMyrConvertCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMyrConvertCard);
};

//____________________________________________________________________________
//
class CMyrCustodianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMyrCustodianCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMyrKinsmithCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMyrKinsmithCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_MyrFilter;
};

//____________________________________________________________________________
//
class CNecrogenRotpriestCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNecrogenRotpriestCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer,
		Damage damage) const;
	bool BeforePoison(CAbilityAction* pAction);
	bool BeforeDeathtouch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COvikaEnigmaGoliathCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(COvikaEnigmaGoliathCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeGoblins(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CRiaIvorBaneOfBladeholdCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRiaIvorBaneOfBladeholdCard);
};

//____________________________________________________________________________
//
class CSerumCoreChimeraCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSerumCoreChimeraCard);

protected:
	bool BeforeOil(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSlaughterSingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSlaughterSingerCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
		AttackSubject attacked) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSoullessJailerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSoullessJailerCard);

protected:
	CCardFilter m_SpellFilter;
};

//____________________________________________________________________________
//
class CTaintedObserverCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTaintedObserverCard);

protected:
	bool BeforeProliferate(CAbilityAction* pAction);

	CProliferateSupport m_Proliferate;
};

//____________________________________________________________________________
//
class CVenserCorpsePuppetCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVenserCorpsePuppetCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CVivisectionEvangelistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVivisectionEvangelistCard);

protected:
	bool SetCorruptedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVoidwingHybridCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CVoidwingHybridCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CZenithChroniclerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CZenithChroniclerCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable std::vector<const CPlayer*> m_Casters;
};

//____________________________________________________________________________
//
