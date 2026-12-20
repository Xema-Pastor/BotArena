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

class COtjDesertDualBase : public CDmuDualBase
{
protected:
	COtjDesertDualBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2);

	bool BeforeDamage(CAbilityAction* pAction);
};

#define BLB_GIFT_CARD			1	// "Gift a card": they draw a card
#define BLB_GIFT_FOOD			2	// "Gift a Food": they create a Food token
#define BLB_GIFT_TAPPED_FISH	3	// "Gift a tapped Fish": they create a tapped 1/1 blue Fish creature token
#define BLB_GIFT_TREASURE		4	// "Gift a Treasure": they create a Treasure token
#define BLB_GIFT_TRIGGER_ID		60399

class CBlbGiftSupport
{
public:
	CBlbGiftSupport(CCard* pCard, int nGift);

	// An instant or sorcery: pSpell is the gift version
	void SetGiftSpell(CSpell* pSpell);
	BOOL IsGift(CAbilityAction* pAction) const;
	CSpell* GetGiftSpell() const { return m_pSpell; }

	// A permanent: adds the gift spell (the main spell is the card's first spell) and "when it enters, they get the gift"
	CSpell* AddPermanentGiftSpell(LPCTSTR strCost, AbilityType abilityType);
	// The permanent entered cast with the gift promised (in the context function of an enter trigger)
	BOOL IsPromisedOnEnter(MoveType moveType) const { return moveType == MoveType::Cast && m_bPending; }

	// The first opponent of pController gets the gift
	void Give(CPlayer* pController);

protected:
	LPCTSTR GetCastText() const;
	bool OnNormalCast(CAbilityAction* pAction);
	bool OnGiftCast(CAbilityAction* pAction);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool OnGiveGift(CAbilityAction* pAction);

	CCard* m_pCard;
	int m_nGift;
	CSpell* m_pSpell;
	mutable BOOL m_bPending;
};

class CBlbSeasonBase : public CCard
{
protected:
	CBlbSeasonBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost);

	// Called by the constructor of the card (the virtual functions are used)
	void AddSeasonSpells();

	virtual LPCTSTR GetModeText(int nMode) const = 0;
	virtual BOOL ModeHasTargets(int nMode) const { return FALSE; }
	virtual CardComparer* NewModeComparer(int nMode) const { return new FalseCardComparer(); }
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const {}
	// The effect of a mode chosen nTimes times (group: its targets, empty for a mode without targets)
	virtual void ApplyMode(int nMode, int nTimes, const CSubjectGroup& group, CAbilityAction* pAction) = 0;

	bool BeforeModes(CAbilityAction* pAction);

	struct SeasonSpell
	{
		const CAbility* pSpell;
		int nTimes[3];		// how many times each mode was chosen
		int nTarget1;		// the mode that uses the first target group (-1: none)
		int nTarget2;		// the mode that uses the second target group (-1: none)
	};

	CString m_strCost;
	std::vector<SeasonSpell> m_SeasonSpells;
};

class CBlbOffspringSupport
{
public:
	CBlbOffspringSupport(CCreatureCard* pCard, LPCTSTR strCost);

	// Called by the constructor of the card
	void AddOffspring();
	// The creature entered cast with the offspring cost paid
	BOOL WasPaid(MoveType moveType) const;

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool OnEnter(CAbilityAction* pAction);

	CCreatureCard* m_pCard;
	CManaCost m_Cost;
};

class CBlbValiantSupport
{
public:
	CBlbValiantSupport(CCard* pCard) : m_pCard(pCard), m_nTurn(-1) {}

	template <class T>
	void AddTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
							   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, TRUE, FALSE));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(pCard));
		cpAbility->SetContextFunction(typename TriggeredAbility::ContextFunction(this, &CBlbValiantSupport::SetContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
		pCard->AddAbility(cpAbility.GetPointer());
	}

	// With a target (the targeting has no comparers)
	template <class T>
	CTargeting* AddTargetTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), Characteristic characteristic)
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
									 CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, TRUE, FALSE));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(pCard));
		cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
		cpAbility->SetContextFunction(typename TriggeredAbility::ContextFunction(this, &CBlbValiantSupport::SetContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
		pCard->AddAbility(cpAbility.GetPointer());
		return &cpAbility->GetTargeting();
	}

	bool SetContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pByPlayer) const;

protected:
	CCard* m_pCard;
	mutable int m_nTurn;
};

class CBlbPunisherSupport
{
public:
	CBlbPunisherSupport(CCard* pCard);

	void Punish(CPlayer* pPlayer, int nLife);

protected:
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CCard* m_pCard;
	CCardFilter m_NonlandFilter;
	CSelectionSupport m_Selection;
};

class CDskLifeLandBase : public CNonbasicLandCard
{
protected:
	CDskLifeLandBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2);

	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

class CDskVergeBase : public CNonbasicLandCard
{
protected:
	CDskVergeBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2,
		LPCTSTR strLands1, LPCTSTR strLands2);

	BOOL CanTapSecond(BOOL bIncludeTricks);

	LPCTSTR m_strLands1;	// predefined filters ("Swamps", "Mountains"...)
	LPCTSTR m_strLands2;
};

#define DSK_DOOR_UNLOCKED_TRIGGER_ID	60400	// + the door (0: left, 1: right): "When you unlock this door"
#define DSK_ROOM_UNLOCKED_TRIGGER_ID	60402	// both doors unlocked: "Whenever you fully unlock a Room" (Eerie)
#define DSK_MANIFEST_DREAD_TRIGGER_ID	60403	// on the card put into the graveyard: "Whenever you manifest dread" (Paranormal Analyst)
#define DSK_LEFT_DOOR_COUNTER			_T("unlocked left door")
#define DSK_RIGHT_DOOR_COUNTER			_T("unlocked right door")

class CDskRoomBase : public CInPlaySpellCard
{
public:
	BOOL IsUnlocked(int nDoor) const;
	int CountUnlocked() const;
	CString GetDoorName(int nDoor) const { return m_strDoorNames[nDoor & 1]; }
	// Unlocks the door; bTrigger: "when you unlock this door" (and "fully unlock") trigger
	void Unlock(int nDoor, BOOL bTrigger) const;
	void Lock(int nDoor) const;

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > RoomEnterAbility;

	CDskRoomBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strLeftName, LPCTSTR strLeftCost,
		LPCTSTR strRightName, LPCTSTR strRightCost);

	// "When you unlock this door, <effect>"
	void AddUnlockTrigger(int nDoor, CAbility::ResolutionStartedCallback callback, BOOL bOptional = FALSE);
	// The same with a target (the filter is empty: add the comparers)
	CTargeting* AddUnlockTargetTrigger(int nDoor, CAbility::ResolutionStartedCallback callback, Characteristic characteristic);
	// A static ability of a door (added with AddAbility too)
	void AddDoorStatic(int nDoor, CEnchantment* pEnchantment);

	bool OnLeftCast(CAbilityAction* pAction);
	bool OnRightCast(CAbilityAction* pAction);
	bool SetRoomEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeRoomEnter(RoomEnterAbility::TriggeredActionType* pAction);
	bool BeforeUnlockDoor(CAbilityAction* pAction);
	BOOL CanUnlockLeft(BOOL bIncludeTricks);
	BOOL CanUnlockRight(BOOL bIncludeTricks);
	void FireUnlockTriggers(int nDoor) const;
	void Update() const;

	CString m_strDoorNames[2];
	CAbility* m_pUnlockAbilities[2];
	mutable int m_nPendingDoor;
	std::vector<std::pair<int, CEnchantment*> > m_Statics;
};

class CDskManifestDreadSupport
{
public:
	CDskManifestDreadSupport(CCard* pSource);

	// nTimes: "manifest dread X times" (each one after the previous selection)
	void ManifestDread(CPlayer* pPlayer, int nCounters = 0, BOOL bAttach = FALSE, int nTimes = 1);

protected:
	void OnDreadSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void Finish(CCard* pChosen, CCard* pOther, CPlayer* pPlayer, int nCounters, BOOL bAttach);

	CCard* m_pSource;
	CSelectionSupport m_Selection;
};

class CDskDamageDestroyAuraBase : public CChgPwrTghAttrEnchantCard
{
protected:
	CDskDamageDestroyAuraBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost);

	bool SetDamagedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
		CCreatureCard* pToCreature, Damage damage) const;
	bool BeforeDestroyEnchanted(CAbilityAction* pAction);
};

class CDskDreadEquipmentBase : public CLciEquipmentBase
{
protected:
	CDskDreadEquipmentBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost);

	bool BeforeDreadAttach(CAbilityAction* pAction);

	CDskManifestDreadSupport m_Dread;
};

class CDskEnchantmentCreatureSupport
{
public:
	CDskEnchantmentCreatureSupport(CCard* pCard, LPCTSTR strCreatureToken, UINT uCreatureTokenID);
	virtual ~CDskEnchantmentCreatureSupport();

	// "Impending N-{cost}": a second spell that puts N time counters on it; one is removed at the beginning of your end step
	void AddImpending(int nCounters, LPCTSTR strCost);
	// "When <this> dies, if it was a creature, return it to the battlefield under its owner's control. It's an enchantment."
	void AddEnduring();

	// Is it a creature now?
	BOOL IsCreature() const { return m_apAnimate.get() != NULL; }
	// Checks the counters and adds or removes the creature
	void Update() const;

protected:
	bool OnNormalCast(CAbilityAction* pAction);
	bool OnImpendingCast(CAbilityAction* pAction);
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeRemoveTime(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	void RemoveCreature() const;

	CCard* m_pCard;
	CString m_strCreatureToken;
	UINT m_uCreatureTokenID;
	int m_nImpending;				// the time counters of the impending spell
	BOOL m_bImpendingPending;		// cast for its impending cost (until it enters)
	BOOL m_bEnduringReturn;			// returning with Enduring (until it enters)
	BOOL m_bEnchantmentOnly;		// returned with Enduring: it's not a creature
	mutable BOOL m_bWasCreature;	// it was a creature the last time it was checked on the battlefield
	mutable std::auto_ptr<CCardIsAlsoAModifier> m_apAnimate;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

// Comparers (from CardDuskmourn.h and earlier modules)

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

//
// A card with mana value nMax or less
struct BlbManaValueAtMostComparer : public CardComparer
{
	BlbManaValueAtMostComparer(int nMax) : m_nMax(nMax) {}

	virtual bool operator()(const CCard* pCard) const
	{
		return (int)pCard->GetConvertedManaCost() <= m_nMax;
	}

	virtual BlbManaValueAtMostComparer* Clone() const
	{
		return new BlbManaValueAtMostComparer(m_nMax);
	}

protected:
	int m_nMax;
};

//
// A creature with toughness greater than its power (Fecund Greenshell)
struct BlbToughnessGreaterComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pCard);
		return pCreature && pCreature->GetCardType().IsCreature() &&
			GET_INTEGER(pCreature->GetToughness()) > GET_INTEGER(pCreature->GetPower());
	}

	virtual BlbToughnessGreaterComparer* Clone() const
	{
		return new BlbToughnessGreaterComparer();
	}
};

// The card itself, while there are nTypes or more card types among the cards it exiled that are still in exile (Keen-Eyed
// Curator)
struct BlbExiledTypesComparer : public CardComparer
{
	BlbExiledTypesComparer(const CCard* pCard, const CCountedCardContainer_* pExiled, int nTypes)
		: m_pCard(pCard), m_pExiled(pExiled), m_nTypes(nTypes) {}

	virtual bool operator()(const CCard* pCard) const
	{
		if (pCard != m_pCard)
			return false;
		CardType types[] = { CardType::Artifact, CardType::Creature, CardType::_Enchantment, CardType::Instant, CardType::_Land,
			CardType::Planeswalker, CardType::Sorcery, CardType::Battle };
		int nCount = 0;
		for (int t = 0; t < 8; ++t)
			for (int i = 0; i < m_pExiled->GetSize(); ++i)
				if (m_pExiled->GetAt(i)->GetZoneId() == ZoneId::Exile && CardTypeComparer(types[t], false)(m_pExiled->GetAt(i)))
				{
					++nCount;
					break;
				}
		return nCount >= m_nTypes;
	}

	virtual BlbExiledTypesComparer* Clone() const
	{
		return new BlbExiledTypesComparer(m_pCard, m_pExiled, m_nTypes);
	}

protected:
	const CCard* m_pCard;
	const CCountedCardContainer_* m_pExiled;
	int m_nTypes;
};

// A card with mana value less than the value pointed to (Clement, the Worrywort: the value is set by the trigger context)
struct BlbManaValueLessThanRefComparer : public CardComparer
{
	BlbManaValueLessThanRefComparer(const int* pValue) : m_pValue(pValue) {}

	virtual bool operator()(const CCard* pCard) const
	{
		return (int)pCard->GetConvertedManaCost() < *m_pValue;
	}

