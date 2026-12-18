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

// Comparers (from CardWildsOfEldraine.h and earlier modules)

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

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// The Lost Caverns of Ixalan: the Hidden lands (Cave lands that discover 4)
class CLciHiddenLandBase : public CNonbasicLandCard
{
protected:
	CLciHiddenLandBase(CGame* pGame, LPCTSTR strName, UINT nID, LPCTSTR strMana, LPCTSTR strDiscoverCost);

	bool BeforeDiscover(CAbilityAction* pAction);

	CDiscoverSupport m_Discover;
};

//____________________________________________________________________________
//
class CCaptivatingCaveCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CCaptivatingCaveCard);
};

//____________________________________________________________________________
//
class CCavernousMawCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CCavernousMawCard);

protected:
	BOOL CanAnimate(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CForgottenMonumentCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CForgottenMonumentCard);

protected:
	counted_ptr<CAbility> CreateAbility1(CCard* pCard);
	counted_ptr<CAbility> CreateAbility2(CCard* pCard);
	counted_ptr<CAbility> CreateAbility3(CCard* pCard);
	counted_ptr<CAbility> CreateAbility4(CCard* pCard);
	counted_ptr<CAbility> CreateAbility5(CCard* pCard);
};

//____________________________________________________________________________
//
class CHiddenCataractCard : public CLciHiddenLandBase
{
	DECLARE_CARD_CSTOR(CHiddenCataractCard);
};

//____________________________________________________________________________
//
class CHiddenCourtyardCard : public CLciHiddenLandBase
{
	DECLARE_CARD_CSTOR(CHiddenCourtyardCard);
};

//____________________________________________________________________________
//
class CHiddenNecropolisCard : public CLciHiddenLandBase
{
	DECLARE_CARD_CSTOR(CHiddenNecropolisCard);
};

//____________________________________________________________________________
//
class CHiddenNurseryCard : public CLciHiddenLandBase
{
	DECLARE_CARD_CSTOR(CHiddenNurseryCard);
};

//____________________________________________________________________________
//
class CHiddenVolcanoCard : public CLciHiddenLandBase
{
	DECLARE_CARD_CSTOR(CHiddenVolcanoCard);
};

//____________________________________________________________________________
//
class CPitOfOfferingsCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CPitOfOfferingsCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	BOOL HasExiledColor(CardType color);
	BOOL CanAddWhite(BOOL bIncludeTricks)	{ return HasExiledColor(CardType::White); }
	BOOL CanAddBlue(BOOL bIncludeTricks)	{ return HasExiledColor(CardType::Blue); }
	BOOL CanAddBlack(BOOL bIncludeTricks)	{ return HasExiledColor(CardType::Black); }
	BOOL CanAddRed(BOOL bIncludeTricks)		{ return HasExiledColor(CardType::Red); }
	BOOL CanAddGreen(BOOL bIncludeTricks)	{ return HasExiledColor(CardType::Green); }

	CCountedCardContainer_ m_Exiled;	// the cards exiled by its "enters" ability
};

