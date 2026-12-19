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

class COneForMirrodinSupport
{
public:
	COneForMirrodinSupport(CCard* pCard);

	void AddForMirrodin();

protected:
	bool BeforeRebel(CAbilityAction* pAction);

	CCard* m_pCard;
};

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

class CMomSiegeBase : public CBattleCard
{
protected:
	CMomSiegeBase(CGame* pGame, LPCTSTR strCardName, UINT uID, LPCTSTR strCostText, int nDefense, LPCTSTR strBackName);

public:
	virtual void OnSiegeDefeated();

protected:
	virtual BOOL HasSorceryBackFace() const { return FALSE; }
	virtual void OnBackFaceSorcery(CPlayer* pController) {}

	LPCTSTR m_strBackName;
};

class CMadnessSupport
{
public:
	CMadnessSupport(CCard* pCard);
	void SetMadnessSpell(CSpell* pMadnessSpell);

protected:
	BOOL CanCastMadness(BOOL bIncludeTricks);
	CCard* m_pCard;
};

class CMatArtifactManaValueSupport
{
public:
	CMatArtifactManaValueSupport(CCreatureCard* pCard);

	void Update() const;

protected:
	bool SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	CCreatureCard* m_pCard;
	mutable CPowerModifier m_PowerModifier;
	mutable CLifeModifier m_LifeModifier;
	mutable BOOL m_bApplied;
};

class CWoeBargainSupport
{
public:
	CWoeBargainSupport(CCard* pCard);

	void SetBargainSpell(CSpell* pSpell);
	CSpell* AddBargainPermanent();

	BOOL IsBargained(const CAbilityAction* pAction) const;
	BOOL WasBargained() const { return m_bBargained; }

	const CCardFilter* GetFilter() const { return &m_Filter; }

protected:
	bool BeforeMainResolution(CAbilityAction* pAction);
	bool BeforeBargainResolution(CAbilityAction* pAction);

	CCard* m_pCard;
	CCardFilter m_Filter;
	std::vector<const CAbility*> m_BargainSpells;
	BOOL m_bBargained;
};

class CWoeRestlessLandBase : public CNonbasicLandCard
{
protected:
	CWoeRestlessLandBase(CGame* pGame, LPCTSTR strName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2, LPCTSTR strAnimateCost,
		LPCTSTR strToken, UINT uTokenID);

	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
};

class CLciCraftSupport
{
public:
	CLciCraftSupport(CCard* pCard);

	void AddCraft(LPCTSTR strCost, CardComparer* pMaterialComparer, int nMaterials, LPCTSTR strBackName, LPCTSTR strText);
	const CCountedCardContainer_& GetMaterials() const { return m_Materials; }

protected:
	bool BeforeCraft(CAbilityAction* pAction);

	CCard* m_pCard;
	CString m_strBackName;
	std::auto_ptr<CCardFilter> m_apBattlefieldFilter;
	std::auto_ptr<CCardFilter> m_apGraveyardFilter;
	std::vector<std::pair<CAbility*, int> > m_Variants;	// (ability, materials from the battlefield)
	int m_nMaterials;
	CCountedCardContainer_ m_Materials;
};

class CLciEquipmentBase : public CInPlaySpellCard
{
protected:
	CLciEquipmentBase(CGame* pGame, LPCTSTR strCardName, CardType cardType, UINT nID, LPCTSTR strCostText);

	// The creature this Equipment is attached to (NULL if none)
	CCreatureCard* GetEquippedCreature();

	bool SetEquippedAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
		AttackSubject attacked) const;

	// "{cost}, {T} the equipped creature": a tap cost with this filter (the equipped creature taps as the ability's cost)
	CCardFilter m_EquippedFilter;
};

// Comparers (from CardLostCavernsOfIxalan.h and earlier modules)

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

// Comparers (from CardPhyrexiaAllWillBeOne.h)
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

// Comparers (from CardMarchOfTheMachine.h)
//
// The enchanted creature's controller has N or more cards in their graveyard (Disturbing Conversion)
struct MomControllerGraveyardAtLeastComparer : public CardComparer
{
	MomControllerGraveyardAtLeastComparer(int nCount) : m_nCount(nCount) {}

	virtual bool operator()(const CCard* pCard) const
	{
		CPlayer* pController = pCard->GetController();
		return pController && pController->GetZoneById(ZoneId::Graveyard)->GetSize() >= m_nCount;
	}

	virtual MomControllerGraveyardAtLeastComparer* Clone() const
	{
		return new MomControllerGraveyardAtLeastComparer(m_nCount);
	}

protected:
	int m_nCount;
};

//
// The card is exactly two colors (Invasion of Ravnica, Guildpact Paragon)
struct MomExactlyTwoColorsComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		CardType colors[] = { CardType::White, CardType::Blue, CardType::Black, CardType::Red, CardType::Green };
		int nCount = 0;
		for (int i = 0; i < 5; ++i)
			if ((pCard->GetCardType() & colors[i]).Any())
				++nCount;
		return nCount == 2;
	}

	virtual MomExactlyTwoColorsComparer* Clone() const
	{
		return new MomExactlyTwoColorsComparer();
	}
};

// The controller of pSource controls at least N other enchantments (Ephara, Ever-Sheltering)
struct MomOtherEnchantmentsComparer : public CardComparer
{
	MomOtherEnchantmentsComparer(const CCard* pSource, int nCount) : m_pSource(pSource), m_nCount(nCount) {}

	virtual bool operator()(const CCard* pCard) const
	{
		CPlayer* pController = m_pSource->GetController();
		if (!pController)
			return false;
		CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
		int nCount = 0;
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (pBattlefield->GetAt(i) != m_pSource && (pBattlefield->GetAt(i)->GetCardType() & CardType::_Enchantment).Any())
				++nCount;
		return nCount >= m_nCount;
	}

	virtual MomOtherEnchantmentsComparer* Clone() const
	{
		return new MomOtherEnchantmentsComparer(m_pSource, m_nCount);
	}

protected:
	const CCard* m_pSource;
	int m_nCount;
};

//
// A land or a double-faced card (Overgrown Pest, Invasion of Pyrulea): the transforming double-faced cards, the Sieges and the modal
// double-faced cards the engine knows
struct MomLandOrDoubleFacedComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		CCard* pNonConst = const_cast<CCard*>(pCard);
		return (pCard->GetCardType() & CardType::_Land).Any() || dynamic_cast<CDoubleFacedCreatureCard*>(pNonConst) != NULL ||
			dynamic_cast<CMomSiegeBase*>(pNonConst) != NULL || pCard->IsDoubleNamed();
	}

	virtual MomLandOrDoubleFacedComparer* Clone() const
	{
		return new MomLandOrDoubleFacedComparer();
	}
};