	virtual BlbManaValueLessThanRefComparer* Clone() const
	{
		return new BlbManaValueLessThanRefComparer(m_pValue);
	}

protected:
	const int* m_pValue;
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Aetherdrift (DFT): Mounts and Vehicles, speed
//
// The card is a Mount (the creature type Mount, or saddle) or a Vehicle (crew)
struct DftMountOrVehicleComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		if (!pCard)
			return false;
		return CCrewSupport::Find(pCard) != NULL || CSaddleSupport::Find(pCard) != NULL ||
			CreatureTypeComparer(CREATURE_TYPE(Mount), false)(pCard);
	}

	virtual DftMountOrVehicleComparer* Clone() const
	{
		return new DftMountOrVehicleComparer();
	}
};

// The controller of the card has max speed (Max speed - static abilities)
struct DftMaxSpeedComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return pCard && CSpeedSupport::HasMaxSpeed(pCard->GetController());
	}

	virtual DftMaxSpeedComparer* Clone() const
	{
		return new DftMaxSpeedComparer();
	}
};

// A land with "Start your engines!" and "{T}: Add {C}." (the Raceways); the card adds its "Max speed" ability with
// AddPlayableIf<CDftRacewayBase>(this, pAbility, &CDftRacewayBase::HasMaxSpeed)
class CDftRacewayBase : public CNonbasicLandCard
{
protected:
	CDftRacewayBase(CGame* pGame, LPCTSTR strCardName, UINT nID);

public:
	BOOL HasMaxSpeed(BOOL bIncludeTricks);

protected:

	CSpeedSupport m_Speed;
};

// "This land enters tapped unless you control a Mount or Vehicle. {T}: Add <mana>. {1}<mana>, {T}, Sacrifice this land: Create a
// 1/1 colorless Pilot creature token with ... Activate only as a sorcery." (the Roads)
class CDftRoadsBase : public CNonbasicLandCard
{
protected:
	CDftRoadsBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana);

	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CAmonkhetRacewayCard : public CDftRacewayBase
{
	DECLARE_CARD_CSTOR(CAmonkhetRacewayCard);
};

//____________________________________________________________________________
//
class CAvishkarRacewayCard : public CDftRacewayBase
{
	DECLARE_CARD_CSTOR(CAvishkarRacewayCard);
};

//____________________________________________________________________________
//
class CMuragandaRacewayCard : public CDftRacewayBase
{
	DECLARE_CARD_CSTOR(CMuragandaRacewayCard);
};

//____________________________________________________________________________
//
class CBleachboneVergeCard : public CDskVergeBase
{
	DECLARE_CARD_CSTOR(CBleachboneVergeCard);
};

//____________________________________________________________________________
//
class CRiverpyreVergeCard : public CDskVergeBase
{
	DECLARE_CARD_CSTOR(CRiverpyreVergeCard);
};

//____________________________________________________________________________
//
class CSunbillowVergeCard : public CDskVergeBase
{
	DECLARE_CARD_CSTOR(CSunbillowVergeCard);
};

//____________________________________________________________________________
//
class CWastewoodVergeCard : public CDskVergeBase
{
	DECLARE_CARD_CSTOR(CWastewoodVergeCard);
};

//____________________________________________________________________________
//
class CWillowrushVergeCard : public CDskVergeBase
{
	DECLARE_CARD_CSTOR(CWillowrushVergeCard);
};

//____________________________________________________________________________
//
class CCountryRoadsCard : public CDftRoadsBase
{
	DECLARE_CARD_CSTOR(CCountryRoadsCard);
};

//____________________________________________________________________________
//
class CFoulRoadsCard : public CDftRoadsBase
{
	DECLARE_CARD_CSTOR(CFoulRoadsCard);
};

//____________________________________________________________________________
//
class CReefRoadsCard : public CDftRoadsBase
{
	DECLARE_CARD_CSTOR(CReefRoadsCard);
};

//____________________________________________________________________________
//
class CRockyRoadsCard : public CDftRoadsBase
{
	DECLARE_CARD_CSTOR(CRockyRoadsCard);
};

//____________________________________________________________________________
//
class CWildRoadsCard : public CDftRoadsBase
{
	DECLARE_CARD_CSTOR(CWildRoadsCard);
};

//____________________________________________________________________________
//
class CNightMarketCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CNightMarketCard);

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
class CChandraSparkHunterCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CChandraSparkHunterCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);
	bool BeforeLoot(CAbilityAction* pAction);
	void OnLootSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_LootSelection;
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Aetherdrift (DFT): the card is a Mount (saddle or the creature type Mount)
struct DftMountComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return pCard && (CSaddleSupport::Find(pCard) != NULL || CreatureTypeComparer(CREATURE_TYPE(Mount), false)(pCard));
	}

	virtual DftMountComparer* Clone() const
	{
		return new DftMountComparer();
	}
};

//____________________________________________________________________________
//
class CAetherSyphonCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CAetherSyphonCard);

protected:
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
		CPlayer* pByPlayer) const;
	bool BeforeMill(CAbilityAction* pAction);

	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CAlacrianArmoryCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CAlacrianArmoryCard);

protected:
	bool BeforeSaddle(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBroodheartEngineCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBroodheartEngineCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGrimBaubleCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGrimBaubleCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGuidelightMatrixCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGuidelightMatrixCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeSaddle(CAbilityAction* pAction);
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMonumenttoEnduranceCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMonumenttoEnduranceCard);

protected:
	int GetChosenModes() const;
	bool SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
		CPlayer* pByPlayer) const;
	bool BeforeChoose(CAbilityAction* pAction);
	void OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	int_ m_nModesTurn;		// the turn of the chosen modes
	int_ m_nModes;			// the modes chosen that turn (bits 1, 2, 4)
};

//____________________________________________________________________________
//
class CPerilousSnareCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CPerilousSnareCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeCounter(CAbilityAction* pAction);
	BOOL HasMaxSpeed(BOOL bIncludeTricks);

	CSpeedSupport m_Speed;
	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CRacersScoreboardCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRacersScoreboardCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);

	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CRiverchurnMonumentCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRiverchurnMonumentCard);

protected:
	bool BeforeMillTwo(CAbilityAction* pAction);
	bool BeforeMillGraveyard(CAbilityAction* pAction);

	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CScrapCompactorCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CScrapCompactorCard);
};

//____________________________________________________________________________
//
class CStartingColumnCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CStartingColumnCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
	BOOL HasMaxSpeed(BOOL bIncludeTricks);

	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CDredgersInsightCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDredgersInsightCard);

