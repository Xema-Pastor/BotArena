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

// Comparers (from CardMurdersAtKarlovManor.h and earlier modules)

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
// Spree (Outlaws of Thunder Junction, rule 702.172): "Choose one or more additional costs." As the Commands (CStxCommandBase): one
// spell for each combination of modes, whose cost is the base cost plus the additional costs of its modes. A combination with
// one targeted mode is a CTargetSpell and with two or more a CDoubleTargetSpell (the first two targeted modes); the targets of a
// third targeted mode are chosen at resolution (ApplyModeWithoutTarget). Modes with the same target (SharesTargetWith: "target
// opponent" in every mode of Rush of Dread) share it.
class COtjSpreeBase : public CCard
{
protected:
	COtjSpreeBase(CGame* pGame, LPCTSTR strCardName, UINT nID, BOOL bInstant);

	// One spell for each combination of the nModes modes (2 to 4)
	void AddSpreeSpells(LPCTSTR strBaseCost, int nModes);

	// The additional mana cost of a mode (e.g. _T("2") BLACK_MANA_TEXT)
	virtual LPCTSTR GetModeCost(int nMode) const = 0;
	virtual LPCTSTR GetModeText(int nMode) const = 0;
	// A mode without targets
	virtual BOOL ModeHasTargets(int nMode) const { return TRUE; }
	// A mode that can't be chosen (not implemented)
	virtual BOOL ModeAvailable(int nMode) const { return TRUE; }
	// A targeted mode that uses the target of an earlier mode when both are chosen (-1: its own target)
	virtual int SharesTargetWith(int nMode) const { return -1; }
	// Targeted modes
	virtual CardComparer* NewModeComparer(int nMode) const { return new FalseCardComparer(); }
	virtual BOOL ModeTargetsPlayers(int nMode) const { return FALSE; }
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const {}
	// The effect of a mode (group: its targets, empty for a mode without targets)
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction) = 0;
	// A targeted mode whose targets weren't chosen when it was cast (the third targeted mode): chosen at resolution
	virtual void ApplyModeWithoutTarget(int nMode, CAbilityAction* pAction) {}

	bool BeforeModes(CAbilityAction* pAction);

	// The sum of mana costs: the generic parts are added, the other symbols are kept
	static CString SumManaCosts(const std::vector<CString>& costs);

	struct SpreeSpell
	{
		const CAbility* pSpell;
		int nMask;			// the chosen modes (bit nMode)
		int nTarget1;		// the mode that uses the first target group (-1: none)
		int nTarget2;		// the mode that uses the second target group (-1: none)
	};

	AbilityType m_AbilityType;
	std::vector<SpreeSpell> m_SpreeSpells;
};

//____________________________________________________________________________
//
// The Deserts of Outlaws of Thunder Junction that enter tapped and deal 1 damage to target opponent
class COtjDesertDualBase : public CDmuDualBase
{
protected:
	COtjDesertDualBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2);

	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAbradedBluffsCard : public COtjDesertDualBase
{
	DECLARE_CARD_CSTOR(CAbradedBluffsCard);
};

//____________________________________________________________________________
//
class CBristlingBackwoodsCard : public COtjDesertDualBase
{
	DECLARE_CARD_CSTOR(CBristlingBackwoodsCard);
};

//____________________________________________________________________________
//
class CCreosoteHeathCard : public COtjDesertDualBase
{
	DECLARE_CARD_CSTOR(CCreosoteHeathCard);
};

//____________________________________________________________________________
//
class CErodedCanyonCard : public COtjDesertDualBase
{
	DECLARE_CARD_CSTOR(CErodedCanyonCard);
};

//____________________________________________________________________________
//
class CFesteringGulchCard : public COtjDesertDualBase
{
	DECLARE_CARD_CSTOR(CFesteringGulchCard);
};

//____________________________________________________________________________
//
class CForlornFlatsCard : public COtjDesertDualBase
{
	DECLARE_CARD_CSTOR(CForlornFlatsCard);
};

//____________________________________________________________________________
//
class CJaggedBarrensCard : public COtjDesertDualBase
{
	DECLARE_CARD_CSTOR(CJaggedBarrensCard);
};

//____________________________________________________________________________
//
class CLonelyArroyoCard : public COtjDesertDualBase
{
	DECLARE_CARD_CSTOR(CLonelyArroyoCard);
};

//____________________________________________________________________________
//
class CLushOasisCard : public COtjDesertDualBase
{
	DECLARE_CARD_CSTOR(CLushOasisCard);
};

//____________________________________________________________________________
//
class CSouredSpringsCard : public COtjDesertDualBase
{
	DECLARE_CARD_CSTOR(CSouredSpringsCard);
};

