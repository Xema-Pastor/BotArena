#pragma once

//____________________________________________________________________________
//
__declspec(dllexport)
counted_ptr<CCard> _cdecl CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID);

//____________________________________________________________________________
//
// Helpers (from Ixalan, see no_vale/PATRONES_MOTOR.md)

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

class CBroUnearthSupport
{
public:
	CBroUnearthSupport(CCard* pCard);

	CAbility* AddUnearth(LPCTSTR strCost);

protected:
	bool BeforeUnearth(CAbilityAction* pAction);

	CCard* m_pCard;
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

class CColorMaskCondition
{
public:
	CColorMaskCondition(CCard* pCard, int nMask) : m_pCard(pCard), m_nMask(nMask) {}

	BOOL IsPlayable(BOOL bIncludeTricks);

protected:
	CCard* m_pCard;
	int m_nMask;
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

class CCrystalBase : public CInPlaySpellCard
{
protected:
	CCrystalBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2, LPCTSTR strMana3);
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

class CDftRacewayBase : public CNonbasicLandCard
{
protected:
	CDftRacewayBase(CGame* pGame, LPCTSTR strCardName, UINT nID);

public:
	BOOL HasMaxSpeed(BOOL bIncludeTricks);

protected:

	CSpeedSupport m_Speed;
};

class CDftRoadsBase : public CNonbasicLandCard
{
protected:
	CDftRoadsBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana);

	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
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

class CDskDamageDestroyAuraBase : public CChgPwrTghAttrEnchantCard
{
protected:
	CDskDamageDestroyAuraBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost);

	bool SetDamagedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
		CCreatureCard* pToCreature, Damage damage) const;
	bool BeforeDestroyEnchanted(CAbilityAction* pAction);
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

class CDskLifeLandBase : public CNonbasicLandCard
{
protected:
	CDskLifeLandBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2);

	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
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

class CDskVergeBase : public CNonbasicLandCard
{
protected:
	CDskVergeBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2,
		LPCTSTR strLands1, LPCTSTR strLands2);

	BOOL CanTapSecond(BOOL bIncludeTricks);

	LPCTSTR m_strLands1;	// predefined filters ("Swamps", "Mountains"...)
	LPCTSTR m_strLands2;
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

class CDskDreadEquipmentBase : public CLciEquipmentBase
{
protected:
	CDskDreadEquipmentBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost);

	bool BeforeDreadAttach(CAbilityAction* pAction);

	CDskManifestDreadSupport m_Dread;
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

class CMentorSupport
{
public:
	CMentorSupport(CCreatureCard* pCreature);

	CAbility* AddMentorAbility();

protected:
	bool OnMentorResolving(CAbilityAction* pAction);

	CCreatureCard* m_pCreature;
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

class CNeoMarchBase : public CCard
{
protected:
	CNeoMarchBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType color);

	void SetMarchSpell(CSpell* pSpell, int nExiled);
	int GetMarchX(CAbilityAction* pAction) const;

	CCardFilter m_ExileFilter;
	CSpell* m_pSpells[4];
};

class CNeoSagaBase : public CInPlaySpellCard
{
protected:
	CNeoSagaBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, LPCTSTR strBackName);

	bool BeforeTransform(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	CString m_strBackName;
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

class COneForMirrodinSupport
{
public:
	COneForMirrodinSupport(CCard* pCard);

	void AddForMirrodin();

protected:
	bool BeforeRebel(CAbilityAction* pAction);

	CCard* m_pCard;
};

class COtjDesertDualBase : public CDmuDualBase
{
protected:
	COtjDesertDualBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2);

	bool BeforeDamage(CAbilityAction* pAction);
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

class CRuneBase : public CEnchantCard
{
protected:
	CRuneBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, int nPower, int nToughness,
		CreatureKeyword creatureKeyword, CardKeyword cardKeyword);

	bool BeforeDraw(CAbilityAction* pAction);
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

class CSncAuraBase : public CChgPwrTghAttrEnchantCard
{
protected:
	CSncAuraBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, int nPower, int nToughness, CreatureKeyword keyword);

	void AddEnchantedDiesTrigger(CAbility::ResolutionStartedCallback callback);
	void AddEnchantedDamageTrigger(CAbility::ResolutionStartedCallback callback);
	bool SetEnchantedDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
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

class CSnowDualBase : public CNonbasicLandCard
{
protected:
	CSnowDualBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landTypes, LPCTSTR strMana1, LPCTSTR strMana2);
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

class CTokenEquipmentBase : public CInPlaySpellCard
{
protected:
	CTokenEquipmentBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, LPCTSTR strPayCost,
		LPCTSTR strTokenName, UINT uTokenID, LPCTSTR strEquipCost, int nPower, int nToughness, CreatureKeyword keywords);

	bool BeforeToken(CAbilityAction* pAction);

	CString m_strTokenName;
	UINT m_uTokenID;
};

class CTriomeBase : public CNonbasicLandCard
{
protected:
	CTriomeBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landType,
		LPCTSTR strMana1, LPCTSTR strMana2, LPCTSTR strMana3);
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

class CTdmVillageBase : public CNonbasicLandCard
{
protected:
	CTdmVillageBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana, LPCTSTR strFilter1, LPCTSTR strFilter2);

	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
	LPCTSTR m_strFilter1;
	LPCTSTR m_strFilter2;
};

class CTdmBeholdSupport
{
public:
	CTdmBeholdSupport(CCard* pCard);

	// The versions of the spell that behold a Dragon (strText: the ability text before " (behold ...). Casts")
	void SetBeholdSpells(CSpell* pControlSpell, CSpell* pRevealSpell, LPCTSTR strText);
	// Was a Dragon beheld to cast the spell?
	BOOL WasBeheld(CAbilityAction* pAction) const;
	// Can pPlayer behold a Dragon (for "you may behold a Dragon" in a trigger)?
	BOOL CanBehold(CPlayer* pPlayer) const;

protected:
	BOOL ControlsDragon(BOOL bIncludeTricks);

	CCard* m_pCard;
	CCardFilter m_DragonFilter;
	CSpell* m_pControlSpell;
	CSpell* m_pRevealSpell;
};