protected:
	bool SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeGain(CAbilityAction* pAction);
	bool BeforeMill(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CFloodtheEngineCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CFloodtheEngineCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHourofVictoryCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHourofVictoryCard);

protected:
	bool BeforeZombie(CAbilityAction* pAction);
	bool BeforeSearch(CAbilityAction* pAction);
	BOOL HasMaxSpeed(BOOL bIncludeTricks);

	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CKickoffCelebrationsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CKickoffCelebrationsCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
	bool BeforeHaste(CAbilityAction* pAction);
	BOOL HasMaxSpeed(BOOL bIncludeTricks);

	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CLightwheelEnhancementsCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CLightwheelEnhancementsCard);

protected:
	BOOL HasMaxSpeed(BOOL bIncludeTricks);

	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CMomentumBreakerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMomentumBreakerCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
	bool BeforeGain(CAbilityAction* pAction);

	CSpeedSupport m_Speed;
	CCardFilter m_CreatureOrVehicleFilter;
};

//____________________________________________________________________________
//
class COutpaceOblivionCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(COutpaceOblivionCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeDamagePlayers(CAbilityAction* pAction);

	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CPointtheWayCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CPointtheWayCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CRoadsideAssistanceCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CRoadsideAssistanceCard);

protected:
	bool BeforePilot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSilkenStrengthCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CSilkenStrengthCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnstoppablePlanCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CUnstoppablePlanCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
class CAncientVendettaCard : public CCard
{
	DECLARE_CARD_CSTOR(CAncientVendettaCard);

protected:
	CCardFilter m_Filter;
};