//____________________________________________________________________________
//
class CPromisingVeinCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CPromisingVeinCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRestlessAnchorageCard : public CWoeRestlessLandBase
{
	DECLARE_CARD_CSTOR(CRestlessAnchorageCard);

protected:
	bool BeforeMap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRestlessPrairieCard : public CWoeRestlessLandBase
{
	DECLARE_CARD_CSTOR(CRestlessPrairieCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRestlessReefCard : public CWoeRestlessLandBase
{
	DECLARE_CARD_CSTOR(CRestlessReefCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRestlessRidgelineCard : public CWoeRestlessLandBase
{
	DECLARE_CARD_CSTOR(CRestlessRidgelineCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRestlessVentsCard : public CWoeRestlessLandBase
{
	DECLARE_CARD_CSTOR(CRestlessVentsCard);

protected:
	bool BeforeRummage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSunkenCitadelCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CSunkenCitadelCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnColorSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	BOOL CanAddWhite(BOOL bIncludeTricks)	{ return m_dwChosenColor == 1; }
	BOOL CanAddBlue(BOOL bIncludeTricks)	{ return m_dwChosenColor == 2; }
	BOOL CanAddBlack(BOOL bIncludeTricks)	{ return m_dwChosenColor == 3; }
	BOOL CanAddRed(BOOL bIncludeTricks)		{ return m_dwChosenColor == 4; }
	BOOL CanAddGreen(BOOL bIncludeTricks)	{ return m_dwChosenColor == 5; }

	CSelectionSupport m_ColorSelection;
	DWORD m_dwChosenColor;	// 1..5 (white, blue, black, red, green), 0 before choosing
};

//____________________________________________________________________________
//
class CVolatileFaultCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CVolatileFaultCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
class CQuintoriusKandCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CQuintoriusKandCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDrain(CAbilityAction* pAction);
	bool BeforeSpirit(CAbilityAction* pAction);
	bool BeforeDiscover(CAbilityAction* pAction);
	bool BeforeExile(CAbilityAction* pAction);

	CDiscoverSupport m_Discover;
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// An enchantment that transforms into a land (as Ixalan's CTransformEnchantmentBase, which made them legendary): the back face is
// a nonbasic land of the given land type (CardType::Cave...), with the front face's supertypes. The same object: keeps its counters.
class CLciTransformEnchantmentBase : public CDoubleFacedInPlaySpellCard
{
protected:
	CLciTransformEnchantmentBase(CGame* pGame, LPCTSTR strCardName, CardType cardType, UINT nID, LPCTSTR strCostText,
		LPCTSTR strBackName, CardType backLandType);

	// The ability works on the first (bFirstFace) or the second face only
	void SetFace(CAbility* pAbility, BOOL bFirstFace);
	// "{T}: Add <mana>." on the second face
	void AddBackManaAbility(LPCTSTR strMana);
	// Transforms the card if it's on the battlefield on its first face
	void DoTransform();

	BOOL IsFirstFaceInPlay() const;
};

//____________________________________________________________________________
//
class CBatColonyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBatColonyCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeBats(CAbilityAction* pAction);
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCanonizedInBloodCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCanonizedInBloodCard);

protected:
	bool SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCorpsesOfTheLostCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCorpsesOfTheLostCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
	bool SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDeeprootPilgrimageCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDeeprootPilgrimageCard);

protected:
	bool SetTapContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, Orientation fromOrientation, Orientation toOrientation) const;
	bool BeforeToken(CAbilityAction* pAction);

	// "One or more": the taps until the trigger resolves (in the same step) are one event
	mutable BOOL m_bPending;
	mutable int m_nTurn;
	mutable CNode* m_pNode;
};

//____________________________________________________________________________
//
class CEtalisFavorCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CEtalisFavorCard);

protected:
	bool BeforeDiscover(CAbilityAction* pAction);

	CDiscoverSupport m_Discover;
};

//____________________________________________________________________________
//
class CFungalFortitudeCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CFungalFortitudeCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CGraspingShadowsCard : public CLciTransformEnchantmentBase
{
	DECLARE_CARD_CSTOR(CGraspingShadowsCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback,
						   &CWhenAttackedBlocked::SetAttackingAloneEventCallback > TriggeredAbility;

	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeKeywords(TriggeredAbility::TriggeredActionType* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShadowsLairCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CShadowsLairCard);
};

//____________________________________________________________________________
//
class CMightOfTheAncestorsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMightOfTheAncestorsCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPetrifyCard : public CNeoAuraBase
{
	DECLARE_CARD_CSTOR(CPetrifyCard);

protected:
	CCardFilter m_CardFilter;
};

//____________________________________________________________________________
//
class CPoeticIngenuityCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CPoeticIngenuityCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeTreasures(CAbilityAction* pAction);
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDinosaur(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CSongOfStupefactionCard : public CCard
{
	DECLARE_CARD_CSTOR(CSongOfStupefactionCard);

protected:
	counted_ptr<CAbility> CreateEnchantAbility(CCard* pEnchantedCard, CCard* pEnchantCard, ContextValue_& contextValue);
	void PostEnchant(CAbility* pAbility);
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpelunkingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSpelunkingCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool SetLandContext(CTriggeredTapCardAbility::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

//____________________________________________________________________________
//
class CTwistsAndTurnsCard : public CLciTransformEnchantmentBase
{
	DECLARE_CARD_CSTOR(CTwistsAndTurnsCard);

protected:
	bool BeforeExplore(CAbilityAction* pAction);
	bool SetLandContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeTransform(CAbilityAction* pAction);
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMycoidMazeCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CMycoidMazeCard);
};

//____________________________________________________________________________
//
class CZoeticGlyphCard : public CEnchantCard
{
	DECLARE_CARD_CSTOR(CZoeticGlyphCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);
	bool BeforeRemove(CAbilityAction* pAction);
	bool BeforeDiscover(CAbilityAction* pAction);

	CDiscoverSupport m_Discover;
	std::auto_ptr<CCardIsAlsoAModifier> m_apAnimate;
	CCard* m_pAnimated;
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Craft (The Lost Caverns of Ixalan, rule 702.167): "Craft with <materials> <cost>: Exile this permanent, exile <materials> from
// among other permanents you control and/or cards in your graveyard: Return this card transformed under its owner's control.
// Activate only as a sorcery." The card has a member CLciCraftSupport m_Craft (m_Craft(this)) and calls m_Craft.AddCraft. The back
// face enters as another object (the next .rc entry: a CMdfcBackFaceCreatureCard, CMdfcBackFacePermanentCard or
// CMdfcBackFaceLandCard), as the Praetors of March of the Machine. One ability for each way to split the materials between the
// battlefield and the graveyard. The materials exiled the last time are kept (GetMaterials) for the back faces that use them.
// Partial: this permanent is exiled as the ability resolves (not as a cost); "one or more" materials is exactly one.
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

//____________________________________________________________________________
//
// An artifact that transforms into a land (as Ixalan's CTransformArtifactBase): the back face gets the types backAddTypes and loses
// backRemoveTypes (CardType::Artifact, or CardType::Null for an artifact land). The same object: keeps its counters.
class CLciTransformArtifactBase : public CDoubleFacedInPlaySpellCard
{
protected:
	CLciTransformArtifactBase(CGame* pGame, LPCTSTR strCardName, CardType cardType, UINT nID, LPCTSTR strCostText,
		LPCTSTR strBackName, CardType backAddTypes, CardType backRemoveTypes);

	// The ability works on the first (bFirstFace) or the second face only
	void SetFace(CAbility* pAbility, BOOL bFirstFace);
	// "{T}: Add <mana>." on the second face
	void AddBackManaAbility(LPCTSTR strMana);
	// Transforms the card if it's on the battlefield on its first face
	void DoTransform();

	BOOL IsFirstFaceInPlay() const;
};

//____________________________________________________________________________
//
// "Whenever equipped creature attacks" (as Delver's Torch in AFR)
typedef
	TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
					   CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > LciEquippedAttackAbility;
typedef
	TTriggeredTargetAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
							 CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > LciEquippedAttackTargetAbility;

// An Equipment with "Whenever equipped creature attacks" triggers and costs that tap the equipped creature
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

//____________________________________________________________________________
//
class CBloodthornFlailCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBloodthornFlailCard);
};

//____________________________________________________________________________
//
class CBuriedTreasureCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBuriedTreasureCard);

protected:
	bool BeforeDiscover(CAbilityAction* pAction);

	CDiscoverSupport m_Discover;
};

//____________________________________________________________________________
//
class CChimilTheInnerSunCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CChimilTheInnerSunCard);

protected:
	bool BeforeDiscover(CAbilityAction* pAction);

	CDiscoverSupport m_Discover;
};

//____________________________________________________________________________
//
class CContestedGameBallCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CContestedGameBallCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > DamageAbility;

	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeControl(DamageAbility::TriggeredActionType* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDeconstructionHammerCard : public CLciEquipmentBase
{
	DECLARE_CARD_CSTOR(CDeconstructionHammerCard);
};

//____________________________________________________________________________
//
class CDiamondPickAxeCard : public CLciEquipmentBase
{
	DECLARE_CARD_CSTOR(CDiamondPickAxeCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDuskRoseReliquaryCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDuskRoseReliquaryCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
	CWardSupport m_Ward;
	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CExplorersCacheCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CExplorersCacheCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);

	mutable std::map<CCard*, int> m_Counters;
};

//____________________________________________________________________________
//
class CFabricationFoundryCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CFabricationFoundryCard);
};