class CTdmSiegeBase : public CInPlaySpellCard
{
protected:
	CTdmSiegeBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, LPCTSTR strMode1, LPCTSTR strMode2);

	OVERRIDE(void, Move)(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType,
		CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);
	void OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void SetStaticMode(int nMode, CCardAbilityModifier::CreateAbilityCallback callback);
	void EndStaticMode();

	CSelectionSupport m_ModeSelection;
	CString m_strMode1;
	CString m_strMode2;
	int m_nMode;		// 0: none chosen, 1: the first clan, 2: the second clan
	int m_nStaticMode;	// the mode with a static ability (0: none)
	CCardAbilityModifier::CreateAbilityCallback m_StaticCallback;
	BOOL m_bStaticAdded;
};

class CTdmDragonstormBase : public CInPlaySpellCard
{
protected:
	CTdmDragonstormBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost);

	bool BeforeReturnToHand(CAbilityAction* pAction);
};

class CTdmMonumentBase : public CInPlaySpellCard
{
protected:
	CTdmMonumentBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landTypes, LPCTSTR strFilterName);

	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_LandFilter;
};

class CTdmEndureSupport
{
public:
	CTdmEndureSupport(CCard* pCard);

	void Endure(CPlayer* pController, int nCount);
	// "<another creature> endures N" (Warden of the Grove)
	void EndureCreature(CPlayer* pController, int nCount, CCard* pCreature);

protected:
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void CreateSpirit(CPlayer* pController, int nCount);

	CCard* m_pCard;
	CSelectionSupport m_Selection;
};

class CTdmRenewSupport
{
public:
	CTdmRenewSupport(CCard* pCard);

	CTargeting* AddRenew(LPCTSTR strCost, CAbility::ResolutionStartedCallback callback);

protected:
	CCard* m_pCard;
	CCardFilter m_SelfFilter;
};

class CTdmCounterConditionSupport
{
public:
	CTdmCounterConditionSupport(CCard* pCard);

	void Add(CEnchantment* pEnchantment);
	void AddTriggers();

	// The player controls a creature with a counter on it
	static BOOL ControlsCreatureWithCounter(CPlayer* pPlayer);

	// Another condition on the controller (default: ControlsCreatureWithCounter)
	typedef BOOL (*ConditionFunction)(CPlayer* pPlayer);
	void SetCondition(ConditionFunction condition)	{ m_Condition = condition; }

protected:
	ConditionFunction m_Condition;

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	void Update() const;

	CCard* m_pCard;
	std::vector<CEnchantment*> m_Enchantments;
};

// Comparers (from CardTarkirDragonstorm.h and earlier modules)
// Comparers (from CardTarkirDragonstorm.h)
// A creature with power N or greater (the tap cost of Harmonize)
struct TdmPowerAtLeastComparer : public CardComparer
{
	TdmPowerAtLeastComparer(int nPower) : m_nPower(nPower) {}

	virtual bool operator()(const CCard* pCard) const
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pCard);
		return pCreature && pCard->GetCardType().IsCreature() && (int)pCreature->GetPower() >= m_nPower;
	}

	virtual TdmPowerAtLeastComparer* Clone() const
	{
		return new TdmPowerAtLeastComparer(m_nPower);
	}

protected:
	int m_nPower;
};

//____________________________________________________________________________
//
// The creatures with at least N colors (the equip cost of Dragonfire Blade)
struct TdmColorCountComparer : public CardComparer
{
	TdmColorCountComparer(int nColors) : m_nColors(nColors) {}

	virtual bool operator()(const CCard* pCard) const
	{
		if (!pCard->GetCardType().IsCreature())
			return false;
		int nCount = 0;
		if (CardTypeComparer(CardType::White, false)(pCard)) ++nCount;
		if (CardTypeComparer(CardType::Blue, false)(pCard)) ++nCount;
		if (CardTypeComparer(CardType::Black, false)(pCard)) ++nCount;
		if (CardTypeComparer(CardType::Red, false)(pCard)) ++nCount;
		if (CardTypeComparer(CardType::Green, false)(pCard)) ++nCount;
		return nCount >= m_nColors;
	}

	virtual TdmColorCountComparer* Clone() const
	{
		return new TdmColorCountComparer(m_nColors);
	}

protected:
	int m_nColors;
};

//____________________________________________________________________________
//
// The creatures without flying (Charring Bite)
struct TdmWithoutFlyingComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pCard);
		return pCreature && pCard->GetCardType().IsCreature() &&
			!const_cast<CCreatureCard*>(pCreature)->GetCreatureKeyword()->Flying();
	}

	virtual TdmWithoutFlyingComparer* Clone() const
	{
		return new TdmWithoutFlyingComparer();
	}
};

//____________________________________________________________________________
//
// The cards of a list (the cards just milled, Ainok Wayfarer)
struct TdmInListComparer : public CardComparer
{
	TdmInListComparer(const std::vector<const CCard*>& cards) : m_Cards(cards) {}

	virtual bool operator()(const CCard* pCard) const
	{
		for (size_t i = 0; i < m_Cards.size(); ++i)
			if (m_Cards[i] == pCard)
				return true;
		return false;
	}

	virtual TdmInListComparer* Clone() const
	{
		return new TdmInListComparer(m_Cards);
	}

protected:
	std::vector<const CCard*> m_Cards;
};

// The creatures whose power is at least the source's power (the creatures that can block Formation Breaker)
struct TdmPowerAtLeastSourceComparer : public CardComparer
{
	TdmPowerAtLeastSourceComparer(const CCard* pSource) : m_pSource(pSource) {}

	virtual bool operator()(const CCard* pCard) const
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pCard);
		const CCreatureCard* pSource = dynamic_cast<const CCreatureCard*>(m_pSource);
		if (!pCreature || !pSource)
			return true;
		return (int)pCreature->GetPower() >= (int)pSource->GetPower();
	}

	virtual TdmPowerAtLeastSourceComparer* Clone() const
	{
		return new TdmPowerAtLeastSourceComparer(m_pSource);
	}