//____________________________________________________________________________
//
class CBackonTrackCard : public CCard
{
	DECLARE_CARD_CSTOR(CBackonTrackCard);

protected:
	bool BeforePilot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCollisionCourseCard : public CCard
{
	DECLARE_CARD_CSTOR(CCollisionCourseCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExplosiveGetawayCard : public CCard
{
	DECLARE_CARD_CSTOR(CExplosiveGetawayCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFullThrottleCard : public CCard
{
	DECLARE_CARD_CSTOR(CFullThrottleCard);
};

//____________________________________________________________________________
//
class CHaunttheNetworkCard : public CCard
{
	DECLARE_CARD_CSTOR(CHaunttheNetworkCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHellishSideswipeCard : public CCard
{
	DECLARE_CARD_CSTOR(CHellishSideswipeCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
	CCardFilter m_VehicleFilter;
};

//____________________________________________________________________________
//
class CIntimidationTacticsCard : public CCard
{
	DECLARE_CARD_CSTOR(CIntimidationTacticsCard);

protected:
	CCardFilter m_Filter;
};

//____________________________________________________________________________
//
class CPlowThroughCard : public CCard
{
	DECLARE_CARD_CSTOR(CPlowThroughCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPushtheLimitCard : public CCard
{
	DECLARE_CARD_CSTOR(CPushtheLimitCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CQuagFeastCard : public CCard
{
	DECLARE_CARD_CSTOR(CQuagFeastCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRiskyShortcutCard : public CCard
{
	DECLARE_CARD_CSTOR(CRiskyShortcutCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRoadsideBlowoutCard : public CCard
{
	DECLARE_CARD_CSTOR(CRoadsideBlowoutCard);

protected:
	CTargetMoveCardSpell* AddBlowoutSpell(LPCTSTR strCost);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpectacularPileupCard : public CCard
{
	DECLARE_CARD_CSTOR(CSpectacularPileupCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStallOutCard : public CCard
{
	DECLARE_CARD_CSTOR(CStallOutCard);

protected:
	bool BeforeStun(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStockUpCard : public CCard
{
	DECLARE_CARD_CSTOR(CStockUpCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTradetheHelmCard : public CCard
{
	DECLARE_CARD_CSTOR(CTradetheHelmCard);

protected:
	bool BeforeExchange(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTuneUpCard : public CCard
{
	DECLARE_CARD_CSTOR(CTuneUpCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVoyageHomeCard : public CCard
{
	DECLARE_CARD_CSTOR(CVoyageHomeCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CBestowGreatnessCard : public CCard
{
	DECLARE_CARD_CSTOR(CBestowGreatnessCard);
};

//____________________________________________________________________________
//
class CBounceOffCard : public CCard
{
	DECLARE_CARD_CSTOR(CBounceOffCard);
};

//____________________________________________________________________________
//
class CBroadsideBarrageCard : public CCard
{
	DECLARE_CARD_CSTOR(CBroadsideBarrageCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCrashandBurnCard : public CCard
{
	DECLARE_CARD_CSTOR(CCrashandBurnCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDefendtheRiderCard : public CCard
{
	DECLARE_CARD_CSTOR(CDefendtheRiderCard);

protected:
	bool BeforeProtect(CAbilityAction* pAction);
	bool BeforePilot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFueltheFlamesCard : public CCard
{
	DECLARE_CARD_CSTOR(CFueltheFlamesCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGallantStrikeCard : public CCard
{
	DECLARE_CARD_CSTOR(CGallantStrikeCard);
};

//____________________________________________________________________________
//
class CLightshieldParryCard : public CCard
{
	DECLARE_CARD_CSTOR(CLightshieldParryCard);
};

//____________________________________________________________________________
//
class CLocustSprayCard : public CCard
{
	DECLARE_CARD_CSTOR(CLocustSprayCard);
};

//____________________________________________________________________________
//
class CMaximumOverdriveCard : public CCard
{
	DECLARE_CARD_CSTOR(CMaximumOverdriveCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPedaltotheMetalCard : public CCard
{
	DECLARE_CARD_CSTOR(CPedaltotheMetalCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRidesEndCard : public CCard
{
	DECLARE_CARD_CSTOR(CRidesEndCard);
};

//____________________________________________________________________________
//
class CRoadRageCard : public CCard
{
	DECLARE_CARD_CSTOR(CRoadRageCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRunOverCard : public CCard
{
	DECLARE_CARD_CSTOR(CRunOverCard);

protected:
	CDoubleTargetSpell* AddRunOverSpell(LPCTSTR strCost);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSkycrashCard : public CCard
{
	DECLARE_CARD_CSTOR(CSkycrashCard);
};

//____________________________________________________________________________
//
class CSpectralInterferenceCard : public CCounterSpellCard
{
	DECLARE_CARD_CSTOR(CSpectralInterferenceCard);
};

//____________________________________________________________________________
//
class CSpinOutCard : public CCard
{
	DECLARE_CARD_CSTOR(CSpinOutCard);
};

//____________________________________________________________________________
//
class CSyphonFuelCard : public CCard
{
	DECLARE_CARD_CSTOR(CSyphonFuelCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTripUpCard : public CCard
{
	DECLARE_CARD_CSTOR(CTripUpCard);

protected:
	bool BeforeTuck(CAbilityAction* pAction);

	CSncTopOrBottomSupport m_TopOrBottom;
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Aetherdrift (DFT): a permanent that isn't this Vehicle nor the creature it is now (its IsAlsoA token)
struct DftNotThisVehicleComparer : public CardComparer
{
	DftNotThisVehicleComparer(const CCard* pVehicle)
		: m_pVehicle(pVehicle)
	{}

	virtual bool operator()(const CCard* pCard) const
	{
		return pCard != m_pVehicle && pCard != m_pVehicle->GetIsAlsoA();
	}

	virtual DftNotThisVehicleComparer* Clone() const
	{
		return new DftNotThisVehicleComparer(m_pVehicle);
	}

	const CCard* m_pVehicle;
};

//____________________________________________________________________________
//
class CAirResponseUnitCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CAirResponseUnitCard);

protected:
	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CApocalypseRunnerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CApocalypseRunnerCard);

protected:
	bool BeforeEvasion(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CBoommobileCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBoommobileCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CCrewSupport m_Crew;
	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CBoostedSloopCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBoostedSloopCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeLoot(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CBroadcastRamblerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBroadcastRamblerCard);

protected:
	bool BeforeThopter(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CBurnerRocketCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBurnerRocketCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CCarrionCruiserCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCarrionCruiserCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);

	CCrewSupport m_Crew;
	CCardFilter m_Filter;
};

//____________________________________________________________________________
//
class CClamorousIroncladCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CClamorousIroncladCard);

protected:
	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CCloudspireSkycycleCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCloudspireSkycycleCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CCryptcallerChariotCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCryptcallerChariotCard);

protected:
	bool SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
		CPlayer* pByPlayer) const;
	bool BeforeZombie(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CDebrisBeetleCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDebrisBeetleCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CDemonicJunkerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDemonicJunkerCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CCrewSupport m_Crew;
	CSelectionSupport m_Selection;
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CDetentionChariotCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDetentionChariotCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCrewSupport m_Crew;
	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CEarthrumblerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CEarthrumblerCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);

	CCrewSupport m_Crew;
	CCardFilter m_ExileFilter;
};

//____________________________________________________________________________
//
class CGastalThrillrollerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGastalThrillrollerCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CGuidelightPathmakerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGuidelightPathmakerCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	void OnArtifactSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CCrewSupport m_Crew;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CHauntedHellrideCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHauntedHellrideCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePump(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CHulldrifterCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHulldrifterCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CMarshalsPathcruiserCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMarshalsPathcruiserCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool BeforeAnimate(CAbilityAction* pAction);

	CCrewSupport m_Crew;
	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CMidnightManglerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMidnightManglerCard);

protected:
	bool SetTurnContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeAnimate(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CRangersAetherhiveCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRangersAetherhiveCard);

protected:
	bool BeforeThopter(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CRangersRefuelerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRangersRefuelerCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeAnimate(CAbilityAction* pAction);

	CCrewSupport m_Crew;
	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CRipclawWranglerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRipclawWranglerCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CRocketeerBoostbuggyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRocketeerBoostbuggyCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
		AttackSubject attacked) const;
	bool BeforeTreasure(CAbilityAction* pAction);
	bool BeforeAnimate(CAbilityAction* pAction);

	CCrewSupport m_Crew;
	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CSalvationEngineCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSalvationEngineCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
		AttackSubject attacked) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CSkyboxFerryCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSkyboxFerryCard);

protected:
	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CSpireMechcycleCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSpireMechcycleCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);

	CCrewSupport m_Crew;
	CExhaustSupport m_Exhaust;
	CCardFilter m_TapFilter;
};

//____________________________________________________________________________
//
class CSpotcycleScouterCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSpotcycleScouterCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CThopterFabricatorCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CThopterFabricatorCard);

protected:
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
		CPlayer* pByPlayer) const;
	bool BeforeThopter(CAbilityAction* pAction);

	CCrewSupport m_Crew;
	mutable int m_nTurn;
	mutable int m_nDraws;
};

//____________________________________________________________________________
//
class CThunderingBroodwagonCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CThunderingBroodwagonCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CThunderousVelocipedeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CThunderousVelocipedeCard);

protected:
	bool SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CValorsFlagshipCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CValorsFlagshipCard);

protected:
	bool BeforePilots(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CVeloheartBikeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CVeloheartBikeCard);

protected:
	bool BeforeGain(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CVoyagerGlidecarCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CVoyagerGlidecarCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
	bool BeforeAnimate(CAbilityAction* pAction);

	CCrewSupport m_Crew;
	CCardFilter m_TapFilter;
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Aetherdrift (DFT): "Max speed - <activated ability>" (a CPlayableIfTrait on the ability) and "Max speed - {3}, Exile this card
// from your graveyard: Draw a card." (AddGraveyardDraw; the exile is a graveyard cost with the card itself, as Scavenge)
class CDftMaxSpeedSupport
{
public:
	CDftMaxSpeedSupport(CCard* pCard)
		: m_pCard(pCard)
	{
		m_SelfFilter.AddComparer(new SpecificCardComparer(pCard));
	}

	BOOL IsPlayable(BOOL bIncludeTricks)
	{
		CPlayer* pController = m_pCard->GetController();
		return pController && CSpeedSupport::HasMaxSpeed(pController);
	}

	void AddTrait(CAbility* pAbility)
	{
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(pAbility, CPlayableIfTrait::PlayableCallback(this, &CDftMaxSpeedSupport::IsPlayable)));
		pAbility->Add(cpTrait.GetPointer());
	}

	void AddGraveyardDraw()
	{
		counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CDrawCardSpell>>(m_pCard, _T("3"), 1));
		cpAbility->SetGraveyardOnly();
		cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_SelfFilter);
		AddTrait(cpAbility.GetPointer());
		m_pCard->AddAbility(cpAbility.GetPointer());
	}

protected:
	CCard* m_pCard;
	CCardFilter m_SelfFilter;
};

// A Mount or a Vehicle, or the creature a Vehicle is now (its IsAlsoA token): "Mounts and Vehicles you control get +1/+1"
struct DftMountOrVehicleCreatureComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		if (!pCard)
			return false;
		if (CCrewSupport::Find(pCard) || CSaddleSupport::Find(pCard) || CreatureTypeComparer(CREATURE_TYPE(Mount), false)(pCard))
			return true;
		return pCard->GetIsAlsoOf() && CCrewSupport::Find(pCard->GetIsAlsoOf());
	}

	virtual DftMountOrVehicleCreatureComparer* Clone() const
	{
		return new DftMountOrVehicleCreatureComparer;
	}
};

// "Whenever this creature saddles a Mount or crews a Vehicle": the comparer of the CSpecialTrigger (CREWED_TRIGGER_ID /
// SADDLE_TRIGGER_ID) on the Mount or Vehicle; it remembers that permanent for the resolution
struct DftCrewedByComparer : public CardComparer
{
	DftCrewedByComparer(const CCard* pCreature, CCard** ppVehicle)
		: m_pCreature(pCreature), m_ppVehicle(ppVehicle)
	{}

	virtual bool operator()(const CCard* pCard) const
	{
		if (!CCrewSupport::CrewedOrSaddledBy(pCard, m_pCreature))
			return false;
		*m_ppVehicle = const_cast<CCard*>(pCard);
		return true;
	}

	virtual DftCrewedByComparer* Clone() const
	{
		return new DftCrewedByComparer(m_pCreature, m_ppVehicle);
	}

	const CCard* m_pCreature;
	CCard** m_ppVehicle;
};

//____________________________________________________________________________
//
class CBasriTomorrowsChampionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBasriTomorrowsChampionCard);

protected:
	bool BeforeCat(CAbilityAction* pAction);
	bool BeforeProtect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBrightfieldGliderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBrightfieldGliderCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforePump(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CBrightfieldMustangCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBrightfieldMustangCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeUntap(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CBulwarkOxCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBulwarkOxCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeProtect(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CCanyonVaulterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCanyonVaulterCard);

protected:
	void AddCrewedTrigger(int nTriggerId);
	bool BeforeFlying(CAbilityAction* pAction);

	CCard* m_pVehicle;	// the Mount or Vehicle this creature saddled or crewed last
};

//____________________________________________________________________________
//
class CCloudspireCaptainCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCloudspireCaptainCard);

protected:
	CCrewerSupport m_Crewer;
};

//____________________________________________________________________________
//
class CDaringMechanicCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDaringMechanicCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGloryheathLynxCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGloryheathLynxCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeSearch(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
	CCardFilter m_PlainsFilter;
};

//____________________________________________________________________________
//
class CGuardianSunmareCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGuardianSunmareCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeSearch(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
	CWardSupport m_Ward;
	CCardFilter m_SearchFilter;
};

//____________________________________________________________________________
//
class CGuidelightSynergistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGuidelightSynergistCard);
};

//____________________________________________________________________________
//
class CInterfaceAceCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CInterfaceAceCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);

	CCrewerSupport m_Crewer;
	int_ m_nUntapTurn;
};

//____________________________________________________________________________
//
class CLeoninSurveyorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLeoninSurveyorCard);

protected:
	CSpeedSupport m_Speed;
	CDuringYourTurnSupport m_DuringYourTurn;
	CDftMaxSpeedSupport m_MaxSpeed;
};

//____________________________________________________________________________
//
class CLotusguardDiscipleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLotusguardDiscipleCard);

protected:
	bool BeforeProtect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNestingBotCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNestingBotCard);

protected:
	bool BeforeServo(CAbilityAction* pAction);

	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CPrideoftheRoadCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPrideoftheRoadCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDoubleStrike(CAbilityAction* pAction);

	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CSundialDawnTyrantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSundialDawnTyrantCard);
};

//____________________________________________________________________________
//
class CSwiftwingAssailantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSwiftwingAssailantCard);

protected:
	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CUnswervingSlothCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnswervingSlothCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeUntap(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CVoyagerQuickwelderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVoyagerQuickwelderCard);
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Aetherdrift (DFT): a creature card with no abilities (approximation: no abilities in its list, keywords aside)
struct DftNoAbilitiesCreatureComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return pCard && pCard->GetCardType().IsCreature() && pCard->GetAbilityCount() == 0;
	}

	virtual DftNoAbilitiesCreatureComparer* Clone() const
	{
		return new DftNoAbilitiesCreatureComparer;
	}
};

//____________________________________________________________________________
//
class CAfterburnerExpertCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAfterburnerExpertCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CAgonasaurRexCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAgonasaurRexCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAlacrianJaguarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAlacrianJaguarCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforePump(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CAutarchMammothCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAutarchMammothCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeElephant(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CBeastriderVanguardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBeastriderVanguardCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_PermanentFilter;
};

//____________________________________________________________________________
//
class CDistrictMascotCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDistrictMascotCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeCounter(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CElvishRefuelerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CElvishRefuelerCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CFangDruidSummonerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFangDruidSummonerCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CFangGuardianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFangGuardianCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGreenbeltGuardianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGreenbeltGuardianCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);

	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CHazardoftheDunesCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHazardoftheDunesCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);

	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CJibbirikOmnivoreCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJibbirikOmnivoreCard);
};

//____________________________________________________________________________
//
class CLoxodonSurveyorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLoxodonSurveyorCard);

protected:
	CSpeedSupport m_Speed;
	CDftMaxSpeedSupport m_MaxSpeed;
};

//____________________________________________________________________________
//
class CMigratingKetradonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMigratingKetradonCard);

protected:
	bool BeforeGain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMoltTenderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMoltTenderCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COozePatrolCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COozePatrolCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COviyaAutomechArtisanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COviyaAutomechArtisanCard);

protected:
	bool BeforePut(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CPotholeMoleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPotholeMoleCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);

	CCardFilter m_LandFilter;
};

//____________________________________________________________________________
//
class CRegalImperiosaurCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRegalImperiosaurCard);
};

//____________________________________________________________________________
//
class CStampedingScurryfootCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStampedingScurryfootCard);

protected:
	bool BeforeElephant(CAbilityAction* pAction);

	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CTerrianWorldTyrantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTerrianWorldTyrantCard);
};