//____________________________________________________________________________
//
class CGlowcapLanternCard : public CLciEquipmentBase
{
	DECLARE_CARD_CSTOR(CGlowcapLanternCard);

protected:
	bool BeforeExplore(LciEquippedAttackAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CHuntersBlowgunCard : public CLciEquipmentBase
{
	DECLARE_CARD_CSTOR(CHuntersBlowgunCard);

protected:
	CDuringYourTurnSupport m_DuringYourTurn;
};

//____________________________________________________________________________
//
class CMephiticDraughtCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMephiticDraughtCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COrazcaPuzzleDoorCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(COrazcaPuzzleDoorCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPirateHatCard : public CLciEquipmentBase
{
	DECLARE_CARD_CSTOR(CPirateHatCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRunawayBoulderCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRunawayBoulderCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSunfireTorchCard : public CLciEquipmentBase
{
	DECLARE_CARD_CSTOR(CSunfireTorchCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSwashbucklersWhipCard : public CLciEquipmentBase
{
	DECLARE_CARD_CSTOR(CSwashbucklersWhipCard);

protected:
	bool BeforeDiscover(CAbilityAction* pAction);

	CDiscoverSupport m_Discover;
};

//____________________________________________________________________________
//
class CTarriansSoulcleaverCard : public CLciEquipmentBase
{
	DECLARE_CARD_CSTOR(CTarriansSoulcleaverCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTinkersToteCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTinkersToteCard);

protected:
	bool BeforeGnomes(CAbilityAction* pAction);
	bool BeforeLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheMillenniumCalendarCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheMillenniumCalendarCard);

protected:
	bool SetUntapContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, Orientation fromOrientation, Orientation toOrientation) const;
	bool BeforeDouble(CAbilityAction* pAction);
	void CheckThousand() const;
};

//____________________________________________________________________________
//
class CTheSkullsporeNexusCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheSkullsporeNexusCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > DiesAbility;

	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeToken(DiesAbility::TriggeredActionType* pAction);
	bool BeforeDouble(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CBrasssTunnelGrinderCard : public CLciTransformArtifactBase
{
	DECLARE_CARD_CSTOR(CBrasssTunnelGrinderCard);

protected:
	bool BeforeRummage(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeBore(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CTecutlanTheSearingRiftCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CTecutlanTheSearingRiftCard);
};

//____________________________________________________________________________
//
class CDowsingDeviceCard : public CLciTransformArtifactBase
{
	DECLARE_CARD_CSTOR(CDowsingDeviceCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeGrotto(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGeodeGrottoCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CGeodeGrottoCard);
};

//____________________________________________________________________________
//
class CMatzalantliTheGreatDoorCard : public CLciTransformArtifactBase
{
	DECLARE_CARD_CSTOR(CMatzalantliTheGreatDoorCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
	BOOL CanTransform(BOOL bIncludeTricks);
	bool BeforeTransform(CAbilityAction* pAction);
	void AddCoreMana(CPlayer* pPlayer, LPCTSTR strMana);
	bool BeforeWhite(CAbilityAction* pAction);
	bool BeforeBlue(CAbilityAction* pAction);
	bool BeforeBlack(CAbilityAction* pAction);
	bool BeforeRed(CAbilityAction* pAction);
	bool BeforeGreen(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheCoreCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CTheCoreCard);
};

//____________________________________________________________________________
//
class CTarriansJournalCard : public CLciTransformArtifactBase
{
	DECLARE_CARD_CSTOR(CTarriansJournalCard);

protected:
	bool BeforeTransform(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CTheTombOfAclazotzCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CTheTombOfAclazotzCard);
};

//____________________________________________________________________________
//
class CTheEverflowingWellCard : public CLciTransformArtifactBase
{
	DECLARE_CARD_CSTOR(CTheEverflowingWellCard);

protected:
	bool BeforeMillDraw(CAbilityAction* pAction);
	bool SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeTransform(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheMyriadPoolsCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CTheMyriadPoolsCard);
};

//____________________________________________________________________________
//
class CThousandMoonsSmithyCard : public CLciTransformArtifactBase
{
	DECLARE_CARD_CSTOR(CThousandMoonsSmithyCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
	bool SetMainContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeTap(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CBarracksOfTheThousandCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CBarracksOfTheThousandCard);
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
class CBraidedNetCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBraidedNetCard);

protected:
	CLciCraftSupport m_Craft;
};

//____________________________________________________________________________
//
class CBraidedQuipuCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CBraidedQuipuCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CClayFiredBricksCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CClayFiredBricksCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_PlainsFilter;
	CLciCraftSupport m_Craft;
};

//____________________________________________________________________________
//
class CCosmiumKilnCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CCosmiumKilnCard);

protected:
	bool BeforeGnomes(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDireFlailCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDireFlailCard);

protected:
	CLciCraftSupport m_Craft;
};

//____________________________________________________________________________
//
class CDireBlunderbussCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CDireBlunderbussCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeDamage(CAbilityAction* pAction);

	CCardFilter m_OtherArtifactFilter;
};

//____________________________________________________________________________
//
class CIdolOfTheDeepKingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CIdolOfTheDeepKingCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CLciCraftSupport m_Craft;
};

//____________________________________________________________________________
//
class CSovereignsMacuahuitlCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CSovereignsMacuahuitlCard);

protected:
	bool BeforeAttach(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInvertedIcebergCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CInvertedIcebergCard);

protected:
	bool BeforeMillDraw(CAbilityAction* pAction);

	CLciCraftSupport m_Craft;
};

//____________________________________________________________________________
//
class CIcebergTitanCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CIcebergTitanCard);

protected:
	bool BeforeTapUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJadeSeedstonesCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CJadeSeedstonesCard);

public:
	const CLciCraftSupport& GetCraft() const { return m_Craft; }

protected:
	bool BeforeCounters(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CLciCraftSupport m_Craft;
};