//
// An opponent of pSource's controller has N or more cards in their graveyard (Tenured Oilcaster, Sheoldred)
struct MomOpponentGraveyardAtLeastComparer : public CardComparer
{
	MomOpponentGraveyardAtLeastComparer(const CCard* pSource, int nCount) : m_pSource(pSource), m_nCount(nCount) {}

	virtual bool operator()(const CCard* pCard) const
	{
		CPlayer* pController = m_pSource->GetController();
		CGame* pGame = m_pSource->GetGame();
		if (!pController || !pGame)
			return false;
		for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
		{
			CPlayer* pPlayer = pGame->GetPlayer(ip);
			if (pPlayer != pController && pPlayer->GetZoneById(ZoneId::Graveyard)->GetSize() >= m_nCount)
				return true;
		}
		return false;
	}

	virtual MomOpponentGraveyardAtLeastComparer* Clone() const
	{
		return new MomOpponentGraveyardAtLeastComparer(m_pSource, m_nCount);
	}

protected:
	const CCard* m_pSource;
	int m_nCount;
};
// Comparers (from CardWildsOfEldraine.h)
// Celebration (Wilds of Eldraine): two or more nonland permanents entered the battlefield under the controller of pSource this turn
// (CPlayer::HasCelebration, counted in the core as Revolt). For static abilities.
struct WoeCelebrationComparer : public CardComparer
{
	WoeCelebrationComparer(const CCard* pSource) : m_pSource(pSource) {}

	virtual bool operator()(const CCard* pCard) const
	{
		CPlayer* pController = m_pSource->GetController();
		return pController && pController->HasCelebration() == TRUE;
	}

	virtual WoeCelebrationComparer* Clone() const
	{
		return new WoeCelebrationComparer(m_pSource);
	}

protected:
	const CCard* m_pSource;
};

//
// A card that has an Adventure (Edgewall Inn)
struct WoeAdventureCardComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return CAdventureSupport::Find(pCard) != NULL;
	}

	virtual WoeAdventureCardComparer* Clone() const
	{
		return new WoeAdventureCardComparer;
	}
};

//
// An enchanted creature (A Tale for the Ages, Lord Skitter's Blessing)
struct WoeEnchantedCreatureComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return pCard->GetCardType().IsCreature() && pCard->GetEnchantCount() > 0;
	}

	virtual WoeEnchantedCreatureComparer* Clone() const
	{
		return new WoeEnchantedCreatureComparer;
	}
};

//
// pSource's owner owns a card in exile that has an Adventure (Howling Galefang)
struct WoeAdventureInExileComparer : public CardComparer
{
	WoeAdventureInExileComparer(const CCard* pSource) : m_pSource(pSource) {}

	virtual bool operator()(const CCard* pCard) const
	{
		CPlayer* pOwner = m_pSource->GetOwner();
		if (!pOwner)
			return false;
		CZone* pExile = pOwner->GetZoneById(ZoneId::Exile);
		for (int i = 0; i < pExile->GetSize(); ++i)
			if (pExile->GetAt(i)->GetOwner() == pOwner && CAdventureSupport::Find(pExile->GetAt(i)))
				return true;
		return false;
	}

	virtual WoeAdventureInExileComparer* Clone() const
	{
		return new WoeAdventureInExileComparer(m_pSource);
	}

protected:
	const CCard* m_pSource;
};

//
// The card is the source and it's its controller's turn (Ratcatcher Trainee)
struct WoeSelfYourTurnComparer : public CardComparer
{
	WoeSelfYourTurnComparer(const CCard* pSource) : m_pSource(pSource) {}

	virtual bool operator()(const CCard* pCard) const
	{
		return pCard == m_pSource && m_pSource->GetController() && m_pSource->GetGame()->GetActivePlayer() == m_pSource->GetController();
	}

	virtual WoeSelfYourTurnComparer* Clone() const
	{
		return new WoeSelfYourTurnComparer(m_pSource);
	}

protected:
	const CCard* m_pSource;
};

//
// The blocker's power is greater than or equal to the source creature's power (Elusive Otter: "Creatures with power less than this
// creature's power can't block it")
struct WoeNotLesserPowerComparer : public CardComparer
{
	WoeNotLesserPowerComparer(const CCard* pSource) : m_pSource(pSource) {}

	virtual bool operator()(const CCard* pCard) const
	{
		const CCreatureCard* pBlocker = dynamic_cast<const CCreatureCard*>(pCard);
		const CCreatureCard* pSource = dynamic_cast<const CCreatureCard*>(m_pSource);
		if (!pBlocker || !pSource)
			return true;
		return (int)pBlocker->GetPower() >= (int)pSource->GetPower();
	}

	virtual WoeNotLesserPowerComparer* Clone() const
	{
		return new WoeNotLesserPowerComparer(m_pSource);
	}

protected:
	const CCard* m_pSource;
};

//
// The card is an Aura attached to pCreature (Faunsbane Troll: "Sacrifice an Aura attached to this creature")
struct WoeAuraAttachedToComparer : public CardComparer
{
	WoeAuraAttachedToComparer(const CCard* pCreature) : m_pCreature(pCreature) {}

	virtual bool operator()(const CCard* pCard) const
	{
		CCard* pAura = const_cast<CCard*>(pCard);
		for (int i = 0; i < pAura->GetAbilityCount(); ++i)
		{
			CEnchant* pEnchant = dynamic_cast<CEnchant*>(pAura->GetAbility(i));
			if (pEnchant && pEnchant->GetEnchantedOnCard() == m_pCreature)
				return true;
		}
		return false;
	}

	virtual WoeAuraAttachedToComparer* Clone() const
	{
		return new WoeAuraAttachedToComparer(m_pCreature);
	}

protected:
	const CCard* m_pCreature;
};
// Comparers (from CardLostCavernsOfIxalan.h)
//
// A permanent with N or more counters of any kind (Warden of the Inner Sky)
struct LciCountersAtLeastComparer : public CardComparer
{
	LciCountersAtLeastComparer(int nCount) : m_nCount(nCount) {}

	virtual bool operator()(const CCard* pCard) const
	{
		return const_cast<CCard*>(pCard)->GetCounterContainer()->GetTotalCount() >= m_nCount;
	}

	virtual LciCountersAtLeastComparer* Clone() const
	{
		return new LciCountersAtLeastComparer(m_nCount);
	}

protected:
	int m_nCount;
};

//
// The controller of the card has fewer than nCount permanent cards in their graveyard (The Ancient One)
struct LciGraveyardBelowComparer : public CardComparer
{
	LciGraveyardBelowComparer(int nCount) : m_nCount(nCount) {}

	virtual bool operator()(const CCard* pCard) const
	{
		CPlayer* pController = pCard->GetController();
		if (!pController)
			return false;
		CardTypeComparer instantOrSorcery(CardType::Instant | CardType::Sorcery, false);
		CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
		int n = 0;
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
			if (!instantOrSorcery(pGraveyard->GetAt(i)))
				++n;
		return n < m_nCount;
	}