protected:
	const CCard* m_pSource;
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// The creatures that were dealt damage this turn (the damage marked on them, Unsparing Boltcaster)
struct TdmDamagedComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pCard);
		return pCreature && pCard->GetCardType().IsCreature() && (int)pCreature->GetDamage() > 0;
	}

	virtual TdmDamagedComparer* Clone() const
	{
		return new TdmDamagedComparer;
	}
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// The untapped creatures (Dragonologist)
struct TdmUntappedComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return !pCard->GetOrientation()->IsTapped();
	}

	virtual TdmUntappedComparer* Clone() const
	{
		return new TdmUntappedComparer;
	}
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// The attacking tokens (Bone-Cairn Butcher)
struct TdmAttackingTokenComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pCard);
		return pCreature && pCard->GetCardType().IsToken() && pCreature->IsAttacking();
	}

	virtual TdmAttackingTokenComparer* Clone() const
	{
		return new TdmAttackingTokenComparer;
	}
};

// Comparers (from CardAetherdrift.h)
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
// Edge of Eternities: mechanics (Warp, Station, Void) and tokens
#define EOE_WARP_ABILITY_NAME		_T("Warp")	// CStack::AddAction counts the spells cast with this name (Void)
#define EOE_WARPED_ABILITY_NAME		_T("Cast after warp")
#define ROBOT_A_TOKEN_NAME			_T("Robot (A)")
#define ROBOT_A_TOKEN_ID			55345
#define DRONE_B_TOKEN_NAME			_T("Drone (B)")
#define DRONE_B_TOKEN_ID			55346

//____________________________________________________________________________
//
// Warp (Edge of Eternities): "You may cast this card from your hand for its warp cost. Exile this permanent at the beginning of
// the next end step, then you may cast it from exile on a later turn." As Blitz (Streets of New Capenna) and Plot (the spell
// cast from exile). The warp spell is named EOE_WARP_ABILITY_NAME: CStack::AddAction counts it for Void.
// Approximation: any exile of the warped permanent counts as the warp exile.
class CEoeWarpSupport
{
public:
	CEoeWarpSupport(CCard* pCard);
	~CEoeWarpSupport();

	// "Warp <cost>": the warp spell (from the hand) and the spell cast from exile (its mana cost) after the warp exile
	CSpell* AddWarp(LPCTSTR strCost);
	// Another warp spell from another zone (Timeline Culler: from the graveyard); call AddWarp first
	CSpell* AddWarpSpell(LPCTSTR strCost, ZoneId fromZone);

	// The permanent was cast for its warp cost (Full Bore)
	BOOL IsWarped() const;
	// The card is in exile after the warp exile ("a warped card in exile")
	BOOL IsWarpExiled() const;

	static CEoeWarpSupport* Find(const CCard* pCard);
	static BOOL HasWarp(const CCard* pCard)	{ return Find(pCard) != NULL; }
	static BOOL IsWarpedCard(const CCard* pCard);
	static BOOL IsWarpExiledCard(const CCard* pCard);

protected:
	bool OnWarpResolving(CAbilityAction* pAction);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	BOOL CanCastFromExile(BOOL bIncludeTricks);
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CCard* m_pCard;
	BOOL m_bTriggerAdded;
	mutable BOOL m_bPending;			// the warp spell is resolving (it enters warped)
	mutable BOOL m_bWarpedPermanent;	// the permanent was cast for its warp cost
	BOOL m_bWarpExiled;					// in exile after the warp exile
	int m_nExiledTurn;					// the turn of the warp exile (it can't be cast that turn)
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
// Station (Edge of Eternities): "Tap another creature you control: Put charge counters equal to its power on this permanent.
// Station only as a sorcery." Spacecraft are artifact creatures (an animation token of ATokens, as the Vehicles) while they have
// N or more charge counters; Planets are lands with station.
// - Static abilities at N+: EoeSetChargeThreshold(pEnchantment, N) (as the Level up of Rise of the Eldrazi).
// - Triggered abilities at N+: the context function checks m_Station.HasCharge(N).
// - Activated abilities at N+: m_Station.AddThresholdAbility(pAbility, N) (up to four).
class CEoeStationSupport
{
public:
	CEoeStationSupport(CCard* pCard);
	~CEoeStationSupport();

	// The station ability
	CAbility* AddStation();
	// Spacecraft: an artifact creature (strCreature, uID: the token of ATokens) at nThreshold+
	void SetSpacecraft(int nThreshold, LPCTSTR strCreature, UINT uID);
	// Planet (a land with station)
	void SetPlanet()								{ m_bPlanet = TRUE; }

	int GetCharge() const;
	BOOL HasCharge(int nThreshold) const			{ return GetCharge() >= nThreshold; }

	// An activated ability that can be activated only at nThreshold+
	void AddThresholdAbility(CAbility* pAbility, int nThreshold);

	// Updates the creature animation of a Spacecraft (the charge counters changed)
	void Update() const;

	static CEoeStationSupport* Find(const CCard* pCard);	// also from the animation token of a Spacecraft
	static BOOL IsSpacecraft(const CCard* pCard);
	static BOOL IsPlanet(const CCard* pCard);

protected:
	bool OnStation(CAbilityAction* pAction);
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	BOOL CanUseAbility0(BOOL bIncludeTricks)		{ return HasCharge(m_nAbilityThresholds[0]); }
	BOOL CanUseAbility1(BOOL bIncludeTricks)		{ return HasCharge(m_nAbilityThresholds[1]); }
	BOOL CanUseAbility2(BOOL bIncludeTricks)		{ return HasCharge(m_nAbilityThresholds[2]); }
	BOOL CanUseAbility3(BOOL bIncludeTricks)		{ return HasCharge(m_nAbilityThresholds[3]); }