//____________________________________________________________________________
//
class CVenomsacLagacCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVenomsacLagacCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforePump(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CWebstrikeEliteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWebstrikeEliteCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
	void OnPermanentSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Aetherdrift (DFT): power equal to the greatest mana value among artifacts its controller controls (Daretti, Rocketeer Engineer;
// as CMatArtifactManaValueSupport, power only)
class CDftArtifactPowerSupport
{
public:
	CDftArtifactPowerSupport(CCreatureCard* pCard);

	void Update() const;

protected:
	bool SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	CCreatureCard* m_pCard;
	mutable CPowerModifier m_PowerModifier;
	mutable BOOL m_bApplied;
};

//____________________________________________________________________________
//
class CAdrenalineJockeyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAdrenalineJockeyCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeCounter(CAbilityAction* pAction);

	mutable CPlayer* m_pCaster;
};

//____________________________________________________________________________
//
class CBurnoutBashtronautCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBurnoutBashtronautCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CDarettiRocketeerEngineerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDarettiRocketeerEngineerCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CDftArtifactPowerSupport m_ArtifactPower;
	CSelectionSupport m_Selection;
	CCard* m_pChosen;
};

//____________________________________________________________________________
//
class CDraconauticsEngineerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDraconauticsEngineerCard);

protected:
	bool BeforeHaste(CAbilityAction* pAction);
	bool BeforeDragon(CAbilityAction* pAction);

	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CDracosaurAuxiliaryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDracosaurAuxiliaryCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeDamage(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CDynamiteDiverCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDynamiteDiverCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CCrewerSupport m_Crewer;
};