	virtual LciGraveyardBelowComparer* Clone() const
	{
		return new LciGraveyardBelowComparer(m_nCount);
	}

protected:
	int m_nCount;
};

//____________________________________________________________________________
//
// Surveil lands: "({T}: Add {C1} or {C2}.) This land enters tapped. When this land enters, surveil 1."
class CMkmSurveilLandBase : public CDmuDualBase
{
protected:
	CMkmSurveilLandBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landTypes, LPCTSTR strMana1, LPCTSTR strMana2);

	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCommercialDistrictCard : public CMkmSurveilLandBase
{
	DECLARE_CARD_CSTOR(CCommercialDistrictCard);
};

//____________________________________________________________________________
//
class CElegantParlorCard : public CMkmSurveilLandBase
{
	DECLARE_CARD_CSTOR(CElegantParlorCard);
};

//____________________________________________________________________________
//
class CHedgeMazeCard : public CMkmSurveilLandBase
{
	DECLARE_CARD_CSTOR(CHedgeMazeCard);
};

//____________________________________________________________________________
//
class CLushPorticoCard : public CMkmSurveilLandBase
{
	DECLARE_CARD_CSTOR(CLushPorticoCard);
};

//____________________________________________________________________________
//
class CMeticulousArchiveCard : public CMkmSurveilLandBase
{
	DECLARE_CARD_CSTOR(CMeticulousArchiveCard);
};

//____________________________________________________________________________
//
class CRaucousTheaterCard : public CMkmSurveilLandBase
{
	DECLARE_CARD_CSTOR(CRaucousTheaterCard);
};

//____________________________________________________________________________
//
class CShadowyBackstreetCard : public CMkmSurveilLandBase
{
	DECLARE_CARD_CSTOR(CShadowyBackstreetCard);
};

//____________________________________________________________________________
//
class CThunderingFallsCard : public CMkmSurveilLandBase
{
	DECLARE_CARD_CSTOR(CThunderingFallsCard);
};

//____________________________________________________________________________
//
class CUndercitySewersCard : public CMkmSurveilLandBase
{
	DECLARE_CARD_CSTOR(CUndercitySewersCard);
};

//____________________________________________________________________________
//
class CUndergroundMortuaryCard : public CMkmSurveilLandBase
{
	DECLARE_CARD_CSTOR(CUndergroundMortuaryCard);
};

//____________________________________________________________________________
//
class CEscapeTunnelCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CEscapeTunnelCard);
};

//____________________________________________________________________________
//
class CPublicThoroughfareCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CPublicThoroughfareCard);

protected:
	bool BeforeTapOrSacrifice(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSceneoftheCrimeCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CSceneoftheCrimeCard);

protected:
	CCardFilter m_CreatureFilter;
};

//____________________________________________________________________________
//
class CKayaSpiritsJusticeCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CKayaSpiritsJusticeCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
	bool BeforeSpirit(CAbilityAction* pAction);
	bool BeforeExile(CAbilityAction* pAction);
	void OnExileSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
// Cases (Murders at Karlov Manor): "To solve - <condition>. (If unsolved, solve at the beginning of your end step.)"
// The solved designation is a counter (as the level of the Classes in Forgotten Realms): it's part of the game state and
// the Case loses it when it changes zones.
#define MKM_SOLVED_COUNTER	_T("solved counter")

class CMkmCaseBase : public CInPlaySpellCard
{
public:
	BOOL IsSolved() const;

protected:
	CMkmCaseBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost);

	// The "To solve" condition (checked at the beginning of your end step and again on resolution)
	virtual BOOL CanSolve() const { return FALSE; }
	// Done when the Case becomes solved
	virtual void OnSolved() {}

	// "Solved - <static ability>": active only while the Case is solved
	void AddSolvedStatic(CEnchantment* pEnchantment);
	// "Solved - <activated ability>": activate only while the Case is solved
	void AddSolvedAbility(CAbility* pAbility);

	BOOL CanActivateSolved(BOOL bIncludeTricks);
	bool SetSolveContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeSolve(CAbilityAction* pAction);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	void UpdateStatics() const;

	std::vector<CEnchantment*> m_SolvedStatics;
};

// The card isn't one of these cards (Illicit Masquerade)
struct MkmNotInContainerComparer : public CardComparer
{
	MkmNotInContainerComparer(const CCountedCardContainer_* pCards) : m_pCards(pCards) {}

	virtual bool operator()(const CCard* pCard) const
	{
		for (int i = 0; i < m_pCards->GetSize(); ++i)
			if (m_pCards->GetAt(i) == pCard)
				return false;
		return true;
	}

	virtual MkmNotInContainerComparer* Clone() const
	{
		return new MkmNotInContainerComparer(m_pCards);
	}

protected:
	const CCountedCardContainer_* m_pCards;
};

//____________________________________________________________________________
//
class CAirtightAlibiCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CAirtightAlibiCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAKillerAmongUsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CAKillerAmongUsCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
	bool BeforeReveal(CAbilityAction* pAction);
	void OnTypeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	int m_nChosen;	// 1 Human, 2 Merfolk, 3 Goblin (0: none)
};

//____________________________________________________________________________
//
class CBloodSpatterAnalysisCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBloodSpatterAnalysisCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeMill(CAbilityAction* pAction);

	CCardFilter m_CreatureCardFilter;
	mutable int m_nTurn;
	mutable int m_nStackSize;
	mutable int m_nTopActionID;
	mutable int m_nNode;
};