//____________________________________________________________________________
//
class CJadeheartAttendantCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CJadeheartAttendantCard);

protected:
	bool BeforeLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKaslemsStonetreeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CKaslemsStonetreeCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CLciCraftSupport m_Craft;
};

//____________________________________________________________________________
//
class CKaslemsStriderCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CKaslemsStriderCard);
};

//____________________________________________________________________________
//
class CLodestoneNeedleCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CLodestoneNeedleCard);

protected:
	bool BeforeStun(CAbilityAction* pAction);

	CLciCraftSupport m_Craft;
};

//____________________________________________________________________________
//
class CGuidestoneCompassCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CGuidestoneCompassCard);

protected:
	bool BeforeExplore(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMastersGuideMuralCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMastersGuideMuralCard);

protected:
	bool BeforeGolem(CAbilityAction* pAction);

	CLciCraftSupport m_Craft;
};

//____________________________________________________________________________
//
class CMastersManufactoryCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CMastersManufactoryCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	BOOL CanCreate(BOOL bIncludeTricks);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class COteclanLandmarkCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(COteclanLandmarkCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);

	CLciCraftSupport m_Craft;
};

//____________________________________________________________________________
//
class COteclanLevitatorCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(COteclanLevitatorCard);

protected:
	bool BeforeFlying(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSaheelisLatticeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSaheelisLatticeCard);

public:
	const CLciCraftSupport& GetCraft() const { return m_Craft; }

protected:
	bool BeforeDiscard(CAbilityAction* pAction);

	CLciCraftSupport m_Craft;
};

//____________________________________________________________________________
//
class CMastercraftRaptorCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CMastercraftRaptorCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeNothing(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpringLoadedSawbladesCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSpringLoadedSawbladesCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CLciCraftSupport m_Craft;
};

//____________________________________________________________________________
//
class CBladewheelChariotCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CBladewheelChariotCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);

	CCrewSupport m_Crew;
	CCardFilter m_OtherArtifactFilter;
};

//____________________________________________________________________________
//
class CTithingBladeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTithingBladeCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CLciCraftSupport m_Craft;
};

//____________________________________________________________________________
//
class CConsumingSepulcherCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CConsumingSepulcherCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnstableGlyphbridgeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CUnstableGlyphbridgeCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeChoose(CAbilityAction* pAction);
	void ChooseFor(int nPlayer, CPlayer* pController);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void DestroyUnchosen(CPlayer* pController);

	CSelectionSupport m_Selection;
	CCountedCardContainer_ m_Chosen;
	CLciCraftSupport m_Craft;
};

//____________________________________________________________________________
//
class CSandswirlWanderglyphCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CSandswirlWanderglyphCard);
};

//____________________________________________________________________________
//
class CVisageOfDreadCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CVisageOfDreadCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CLciCraftSupport m_Craft;
};

//____________________________________________________________________________
//
class CDreadOsseosaurCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CDreadOsseosaurCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWaterloggedHulkCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CWaterloggedHulkCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);

	CLciCraftSupport m_Craft;
};

//____________________________________________________________________________
//
class CWatertightGondolaCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CWatertightGondolaCard);

protected:
	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CSunbirdStandardCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSunbirdStandardCard);
};

//____________________________________________________________________________
//
class CSunbirdEffigyCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CSunbirdEffigyCard);
};

//____________________________________________________________________________
//
class CThroneOfTheGrimCaptainCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CThroneOfTheGrimCaptainCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheGrimCaptainCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CTheGrimCaptainCard);
};

//____________________________________________________________________________
//
class CTheEnigmaJewelCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheEnigmaJewelCard);
};

//____________________________________________________________________________
//
class CLocusOfEnlightenmentCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CLocusOfEnlightenmentCard);
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// Fathomless descent: a card with mana value less than or equal to the number of permanent cards in its owner's graveyard
// (Squirming Emergence)
struct LciFathomlessManaValueComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		if (!pCard || !pCard->GetOwner())
			return false;
		CZone* pGraveyard = pCard->GetOwner()->GetZoneById(ZoneId::Graveyard);
		CardTypeComparer permanentComparer(CardType::_Permanent, false);
		int nCount = 0;
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
			if (permanentComparer(pGraveyard->GetAt(i)))
				++nCount;
		return (int)pCard->GetConvertedManaCost() <= nCount;
	}

	virtual LciFathomlessManaValueComparer* Clone() const
	{
		return new LciFathomlessManaValueComparer();
	}
};