//____________________________________________________________________________
//
class CEndriderCatalyzerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEndriderCatalyzerCard);

protected:
	CSpeedSupport m_Speed;
	CDftMaxSpeedSupport m_MaxSpeed;
};

//____________________________________________________________________________
//
class CGastalBlockbusterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGastalBlockbusterCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
	void OnSacrificeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CCard* m_pTarget;
};

//____________________________________________________________________________
//
class CGildedGhodaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGildedGhodaCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeTreasure(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CGoblinSurveyorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGoblinSurveyorCard);

protected:
	CSpeedSupport m_Speed;
	CDftMaxSpeedSupport m_MaxSpeed;
};

//____________________________________________________________________________
//
class CGreasewrenchGoblinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGreasewrenchGoblinCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);

	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CHazoretGodseekerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHazoretGodseekerCard);

protected:
	bool BeforeEvasion(CAbilityAction* pAction);

	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CHowlsquadHeavyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHowlsquadHeavyCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeGoblin(CAbilityAction* pAction);
	bool BeforeMana(CAbilityAction* pAction);

	CSpeedSupport m_Speed;
	CDftMaxSpeedSupport m_MaxSpeed;
};

//____________________________________________________________________________
//
class CMagmakinArtilleristCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMagmakinArtilleristCard);

protected:
	bool SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer,
		CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMaraudingMakoCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMaraudingMakoCard);

protected:
	bool SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer,
		CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPacesetterParagonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPacesetterParagonCard);

protected:
	bool BeforeDoubleStrike(CAbilityAction* pAction);

	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CProwcatcherSpecialistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CProwcatcherSpecialistCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);

	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CRecklessVelocitaurCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRecklessVelocitaurCard);

protected:
	void AddCrewedTrigger(int nTriggerId);
	bool BeforePump(CAbilityAction* pAction);

	CCard* m_pVehicle;	// the Mount or Vehicle this creature saddled or crewed last
};

//____________________________________________________________________________
//
class CThunderheadGunnerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThunderheadGunnerCard);
};

//____________________________________________________________________________
//
class CTyroxSauridTyrantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTyroxSauridTyrantCard);
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
class CChitinGravestalkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChitinGravestalkerCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CDeathlessPilotCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDeathlessPilotCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CCrewerSupport m_Crewer;
};

//____________________________________________________________________________
//
class CEngineRatCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEngineRatCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGasGuzzlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGasGuzzlerCard);

protected:
	CSpeedSupport m_Speed;
	CDftMaxSpeedSupport m_MaxSpeed;
	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CGastalRaiderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGastalRaiderCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSpeedSupport m_Speed;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CGrimJavelineerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGrimJavelineerCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePump(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSurveil(CAbilityAction* pAction);

	CCard* m_pPumped;	// the creature that got +1/+0 this turn
	int m_nPumpedTurn;
};

//____________________________________________________________________________
//
class CKalakscionHungerTyrantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKalakscionHungerTyrantCard);
};

//____________________________________________________________________________
//
class CMutantSurveyorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMutantSurveyorCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CSpeedSupport m_Speed;
	CDftMaxSpeedSupport m_MaxSpeed;
};

//____________________________________________________________________________
//
class CPactdollTerrorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPactdollTerrorCard);

protected:
	bool SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRisenNecroregentCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRisenNecroregentCard);

protected:
	bool SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeZombie(CAbilityAction* pAction);

	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CShefetArchfiendCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShefetArchfiendCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStreakingOilgorgerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStreakingOilgorgerCard);

protected:
	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CTheSpeedDemonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTheSpeedDemonCard);

protected:
	bool SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);

	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CWickerfolkIndomitableCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWickerfolkIndomitableCard);

protected:
	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CWreckageWickerfolkCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWreckageWickerfolkCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWretchedDollCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWretchedDollCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Aetherdrift (DFT): a Vehicle (its card, or the creature it becomes when crewed or animated) (Mu Yanling, Wind Rider)
struct DftVehicleCreatureComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		if (!pCard)
			return false;
		if (CCrewSupport::Find(pCard))
			return true;
		return pCard->GetIsAlsoOf() && CCrewSupport::Find(pCard->GetIsAlsoOf());
	}

	virtual DftVehicleCreatureComparer* Clone() const
	{
		return new DftVehicleCreatureComparer;
	}
};

//____________________________________________________________________________
//
class CCaelornaCoralTyrantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCaelornaCoralTyrantCard);
};

//____________________________________________________________________________
//
class CDiversionUnitCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDiversionUnitCard);
};

//____________________________________________________________________________
//
class CGlitchGhostSurveyorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGlitchGhostSurveyorCard);

protected:
	CSpeedSupport m_Speed;
	CDftMaxSpeedSupport m_MaxSpeed;
};

//____________________________________________________________________________
//
class CGuidelightOptimizerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGuidelightOptimizerCard);
};

//____________________________________________________________________________
//
class CHowlersHeavyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHowlersHeavyCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKeenBuccaneerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKeenBuccaneerCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);

	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CMemoryGuardianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMemoryGuardianCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CMindspringMerfolkCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMindspringMerfolkCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CMuYanlingWindRiderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMuYanlingWindRiderCard);

protected:
	bool BeforeVehicle(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
		CPlayer* pToPlayer, Damage damage) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nStackSize;
	mutable int m_nTopActionID;
	mutable int m_nNode;
};

//____________________________________________________________________________
//
class CNimbleThopteristCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNimbleThopteristCard);