//____________________________________________________________________________
//
class CBuriedintheGardenCard : public CCard
{
	DECLARE_CARD_CSTOR(CBuriedintheGardenCard);

protected:
	counted_ptr<CAbility> CreateEnchantAbility(CCard* pEnchantedCard, CCard* pEnchantCard, ContextValue_& contextValue);
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CCaseoftheCrimsonPulseCard : public CMkmCaseBase
{
	DECLARE_CARD_CSTOR(CCaseoftheCrimsonPulseCard);

protected:
	virtual BOOL CanSolve() const;
	bool BeforeLoot(CAbilityAction* pAction);
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeWheel(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCaseoftheFilchedFalconCard : public CMkmCaseBase
{
	DECLARE_CARD_CSTOR(CCaseoftheFilchedFalconCard);

protected:
	virtual BOOL CanSolve() const;
	bool BeforeInvestigate(CAbilityAction* pAction);
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCaseoftheGatewayExpressCard : public CMkmCaseBase
{
	DECLARE_CARD_CSTOR(CCaseoftheGatewayExpressCard);

protected:
	virtual BOOL CanSolve() const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCaseoftheGorgonsKissCard : public CMkmCaseBase
{
	DECLARE_CARD_CSTOR(CCaseoftheGorgonsKissCard);

protected:
	virtual BOOL CanSolve() const;
	virtual void OnSolved();
	bool BeforeDestroy(CAbilityAction* pAction);
	bool SetGraveyardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	mutable int m_nTurn;
	mutable int m_nCount;
};

//____________________________________________________________________________
//
class CCaseoftheLockedHothouseCard : public CMkmCaseBase
{
	DECLARE_CARD_CSTOR(CCaseoftheLockedHothouseCard);

protected:
	virtual BOOL CanSolve() const;
};

//____________________________________________________________________________
//
class CCaseofthePilferedProofCard : public CMkmCaseBase
{
	DECLARE_CARD_CSTOR(CCaseofthePilferedProofCard);

protected:
	virtual BOOL CanSolve() const;
	bool SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetFaceUpContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCaseoftheRansackedLabCard : public CMkmCaseBase
{
	DECLARE_CARD_CSTOR(CCaseoftheRansackedLabCard);

protected:
	virtual BOOL CanSolve() const;
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCaseoftheShatteredPactCard : public CMkmCaseBase
{
	DECLARE_CARD_CSTOR(CCaseoftheShatteredPactCard);

protected:
	virtual BOOL CanSolve() const;
	bool BeforeSearch(CAbilityAction* pAction);
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCaseoftheStashedSkeletonCard : public CMkmCaseBase
{
	DECLARE_CARD_CSTOR(CCaseoftheStashedSkeletonCard);

protected:
	virtual BOOL CanSolve() const;
	bool BeforeToken(CAbilityAction* pAction);
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCaseoftheTrampledGardenCard : public CMkmCaseBase
{
	DECLARE_CARD_CSTOR(CCaseoftheTrampledGardenCard);

protected:
	virtual BOOL CanSolve() const;
	bool BeforeCounters(CAbilityAction* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeTrample(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCaseoftheUneatenFeastCard : public CMkmCaseBase
{
	DECLARE_CARD_CSTOR(CCaseoftheUneatenFeastCard);

protected:
	virtual BOOL CanSolve() const;
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChalkOutlineCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CChalkOutlineCard);

protected:
	bool SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeToken(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nStackSize;
	mutable int m_nTopActionID;
	mutable int m_nNode;
};

//____________________________________________________________________________
//
class CConnectingtheDotsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CConnectingtheDotsCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CConvenientTargetCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CConvenientTargetCard);

protected:
	bool BeforeSuspect(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCuriousInquiryCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CCuriousInquiryCard);

protected:
	bool BeforeInvestigate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDramaticAccusationCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CDramaticAccusationCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
	bool BeforeShuffle(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDueDiligenceCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CDueDiligenceCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFaeFlightCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CFaeFlightCard);

protected:
	bool BeforeHexproof(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIllicitMasqueradeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CIllicitMasqueradeCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Impostors;	// the creatures that got an impostor counter from this enchantment
};

//____________________________________________________________________________
//
class CInsidiousRootsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CInsidiousRootsCard);

protected:
	counted_ptr<CAbility> CreateAbility1(CCard* pCard);
	counted_ptr<CAbility> CreateAbility2(CCard* pCard);
	counted_ptr<CAbility> CreateAbility3(CCard* pCard);
	counted_ptr<CAbility> CreateAbility4(CCard* pCard);
	counted_ptr<CAbility> CreateAbility5(CCard* pCard);
	bool SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforePlant(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nStackSize;
	mutable int m_nTopActionID;
	mutable int m_nNode;
};

//____________________________________________________________________________
//
class CLeylineoftheGuildpactCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CLeylineoftheGuildpactCard);

protected:
	counted_ptr<CAbility> CreateAbility1(CCard* pCard);
	counted_ptr<CAbility> CreateAbility2(CCard* pCard);
	counted_ptr<CAbility> CreateAbility3(CCard* pCard);
	counted_ptr<CAbility> CreateAbility4(CCard* pCard);
	counted_ptr<CAbility> CreateAbility5(CCard* pCard);
};

//____________________________________________________________________________
//
class CLostintheMazeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CLostintheMazeCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeTap(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CMakeshiftBindingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMakeshiftBindingCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CProftsEideticMemoryCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CProftsEideticMemoryCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSoulEnervationCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSoulEnervationCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
	bool SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDrain(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nStackSize;
	mutable int m_nTopActionID;
	mutable int m_nNode;
};

//____________________________________________________________________________
//
class CUndergrowthReconCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CUndergrowthReconCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWarleadersCallCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CWarleadersCallCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// "During your turn" for the equipped creature (Knife): the controller of the Equipment is the active player
struct MkmEquipmentYourTurnComparer : public CardComparer
{
	MkmEquipmentYourTurnComparer(const CCard* pEquipment) : m_pEquipment(pEquipment) {}

	virtual bool operator()(const CCard* pCard) const
	{
		return m_pEquipment->GetController() && m_pEquipment->GetGame()->GetActivePlayer() == m_pEquipment->GetController();
	}

	virtual MkmEquipmentYourTurnComparer* Clone() const
	{
		return new MkmEquipmentYourTurnComparer(m_pEquipment);
	}

protected:
	const CCard* m_pEquipment;
};

// Clue Equipment (Candlestick, Knife, Lead Pipe, Rope, Wrench): "{2}, Sacrifice this Equipment: Draw a card."
class CMkmClueEquipmentBase : public CLciEquipmentBase
{
protected:
	CMkmClueEquipmentBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCostText);
};

//____________________________________________________________________________
//
class CCandlestickCard : public CMkmClueEquipmentBase
{
	DECLARE_CARD_CSTOR(CCandlestickCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCryptexCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCryptexCard);

protected:
	bool BeforeUnlock(CAbilityAction* pAction);
	BOOL CanSacrifice(BOOL bIncludeTricks);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCrypticCoatCard : public CLciEquipmentBase
{
	DECLARE_CARD_CSTOR(CCrypticCoatCard);

protected:
	BOOL CanEquip(BOOL bIncludeTricks) { return FALSE; }
	bool BeforeCloak(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDetectivesSatchelCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDetectivesSatchelCard);

protected:
	bool BeforeInvestigate(CAbilityAction* pAction);
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	BOOL CanCreate(BOOL bIncludeTricks);

	mutable int m_nSacrificeTurn;
};

//____________________________________________________________________________
//
class CKnifeCard : public CMkmClueEquipmentBase
{
	DECLARE_CARD_CSTOR(CKnifeCard);
};

//____________________________________________________________________________
//
class CKrovodHaunchCard : public CLciEquipmentBase
{
	DECLARE_CARD_CSTOR(CKrovodHaunchCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
	bool BeforeDogs(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLeadPipeCard : public CMkmClueEquipmentBase
{
	DECLARE_CARD_CSTOR(CLeadPipeCard);

protected:
	counted_ptr<CAbility> CreateDiesAbility(CCard* pCard);
	bool BeforeLoseLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMagnifyingGlassCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMagnifyingGlassCard);

protected:
	bool BeforeInvestigate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPolygraphOrbCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CPolygraphOrbCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	bool BeforeInterrogate(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CCardFilter m_CreatureFilter;
};

//____________________________________________________________________________
//
class CRopeCard : public CMkmClueEquipmentBase
{
	DECLARE_CARD_CSTOR(CRopeCard);
};

//____________________________________________________________________________
//
class CThinkingCapCard : public CLciEquipmentBase
{
	DECLARE_CARD_CSTOR(CThinkingCapCard);
};

//____________________________________________________________________________
//
class CWrenchCard : public CMkmClueEquipmentBase
{
	DECLARE_CARD_CSTOR(CWrenchCard);

protected:
	counted_ptr<CAbility> CreateTapAbility(CCard* pCard);
};

//____________________________________________________________________________
//
class CAnalyzethePollenCard : public CCard
{
	DECLARE_CARD_CSTOR(CAnalyzethePollenCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_CreatureOrLandFilter;
};

//____________________________________________________________________________
//
class CAnzragsRampageCard : public CCard
{
	DECLARE_CARD_CSTOR(CAnzragsRampageCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	bool SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	mutable int m_nTurn;
	mutable int m_nArtifacts;
	CCardFilter m_CreatureFilter;
};

//____________________________________________________________________________
//
class CAudiencewithTrostaniCard : public CCard
{
	DECLARE_CARD_CSTOR(CAudiencewithTrostaniCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBiteDownonCrimeCard : public CCard
{
	DECLARE_CARD_CSTOR(CBiteDownonCrimeCard);

protected:
	bool BeforeBite(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBreakOutCard : public CCard
{
	DECLARE_CARD_CSTOR(CBreakOutCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CCardFilter m_CreatureFilter;
};

//____________________________________________________________________________
//
class CCallaSurpriseWitnessCard : public CCard
{
	DECLARE_CARD_CSTOR(CCallaSurpriseWitnessCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCeaseDesistCard : public CCard
{
	DECLARE_CARD_CSTOR(CCeaseDesistCard);

protected:
	bool BeforeCease(CAbilityAction* pAction);
	bool BeforeDesist(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCerebralConfiscationCard : public CCard
{
	DECLARE_CARD_CSTOR(CCerebralConfiscationCard);

protected:
	CCardFilter m_NonlandFilter;
};

//____________________________________________________________________________
//
class CDeadlyComplicationCard : public CCard
{
	DECLARE_CARD_CSTOR(CDeadlyComplicationCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeBoth(CAbilityAction* pAction);
	void PutCounter(CCard* pCreature, CPlayer* pController);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CDeadlyCoverUpCard : public CCard
{
	DECLARE_CARD_CSTOR(CDeadlyCoverUpCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CDoppelgangCard : public CCard
{
	DECLARE_CARD_CSTOR(CDoppelgangCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExtractaConfessionCard : public CCard
{
	DECLARE_CARD_CSTOR(CExtractaConfessionCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFlotsamJetsamCard : public CCard
{
	DECLARE_CARD_CSTOR(CFlotsamJetsamCard);

protected:
	bool BeforeFlotsam(CAbilityAction* pAction);
	bool BeforeJetsam(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFussBotherCard : public CCard
{
	DECLARE_CARD_CSTOR(CFussBotherCard);

protected:
	bool BeforeFuss(CAbilityAction* pAction);
	bool BeforeBother(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHardHittingQuestionCard : public CCard
{
	DECLARE_CARD_CSTOR(CHardHittingQuestionCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHideinPlainSightCard : public CCard
{
	DECLARE_CARD_CSTOR(CHideinPlainSightCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CHustleBustleCard : public CCard
{
	DECLARE_CARD_CSTOR(CHustleBustleCard);

protected:
	bool BeforeHustle(CAbilityAction* pAction);
	bool BeforeBustle(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CIllTimedExplosionCard : public CCard
{
	DECLARE_CARD_CSTOR(CIllTimedExplosionCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CMacabreReconstructionCard : public CCard
{
	DECLARE_CARD_CSTOR(CMacabreReconstructionCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	bool SetCreatureContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	BOOL CanReduce(BOOL bIncludeTricks);
	BOOL CantReduce(BOOL bIncludeTricks);

	mutable int m_nCreatureTurn;
};

//____________________________________________________________________________
//
class CNoWitnessesCard : public CCard
{
	DECLARE_CARD_CSTOR(CNoWitnessesCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPickYourPoisonCard : public CCard
{
	DECLARE_CARD_CSTOR(CPickYourPoisonCard);

protected:
	bool BeforeArtifact(CAbilityAction* pAction);
	bool BeforeEnchantment(CAbilityAction* pAction);
	bool BeforeFlying(CAbilityAction* pAction);

	CCardFilter m_ArtifactFilter;
	CCardFilter m_EnchantmentFilter;
	CCardFilter m_FlyingFilter;
};

//____________________________________________________________________________
//
class CPushPullCard : public CCard
{
	DECLARE_CARD_CSTOR(CPushPullCard);

protected:
	bool BeforePull(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSlimeAgainstHumanityCard : public CCard
{
	DECLARE_CARD_CSTOR(CSlimeAgainstHumanityCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSoulSearchCard : public CCard
{
	DECLARE_CARD_CSTOR(CSoulSearchCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSuspiciousDetonationCard : public CCard
{
	DECLARE_CARD_CSTOR(CSuspiciousDetonationCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	BOOL CanReduce(BOOL bIncludeTricks);
	BOOL CantReduce(BOOL bIncludeTricks);

	mutable int m_nSacrificeTurn;
};

//____________________________________________________________________________
//
class CTheyWentThisWayCard : public CCard
{
	DECLARE_CARD_CSTOR(CTheyWentThisWayCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTorchtheWitnessCard : public CCard
{
	DECLARE_CARD_CSTOR(CTorchtheWitnessCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWorldsoulsRageCard : public CCard
{
	DECLARE_CARD_CSTOR(CWorldsoulsRageCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// A face-down permanent: morph, disguise or cloak (Expose the Culprit)
struct MkmFaceDownComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return CCloakSupport::IsFaceDown(pCard) ? true : false;
	}

	virtual MkmFaceDownComparer* Clone() const
	{
		return new MkmFaceDownComparer;
	}
};

// The card is one of these cards, noted on the turn *pTurn, and it's that turn (Treacherous Greed)
struct MkmInContainerThisTurnComparer : public CardComparer
{
	MkmInContainerThisTurnComparer(const CCountedCardContainer_* pCards, const int* pTurn) : m_pCards(pCards), m_pTurn(pTurn) {}

	virtual bool operator()(const CCard* pCard) const
	{
		if (!pCard->GetGame() || pCard->GetGame()->GetGameTurnNumber() != *m_pTurn)
			return false;
		for (int i = 0; i < m_pCards->GetSize(); ++i)
			if (m_pCards->GetAt(i) == pCard)
				return true;
		return false;
	}

	virtual MkmInContainerThisTurnComparer* Clone() const
	{
		return new MkmInContainerThisTurnComparer(m_pCards, m_pTurn);
	}

protected:
	const CCountedCardContainer_* m_pCards;
	const int* m_pTurn;
};

//____________________________________________________________________________
//
class CArchdruidsCharmCard : public CCard
{
	DECLARE_CARD_CSTOR(CArchdruidsCharmCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool BeforeBite(CAbilityAction* pAction);

	CCardFilter m_CreatureOrLandFilter;
};

//____________________________________________________________________________
//
class CAuspiciousArrivalCard : public CCard
{
	DECLARE_CARD_CSTOR(CAuspiciousArrivalCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBehindtheMaskCard : public CCard
{
	DECLARE_CARD_CSTOR(CBehindtheMaskCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCaughtRedHandedCard : public CCard
{
	DECLARE_CARD_CSTOR(CCaughtRedHandedCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDeduceCard : public CCard
{
	DECLARE_CARD_CSTOR(CDeduceCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDemandAnswersCard : public CCard
{
	DECLARE_CARD_CSTOR(CDemandAnswersCard);
};

//____________________________________________________________________________
//
class CDragtheCanalCard : public CCard
{
	DECLARE_CARD_CSTOR(CDragtheCanalCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	mutable int m_nDiedTurn;
};

//____________________________________________________________________________
//
class CEliminatetheImpossibleCard : public CCard
{
	DECLARE_CARD_CSTOR(CEliminatetheImpossibleCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExposetheCulpritCard : public CCard
{
	DECLARE_CARD_CSTOR(CExposetheCulpritCard);

protected:
	bool BeforeTurnFaceUp(CAbilityAction* pAction);
	bool BeforeCloak(CAbilityAction* pAction);
	bool BeforeBoth(CAbilityAction* pAction);
	void RequestCloak(CPlayer* pController);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CFanaticalStrengthCard : public CCard
{
	DECLARE_CARD_CSTOR(CFanaticalStrengthCard);
};

//____________________________________________________________________________
//
class CFeloniousRageCard : public CCard
{
	DECLARE_CARD_CSTOR(CFeloniousRageCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDetective(CAbilityAction* pAction);

	CCard* m_pTarget;	// the creature, until the end of the turn m_nTurn
	int m_nTurn;
	CPlayer* m_pController;
};

//____________________________________________________________________________
//
class CGalvanizeCard : public CCard
{
	DECLARE_CARD_CSTOR(CGalvanizeCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGetaLegUpCard : public CCard
{
	DECLARE_CARD_CSTOR(CGetaLegUpCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIntrudeontheMindCard : public CCard
{
	DECLARE_CARD_CSTOR(CIntrudeontheMindCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CCountedCardContainer_ m_Pile1;
	CCountedCardContainer_ m_Pile2;
};

//____________________________________________________________________________
//
class CItDoesntAddUpCard : public CCard
{
	DECLARE_CARD_CSTOR(CItDoesntAddUpCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLongGoodbyeCard : public CCard
{
	DECLARE_CARD_CSTOR(CLongGoodbyeCard);
};

//____________________________________________________________________________
//
class CMakeYourMoveCard : public CCard
{
	DECLARE_CARD_CSTOR(CMakeYourMoveCard);
};

//____________________________________________________________________________
//
class CNoMoreLiesCard : public CCard
{
	DECLARE_CARD_CSTOR(CNoMoreLiesCard);
};

//____________________________________________________________________________
//
class CNotonMyWatchCard : public CCard
{
	DECLARE_CARD_CSTOR(CNotonMyWatchCard);
};

//____________________________________________________________________________
//
class COfficiousInterrogationCard : public CCard
{
	DECLARE_CARD_CSTOR(COfficiousInterrogationCard);

protected:
	bool BeforeOne(CAbilityAction* pAction);
	bool BeforeAll(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COntheJobCard : public CCard
{
	DECLARE_CARD_CSTOR(COntheJobCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COutColdCard : public CCard
{
	DECLARE_CARD_CSTOR(COutColdCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPresumedDeadCard : public CCard
{
	DECLARE_CARD_CSTOR(CPresumedDeadCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CCard* m_pTarget;	// the creature that gained the ability, until the end of the turn m_nTurn
	int m_nTurn;
};

//____________________________________________________________________________
//
class CReasonableDoubtCard : public CCard
{
	DECLARE_CARD_CSTOR(CReasonableDoubtCard);
};

//____________________________________________________________________________
//
class CSlicefromtheShadowsCard : public CCard
{
	DECLARE_CARD_CSTOR(CSlicefromtheShadowsCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSuddenSetbackCard : public CCard
{
	DECLARE_CARD_CSTOR(CSuddenSetbackCard);

protected:
	bool BeforePermanent(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CTheChaseIsOnCard : public CCard
{
	DECLARE_CARD_CSTOR(CTheChaseIsOnCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CToxinAnalysisCard : public CCard
{
	DECLARE_CARD_CSTOR(CToxinAnalysisCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTreacherousGreedCard : public CCard
{
	DECLARE_CARD_CSTOR(CTreacherousGreedCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	bool SetCreatureDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const;
	bool SetPlayerDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	void NoteDamage(CCard* pFromCard) const;

	mutable CCountedCardContainer_ m_Damagers;	// the creatures that dealt damage this turn (m_nTurn)
	mutable int m_nTurn;
	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CUnauthorizedExitCard : public CCard
{
	DECLARE_CARD_CSTOR(CUnauthorizedExitCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKyloxsVoltstriderCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CKyloxsVoltstriderCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CAbsolvingLammasuCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAbsolvingLammasuCard);

protected:
	bool BeforeUnsuspect(CAbilityAction* pAction);
	bool BeforeSuspect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAureliasVindicatorCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CAureliasVindicatorCard);
};

//____________________________________________________________________________
//
class CCaseFileAuditorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCaseFileAuditorCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	bool SetSolveContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
};

//____________________________________________________________________________
//
class CDefenestratedPhantomCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CDefenestratedPhantomCard);
};

//____________________________________________________________________________
//
class CEssenceofAntiquityCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CEssenceofAntiquityCard);

protected:
	bool BeforeHexproof(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CForumFamiliarCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CForumFamiliarCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGriffnautTrackerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGriffnautTrackerCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHaazdaVigilanteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHaazdaVigilanteCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInsideSourceCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CInsideSourceCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKarlovWatchdogCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKarlovWatchdogCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMarketwatchPhantomCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMarketwatchPhantomCard);

protected:
	bool SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeFlying(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMuseumNightwatchCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CMuseumNightwatchCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNeighborhoodGuardianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNeighborhoodGuardianCard);

protected:
	bool SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNoviceInspectorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNoviceInspectorCard);

protected:
	bool BeforeInvestigate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPerimeterEnforcerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CPerimeterEnforcerCard);

protected:
	bool SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetFaceUpContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSanctuaryWallCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSanctuaryWallCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSeasonedConsultantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSeasonedConsultantCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnyieldingGatekeeperCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CUnyieldingGatekeeperCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWojekInvestigatorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CWojekInvestigatorCard);

protected:
	int CountOpponentsWithMoreCards() const;
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeInvestigate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAftermathAnalystCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAftermathAnalystCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAxebaneFeroxCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAxebaneFeroxCard);

protected:
	void AddWardCost(CCost& cost, CCard* pWardCard, CPlayer* pPayer);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CGlintWeaverCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGlintWeaverCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
	void RequestCounter(CPlayer* pController, int nRemaining);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void GainGreatestToughness(CPlayer* pController);

	CSelectionSupport m_Selection;
	CCountedCardContainer_ m_Targets;
};

//____________________________________________________________________________
//
class CGreenbeltRadicalCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CGreenbeltRadicalCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLoxodonEavesdropperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLoxodonEavesdropperCard);

protected:
	bool BeforeInvestigate(CAbilityAction* pAction);
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforePump(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDraws;
};

//____________________________________________________________________________
//
class CNervousGardenerCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CNervousGardenerCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_LandFilter;
};

//____________________________________________________________________________
//
class CPompousGadaboutCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPompousGadaboutCard);

protected:
	CCardFilter m_BlockerFilter;
};

//____________________________________________________________________________
//
class CRubblebeltMaverickCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRubblebeltMaverickCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
	bool BeforeCounter(CAbilityAction* pAction);

	CCardFilter m_ThisCardFilter;
};

//____________________________________________________________________________
//
class CSampleCollectorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSampleCollectorCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSharpEyedRookieCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSharpEyedRookieCard);

protected:
	bool SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTopiaryPantherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTopiaryPantherCard);
};

//____________________________________________________________________________
//
class CTunnelTipsterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTunnelTipsterCard);

protected:
	bool SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);

	mutable int m_nTurn;	// the last turn a face-down creature entered under your control
};

//____________________________________________________________________________
//
class CVengefulCreeperCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CVengefulCreeperCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVituGhaziInspectorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVituGhaziInspectorCard);

protected:
	bool BeforeMainResolution(CAbilityAction* pAction);
	bool BeforeEvidenceResolution(CAbilityAction* pAction);
	bool SetEvidenceContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);

	BOOL m_bEvidence;	// the last cast of this card collected evidence
};

//____________________________________________________________________________
//
class CBolracClanBasherCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CBolracClanBasherCard);
};

//____________________________________________________________________________
//
class CCorneredCrookCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCorneredCrookCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCrimeNovelistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCrimeNovelistCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFranticScapegoatCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFranticScapegoatCard);

protected:
	bool BeforeSuspectSelf(CAbilityAction* pAction);
	bool SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSuspectOther(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFugitiveCodebreakerCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CFugitiveCodebreakerCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGearbaneOrangutanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGearbaneOrangutanCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CHarriedDronesmithCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHarriedDronesmithCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeThopter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIncineratoroftheGuiltyCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CIncineratoroftheGuiltyCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforeEvidence(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CInnocentBystanderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CInnocentBystanderCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const;
	bool BeforeInvestigate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKrenkoBaronofTinStreetCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKrenkoBaronofTinStreetCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
	bool BeforeGoblin(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKrenkosBuzzcrusherCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CKrenkosBuzzcrusherCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
	void RequestLand(CPlayer* pController, int nPlayer);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CLamplightPhoenixCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CLamplightPhoenixCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COffenderatLargeCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(COffenderatLargeCard);

protected:
	bool SetFaceUpEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPersonofInterestCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPersonofInterestCard);

protected:
	bool BeforeSuspect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPyrotechnicPerformerCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CPyrotechnicPerformerCard);

protected:
	bool SetFaceUpContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRecklessDetectiveCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRecklessDetectiveCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CRedHerringCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRedHerringCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRubblebeltBraggartCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRubblebeltBraggartCard);

protected:
	bool BeforeSuspect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVengefulTrackerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVengefulTrackerCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAgencyCoronerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAgencyCoronerCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable CCountedCardContainer_ m_Suspected;	// the suspected creatures of the controller that were sacrificed
	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CAlleyAssailantCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CAlleyAssailantCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBarbedServitorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBarbedServitorCard);

protected:
	bool BeforeSuspect(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const;
	bool BeforeLoseLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBasilicaStalkerCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CBasilicaStalkerCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CClandestineMeddlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CClandestineMeddlerCard);

protected:
	bool BeforeSuspect(CAbilityAction* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFesterleechCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFesterleechCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHomicideInvestigatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHomicideInvestigatorCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeInvestigate(CAbilityAction* pAction);

	mutable int m_nTurn;	// the last turn it triggered
};

//____________________________________________________________________________
//
class CHuntedBonebruteCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CHuntedBonebruteCard);

protected:
	bool SetFaceUpEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDogs(CAbilityAction* pAction);
	bool BeforeLoseLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLeeringOnlookerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CLeeringOnlookerCard);

protected:
	bool BeforeBats(CAbilityAction* pAction);

	CCardFilter m_ThisCardFilter;
};

//____________________________________________________________________________
//
class CMassacreGirlKnownKillerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMassacreGirlKnownKillerCard);
};

//____________________________________________________________________________
//
class CNightdrinkerMoroiiCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CNightdrinkerMoroiiCard);

protected:
	bool SetFaceUpEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeLoseLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPersuasiveInterrogatorsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPersuasiveInterrogatorsCard);

protected:
	bool BeforeInvestigate(CAbilityAction* pAction);
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforePoison(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRepeatOffenderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRepeatOffenderCard);

protected:
	bool BeforeSuspect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRotFarmMortipedeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRotFarmMortipedeCard);

protected:
	bool SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSlimyDualleechCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSlimyDualleechCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSnarlingGorehoundCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSnarlingGorehoundCard);

protected:
	bool SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUndercityEliminatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUndercityEliminatorCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnscrupulousAgentCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnscrupulousAgentCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVeinRipperCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CVeinRipperCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CAgencyOutfitterCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAgencyOutfitterCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBenthicCriminologistsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBenthicCriminologistsCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBubbleSmugglerCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CBubbleSmugglerCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CColdCaseCrackerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CColdCaseCrackerCard);

protected:
	bool BeforeInvestigate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCrimestopperSpriteCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CCrimestopperSpriteCard);

protected:
	bool BeforeMainResolution(CAbilityAction* pAction);
	bool BeforeEvidenceResolution(CAbilityAction* pAction);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeTap(CAbilityAction* pAction);

	BOOL m_bEvidence;					// the last cast of this card collected evidence
	mutable BOOL m_bEnteredWithEvidence;	// the last time it entered, it was cast with evidence
};

//____________________________________________________________________________
//
class CExitSpecialistCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CExitSpecialistCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_BlockerFilter;
};

//____________________________________________________________________________
//
class CForensicGadgeteerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CForensicGadgeteerCard);

protected:
	bool BeforeInvestigate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CForensicResearcherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CForensicResearcherCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFurtiveCourierCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFurtiveCourierCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeLoot(CAbilityAction* pAction);

	mutable int m_nSacrificeTurn;	// the last turn its controller sacrificed an artifact
};

//____________________________________________________________________________
//
class CHotshotInvestigatorsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHotshotInvestigatorsCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJadedAnalystCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJadedAnalystCard);

protected:
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeVigilance(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDraws;
};

//____________________________________________________________________________
//
class CLivingConundrumCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLivingConundrumCard);
};

//____________________________________________________________________________
//
class CMistwaySpyCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CMistwaySpyCard);

protected:
	bool BeforeFaceUp(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeInvestigate(CAbilityAction* pAction);

	int m_nTurn;	// the turn it was turned face up
};

//____________________________________________________________________________
//
class CProjektorInspectorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CProjektorInspectorCard);

protected:
	bool SetFaceUpContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const;
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSteamcoreScholarCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSteamcoreScholarCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CCardFilter m_DiscardFilter;
};

//____________________________________________________________________________
//
class CSurveillanceMonitorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSurveillanceMonitorCard);

protected:
	bool BeforeEvidence(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAgrusKosSpiritofJusticeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAgrusKosSpiritofJusticeCard);

protected:
	bool BeforeJustice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAlquistProftMasterSleuthCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAlquistProftMasterSleuthCard);

protected:
	bool BeforeInvestigate(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_ClueFilter;
};

//____________________________________________________________________________
//
class CAureliatheLawAboveCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAureliatheLawAboveCard);

protected:
	bool SetThreeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool SetFiveContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCrowdControlWardenCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CCrowdControlWardenCard);

protected:
	bool SetFaceUpEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCuriousCadaverCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CCuriousCadaverCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDogWalkerCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CDogWalkerCard);

protected:
	bool BeforeDogs(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEvidenceExaminerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEvidenceExaminerCard);

protected:
	bool BeforeEvidence(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEzrimAgencyChiefCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CEzrimAgencyChiefCard);

protected:
	bool BeforeInvestigate(CAbilityAction* pAction);
	bool BeforeVigilance(CAbilityAction* pAction);
	bool BeforeLifelink(CAbilityAction* pAction);
	bool BeforeHexproof(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFaerieSnoopCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CFaerieSnoopCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGadgetTechnicianCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CGadgetTechnicianCard);

protected:
	bool SetFaceUpEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeThopter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGleamingGeardrakeCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGleamingGeardrakeCard);

protected:
	bool BeforeInvestigate(CAbilityAction* pAction);
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGraniteWitnessCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CGraniteWitnessCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIzoniCenteroftheWebCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIzoniCenteroftheWebCard);

protected:
	bool BeforeSpiders(CAbilityAction* pAction);
	bool BeforeSurveil(CAbilityAction* pAction);

	CCardFilter m_TokenFilter;
};

//____________________________________________________________________________
//
class CKellanInquisitiveProdigyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKellanInquisitiveProdigyCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
	bool BeforeTail(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CKraulWhipcrackerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKraulWhipcrackerCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMeddlingYouthsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMeddlingYouthsCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeInvestigate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMelekReforgedResearcherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMelekReforgedResearcherCard);
};

//____________________________________________________________________________
//
class CNivMizzetGuildpactCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CNivMizzetGuildpactCard);

protected:
	bool BeforeGuildpact(CAbilityAction* pAction);

	CHexproofFromSupport m_HexproofFrom;
};

//____________________________________________________________________________
//
class CPrivateEyeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPrivateEyeCard);

protected:
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeUnblockable(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDraws;
};

//____________________________________________________________________________
//
class CRakdosPatronofChaosCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CRakdosPatronofChaosCard);

protected:
	bool BeforeChaos(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CRakishScoundrelCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CRakishScoundrelCard);

protected:
	bool SetFaceUpEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeIndestructible(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRiftburstHellionCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CRiftburstHellionCard);
};

//____________________________________________________________________________
//
class CRuneBrandJugglerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRuneBrandJugglerCard);

protected:
	bool BeforeSuspect(CAbilityAction* pAction);

	CCardFilter m_SuspectedFilter;
};

//____________________________________________________________________________
//
class CSanguineSaviorCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CSanguineSaviorCard);

protected:
	bool BeforeLifelink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShadyInformantCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CShadyInformantCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSumalaSentryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSumalaSentryCard);

protected:
	bool SetFaceUpContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const;
	bool BeforeCounters(CAbilityAction* pAction);

	mutable CCard* m_pFaceUp;
};

//____________________________________________________________________________
//
class CTeysaOpulentOligarchCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTeysaOpulentOligarchCard);

protected:
	bool BeforeInvestigate(CAbilityAction* pAction);
	bool SetClueContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSpirit(CAbilityAction* pAction);

	mutable int m_nLastTurn;
};

//____________________________________________________________________________
//
class CTinStreetGossipCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTinStreetGossipCard);
};

//____________________________________________________________________________
//
class CTolsimirMidnightsLightCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTolsimirMidnightsLightCard);

protected:
	bool BeforeVoja(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTomikWielderofLawCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTomikWielderofLawCard);

protected:
	BOOL ControlsPlaneswalkerForAffinity(BOOL bIncludeTricks);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTrostaniThreeWhispersCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTrostaniThreeWhispersCard);

protected:
	bool BeforeDeathtouch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUndercoverCrocodelfCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CUndercoverCrocodelfCard);

protected:
	bool BeforeInvestigate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVannifarEvolvedEnigmaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVannifarEvolvedEnigmaCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CVojaJawsoftheConclaveCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVojaJawsoftheConclaveCard);

protected:
	bool BeforeAttack(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CWispdrinkerVampireCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CWispdrinkerVampireCard);

protected:
	bool SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDrain(CAbilityAction* pAction);
	bool BeforeKeywords(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CYarusRoaroftheOldGodsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CYarusRoaroftheOldGodsCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nLastTurn;
};

//____________________________________________________________________________
//
class CGravestoneStriderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGravestoneStriderCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);

	CCardFilter m_ThisCardFilter;
};

//____________________________________________________________________________
//
class CLumberingLaundryCard : public CDisguiseCreatureCard
{
	DECLARE_CARD_CSTOR(CLumberingLaundryCard);
};

//____________________________________________________________________________
//
class CMagneticSnufflerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMagneticSnufflerCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSanitationAutomatonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSanitationAutomatonCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