//____________________________________________________________________________
//
class CAridArchwayCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CAridArchwayCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CBucolicRanchCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CBucolicRanchCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_MountFilter;
};

//____________________________________________________________________________
//
class CConduitPylonsCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CConduitPylonsCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMirageMesaCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CMirageMesaCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	BOOL IsWhite(BOOL bIncludeTricks) { return m_nColor == 0; }
	BOOL IsBlue(BOOL bIncludeTricks) { return m_nColor == 1; }
	BOOL IsBlack(BOOL bIncludeTricks) { return m_nColor == 2; }
	BOOL IsRed(BOOL bIncludeTricks) { return m_nColor == 3; }
	BOOL IsGreen(BOOL bIncludeTricks) { return m_nColor == 4; }

	CSelectionSupport m_Selection;
	int_ m_nColor;	// the chosen color (0 white to 4 green; -1 none)
};

//____________________________________________________________________________
//
class CSandstormVergeCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CSandstormVergeCard);

protected:
	bool BeforeCantBlock(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJaceReawakenedCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CJaceReawakenedCard);

protected:
	BOOL CanCast(BOOL bIncludeTricks);
	bool BeforeLoot(CAbilityAction* pAction);
	bool BeforePlot(CAbilityAction* pAction);
	void OnPlotSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class COkotheRingleaderCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(COkotheRingleaderCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeElk(CAbilityAction* pAction);
	bool BeforeCopies(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBanditsHaulCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBanditsHaulCard);

protected:
	bool BeforeLootCounter(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);

	int m_nCrimeTurn;
};

//____________________________________________________________________________
//
class CBoomBoxCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBoomBoxCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CGoldPanCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGoldPanCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLavaspurBootsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CLavaspurBootsCard);
};

//____________________________________________________________________________
//
class CThunderLassoCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CThunderLassoCard);

protected:
	bool BeforeAttach(CAbilityAction* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
		AttackSubject attacked) const;
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLuxuriousLocomotiveCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CLuxuriousLocomotiveCard);

protected:
	bool OnCrewed(CAbilityAction* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
		AttackSubject attacked) const;
	bool BeforeTreasures(CAbilityAction* pAction);

	CCrewSupport m_Crew;
	int m_nCrewTurn;		// the turn it was crewed
	int m_nCrewedCount;		// the creatures that crewed it that turn
};

//____________________________________________________________________________
//
class CMobileHomesteadCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMobileHomesteadCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
		AttackSubject attacked) const;
	bool BeforeLook(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CCrewSupport m_Crew;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CAnnieJoinsUpCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CAnnieJoinsUpCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAtKnifepointCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CAtKnifepointCard);

protected:
	bool BeforeMercenary(CAbilityAction* pAction);

	CDuringYourTurnSupport m_DuringYourTurn;
	int m_nCrimeTurn;
};

//____________________________________________________________________________
//
class CBrimstoneRoundupCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBrimstoneRoundupCard);

protected:
	bool SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeMercenary(CAbilityAction* pAction);

	CPlotSupport m_Plot;
};

//____________________________________________________________________________
//
class CDemonicRuckusCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CDemonicRuckusCard);
};

//____________________________________________________________________________
//
class CEmergentHauntingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CEmergentHauntingCard);

protected:
	bool SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeAnimate(CAbilityAction* pAction);
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFerocificationCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CFerocificationCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CHighNoonCard : public CCard
{
	DECLARE_CARD_CSTOR(CHighNoonCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIntimidationCampaignCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CIntimidationCampaignCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKellanJoinsUpCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CKellanJoinsUpCard);

protected:
	bool BeforePlot(CAbilityAction* pAction);
	void OnPlotSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeCounters(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CLassoedbytheLawCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CLassoedbytheLawCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeMercenary(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CMysticalTetherCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMysticalTetherCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CRakdosJoinsUpCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRakdosJoinsUpCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDamage(CAbilityAction* pAction);

	mutable int m_nDiedPower;	// the power of the legendary creature that died
};

//____________________________________________________________________________
//
class CRakishCrewCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRakishCrewCard);

protected:
	bool BeforeMercenary(CAbilityAction* pAction);
	bool SetOutlawDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CReachfortheSkyCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CReachfortheSkyCard);
};