protected:
	bool BeforeThopter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSabotageStrategistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSabotageStrategistCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeShrink(CAbilityAction* pAction);
	bool BeforeCounters(CAbilityAction* pAction);

	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CScroungingSkyrayCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScroungingSkyrayCard);

protected:
	bool SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer,
		CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSkystreakEngineerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkystreakEngineerCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);

	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CSlickImitatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSlickImitatorCard);

protected:
	CSpeedSupport m_Speed;
	CDftMaxSpeedSupport m_MaxSpeed;
};

//____________________________________________________________________________
//
class CSpikeshellHarrierCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpikeshellHarrierCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTransitMageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTransitMageCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_SearchFilter;
};

//____________________________________________________________________________
//
class CVnwxtVerboseHostCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVnwxtVerboseHostCard);

protected:
	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Aetherdrift (DFT): the card has an odd number of counters on it (Sab-Sunen, Luxa Embodied)
struct DftOddCountersComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return pCard && (const_cast<CCard*>(pCard)->GetCounterContainer()->GetTotalCount() % 2) == 1;
	}

	virtual DftOddCountersComparer* Clone() const
	{
		return new DftOddCountersComparer;
	}
};

//____________________________________________________________________________
//
class CAatchikEmeraldRadianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAatchikEmeraldRadianCard);

protected:
	bool BeforeInsects(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBoomScholarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBoomScholarCard);

protected:
	bool BeforeTrample(CAbilityAction* pAction);

	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CBrightglassGearhulkCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBrightglassGearhulkCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_SearchFilter;
};

//____________________________________________________________________________
//
class CCaptainHowlerSeaScourgeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCaptainHowlerSeaScourgeCard);

protected:
	bool SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer,
		CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforePump(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
		CPlayer* pToPlayer, Damage damage) const;
	bool BeforeDraw(CAbilityAction* pAction);

	CWardSupport m_Ward;
	CCard* m_pPumped;	// the creature that got +2/+0 this turn
	int m_nPumpedTurn;
};

//____________________________________________________________________________
//
class CCaradoraHeartofAlacriaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCaradoraHeartofAlacriaCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_SearchFilter;
};

//____________________________________________________________________________
//
class CCloudspireCoordinatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCloudspireCoordinatorCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
	bool SetEnteredContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforePilots(CAbilityAction* pAction);

	mutable int m_nEnteredTurn;
	mutable int m_nEntered;		// Mounts and/or Vehicles that entered under your control this turn
};

//____________________________________________________________________________
//
class CCoalstokeGearhulkCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCoalstokeGearhulkCard);

protected:
	bool BeforeReanimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEmbalmedAscendantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEmbalmedAscendantCard);

protected:
	bool BeforeZombie(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDrain(CAbilityAction* pAction);

	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CFarFortuneEndBossCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFarFortuneEndBossCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDamage(CAbilityAction* pAction);

	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CFearlessSwashbucklerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFearlessSwashbucklerCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGastalThrillseekerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGastalThrillseekerCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CKetramosetheNewDawnCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKetramosetheNewDawnCard);

protected:
	bool SetExiledContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nStackSize;
	mutable int m_nTopActionID;
	mutable int m_nNode;
};

//____________________________________________________________________________
//
class CKolodinTriumphCasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKolodinTriumphCasterCard);

protected:
	bool SetEnteredContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSaddle(CAbilityAction* pAction);

	mutable std::list<CCard*> m_Entered;	// the Mounts and Vehicles whose triggers are waiting to resolve
};

//____________________________________________________________________________
//
class CLagorinSoulofAlacriaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLagorinSoulofAlacriaCard);

protected:
	bool SetSaddledContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeCounters(CAbilityAction* pAction);

	CSaddleSupport m_Saddle;
};

//____________________________________________________________________________
//
class CLootthePathfinderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLootthePathfinderCard);

protected:
	bool BeforeMana(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);

	CExhaustSupport m_Exhaust;
	CAbility* m_pManaAbilities[5];
};

//____________________________________________________________________________
//
class CMendicantCoreGuidelightCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMendicantCoreGuidelightCard);

protected:
	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class COildeepGearhulkCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COildeepGearhulkCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CWardSupport m_Ward;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CPyrewoodGearhulkCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPyrewoodGearhulkCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRedshiftRocketeerChiefCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRedshiftRocketeerChiefCard);

protected:
	bool BeforeWhite(CAbilityAction* pAction);
	bool BeforeBlue(CAbilityAction* pAction);
	bool BeforeBlack(CAbilityAction* pAction);
	bool BeforeRed(CAbilityAction* pAction);
	bool BeforeGreen(CAbilityAction* pAction);
	void AddPowerMana(CPlayer* pController, LPCTSTR strMana);
	bool BeforePut(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CExhaustSupport m_Exhaust;
	CSelectionSupport m_Selection;
	CCardFilter m_PermanentFilter;
};

//____________________________________________________________________________
//
class CRiptideGearhulkCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRiptideGearhulkCard);

protected:
	bool BeforeTuck(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSabSunenLuxaEmbodiedCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSabSunenLuxaEmbodiedCard);

protected:
	bool SetMainContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSamuttheDrivingForceCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSamuttheDrivingForceCard);

protected:
	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CSitaVarmaMaskedRacerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSitaVarmaMaskedRacerCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);

	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CSkyserpentSeekerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkyserpentSeekerCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);

	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CVeteranBeastriderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVeteranBeastriderCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWinterCursedRiderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWinterCursedRiderCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);

	CWardSupport m_Ward;
	CExhaustSupport m_Exhaust;
	CCardFilter m_ArtifactCardFilter;
	CAbility* m_pAbilities[7];	// the exhaust ability for X = 1 to 7
};

//____________________________________________________________________________
//
class CZahurGlorysPastCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CZahurGlorysPastCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeZombie(CAbilityAction* pAction);

	CSpeedSupport m_Speed;
	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CAetherjacketCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAetherjacketCard);
};

//____________________________________________________________________________
//
class CCameraLauncherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCameraLauncherCard);

protected:
	bool BeforeThopter(CAbilityAction* pAction);

	CExhaustSupport m_Exhaust;
};

//____________________________________________________________________________
//
class CPitAutomatonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPitAutomatonCard);
};

//____________________________________________________________________________
//
class CTicketTortoiseCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTicketTortoiseCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWalkingSarcophagusCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWalkingSarcophagusCard);

protected:
	CSpeedSupport m_Speed;
};

//____________________________________________________________________________
//
class CWreckRemoverCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWreckRemoverCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