//____________________________________________________________________________
//
class CAbuelosAwakeningCard : public CCard
{
	DECLARE_CARD_CSTOR(CAbuelosAwakeningCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAncestralReminiscenceCard : public CCard
{
	DECLARE_CARD_CSTOR(CAncestralReminiscenceCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCalamitousCaveInCard : public CCard
{
	DECLARE_CARD_CSTOR(CCalamitousCaveInCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCosmiumConfluenceCard : public CCard
{
	DECLARE_CARD_CSTOR(CCosmiumConfluenceCard);

protected:
	bool BeforeModes(CAbilityAction* pAction);
	void ChooseCave(CPlayer* pPlayer, int nLeft);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	std::vector<std::pair<CAbility*, int> > m_Modes;	// the spell and its modes (search * 100 + counters * 10 + destroy)
};

//____________________________________________________________________________
//
class CDaringDiscoveryCard : public CCard
{
	DECLARE_CARD_CSTOR(CDaringDiscoveryCard);

protected:
	bool BeforeDiscover(CAbilityAction* pAction);

	CDiscoverSupport m_Discover;
};

//____________________________________________________________________________
//
class CDefossilizeCard : public CCard
{
	DECLARE_CARD_CSTOR(CDefossilizeCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGlimpseTheCoreCard : public CCard
{
	DECLARE_CARD_CSTOR(CGlimpseTheCoreCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_ForestFilter;
};

//____________________________________________________________________________
//
class CHelpingHandCard : public CCard
{
	DECLARE_CARD_CSTOR(CHelpingHandCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHitTheMotherLodeCard : public CCard
{
	DECLARE_CARD_CSTOR(CHitTheMotherLodeCard);

protected:
	bool BeforeDiscover(CAbilityAction* pAction);
	void OnDiscovered(CCard* pDiscovered, CPlayer* pPlayer);

	CDiscoverSupport m_Discover;
};

//____________________________________________________________________________
//
class CMalametBattleGlyphCard : public CCard
{
	DECLARE_CARD_CSTOR(CMalametBattleGlyphCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMaliciousEclipseCard : public CCard
{
	DECLARE_CARD_CSTOR(CMaliciousEclipseCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMoltenCollapseCard : public CCard
{
	DECLARE_CARD_CSTOR(CMoltenCollapseCard);

protected:
	bool BeforeBoth(CAbilityAction* pAction);
	BOOL CanChooseBoth(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class COverTheEdgeCard : public CCard
{
	DECLARE_CARD_CSTOR(COverTheEdgeCard);

protected:
	bool BeforeExplore(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRayOfRuinCard : public CCard
{
	DECLARE_CARD_CSTOR(CRayOfRuinCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSelfReflectionCard : public CCard
{
	DECLARE_CARD_CSTOR(CSelfReflectionCard);

protected:
	bool BeforeCopy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSquirmingEmergenceCard : public CCard
{
	DECLARE_CARD_CSTOR(CSquirmingEmergenceCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTectonicHazardCard : public CCard
{
	DECLARE_CARD_CSTOR(CTectonicHazardCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTerrorTideCard : public CCard
{
	DECLARE_CARD_CSTOR(CTerrorTideCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTriumphantChompCard : public CCard
{
	DECLARE_CARD_CSTOR(CTriumphantChompCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWailOfTheForgottenCard : public CCard
{
	DECLARE_CARD_CSTOR(CWailOfTheForgottenCard);

protected:
	bool BeforeModes(CAbilityAction* pAction);
	BOOL CanChooseMore(BOOL bIncludeTricks);
	void AddModeSpell(int nModes);

	std::vector<std::pair<CAbility*, int> > m_Modes;	// the spell and its modes (1: bounce, 2: discard, 4: look)
};

//____________________________________________________________________________
//
class CWalkWithTheAncestorsCard : public CCard
{
	DECLARE_CARD_CSTOR(CWalkWithTheAncestorsCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CDiscoverSupport m_Discover;
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
class CAcrobaticLeapCard : public CCard
{
	DECLARE_CARD_CSTOR(CAcrobaticLeapCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAncestorsAidCard : public CCard
{
	DECLARE_CARD_CSTOR(CAncestorsAidCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAnotherChanceCard : public CCard
{
	DECLARE_CARD_CSTOR(CAnotherChanceCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBitterTriumphCard : public CCard
{
	DECLARE_CARD_CSTOR(CBitterTriumphCard);
};

//____________________________________________________________________________
//
class CBrackishBlunderCard : public CCard
{
	DECLARE_CARD_CSTOR(CBrackishBlunderCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CConfoundingRiddleCard : public CCard
{
	DECLARE_CARD_CSTOR(CConfoundingRiddleCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCosmiumBlastCard : public CCard
{
	DECLARE_CARD_CSTOR(CCosmiumBlastCard);
};

//____________________________________________________________________________
//
class CDisturbedSlumberCard : public CCard
{
	DECLARE_CARD_CSTOR(CDisturbedSlumberCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDreadmawsIreCard : public CCard
{
	DECLARE_CARD_CSTOR(CDreadmawsIreCard);
};

//____________________________________________________________________________
//
class CFamilyReunionCard : public CCard
{
	DECLARE_CARD_CSTOR(CFamilyReunionCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeHexproof(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFanaticalOfferingCard : public CCard
{
	DECLARE_CARD_CSTOR(CFanaticalOfferingCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CGetLostCard : public CCard
{
	DECLARE_CARD_CSTOR(CGetLostCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHuatlisFinalStrikeCard : public CCard
{
	DECLARE_CARD_CSTOR(CHuatlisFinalStrikeCard);

protected:
	bool BeforeStrike(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHurlIntoHistoryCard : public CCard
{
	DECLARE_CARD_CSTOR(CHurlIntoHistoryCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	CDiscoverSupport m_Discover;
};

//____________________________________________________________________________
//
class CInThePresenceOfAgesCard : public CCard
{
	DECLARE_CARD_CSTOR(CInThePresenceOfAgesCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CCountedCardContainer_ m_Revealed;
};

//____________________________________________________________________________
//
class CJoinTheDeadCard : public CCard
{
	DECLARE_CARD_CSTOR(CJoinTheDeadCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COutOfAirCard : public CCard
{
	DECLARE_CARD_CSTOR(COutOfAirCard);
};

//____________________________________________________________________________
//
class CQuicksandWhirlpoolCard : public CCard
{
	DECLARE_CARD_CSTOR(CQuicksandWhirlpoolCard);
};

//____________________________________________________________________________
//
class CRelicsRoarCard : public CCard
{
	DECLARE_CARD_CSTOR(CRelicsRoarCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStaggeringSizeCard : public CCard
{
	DECLARE_CARD_CSTOR(CStaggeringSizeCard);
};

//____________________________________________________________________________
//
class CUnluckyDropCard : public CCard
{
	DECLARE_CARD_CSTOR(CUnluckyDropCard);

protected:
	bool BeforeDrop(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
//____________________________________________________________________________
//
// The attack trigger of a Vehicle card: the attacking creature is the Vehicle or the creature it is also (GetIsAlsoA), as
// Mysterious Limousine
typedef
	TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
					   CWhenAttackedBlocked::PlayerEventCallback,
					   &CWhenAttackedBlocked::SetAttackingEventCallback > LciVehicleAttackAbility;

typedef
	TTriggeredTargetAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
							 CWhenAttackedBlocked::PlayerEventCallback,
							 &CWhenAttackedBlocked::SetAttackingEventCallback > LciVehicleAttackTargetAbility;

//____________________________________________________________________________
//
class CCareeningMineCartCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCareeningMineCartCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeTreasure(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CMagmaticGalleonCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMagmaticGalleonCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CSubterraneanSchoonerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSubterraneanSchoonerCard);

public:
	BOOL CrewedThisTurn(const CCard* pCard) const;

protected:
	bool OnCrewed(CAbilityAction* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeExplore(CAbilityAction* pAction);

	CCrewSupport m_Crew;
	CCountedCardContainer_ m_Crewed;	// the creatures that crewed it this turn
	int_ m_nCrewTurn;
};

// A creature that crewed the Subterranean Schooner this turn
struct LciCrewedComparer : public CardComparer
{
	LciCrewedComparer(const CSubterraneanSchoonerCard* pVehicle) : m_pVehicle(pVehicle) {}

	virtual bool operator()(const CCard* pCard) const
	{
		return m_pVehicle->CrewedThisTurn(pCard) == TRUE;
	}

	virtual LciCrewedComparer* Clone() const
	{
		return new LciCrewedComparer(m_pVehicle);
	}

protected:
	const CSubterraneanSchoonerCard* m_pVehicle;
};

//____________________________________________________________________________
//
class CTheBelligerentCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheBelligerentCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeTreasure(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CAdaptiveGemguardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAdaptiveGemguardCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	CCardFilter m_TapFilter;
};

//____________________________________________________________________________
//
class CAttentiveSunscribeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAttentiveSunscribeCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDauntlessDismantlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDauntlessDismantlerCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEnvoyOfOkinecAhauCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEnvoyOfOkinecAhauCard);
};

//____________________________________________________________________________
//
class CGlorifierOfSufferingCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGlorifierOfSufferingCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CGuardianOfTheGreatDoorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGuardianOfTheGreatDoorCard);

protected:
	CCardFilter m_TapFilter;
};

//____________________________________________________________________________
//
class CIronpawAspirantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIronpawAspirantCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKellanDaringTravelerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKellanDaringTravelerCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
	bool BeforeJourney(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CAdventureSupport m_Adventure;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CKinjallisDawnrunnerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKinjallisDawnrunnerCard);

protected:
	CExploreSupport m_Explore;
};

//____________________________________________________________________________
//
class CKutzilsFlankerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKutzilsFlankerCard);

protected:
	bool SetLeftContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	mutable int m_nTurn;	// the turn of m_nLeft
	mutable int m_nLeft;	// the creatures that left the battlefield under your control that turn
};

//____________________________________________________________________________
//
class CMalametWarScribeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMalametWarScribeCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMarketGnomeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMarketGnomeCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMinersGuidewingCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMinersGuidewingCard);

protected:
	bool BeforeExplore(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMischievousPupCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMischievousPupCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COjerTaqDeepestFoundationCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COjerTaqDeepestFoundationCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTempleOfCivilizationCard : public CMdfcBackFaceLandCard
{
	DECLARE_CARD_CSTOR(CTempleOfCivilizationCard);

protected:
	BOOL CanTransform(BOOL bIncludeTricks);
	bool BeforeTransform(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COltecArchaeologistsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COltecArchaeologistsCard);

protected:
	bool BeforeMode(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COltecCloudGuardCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(COltecCloudGuardCard);

protected:
	bool BeforeGnome(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRuinLurkerBatCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CRuinLurkerBatCard);

protected:
	bool SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSanguineEvangelistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSanguineEvangelistCard);

protected:
	bool BeforeBat(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSoaringSandwingCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSoaringSandwingCard);

protected:
	bool BeforeLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThousandMoonsCrackshotCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThousandMoonsCrackshotCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThousandMoonsInfantryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThousandMoonsInfantryCard);

protected:
	bool SetUntapContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
};

//____________________________________________________________________________
//
class CVanguardOfTheRoseCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVanguardOfTheRoseCard);

protected:
	bool BeforeIndestructible(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CWardenOfTheInnerSkyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWardenOfTheInnerSkyCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	CCardFilter m_TapFilter;
};

//____________________________________________________________________________
//
class CArmoredKincallerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArmoredKincallerCard);

protected:
	bool BeforeLife(CAbilityAction* pAction);
};

class CBaskingCapybaraCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBaskingCapybaraCard);
};

class CBedrockTortoiseCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBedrockTortoiseCard);

protected:
	CDuringYourTurnSupport m_DuringYourTurn;
};

class CCavernStomperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCavernStomperCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
	bool BeforeEvade(CAbilityAction* pAction);

	CCardFilter m_BlockerFilter;
};

class CCenoteScoutCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCenoteScoutCard);

protected:
	CExploreSupport m_Explore;
};

class CCoatiScavengerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCoatiScavengerCard);

protected:
	bool SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);
};

class CColossadactylCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CColossadactylCard);
};

class CEarthshakerDreadmawCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEarthshakerDreadmawCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

class CGhaltaStampedeTyrantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGhaltaStampedeTyrantCard);

protected:
	bool BeforePut(CAbilityAction* pAction);
};

class CHuatliPoetOfUnityCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHuatliPoetOfUnityCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool BeforeTransform(CAbilityAction* pAction);
};

class CRoarOfTheFifthPeopleCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CRoarOfTheFifthPeopleCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);
	bool BeforeChapter4(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	CCardFilter m_DinosaurFilter;
};

class CHulkingRaptorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHulkingRaptorCard);

protected:
	bool SetMainPhaseContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeMana(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

class CIntrepidPaleontologistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIntrepidPaleontologistCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

class CIxallisLorekeeperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIxallisLorekeeperCard);
};

class CJadelightSpelunkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJadelightSpelunkerCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeExplore(CAbilityAction* pAction);

	mutable int m_nX;
};

class CMalametBrawlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMalametBrawlerCard);

protected:
	bool BeforeTrample(CAbilityAction* pAction);
};

class CMalametVeteranCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMalametVeteranCard);

protected:
	bool SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

class CMineshaftSpiderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMineshaftSpiderCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

class CNurturingBristlebackCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNurturingBristlebackCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

class COjerKaslemDeepestGrowthCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COjerKaslemDeepestGrowthCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::PlayerEventCallback,
						   &CWhenSelfDamageDealt::SetPlayerEventCallback > DamageTriggeredAbility;

	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforeReveal(DamageTriggeredAbility::TriggeredActionType* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_PutFilter;
};

class CTempleOfCultivationCard : public CMdfcBackFaceLandCard
{
	DECLARE_CARD_CSTOR(CTempleOfCultivationCard);

protected:
	BOOL CanTransform(BOOL bIncludeTricks);
	bool BeforeTransform(CAbilityAction* pAction);
};

class CPathfindingAxejawCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPathfindingAxejawCard);

protected:
	CExploreSupport m_Explore;
};

class CPoisonDartFrogCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPoisonDartFrogCard);

protected:
	bool BeforeDeathtouch(CAbilityAction* pAction);
};

class CPugnaciousHammerskullCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPugnaciousHammerskullCard);

protected:
	bool BeforeStun(CAbilityAction* pAction);
};

class CRiverHeraldGuideCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRiverHeraldGuideCard);

protected:
	CExploreSupport m_Explore;
};

class CSeekerOfSunlightCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSeekerOfSunlightCard);

protected:
	bool BeforeExplore(CAbilityAction* pAction);
};

class CSentinelOfTheNamelessCityCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSentinelOfTheNamelessCityCard);

protected:
	bool BeforeMap(CAbilityAction* pAction);
};

class CTendrilOfTheMycotyrantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTendrilOfTheMycotyrantCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBelligerentYearlingCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBelligerentYearlingCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforePower(CAbilityAction* pAction);
};

class CBrazenBlademasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBrazenBlademasterCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforePump(CAbilityAction* pAction);
};

class CBurningSunCavalryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBurningSunCavalryCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature) const;
	bool BeforePump(CAbilityAction* pAction);
};

class CChildOfTheVolcanoCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChildOfTheVolcanoCard);

protected:
	bool SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

class CDinotomatonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDinotomatonCard);

protected:
	bool BeforeMenace(CAbilityAction* pAction);
};

class CEnterprisingScallywagCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEnterprisingScallywagCard);

protected:
	bool SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeTreasure(CAbilityAction* pAction);
};

class CGeologicalAppraiserCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGeologicalAppraiserCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDiscover(CAbilityAction* pAction);

	CDiscoverSupport m_Discover;
};

class CGoblinTombRaiderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGoblinTombRaiderCard);
};

class CGoldfuryStriderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGoldfuryStriderCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CCardFilter m_TapFilter;
};

class CHotfootGnomeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHotfootGnomeCard);

protected:
	bool BeforeHaste(CAbilityAction* pAction);
};

class CIntiSeneschalOfTheSunCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIntiSeneschalOfTheSunCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDiscard(CAbilityAction* pAction);
};

class COjerAxonilDeepestMightCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COjerAxonilDeepestMightCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

class CTempleOfPowerCard : public CMdfcBackFaceLandCard
{
	DECLARE_CARD_CSTOR(CTempleOfPowerCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback,
						   &CWhenDamageDealt::SetPlayerEventCallback > PlayerDamageAbility;
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::CreatureEventCallback,
						   &CWhenDamageDealt::SetCreatureEventCallback > CreatureDamageAbility;

	bool SetPlayerDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool SetCreatureDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const;
	void CountDamage(CCard* pFromCard, Damage damage) const;
	BOOL CanTransform(BOOL bIncludeTricks);
	bool BeforeTransform(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDamage;
};

class CPanickedAltisaurCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPanickedAltisaurCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

class CPlunderingPirateCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPlunderingPirateCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
};

class CRampagingCeratopsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRampagingCeratopsCard);
};

class CScytheclawRaptorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScytheclawRaptorCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

class CSeismicMonstrosaurCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSeismicMonstrosaurCard);
};

class CSunshotMilitiaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSunshotMilitiaCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CCardFilter m_TapFilter;
};

class CTrumpetingCarnosaurCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTrumpetingCarnosaurCard);

protected:
	bool BeforeDiscover(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);

	CDiscoverSupport m_Discover;
};

class CVolatileWanderglyphCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVolatileWanderglyphCard);

protected:
	bool BeforeRummage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAbyssalGorestalkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAbyssalGorestalkerCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
};

class CAclazotzDeepestBetrayalCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAclazotzDeepestBetrayalCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardDiscarded > DiscardAbility;

	bool BeforeDiscard(CAbilityAction* pAction);
	bool SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeBat(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

class CTempleOfTheDeadCard : public CMdfcBackFaceLandCard
{
	DECLARE_CARD_CSTOR(CTempleOfTheDeadCard);

protected:
	BOOL CanTransform(BOOL bIncludeTricks);
	bool BeforeTransform(CAbilityAction* pAction);
};

class CAcolyteOfAclazotzCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAcolyteOfAclazotzCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

class CBringerOfTheLastGiftCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CBringerOfTheLastGiftCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSacrifice(CAbilityAction* pAction);
};

class CBroodrageMycoidCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBroodrageMycoidCard);

protected:
	bool SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeFungus(CAbilityAction* pAction);
};

class CChupacabraEchoCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChupacabraEchoCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

class CDeathcapMarionetteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDeathcapMarionetteCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

class CDeepCavernBatCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDeepCavernBatCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CCountedCardContainer_ m_Exiled;
};

class CDeepGoblinSkulltakerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDeepGoblinSkulltakerCard);

protected:
	bool SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

class CEchoOfDuskCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEchoOfDuskCard);
};

class CGargantuanLeechCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGargantuanLeechCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

class CGreedyFreebooterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGreedyFreebooterCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
};

class CPreacherOfTheSchismCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPreacherOfTheSchismCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeAttack(CAbilityAction* pAction);
};

class CPrimordialGnawerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPrimordialGnawerCard);

protected:
	bool BeforeDiscover(CAbilityAction* pAction);

	CDiscoverSupport m_Discover;
};

class CQueensBayPaladinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CQueensBayPaladinCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

class CRampagingSpiketailCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRampagingSpiketailCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

class CScreamingPhantomCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CScreamingPhantomCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

class CSkullcapSnailCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkullcapSnailCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

class CSoulcoilViperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSoulcoilViperCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

class CSoulsOfTheLostCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSoulsOfTheLostCard);
};

class CStalactiteStalkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStalactiteStalkerCard);

protected:
	bool SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeShrink(CAbilityAction* pAction);
};

class CStarvingRevenantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStarvingRevenantCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
		CPlayer* pByPlayer) const;
	bool BeforeDrain(CAbilityAction* pAction);
};

class CStingingCaveCrawlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStingingCaveCrawlerCard);

protected:
	bool SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

class CSynapseNecromageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSynapseNecromageCard);

protected:
	bool BeforeFungus(CAbilityAction* pAction);
};

class CVitosInquisitorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVitosInquisitorCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CAkalPakalFirstAmongEqualsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAkalPakalFirstAmongEqualsCard);

protected:
	bool SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeLook(CAbilityAction* pAction);

	mutable int m_nArtifactTurn;
};

class CCogworkWrestlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCogworkWrestlerCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

class CCouncilOfEchoesCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CCouncilOfEchoesCard);

protected:
	bool SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeBounce(CAbilityAction* pAction);
};

class CDidactEchoCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDidactEchoCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

class CFrilledCaveWurmCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFrilledCaveWurmCard);
};

class CHermiticNautilusCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHermiticNautilusCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

class CMalcolmAlluringScoundrelCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMalcolmAlluringScoundrelCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

class CMaraudingBrinefangCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMaraudingBrinefangCard);

protected:
	CWardSupport m_Ward;
};

class CMerfolkCaveDiverCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMerfolkCaveDiverCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

class COakenSirenCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(COakenSirenCard);
};

class COjerPakpatiqDeepestEpochCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(COjerPakpatiqDeepestEpochCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

class CTempleOfCyclicalTimeCard : public CMdfcBackFaceLandCard
{
	DECLARE_CARD_CSTOR(CTempleOfCyclicalTimeCard);

protected:
	bool BeforeRemoveCounter(CAbilityAction* pAction);
	BOOL CanTransform(BOOL bIncludeTricks);
	bool BeforeTransform(CAbilityAction* pAction);
};

class CRiverHeraldScoutCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRiverHeraldScoutCard);

protected:
	CExploreSupport m_Explore;
};

class CSageOfDaysCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSageOfDaysCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

class CShipwreckSentryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShipwreckSentryCard);

protected:
	bool SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

class CSinuousBenthisaurCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSinuousBenthisaurCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

class CSpyglassSirenCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSpyglassSirenCard);

protected:
	bool BeforeMap(CAbilityAction* pAction);
};

class CStaunchCrewmateCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStaunchCrewmateCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_RevealFilter;
};

class CWaterwindScoutCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CWaterwindScoutCard);

protected:
	bool BeforeMap(CAbilityAction* pAction);
};

class CWaylayingPiratesCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWaylayingPiratesCard);

protected:
	bool SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeStun(CAbilityAction* pAction);
};

//____________________________________________________________________________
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

class CAbueloAncestralEchoCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAbueloAncestralEchoCard);

protected:
	bool BeforeFlicker(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

class CAkawalliTheSeethingTowerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAkawalliTheSeethingTowerCard);
};

class CAmaliaBenavidesAguirreCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAmaliaBenavidesAguirreCard);

protected:
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeExplore(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

class CAnimPakalThousandthMoonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAnimPakalThousandthMoonCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeGnomes(CAbilityAction* pAction);
};

class CBartolomeDelPresidioCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBartolomeDelPresidioCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

class CCaparoctiSunbornCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCaparoctiSunbornCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CDiscoverSupport m_Discover;
};

class CCaptainStormCosmiumRaiderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCaptainStormCosmiumRaiderCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

class CCartographersCompanionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCartographersCompanionCard);

protected:
	bool BeforeMap(CAbilityAction* pAction);
};

class CCompassGnomeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCompassGnomeCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_SearchFilter;
};

class CDeepfathomEchoCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDeepfathomEchoCard);

protected:
	bool BeforeExplore(CAbilityAction* pAction);
};

class CDigsiteConservatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDigsiteConservatorCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeDiscover(CAbilityAction* pAction);

	CDiscoverSupport m_Discover;
};

class CDisruptorWanderglyphCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDisruptorWanderglyphCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

class CHoverstonePilgrimCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CHoverstonePilgrimCard);

protected:
	bool BeforeBottom(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

class CItzquinthFirstbornOfGishathCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CItzquinthFirstbornOfGishathCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

class CKutzilMalametExemplarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKutzilMalametExemplarCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback,
						   &CWhenDamageDealt::SetPlayerEventCallback > DamageTriggeredAbility;

	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeDraw(CAbilityAction* pAction);

	CDuringYourTurnSupport m_DuringYourTurn;
	mutable int m_nTurn;
};

class CPalanisHatcherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPalanisHatcherCard);

protected:
	bool BeforeEggs(CAbilityAction* pAction);
	bool SetEggContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeHatch(CAbilityAction* pAction);

	CCardFilter m_EggFilter;
};

class CSaheeliTheSunsBrillianceCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSaheeliTheSunsBrillianceCard);

protected:
	bool BeforeCopy(CAbilityAction* pAction);
};

class CScamperingSurveyorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScamperingSurveyorCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_SearchFilter;
};

class CSovereignOkinecAhauCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSovereignOkinecAhauCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

class CTheAncientOneCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTheAncientOneCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

class CTheMycotyrantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTheMycotyrantCard);

protected:
	bool BeforeFungus(CAbilityAction* pAction);
};

class CThreefoldThunderhulkCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThreefoldThunderhulkCard);

protected:
	bool BeforeGnomes(CAbilityAction* pAction);
	bool BeforeCounter(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

class CUchbenbakTheGreatMistakeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUchbenbakTheGreatMistakeCard);

protected:
	BOOL CanReturn(BOOL bIncludeTricks);
	bool BeforeReturn(CAbilityAction* pAction);
};

class CVitoFanaticOfAclazotzCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CVitoFanaticOfAclazotzCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeResolve(CAbilityAction* pAction);

	int m_nTurn;
	int m_nResolved;
};

class CZoyowaLavaTongueCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CZoyowaLavaTongueCard);

protected:
	bool SetDescendContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePunish(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CMalametScytheCard : public CLciEquipmentBase
{
	DECLARE_CARD_CSTOR(CMalametScytheCard);

protected:
	bool BeforeAttach(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