	CCard* m_pCard;
	CCardFilter m_TapFilter;
	BOOL m_bPlanet;
	int m_nCreatureThreshold;			// 0: not a Spacecraft (or a Spacecraft that never becomes a creature)
	CString m_strCreature;
	UINT m_uID;
	mutable int m_nAnimationId;			// the IsAlsoA of the animation (-1: none)
	int m_nAbilityThresholds[4];
	int m_nAbilityCount;
};

//____________________________________________________________________________
//
// A Spacecraft (as a target: "target Spacecraft", also its animation token)
struct EoeSpacecraftComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return CEoeStationSupport::IsSpacecraft(pCard) == TRUE;
	}

	virtual EoeSpacecraftComparer* Clone() const
	{
		return new EoeSpacecraftComparer();
	}
};

// A Spacecraft or a Planet (Drill Too Deep)
struct EoeSpacecraftOrPlanetComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return CEoeStationSupport::Find(pCard) != NULL;
	}

	virtual EoeSpacecraftOrPlanetComparer* Clone() const
	{
		return new EoeSpacecraftOrPlanetComparer();
	}
};

// A card with warp (Blade of the Swarm: "target exiled card with warp")
struct EoeHasWarpComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return CEoeWarpSupport::HasWarp(pCard) == TRUE;
	}

	virtual EoeHasWarpComparer* Clone() const
	{
		return new EoeHasWarpComparer();
	}
};

// A warped card in exile (Close Encounter)
struct EoeWarpExiledComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return CEoeWarpSupport::IsWarpExiledCard(pCard) == TRUE;
	}

	virtual EoeWarpExiledComparer* Clone() const
	{
		return new EoeWarpExiledComparer();
	}
};

//____________________________________________________________________________
//
// A Planet: "This land enters tapped. {T}: Add <mana>. Station"
class CEoePlanetBase : public CNonbasicLandCard
{
protected:
	CEoePlanetBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana);

	CEoeStationSupport m_Station;
};

//____________________________________________________________________________
//
class CAdagiaWindsweptBastionCard : public CEoePlanetBase
{
	DECLARE_CARD_CSTOR(CAdagiaWindsweptBastionCard);

protected:
	bool BeforeCopy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCommandBridgeCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CCommandBridgeCard);
};

//____________________________________________________________________________
//
class CEvendoWakingHavenCard : public CEoePlanetBase
{
	DECLARE_CARD_CSTOR(CEvendoWakingHavenCard);

protected:
	bool BeforeMana(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKavaronMemorialWorldCard : public CEoePlanetBase
{
	DECLARE_CARD_CSTOR(CKavaronMemorialWorldCard);

protected:
	bool BeforeRobot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSecludedStarforgeCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CSecludedStarforgeCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CCardFilter m_TapFilter;
};

//____________________________________________________________________________
//
class CSusurSecundiVoidAltarCard : public CEoePlanetBase
{
	DECLARE_CARD_CSTOR(CSusurSecundiVoidAltarCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUthrosTitanicGodcoreCard : public CEoePlanetBase
{
	DECLARE_CARD_CSTOR(CUthrosTitanicGodcoreCard);

protected:
	bool BeforeMana(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTezzeretCruelCaptainCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CTezzeretCruelCaptainCard);

protected:
	bool BeforeLoyalty(CAbilityAction* pAction);
	bool BeforeUntap(CAbilityAction* pAction);
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_SearchFilter;
};

//____________________________________________________________________________
//
#define MUNITIONS_TOKEN_NAME		_T("Munitions")
#define MUNITIONS_TOKEN_ID			55347

//____________________________________________________________________________
//
class CBioengineeredFutureCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBioengineeredFutureCard);

protected:
	bool BeforeLander(CAbilityAction* pAction);
	bool SetEntersContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

//____________________________________________________________________________
//
class CChoraleOfTheVoidCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CChoraleOfTheVoidCard);

protected:
	bool SetEnchantedAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
		AttackSubject attacked) const;
	bool BeforeReanimate(CAbilityAction* pAction);
	bool SetNoVoidContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeSacrifice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCryoshatterCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CCryoshatterCard);

protected:
	bool SetDamagedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
		CCreatureCard* pToCreature, Damage damage) const;
	bool SetTappedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard,
		Orientation fromOrientation, Orientation toOrientation) const;
	bool BeforeDestroyEnchanted(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEusocialEngineeringCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CEusocialEngineeringCard);

protected:
	bool BeforeRobot(CAbilityAction* pAction);

	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CHardlightContainmentCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CHardlightContainmentCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CMeltstridersResolveCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CMeltstridersResolveCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPainForAllCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CPainForAllCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool SetDamagedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
		CCreatureCard* pToCreature, Damage damage) const;
	bool BeforeDamageOpponents(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSeamRipCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSeamRipCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CSotheraTheSupervoidCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSotheraTheSupervoidCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool SetNoCreaturesContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeReturn(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void PutOntoBattlefield(CCard* pCard, CPlayer* pController);

	CCountedCardContainer_ m_Exiled;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CTerrasymbiosisCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTerrasymbiosisCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool BeforeDraw(CAbilityAction* pAction);

	int m_nDrawTurn;	// the turn it last drew ("Do this only once each turn")
};

//____________________________________________________________________________
//
class CTractorBeamCard : public CCard
{
	DECLARE_CARD_CSTOR(CTractorBeamCard);

protected:
	void OnResolutionCompleted(const CAbilityAction* pAbilityAction, BOOL bResult);

	ListenerPtr<ResolutionCompletedEventSource::Listener> m_cpEventListener;
};

//____________________________________________________________________________
//
class CWeaponsManufacturingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CWeaponsManufacturingCard);