//____________________________________________________________________________
//
class CStopColdCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CStopColdCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTinybonesJoinsUpCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTinybonesJoinsUpCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVraskaJoinsUpCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CVraskaJoinsUpCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAnotherRoundCard : public CCard
{
	DECLARE_CARD_CSTOR(CAnotherRoundCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CBadlandsRevivalCard : public CCard
{
	DECLARE_CARD_CSTOR(CBadlandsRevivalCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBindingNegotiationCard : public CCard
{
	DECLARE_CARD_CSTOR(CBindingNegotiationCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CDanceoftheTumbleweedsCard : public COtjSpreeBase
{
	DECLARE_CARD_CSTOR(CDanceoftheTumbleweedsCard);

protected:
	CCardFilter m_BasicOrDesertFilter;

	virtual LPCTSTR GetModeCost(int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual BOOL ModeHasTargets(int nMode) const { return FALSE; }
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEriettesLullabyCard : public CCard
{
	DECLARE_CARD_CSTOR(CEriettesLullabyCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFormaPosseCard : public CCard
{
	DECLARE_CARD_CSTOR(CFormaPosseCard);

protected:
	bool BeforeMercenaries(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFullSteamAheadCard : public CCard
{
	DECLARE_CARD_CSTOR(CFullSteamAheadCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHelltoPayCard : public CCard
{
	DECLARE_CARD_CSTOR(CHelltoPayCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHighwayRobberyCard : public CCard
{
	DECLARE_CARD_CSTOR(CHighwayRobberyCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CPlotSupport m_Plot;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CInsatiableAvariceCard : public COtjSpreeBase
{
	DECLARE_CARD_CSTOR(CInsatiableAvariceCard);

protected:
	virtual LPCTSTR GetModeCost(int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual BOOL ModeHasTargets(int nMode) const { return nMode == 1; }
	virtual BOOL ModeTargetsPlayers(int nMode) const { return TRUE; }
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJailbreakSchemeCard : public COtjSpreeBase
{
	DECLARE_CARD_CSTOR(CJailbreakSchemeCard);

protected:
	virtual LPCTSTR GetModeCost(int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual CardComparer* NewModeComparer(int nMode) const;
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CLivelyDirgeCard : public COtjSpreeBase
{
	DECLARE_CARD_CSTOR(CLivelyDirgeCard);

protected:
	virtual LPCTSTR GetModeCost(int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual BOOL ModeHasTargets(int nMode) const { return FALSE; }
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CMakeYourOwnLuckCard : public CCard
{
	DECLARE_CARD_CSTOR(CMakeYourOwnLuckCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CMaptheFrontierCard : public CCard
{
	DECLARE_CARD_CSTOR(CMaptheFrontierCard);

protected:
	CCardFilter m_BasicOrDesertFilter;

	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMournersSurpriseCard : public CCard
{
	DECLARE_CARD_CSTOR(CMournersSurpriseCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COneLastJobCard : public COtjSpreeBase
{
	DECLARE_CARD_CSTOR(COneLastJobCard);

protected:
	virtual LPCTSTR GetModeCost(int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual BOOL ModeAvailable(int nMode) const { return nMode != 2; }
	virtual CardComparer* NewModeComparer(int nMode) const;
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPillagetheBogCard : public CCard
{
	DECLARE_CARD_CSTOR(CPillagetheBogCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CPlotSupport m_Plot;
};

//____________________________________________________________________________
//
class CPitilessCarnageCard : public CCard
{
	DECLARE_CARD_CSTOR(CPitilessCarnageCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CPlotSupport m_Plot;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CPlantheHeistCard : public CCard
{
	DECLARE_CARD_CSTOR(CPlantheHeistCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CPlotSupport m_Plot;
};

//____________________________________________________________________________
//
class CRequisitionRaidCard : public COtjSpreeBase
{
	DECLARE_CARD_CSTOR(CRequisitionRaidCard);

protected:
	virtual LPCTSTR GetModeCost(int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual CardComparer* NewModeComparer(int nMode) const;
	virtual BOOL ModeTargetsPlayers(int nMode) const { return nMode == 2; }
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
	virtual void ApplyModeWithoutTarget(int nMode, CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void PutCounters(CPlayer* pPlayer);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CRiseoftheVarmintsCard : public CCard
{
	DECLARE_CARD_CSTOR(CRiseoftheVarmintsCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);

	CPlotSupport m_Plot;
};

//____________________________________________________________________________
//
class CRushofDreadCard : public COtjSpreeBase
{
	DECLARE_CARD_CSTOR(CRushofDreadCard);

protected:
	virtual LPCTSTR GetModeCost(int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual BOOL ModeTargetsPlayers(int nMode) const { return TRUE; }
	virtual int SharesTargetWith(int nMode) const { return nMode > 0 ? 0 : -1; }
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScorchingShotCard : public CCard
{
	DECLARE_CARD_CSTOR(CScorchingShotCard);
};

//____________________________________________________________________________
//
class CSeizetheSecretsCard : public CCard
{
	DECLARE_CARD_CSTOR(CSeizetheSecretsCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	BOOL HasCommittedCrime(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CShiftingGriftCard : public COtjSpreeBase
{
	DECLARE_CARD_CSTOR(CShiftingGriftCard);

protected:
	virtual LPCTSTR GetModeCost(int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual CardComparer* NewModeComparer(int nMode) const;
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
	virtual void ApplyModeWithoutTarget(int nMode, CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CStepBetweenWorldsCard : public CCard
{
	DECLARE_CARD_CSTOR(CStepBetweenWorldsCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CPlotSupport m_Plot;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CTakeforaRideCard : public CCard
{
	DECLARE_CARD_CSTOR(CTakeforaRideCard);

protected:
	bool BeforeControl(CAbilityAction* pAction);
	BOOL HasCommittedCrime(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CThrowfromtheSaddleCard : public CCard
{
	DECLARE_CARD_CSTOR(CThrowfromtheSaddleCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTumbleweedRisingCard : public CCard
{
	DECLARE_CARD_CSTOR(CTumbleweedRisingCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);

	CPlotSupport m_Plot;
};

//____________________________________________________________________________
//
class CBetrayalattheVaultCard : public CCard
{
	DECLARE_CARD_CSTOR(CBetrayalattheVaultCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBovineInterventionCard : public CCard
{
	DECLARE_CARD_CSTOR(CBovineInterventionCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCaughtintheCrossfireCard : public COtjSpreeBase
{
	DECLARE_CARD_CSTOR(CCaughtintheCrossfireCard);

protected:
	virtual LPCTSTR GetModeCost(int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual BOOL ModeHasTargets(int nMode) const { return FALSE; }
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CConsumingAshesCard : public CCard
{
	DECLARE_CARD_CSTOR(CConsumingAshesCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDesertsDueCard : public CCard
{
	DECLARE_CARD_CSTOR(CDesertsDueCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExplosiveDerailmentCard : public COtjSpreeBase
{
	DECLARE_CARD_CSTOR(CExplosiveDerailmentCard);

protected:
	virtual LPCTSTR GetModeCost(int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual CardComparer* NewModeComparer(int nMode) const;
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFailedFordingCard : public CCard
{
	DECLARE_CARD_CSTOR(CFailedFordingCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFinalShowdownCard : public COtjSpreeBase
{
	DECLARE_CARD_CSTOR(CFinalShowdownCard);

protected:
	virtual LPCTSTR GetModeCost(int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual BOOL ModeAvailable(int nMode) const { return nMode != 0; }
	virtual BOOL ModeHasTargets(int nMode) const { return nMode == 1; }
	virtual CardComparer* NewModeComparer(int nMode) const;
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGetawayGlamerCard : public COtjSpreeBase
{
	DECLARE_CARD_CSTOR(CGetawayGlamerCard);

protected:
	virtual LPCTSTR GetModeCost(int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual CardComparer* NewModeComparer(int nMode) const;
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGoldRushCard : public CCard
{
	DECLARE_CARD_CSTOR(CGoldRushCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGreatTrainHeistCard : public COtjSpreeBase
{
	DECLARE_CARD_CSTOR(CGreatTrainHeistCard);

protected:
	virtual LPCTSTR GetModeCost(int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual BOOL ModeAvailable(int nMode) const { return nMode != 2; }
	virtual BOOL ModeHasTargets(int nMode) const { return FALSE; }
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMetamorphicBlastCard : public COtjSpreeBase
{
	DECLARE_CARD_CSTOR(CMetamorphicBlastCard);

protected:
	virtual LPCTSTR GetModeCost(int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual BOOL ModeAvailable(int nMode) const { return nMode != 0; }
	virtual BOOL ModeTargetsPlayers(int nMode) const { return nMode == 1; }
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNeutralizetheGuardsCard : public CCard
{
	DECLARE_CARD_CSTOR(CNeutralizetheGuardsCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COutlawsFuryCard : public CCard
{
	DECLARE_CARD_CSTOR(COutlawsFuryCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPhantomInterferenceCard : public CCard
{
	DECLARE_CARD_CSTOR(CPhantomInterferenceCard);

protected:
	bool BeforeSpirit(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CQuickDrawCard : public CCard
{
	DECLARE_CARD_CSTOR(CQuickDrawCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRustlerRampageCard : public COtjSpreeBase
{
	DECLARE_CARD_CSTOR(CRustlerRampageCard);

protected:
	virtual LPCTSTR GetModeCost(int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual CardComparer* NewModeComparer(int nMode) const;
	virtual BOOL ModeTargetsPlayers(int nMode) const { return nMode == 0; }
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShoottheSheriffCard : public CCard
{
	DECLARE_CARD_CSTOR(CShoottheSheriffCard);
};

//____________________________________________________________________________
//
class CSlickSequenceCard : public CCard
{
	DECLARE_CARD_CSTOR(CSlickSequenceCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSmugglersSurpriseCard : public COtjSpreeBase
{
	DECLARE_CARD_CSTOR(CSmugglersSurpriseCard);

protected:
	virtual LPCTSTR GetModeCost(int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual BOOL ModeHasTargets(int nMode) const { return FALSE; }
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSteerClearCard : public CCard
{
	DECLARE_CARD_CSTOR(CSteerClearCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTaketheFallCard : public CCard
{
	DECLARE_CARD_CSTOR(CTaketheFallCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThisTownAintBigEnoughCard : public CCard
{
	DECLARE_CARD_CSTOR(CThisTownAintBigEnoughCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThreeStepsAheadCard : public CCard
{
	DECLARE_CARD_CSTOR(CThreeStepsAheadCard);

protected:
	CSpell* AddModes(int nMask);
	bool BeforeModes(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	std::vector<std::pair<const CAbility*, int> > m_Modes;
};

//____________________________________________________________________________
//
class CThunderSalvoCard : public CCard
{
	DECLARE_CARD_CSTOR(CThunderSalvoCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTrashtheTownCard : public COtjSpreeBase
{
	DECLARE_CARD_CSTOR(CTrashtheTownCard);

protected:
	virtual LPCTSTR GetModeCost(int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual BOOL ModeAvailable(int nMode) const { return nMode != 2; }
	virtual CardComparer* NewModeComparer(int nMode) const;
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTrickShotCard : public CCard
{
	DECLARE_CARD_CSTOR(CTrickShotCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnfortunateAccidentCard : public COtjSpreeBase
{
	DECLARE_CARD_CSTOR(CUnfortunateAccidentCard);

protected:
	virtual LPCTSTR GetModeCost(int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual BOOL ModeHasTargets(int nMode) const { return nMode == 0; }
	virtual CardComparer* NewModeComparer(int nMode) const;
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CArmoredArmadilloCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArmoredArmadilloCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CBoundingFelidarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBoundingFelidarCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeCounters(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CBridledBighornCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBridledBighornCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeSheep(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CClaimJumperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CClaimJumperCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_PlainsFilter;
};

//____________________________________________________________________________
//
class CDustAnimusCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDustAnimusCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CPlotSupport m_Plot;
	ListenerPtr<CardMovementEventSource::Listener> m_cpListener;
};

//____________________________________________________________________________
//
class CFortuneLoyalSteedCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFortuneLoyalSteedCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CFrontierSeekerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFrontierSeekerCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_MountOrPlainsFilter;
};

//____________________________________________________________________________
//
class CHolyCowCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CHolyCowCard);

protected:
	bool BeforeLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInventiveWingsmithCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CInventiveWingsmithCard);

protected:
	bool SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNurturingPixieCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CNurturingPixieCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COmenportVigilanteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COmenportVigilanteCard);

protected:
	bool BeforeDoubleStrike(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COutlawMedicCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COutlawMedicCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPrairieDogCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPrairieDogCard);

protected:
	bool SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CProsperityTycoonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CProsperityTycoonCard);

protected:
	bool BeforeMercenary(CAbilityAction* pAction);
	bool BeforeIndestructible(CAbilityAction* pAction);

	CCardFilter m_TokenFilter;
};

//____________________________________________________________________________
//
class CShepherdoftheCloudsCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CShepherdoftheCloudsCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSheriffofSafePassageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSheriffofSafePassageCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CPlotSupport m_Plot;
	ListenerPtr<CardMovementEventSource::Listener> m_cpListener;
};

//____________________________________________________________________________
//
class CStagecoachSecurityCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStagecoachSecurityCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CPlotSupport m_Plot;
};

//____________________________________________________________________________
//
class CSterlingKeykeeperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSterlingKeykeeperCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSterlingSupplierCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSterlingSupplierCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTrainedArynxCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTrainedArynxCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeFirstStrike(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CVengefulTownsfolkCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVengefulTownsfolkCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWantedGriffinCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CWantedGriffinCard);

protected:
	bool BeforeMercenary(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAloeAlchemistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAloeAlchemistCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CPlotSupport m_Plot;
};

//____________________________________________________________________________
//
class CAnkleBiterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAnkleBiterCard);
};

//____________________________________________________________________________
//
class CBeastbondOutcasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBeastbondOutcasterCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CPlotSupport m_Plot;
};

//____________________________________________________________________________
//
class CBristlepackSentryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBristlepackSentryCard);
};

//____________________________________________________________________________
//
class CBristlyBillSpineSowerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBristlyBillSpineSowerCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeDouble(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCactarantulaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCactarantulaCard);

protected:
	BOOL ControlsDesert(BOOL bIncludeTricks);
	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CColossalRattlewurmCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CColossalRattlewurmCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_SelfFilter;
	CCardFilter m_DesertFilter;
};

//____________________________________________________________________________
//
class CDroverGrizzlyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDroverGrizzlyCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeTrample(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CFreestriderCommandoCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFreestriderCommandoCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CPlotSupport m_Plot;
	ListenerPtr<CardMovementEventSource::Listener> m_cpListener;
};

//____________________________________________________________________________
//
class CFreestriderLookoutCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFreestriderLookoutCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	int m_nCrimeTurn;
	std::vector<CCard*> m_Looked;
};

//____________________________________________________________________________
//
class CGiantBeaverCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGiantBeaverCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeCounter(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSaddleSupport m_Saddle;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CGoldveinHydraCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGoldveinHydraCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeTreasures(CAbilityAction* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpListener;
};

//____________________________________________________________________________
//
class CHardbristleBanditCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHardbristleBanditCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);

	int m_nCrimeTurn;
};

//____________________________________________________________________________
//
class CIntrepidStablemasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIntrepidStablemasterCard);
};

//____________________________________________________________________________
//
class COrneryTumblewaggCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COrneryTumblewaggCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeDouble(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class COutcasterGreenbladeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COutcasterGreenbladeCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_BasicOrDesertFilter;
};

//____________________________________________________________________________
//
class COutcasterTrailblazerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COutcasterTrailblazerCard);

protected:
	bool BeforeMana(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	CPlotSupport m_Plot;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CPatientNaturalistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPatientNaturalistCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CRailwayBrawlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRailwayBrawlerCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounters(CAbilityAction* pAction);

	CPlotSupport m_Plot;
};

//____________________________________________________________________________
//
class CRamblingPossumCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRamblingPossumCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforePump(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSaddleSupport m_Saddle;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CRaucousEntertainerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRaucousEntertainerCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounters(CAbilityAction* pAction);

	mutable int m_nEnteredTurn;
	mutable std::vector<CCard*> m_Entered;
};

//____________________________________________________________________________
//
class CSpinewoodsArmadilloCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpinewoodsArmadilloCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CWardSupport m_Ward;
	CCardFilter m_BasicOrDesertFilter;
};

//____________________________________________________________________________
//
class CSpinewoodsPaladinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpinewoodsPaladinCard);

protected:
	bool BeforeLife(CAbilityAction* pAction);

	CPlotSupport m_Plot;
};

//____________________________________________________________________________
//
class CStubbornBurrowfiendCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStubbornBurrowfiendCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CVoraciousVarmintCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVoraciousVarmintCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCunningCoyoteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCunningCoyoteCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CPlotSupport m_Plot;
};

//____________________________________________________________________________
//
class CDeadeyeDuelistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDeadeyeDuelistCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDiscerningPeddlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDiscerningPeddlerCard);

protected:
	bool BeforeRummage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGilaCourserCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGilaCourserCard);

protected:
	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CHellspurBruteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHellspurBruteCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CHellspurPosseBossCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHellspurPosseBossCard);

protected:
	bool BeforeMercenaries(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIrascibleWolverineCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIrascibleWolverineCard);

protected:
	CPlotSupport m_Plot;
};

//____________________________________________________________________________
//
class CIronFistPulverizerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIronFistPulverizerCard);

protected:
	bool SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLonghornSharpshooterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLonghornSharpshooterCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CPlotSupport m_Plot;
};

//____________________________________________________________________________
//
class CMagdatheHoardmasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMagdatheHoardmasterCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
	bool BeforeDragon(CAbilityAction* pAction);

	int m_nCrimeTurn;
	CCardFilter m_TreasureFilter;
};

//____________________________________________________________________________
//
class CMagebaneLizardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMagebaneLizardCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDamage(CAbilityAction* pAction);

	mutable int m_nCountTurn;
	mutable std::vector<CPlayer*> m_Casters;	// one entry for each noncreature spell cast this turn
};

//____________________________________________________________________________
//
class CMineRaiderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMineRaiderCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPricklyPairCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPricklyPairCard);

protected:
	bool BeforeMercenary(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CQuilledChargerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CQuilledChargerCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforePump(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CRecklessLackeyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRecklessLackeyCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CResilientRoadrunnerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CResilientRoadrunnerCard);

protected:
	bool BeforeEvasion(CAbilityAction* pAction);

	CCardFilter m_CanBlockFilter;
};

//____________________________________________________________________________
//
class CRodeoPyromancersCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRodeoPyromancersCard);

protected:
	bool SetFirstSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeMana(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScalestormSummonerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScalestormSummonerCard);

protected:
	bool BeforeDinosaur(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSlickshotShowOffCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSlickshotShowOffCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CPlotSupport m_Plot;
};

//____________________________________________________________________________
//
class CStingerbackTerrorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CStingerbackTerrorCard);

protected:
	CPlotSupport m_Plot;
};

//____________________________________________________________________________
//
class CAmbushGigapedeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAmbushGigapedeCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBlacksnagBuzzardCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CBlacksnagBuzzardCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CPlotSupport m_Plot;
	mutable int m_nDiedTurn;
	ListenerPtr<CardMovementEventSource::Listener> m_cpListener;
};

//____________________________________________________________________________
//
class CBloodHustlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodHustlerCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeDrain(CAbilityAction* pAction);

	int m_nCrimeTurn;
};

//____________________________________________________________________________
//
class CBoneyardDesecratorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBoneyardDesecratorCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
	mutable CCard* m_pLastSacrificed;
};

//____________________________________________________________________________
//
class CCausticBroncoCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCausticBroncoCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CDesperateBloodseekerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDesperateBloodseekerCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CForsakenMinerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CForsakenMinerCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGisatheHellraiserCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGisatheHellraiserCard);

protected:
	bool BeforeZombies(CAbilityAction* pAction);

	CWardSupport m_Ward;
	int m_nCrimeTurn;
};

//____________________________________________________________________________
//
class CHollowMarauderCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CHollowMarauderCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CNezumiLinkbreakerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNezumiLinkbreakerCard);

protected:
	bool BeforeMercenary(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COverzealousMuscleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COverzealousMuscleCard);

protected:
	bool BeforeIndestructible(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRattlebackApothecaryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRattlebackApothecaryCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CRavenofFellOmensCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CRavenofFellOmensCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);

	int m_nCrimeTurn;
};

//____________________________________________________________________________
//
class CRictusRobberCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRictusRobberCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeZombie(CAbilityAction* pAction);

	CPlotSupport m_Plot;
	mutable int m_nDiedTurn;
};

//____________________________________________________________________________
//
class CRooftopAssassinCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CRooftopAssassinCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CServantoftheStingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CServantoftheStingerCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTreasureDredgerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTreasureDredgerCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnscrupulousContractorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnscrupulousContractorCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CPlotSupport m_Plot;
};

//____________________________________________________________________________
//
class CVadmirNewBloodCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVadmirNewBloodCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	int m_nCrimeTurn;
};

//____________________________________________________________________________
//
class CVaultPlundererCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVaultPlundererCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// The controller of the card has committed a crime this turn
struct OtjCrimeThisTurnComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return pCard->GetController() && CCrimeSupport::HasCommittedCrimeThisTurn(pCard->GetController()) != FALSE;
	}

	virtual OtjCrimeThisTurnComparer* Clone() const
	{
		return new OtjCrimeThisTurnComparer();
	}
};

// The controller of the card hasn't cast a spell this turn
struct OtjNoSpellCastThisTurnComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return pCard->GetController() && pCard->GetController()->GetTurnCastedSpellCount() == 0;
	}

	virtual OtjNoSpellCastThisTurnComparer* Clone() const
	{
		return new OtjNoSpellCastThisTurnComparer();
	}
};

//____________________________________________________________________________
//
class CCanyonCrabCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCanyonCrabCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDaringThunderThiefCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDaringThunderThiefCard);
};

//____________________________________________________________________________
//
class CDeepmuckDesperadoCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDeepmuckDesperadoCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);

	int m_nCrimeTurn;
};

//____________________________________________________________________________
//
class CDjinnofFoolsFallCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDjinnofFoolsFallCard);

protected:
	CPlotSupport m_Plot;
};

//____________________________________________________________________________
//
class CDuelistoftheMindCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDuelistoftheMindCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeNothing(CAbilityAction* pAction);
	bool BeforeLoot(CAbilityAction* pAction);

	int m_nCrimeTurn;
	ListenerPtr<CardMovementEventSource::Listener> m_cpListener;
};

//____________________________________________________________________________
//
class CGeralftheFleshwrightCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGeralftheFleshwrightCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeZombieToken(CAbilityAction* pAction);
	bool SetZombieContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounters(CAbilityAction* pAction);

	mutable int m_nZombieTurn;
	mutable std::vector<CCard*> m_Zombies;
};

//____________________________________________________________________________
//
class CGeyserDrakeCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGeyserDrakeCard);
};

//____________________________________________________________________________
//
class CHarrierStrixCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CHarrierStrixCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLoanSharkCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLoanSharkCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	CPlotSupport m_Plot;
};

//____________________________________________________________________________
//
class CMaraudingSphinxCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMaraudingSphinxCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);

	CWardSupport m_Ward;
	int m_nCrimeTurn;
};

//____________________________________________________________________________
//
class CNimbleBrigandCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNimbleBrigandCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COutlawStitcherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COutlawStitcherCard);

protected:
	bool BeforeZombie(CAbilityAction* pAction);

	CPlotSupport m_Plot;
};

//____________________________________________________________________________
//
class CPeerlessRopemasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPeerlessRopemasterCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRazzleDazzlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRazzleDazzlerCard);

protected:
	bool SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShackleSlingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShackleSlingerCard);

protected:
	bool SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSlickshotVaultBusterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSlickshotVaultBusterCard);
};

//____________________________________________________________________________
//
class CSpringSplasherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpringSplasherCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStoicSphinxCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CStoicSphinxCard);
};

//____________________________________________________________________________
//
// It is the turn of the controller of the card
struct OtjControllersTurnComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return pCard->GetController() && pCard->GetGame()->GetActivePlayer() == pCard->GetController();
	}

	virtual OtjControllersTurnComparer* Clone() const
	{
		return new OtjControllersTurnComparer();
	}
};

//____________________________________________________________________________
//
class CAkultheUnrepentantCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAkultheUnrepentantCard);

protected:
	bool BeforePut(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CAnnieFlashtheVeteranCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAnnieFlashtheVeteranCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBaronBertramGraywaterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBaronBertramGraywaterCard);

protected:
	bool BeforeVampire(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);

	int m_nTokenTurn;
	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CBonnyPallClearcutterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBonnyPallClearcutterCard);

protected:
	bool BeforeBeau(CAbilityAction* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CBruseTarlRovingRancherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBruseTarlRovingRancherCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCactusfolkSureshotCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCactusfolkSureshotCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CCongregationGryffCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CCongregationGryffCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforePump(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CDocAurlockGrizzledGeniusCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDocAurlockGrizzledGeniusCard);
};

//____________________________________________________________________________
//
class CHonestRutsteinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHonestRutsteinCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJemLightfooteSkyExplorerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CJemLightfooteSkyExplorerCard);

protected:
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJolenePlunderingPugilistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJolenePlunderingPugilistCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeTreasure(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);

	CCardFilter m_TreasureFilter;
};

//____________________________________________________________________________
//
class CKambalProfiteeringMayorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKambalProfiteeringMayorCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKraumViolentCacophonyCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CKraumViolentCacophonyCard);

protected:
	bool SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLazavFamiliarStrangerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLazavFamiliarStrangerCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	int m_nCrimeTurn;
};

//____________________________________________________________________________
//
class CMalcolmtheEyesCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMalcolmtheEyesCard);

protected:
	bool SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeInvestigate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMarchesaDealerofDeathCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMarchesaDealerofDeathCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CMiriamHerdWhispererCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMiriamHerdWhispererCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRakdostheMuscleCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CRakdostheMuscleCard);

protected:
	bool BeforeIndestructible(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CRuthlessLawbringerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRuthlessLawbringerCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CSatorutheInfiltratorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSatorutheInfiltratorCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSelvalaEagerTrailblazerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSelvalaEagerTrailblazerCard);

protected:
	bool BeforeMercenary(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSeraphicSteedCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSeraphicSteedCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeAngel(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CTheGitrogRavenousRideCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTheGitrogRavenousRideCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSaddleSupport m_Saddle;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CVialSmasherGleefulGrenadierCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVialSmasherGleefulGrenadierCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWrangleroftheDamnedCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWrangleroftheDamnedCard);

protected:
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeSpirit(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWylieDukeAtiinHeroCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWylieDukeAtiinHeroCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COasisGardenerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COasisGardenerCard);

protected:
	bool BeforeLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRedrockSentinelCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRedrockSentinelCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_LandFilter;
};

//____________________________________________________________________________
//
class CSilverDeputyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSilverDeputyCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_BasicOrDesertFilter;
};

//____________________________________________________________________________
//
class CSterlingHoundCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSterlingHoundCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTombTrawlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTombTrawlerCard);

protected:
	bool BeforeBottom(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