protected:
	bool BeforeMunitions(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// Sorceries
class CBeyondTheQuietCard : public CCard
{
	DECLARE_CARD_CSTOR(CBeyondTheQuietCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDecodeTransmissionsCard : public CCard
{
	DECLARE_CARD_CSTOR(CDecodeTransmissionsCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDevastatingOnslaughtCard : public CCard
{
	DECLARE_CARD_CSTOR(CDevastatingOnslaughtCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEmbraceOblivionCard : public CCard
{
	DECLARE_CARD_CSTOR(CEmbraceOblivionCard);

protected:
	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CHonorCard : public CCard
{
	DECLARE_CARD_CSTOR(CHonorCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHymnOfTheFallerCard : public CCard
{
	DECLARE_CARD_CSTOR(CHymnOfTheFallerCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMutinousMassacreCard : public CCard
{
	DECLARE_CARD_CSTOR(CMutinousMassacreCard);

protected:
	bool BeforeOdd(CAbilityAction* pAction);
	bool BeforeEven(CAbilityAction* pAction);
	void Massacre(CPlayer* pController, int nParity);
};

//____________________________________________________________________________
//
class COrbitalPlungeCard : public CCard
{
	DECLARE_CARD_CSTOR(COrbitalPlungeCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPlasmaBoltCard : public CCard
{
	DECLARE_CARD_CSTOR(CPlasmaBoltCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPullThroughTheWeftCard : public CCard
{
	DECLARE_CARD_CSTOR(CPullThroughTheWeftCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRuinousRampageCard : public CCard
{
	DECLARE_CARD_CSTOR(CRuinousRampageCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSamisCuriosityCard : public CCard
{
	DECLARE_CARD_CSTOR(CSamisCuriosityCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScoutForSurvivorsCard : public CCard
{
	DECLARE_CARD_CSTOR(CScoutForSurvivorsCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScroungeForEternityCard : public CCard
{
	DECLARE_CARD_CSTOR(CScroungeForEternityCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CShatteredWingsCard : public CCard
{
	DECLARE_CARD_CSTOR(CShatteredWingsCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSingularityRuptureCard : public CCard
{
	DECLARE_CARD_CSTOR(CSingularityRuptureCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpaceTimeAnomalyCard : public CCard
{
	DECLARE_CARD_CSTOR(CSpaceTimeAnomalyCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSystemsOverrideCard : public CCard
{
	DECLARE_CARD_CSTOR(CSystemsOverrideCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTemporalInterventionCard : public CCard
{
	DECLARE_CARD_CSTOR(CTemporalInterventionCard);

protected:
	BOOL HasVoidNow(BOOL bIncludeTricks);

	CCardFilter m_NonlandFilter;
};

//____________________________________________________________________________
//
class CTragicTrajectoryCard : public CCard
{
	DECLARE_CARD_CSTOR(CTragicTrajectoryCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVoteOutCard : public CCard
{
	DECLARE_CARD_CSTOR(CVoteOutCard);

protected:
	void AddVoteOutSpell(LPCTSTR strCost, int nTapped);
};

//____________________________________________________________________________
//
class CZeroPointBalladCard : public CCard
{
	DECLARE_CARD_CSTOR(CZeroPointBalladCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
// Instants
class CArchenemysCharmCard : public CCard
{
	DECLARE_CARD_CSTOR(CArchenemysCharmCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBiosynthicBurstCard : public CCard
{
	DECLARE_CARD_CSTOR(CBiosynthicBurstCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCerebralDownloadCard : public CCard
{
	DECLARE_CARD_CSTOR(CCerebralDownloadCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCloseEncounterCard : public CCard
{
	DECLARE_CARD_CSTOR(CCloseEncounterCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CConsultTheStarChartsCard : public CCard
{
	DECLARE_CARD_CSTOR(CConsultTheStarChartsCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CManaCost m_KickerCost;
};

//____________________________________________________________________________
//
class CCutPropulsionCard : public CCard
{
	DECLARE_CARD_CSTOR(CCutPropulsionCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDarkEnduranceCard : public CCard
{
	DECLARE_CARD_CSTOR(CDarkEnduranceCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDepressurizeCard : public CCard
{
	DECLARE_CARD_CSTOR(CDepressurizeCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDesculptingBlastCard : public CCard
{
	DECLARE_CARD_CSTOR(CDesculptingBlastCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDiplomaticRelationsCard : public CCard
{
	DECLARE_CARD_CSTOR(CDiplomaticRelationsCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDivertDisasterCard : public CCard
{
	DECLARE_CARD_CSTOR(CDivertDisasterCard);
};

//____________________________________________________________________________
//
class CDrillTooDeepCard : public CCard
{
	DECLARE_CARD_CSTOR(CDrillTooDeepCard);

protected:
	bool BeforeCharge(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDualSunTechniqueCard : public CCard
{
	DECLARE_CARD_CSTOR(CDualSunTechniqueCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEmergencyEjectCard : public CCard
{
	DECLARE_CARD_CSTOR(CEmergencyEjectCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFocusFireCard : public CCard
{
	DECLARE_CARD_CSTOR(CFocusFireCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFullBoreCard : public CCard
{
	DECLARE_CARD_CSTOR(CFullBoreCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGravkillCard : public CCard
{
	DECLARE_CARD_CSTOR(CGravkillCard);
};

//____________________________________________________________________________
//
class CInvasiveManeuversCard : public CCard
{
	DECLARE_CARD_CSTOR(CInvasiveManeuversCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLithobrakingCard : public CCard
{
	DECLARE_CARD_CSTOR(CLithobrakingCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLostInSpaceCard : public CCard
{
	DECLARE_CARD_CSTOR(CLostInSpaceCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CSncTopOrBottomSupport m_TopOrBottom;
};

//____________________________________________________________________________
//
class CMentalModulationCard : public CCard
{
	DECLARE_CARD_CSTOR(CMentalModulationCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	BOOL IsYourTurn(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CRadiantStrikeCard : public CCard
{
	DECLARE_CARD_CSTOR(CRadiantStrikeCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRerouteSystemsCard : public CCard
{
	DECLARE_CARD_CSTOR(CRerouteSystemsCard);

protected:
	bool BeforeIndestructible(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRigForWarCard : public CCard
{
	DECLARE_CARD_CSTOR(CRigForWarCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScourForScrapCard : public CCard
{
	DECLARE_CARD_CSTOR(CScourForScrapCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeBoth(CAbilityAction* pAction);

	CCardFilter m_ArtifactFilter;
};

//____________________________________________________________________________
//
class CSeedshipImpactCard : public CCard
{
	DECLARE_CARD_CSTOR(CSeedshipImpactCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnravelCard : public CCard
{
	DECLARE_CARD_CSTOR(CUnravelCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CZealousDisplayCard : public CCard
{
	DECLARE_CARD_CSTOR(CZealousDisplayCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// A Spacecraft: an artifact with station that is an artifact creature (the token of ATokens) at nThreshold+ (0: never)
class CEoeSpacecraftBase : public CInPlaySpellCard
{
protected:
	CEoeSpacecraftBase(CGame* pGame, LPCTSTR strCardName, CardType cardType, UINT nID, LPCTSTR strCost,
		int nThreshold, LPCTSTR strCreature, UINT uCreatureID);

	// "Whenever this Spacecraft attacks, <effect>" (the attacking creature is its animation token)
	void AddSelfAttackTrigger(CAbility::ResolutionStartedCallback callback, BOOL bOptional = FALSE);
	bool SetSelfAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
		AttackSubject attacked) const;

	// The creature it is (its animation token), or NULL
	CCreatureCard* GetSpacecraftCreature() const;

	CEoeStationSupport m_Station;
};

//____________________________________________________________________________
//
class CAllFatesScrollCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CAllFatesScrollCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAtmosphericGreenhouseCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CAtmosphericGreenhouseCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAtomicMicrosizerCard : public CLciEquipmentBase
{
	DECLARE_CARD_CSTOR(CAtomicMicrosizerCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAuxiliaryBoostersCard : public CLciEquipmentBase
{
	DECLARE_CARD_CSTOR(CAuxiliaryBoostersCard);

protected:
	bool BeforeRobot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCryogenRelicCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCryogenRelicCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeStun(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDawnsireSunstarDreadnoughtCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CDawnsireSunstarDreadnoughtCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDebrisFieldCrusherCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CDebrisFieldCrusherCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDubiousDelicacyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDubiousDelicacyCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
	bool BeforeGainLife(CAbilityAction* pAction);
	bool BeforeLoseLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEntropicBattlecruiserCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CEntropicBattlecruiserCard);

protected:
	bool SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer,
		CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeLoseLife(CAbilityAction* pAction);
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExtinguisherBattleshipCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CExtinguisherBattleshipCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFellGravshipCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CFellGravshipCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);

	CCardFilter m_ReturnFilter;
};

//____________________________________________________________________________
//
class CGalvanizingSawshipCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CGalvanizingSawshipCard);
};

//____________________________________________________________________________
//
class CHylderbladeCard : public CLciEquipmentBase
{
	DECLARE_CARD_CSTOR(CHylderbladeCard);

protected:
	bool SetVoidContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeAttach(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIllvoiLightJammerCard : public CLciEquipmentBase
{
	DECLARE_CARD_CSTOR(CIllvoiLightJammerCard);

protected:
	bool BeforeAttach(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInfiniteGuidelineStationCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CInfiniteGuidelineStationCard);

protected:
	bool BeforeRobots(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLarvalScoutlanderCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CLarvalScoutlanderCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CLumenClassFrigateCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CLumenClassFrigateCard);
};

//____________________________________________________________________________
//
class CMeldedMoxiteCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMeldedMoxiteCard);

protected:
	bool BeforeRummage(CAbilityAction* pAction);
	bool BeforeRobot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMeltstridersGearCard : public CLciEquipmentBase
{
	DECLARE_CARD_CSTOR(CMeltstridersGearCard);

protected:
	bool BeforeAttach(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNutrientBlockCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CNutrientBlockCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPinnacleKillShipCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CPinnacleKillShipCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPinnacleStarcageCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CPinnacleStarcageCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeRobots(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CRescueSkiffCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CRescueSkiffCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSledgeClassSeedshipCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CSledgeClassSeedshipCard);

protected:
	bool BeforePut(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpecimenFreighterCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CSpecimenFreighterCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSquiresLightbladeCard : public CLciEquipmentBase
{
	DECLARE_CARD_CSTOR(CSquiresLightbladeCard);

protected:
	bool BeforeAttach(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSusurianDirgecraftCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CSusurianDirgecraftCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_NontokenCreatureFilter;
};

//____________________________________________________________________________
//
class CSynthesizerLabshipCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CSynthesizerLabshipCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThaumatonTorpedoCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CThaumatonTorpedoCard);

protected:
	BOOL AttackedWithSpacecraft(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CTheEndstoneCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheEndstoneCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheEternityElevatorCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CTheEternityElevatorCard);

protected:
	BOOL HasTwentyCharge(BOOL bIncludeTricks);
	void AddChargeMana(CPlayer* pPlayer, LPCTSTR strMana);
	bool BeforeWhite(CAbilityAction* pAction);
	bool BeforeBlue(CAbilityAction* pAction);
	bool BeforeBlack(CAbilityAction* pAction);
	bool BeforeRed(CAbilityAction* pAction);
	bool BeforeGreen(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheSeriemaCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CTheSeriemaCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_LegendaryFilter;
};

//____________________________________________________________________________
//
class CThrummingHivepoolCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CThrummingHivepoolCard);

protected:
	bool BeforeSlivers(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CUthrosScanshipCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CUthrosScanshipCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWarmakerGunshipCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CWarmakerGunshipCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWedgelightRammerCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CWedgelightRammerCard);

protected:
	bool BeforeRobot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWurmwallSweeperCard : public CEoeSpacecraftBase
{
	DECLARE_CARD_CSTOR(CWurmwallSweeperCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAllFatesStalkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAllFatesStalkerCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CAstelliReclaimerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAstelliReclaimerCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);

	mutable int m_nLimit;	// the mana spent to cast it plus one (the targets have a lesser mana value)
	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CBrightspearZealotCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBrightspearZealotCard);

protected:
	bool SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCosmograndZenithCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCosmograndZenithCard);

protected:
	bool SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CDawnstrikeVanguardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDawnstrikeVanguardCard);

protected:
	bool SetTappedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDockworkerDroneCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDockworkerDroneCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDualSunAdeptsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDualSunAdeptsCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExaltedSunbornCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CExaltedSunbornCard);

protected:
	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CExosuitSaviorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CExosuitSaviorCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFlightDeckCoordinatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFlightDeckCoordinatorCard);

protected:
	bool SetTappedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHaliyaGuidedByLightCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHaliyaGuidedByLightCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);

	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CHonoredKnightCaptainCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHonoredKnightCaptainCard);

protected:
	bool BeforeSoldier(CAbilityAction* pAction);
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_EquipmentFilter;
};

//____________________________________________________________________________
//
class CKnightLuminaryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKnightLuminaryCard);

protected:
	bool BeforeSoldier(CAbilityAction* pAction);

	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CLuxknightBreacherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLuxknightBreacherCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

//____________________________________________________________________________
//
class CPulsarSquadronAceCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPulsarSquadronAceCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_SpacecraftFilter;
};

//____________________________________________________________________________
//
class CRaybladeTrooperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRaybladeTrooperCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSoldier(CAbilityAction* pAction);

	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CStarfieldShepherdCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStarfieldShepherdCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_SearchFilter;
	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CStarfighterPilotCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStarfighterPilotCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStarportSecurityCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStarportSecurityCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
	BOOL ControlsCreatureWithCounter(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CSunstarChaplainCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSunstarChaplainCard);

protected:
	bool SetTappedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSunstarExpansionistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSunstarExpansionistCard);

protected:
	bool BeforeLander(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSunstarLightsmithCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSunstarLightsmithCard);

protected:
	bool SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWeftbladeEnhancerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWeftbladeEnhancerCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);

	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CBloomingStingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBloomingStingerCard);

protected:
	bool BeforeDeathtouch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDrixFatemakerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDrixFatemakerCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CEdgeRoverCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEdgeRoverCard);

protected:
	bool BeforeLanders(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEumidianTerrabotanistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEumidianTerrabotanistCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFamishedWorldsireCard : public CDevourCreatureCard
{
	DECLARE_CARD_CSTOR(CFamishedWorldsireCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeLands(CAbilityAction* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CFrenziedBalothCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFrenziedBalothCard);

protected:
	CCardFilter m_CreatureSpellFilter;
};

//____________________________________________________________________________
//
class CFungalColossusCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFungalColossusCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CGalacticWayfarerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGalacticWayfarerCard);

protected:
	bool BeforeLander(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGenePollinatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGenePollinatorCard);

protected:
	CCardFilter m_TapFilter;
};

//____________________________________________________________________________
//
class CGerminatingWurmCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGerminatingWurmCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);

	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CGlacierGodmawCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGlacierGodmawCard);

protected:
	bool BeforeLander(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHarmoniousGrovestriderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHarmoniousGrovestriderCard);

protected:
	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CHemosymbicMiteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHemosymbicMiteCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIcecaveCrasherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIcecaveCrasherCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIcetillExplorerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIcetillExplorerCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIntrepidTenderfootCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIntrepidTenderfootCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLashwhipPredatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLashwhipPredatorCard);

protected:
	BOOL OpponentsControlThreeCreatures(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CMeltstriderEulogistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMeltstriderEulogistCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMightformHarmonizerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMightformHarmonizerCard);

protected:
	bool BeforeDouble(CAbilityAction* pAction);

	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class COuroboroidCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COuroboroidCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSeedshipAgrarianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSeedshipAgrarianCard);

protected:
	bool BeforeLander(CAbilityAction* pAction);
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSkystingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkystingerCard);

protected:
	bool SetBlockContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
		CCreatureCard* pBlocked, int nBlockedCount, int nBlockedIndex) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTapestryWardenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTapestryWardenCard);
};

//____________________________________________________________________________
//
class CThawbringerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThawbringerCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFrontlineWarRagerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFrontlineWarRagerCard);

protected:
	bool SetTappedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKavaronHarrierCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKavaronHarrierCard);
};

//____________________________________________________________________________
//
class CKavaronSkywardenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKavaronSkywardenCard);

protected:
	bool SetVoidContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKavaronTurbodroneCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKavaronTurbodroneCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKavLandseekerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKavLandseekerCard);

protected:
	bool BeforeLander(CAbilityAction* pAction);
	bool SetNextTurnContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCountedCardContainer_ m_Landers;
	int m_nCreatedTurn;
};

//____________________________________________________________________________
//
class CMemorialTeamLeaderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMemorialTeamLeaderCard);

protected:
	CDuringYourTurnSupport m_DuringYourTurn;
	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CMolecularModifierCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMolecularModifierCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNebulaDragonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNebulaDragonCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNovaHellkiteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNovaHellkiteCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class COreplatePangolinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COreplatePangolinCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRedTigerMechanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRedTigerMechanCard);

protected:
	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CRemnantElementalCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRemnantElementalCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRustHarvesterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRustHarvesterCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSlagdrillScrapperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSlagdrillScrapperCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CTannukSteadfastSecondCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTannukSteadfastSecondCard);
};

//____________________________________________________________________________
//
class CTerrapactIntimidatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTerrapactIntimidatorCard);

protected:
	bool BeforeChoice(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CVaultguardTrooperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVaultguardTrooperCard);

protected:
	bool SetTappedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWeftstalkerArdentCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWeftstalkerArdentCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CZookeeperMechanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CZookeeperMechanCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAlpharaelStonechosenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAlpharaelStonechosenCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
		AttackSubject attacked) const;
	bool BeforeLoseLife(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CBeamsawProspectorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBeamsawProspectorCard);

protected:
	bool BeforeLander(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBladeOfTheSwarmCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBladeOfTheSwarmCard);

protected:
	bool BeforeChoice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCometCrawlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCometCrawlerCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CElegyAcolyteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CElegyAcolyteCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback,
						   &CWhenDamageDealt::SetPlayerEventCallback > DamageTriggeredAbility;

	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeDraw(CAbilityAction* pAction);
	bool SetVoidContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeRobot(CAbilityAction* pAction);

	mutable int m_nDrawTurn;
};

//____________________________________________________________________________
//
class CFallersFaithfulCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFallersFaithfulCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGravbladeHeavyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGravbladeHeavyCard);
};

//____________________________________________________________________________
//
class CGravpackMonoistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGravpackMonoistCard);

protected:
	bool BeforeRobot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHullcarverCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHullcarverCard);
};

//____________________________________________________________________________
//
class CInsatiableSkittermawCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CInsatiableSkittermawCard);

protected:
	bool SetVoidContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLightlessEvangelCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLightlessEvangelCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMonoistCircuitFeederCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMonoistCircuitFeederCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMonoistSentryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMonoistSentryCard);
};

//____________________________________________________________________________
//
class CPerigeeBeckonerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPerigeeBeckonerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CCard* m_pChosen;
	int m_nChosenTurn;
	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CSunsetSaboteurCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSunsetSaboteurCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CSusurianVoidbornCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSusurianVoidbornCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);

	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CSwarmCullerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSwarmCullerCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CTimelineCullerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTimelineCullerCard);

protected:
	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CUmbralCollarZealotCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUmbralCollarZealotCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CVoidforgedTitanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVoidforgedTitanCard);

protected:
	bool SetVoidContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// A spell that would be the second one its controller casts this turn (Uthros Psionicist)
struct EoeSecondSpellComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		return pCard->GetController() && pCard->GetController()->GetTurnCastedSpellCount() == 1;
	}

	virtual EoeSecondSpellComparer* Clone() const
	{
		return new EoeSecondSpellComparer();
	}
};

//____________________________________________________________________________
//
class CCloudsculptTechnicianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCloudsculptTechnicianCard);
};

//____________________________________________________________________________
//
class CCodecrackerHoundCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCodecrackerHoundCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CEmissaryEscortCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEmissaryEscortCard);

protected:
	bool SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	void Update() const;

	mutable CPowerModifier m_PowerModifier;
	mutable BOOL m_bApplied;
};

//____________________________________________________________________________
//
class CGigastormTitanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGigastormTitanCard);

protected:
	BOOL CastAnotherSpell(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CIllvoiGalebladeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIllvoiGalebladeCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIllvoiInfiltratorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIllvoiInfiltratorCard);

protected:
	bool SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeUnblockable(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIllvoiOperativeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIllvoiOperativeCard);

protected:
	bool SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMechanAssemblerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMechanAssemblerCard);

protected:
	bool SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeRobot(CAbilityAction* pAction);

	mutable int m_nTriggerTurn;
};

//____________________________________________________________________________
//
class CMechanNavigatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMechanNavigatorCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMechanozoaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMechanozoaCard);

protected:
	bool BeforeStun(CAbilityAction* pAction);

	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CMechanShieldmateCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMechanShieldmateCard);

protected:
	bool SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

//____________________________________________________________________________
//
class CMouthOfTheStormCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMouthOfTheStormCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CNanoformSentinelCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNanoformSentinelCard);

protected:
	bool SetTapContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeUntap(CAbilityAction* pAction);

	mutable int m_nTriggerTurn;
};

//____________________________________________________________________________
//
class CQuantumRiddlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CQuantumRiddlerCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CSelfcraftMechanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSelfcraftMechanCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSinisterCryologistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSinisterCryologistCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);

	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CStarbreachWhaleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStarbreachWhaleCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);

	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CStarwinderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStarwinderCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback,
						   &CWhenDamageDealt::SetPlayerEventCallback > DamageTriggeredAbility;

	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeDraw(CAbilityAction* pAction);

	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CSteelswarmOperatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSteelswarmOperatorCard);
};

//____________________________________________________________________________
//
class CUthrosPsionicistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUthrosPsionicistCard);
};

//____________________________________________________________________________
//
class CAlpharaelDreamingAcolyteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAlpharaelDreamingAcolyteCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CDuringYourTurnSupport m_DuringYourTurn;
	CCardFilter m_ArtifactFilter;
};

//____________________________________________________________________________
//
class CBiomechanEngineerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBiomechanEngineerCard);

protected:
	bool BeforeLander(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBiotechSpecialistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBiotechSpecialistCard);

protected:
	bool BeforeLander(CAbilityAction* pAction);
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCosmogoyfCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCosmogoyfCard);
};

//____________________________________________________________________________
//
class CGenemorphImagoCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGenemorphImagoCard);

protected:
	bool BeforeBase(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHaliyaAscendantCadetCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHaliyaAscendantCadetCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback,
						   &CWhenDamageDealt::SetPlayerEventCallback > DamageTriggeredAbility;

	bool BeforeCounter(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nDrawTurn;
};

//____________________________________________________________________________
//
class CInterceptorMechanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CInterceptorMechanCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	bool SetVoidContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMmmenonUthrosExileCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMmmenonUthrosExileCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPinnacleEmissaryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPinnacleEmissaryCard);

protected:
	bool BeforeDrone(CAbilityAction* pAction);

	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CRagostDeftGastronautCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRagostDeftGastronautCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeUntap(CAbilityAction* pAction);

	CCardFilter m_FoodFilter;
};

//____________________________________________________________________________
//
class CSamiShipsEngineerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSamiShipsEngineerCard);

protected:
	bool SetTappedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeRobot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSamiWildcatCaptainCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSamiWildcatCaptainCard);
};

//____________________________________________________________________________
//
class CSeedshipBroodtenderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSeedshipBroodtenderCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStationMonitorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStationMonitorCard);

protected:
	bool SetSecondSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDrone(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSyrVondamSunstarExemplarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSyrVondamSunstarExemplarCard);

protected:
	bool SetOtherLeavesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
	bool SetSelfLeavesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSyrVondamTheLucentCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSyrVondamTheLucentCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTannukMemorialEnsignCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTannukMemorialEnsignCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	int m_nResolvedTurn;
	int m_nResolvedCount;
};

//____________________________________________________________________________
//
class CAnticausalVestigeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAnticausalVestigeCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	int m_nLimit;	// the number of lands you control plus one (the permanent cards have a lesser mana value)
	CCardFilter m_PermanentFilter;
	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CBygoneColossusCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBygoneColossusCard);

protected:
	CEoeWarpSupport m_Warp;
};

//____________________________________________________________________________
//
class CChromeCompanionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChromeCompanionCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
	bool BeforeBottom(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDauntlessScrapbotCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDauntlessScrapbotCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSurveyMechanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSurveyMechanCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVirulentSilencerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVirulentSilencerCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback,
						   &CWhenDamageDealt::SetPlayerEventCallback > DamageTriggeredAbility;

	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforePoison(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
