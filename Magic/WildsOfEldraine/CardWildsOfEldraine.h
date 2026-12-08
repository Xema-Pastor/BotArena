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

// Comparers (from CardMarchOfTheMachineAftermath.h and earlier modules)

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

//____________________________________________________________________________
//
// Bargain (Wilds of Eldraine): "You may sacrifice an artifact, enchantment, or token as you cast this spell." A second version of
// the spell with that sacrifice cost (as Casualty in Streets of New Capenna).
// - Instants and sorceries: SetBargainSpell(version) and, as the spell resolves, IsBargained(pAction).
// - Permanents: AddBargainPermanent() (the main spell already exists) and, in the "when this enters, if it was bargained" trigger,
//   WasBargained() with MoveType::Cast (as the kicker of Zendikar).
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

//____________________________________________________________________________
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

// The Restless lands: enter tapped, two mana abilities, an animation until end of turn (an IsAlsoA token of ATokens, as Mobilized
// District) and "Whenever this land attacks" (the attacking creature is the land or its IsAlsoA token, as Mysterious Limousine)
class CWoeRestlessLandBase : public CNonbasicLandCard
{
protected:
	CWoeRestlessLandBase(CGame* pGame, LPCTSTR strName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2, LPCTSTR strAnimateCost,
		LPCTSTR strToken, UINT uTokenID);

	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
};

typedef
	TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
					   CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > WoeAttackAbility;
typedef
	TTriggeredTargetAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
							 CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > WoeAttackTargetAbility;

//____________________________________________________________________________
//
class CEdgewallInnCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CEdgewallInnCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	BOOL IsWhite(BOOL bIncludeTricks)	{ return m_nColor == 0; }
	BOOL IsBlue(BOOL bIncludeTricks)	{ return m_nColor == 1; }
	BOOL IsBlack(BOOL bIncludeTricks)	{ return m_nColor == 2; }
	BOOL IsRed(BOOL bIncludeTricks)		{ return m_nColor == 3; }
	BOOL IsGreen(BOOL bIncludeTricks)	{ return m_nColor == 4; }
	bool BeforeReturn(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
	int m_nColor;
};

//____________________________________________________________________________
//
class CRestlessBivouacCard : public CWoeRestlessLandBase
{
	DECLARE_CARD_CSTOR(CRestlessBivouacCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRestlessCottageCard : public CWoeRestlessLandBase
{
	DECLARE_CARD_CSTOR(CRestlessCottageCard);

protected:
	bool BeforeFood(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRestlessFortressCard : public CWoeRestlessLandBase
{
	DECLARE_CARD_CSTOR(CRestlessFortressCard);

protected:
	bool SetDrainContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRestlessSpireCard : public CWoeRestlessLandBase
{
	DECLARE_CARD_CSTOR(CRestlessSpireCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRestlessVinestalkCard : public CWoeRestlessLandBase
{
	DECLARE_CARD_CSTOR(CRestlessVinestalkCard);

protected:
	bool BeforeBase(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAshiokWickedManipulatorCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CAshiokWickedManipulatorCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeNightmares(CAbilityAction* pAction);
	bool BeforeExile(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CATaleForTheAgesCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CATaleForTheAgesCard);
};

//____________________________________________________________________________
//
class CBestialBloodlineCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CBestialBloodlineCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBitterChillCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CBitterChillCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCoopedUpCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CCoopedUpCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFoodComaCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CFoodComaCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CFoodFightCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CFoodFightCard);

protected:
	counted_ptr<CAbility> CreateAbility(CCard* pCard);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGadwicksFirstDuelCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGadwicksFirstDuelCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

//____________________________________________________________________________
//
class CHopefulVigilCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHopefulVigilCard);

protected:
	bool BeforeKnight(CAbilityAction* pAction);
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHopelessNightmareCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHopelessNightmareCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKorvoldAndTheNobleThiefCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CKorvoldAndTheNobleThiefCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

//____________________________________________________________________________
//
class CLordSkittersBlessingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CLordSkittersBlessingCard);

protected:
	bool BeforeRole(CAbilityAction* pAction);
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNightOfTheSweetsRevengeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CNightOfTheSweetsRevengeCard);

protected:
	bool BeforeFood(CAbilityAction* pAction);
	counted_ptr<CAbility> CreateAbility(CCard* pCard);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSolitarySanctuaryCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSolitarySanctuaryCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheApprenticesFollyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheApprenticesFollyCard);

protected:
	bool BeforeCopy(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	CCountedCardContainer_ m_Reflections;
};

//____________________________________________________________________________
//
class CTheHuntsmansRedemptionCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheHuntsmansRedemptionCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	CSelectionSupport m_Selection;
	CCardFilter m_SearchFilter;
};

//____________________________________________________________________________
//
class CThePrincessTakesFlightCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CThePrincessTakesFlightCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CTheWitchsVanityCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheWitchsVanityCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

//____________________________________________________________________________
//
class CThreeBlindMiceCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CThreeBlindMiceCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeCopy(CAbilityAction* pAction);
	bool BeforeChapter4(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

//____________________________________________________________________________
//
class CUpTheBeanstalkCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CUpTheBeanstalkCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVirtueOfCourageCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CVirtueOfCourageCard);

protected:
	bool BeforeBlaze(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CVirtueOfLoyaltyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CVirtueOfLoyaltyCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
	bool BeforeKnight(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CVirtueOfPersistenceCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CVirtueOfPersistenceCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeScorn(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CVirtueOfStrengthCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CVirtueOfStrengthCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredSpecialProdManaAbility, CWhenTappedForMana > ManaTriggeredAbility;

	bool SetManaContext1(CTriggeredSpecialProdManaAbility::TriggerContextType& triggerContext,
		const CManaProductionAbilityAction* pManaAction) const;
	bool SetManaContext2(CTriggeredSpecialProdManaAbility::TriggerContextType& triggerContext,
		const CManaProductionAbilityAction* pManaAction) const;
	bool BeforeGrowth(CAbilityAction* pAction);

	ManaTriggeredAbility* m_pManaAbility1;
	ManaTriggeredAbility* m_pManaAbility2;
	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CWelcomeToSweettoothCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CWelcomeToSweettoothCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

//____________________________________________________________________________
//
class CAgathasSoulCauldronCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CAgathasSoulCauldronCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CBespokeBattlegarbCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBespokeBattlegarbCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeAttach(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCandyTrailCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCandyTrailCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
	bool BeforeSacrifice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCollectorsVaultCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCollectorsVaultCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEriettesTemptingAppleCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CEriettesTemptingAppleCard);

protected:
	bool BeforeControl(CAbilityAction* pAction);
	bool BeforeGain(CAbilityAction* pAction);
	bool BeforeLose(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHyldasCrownOfWinterCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHyldasCrownOfWinterCard);

protected:
	BOOL IsYourTurn(BOOL bIncludeTricks);
	BOOL IsNotYourTurn(BOOL bIncludeTricks);
	bool BeforeTap(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheIrencragCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheIrencragCard);

protected:
	BOOL IsIrencrag(BOOL bIncludeTricks)	{ return !m_bEverflame; }
	BOOL IsEverflame(BOOL bIncludeTricks)	{ return m_bEverflame; }
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeNothing(CAbilityAction* pAction);
	bool SetLegendContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeEverflame(CAbilityAction* pAction);

	mutable BOOL m_bEverflame;
};

//____________________________________________________________________________
//
class CThreeBowlsOfPorridgeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CThreeBowlsOfPorridgeCard);

protected:
	BOOL CanMode1(BOOL bIncludeTricks)	{ return !m_bChosen[0]; }
	BOOL CanMode2(BOOL bIncludeTricks)	{ return !m_bChosen[1]; }
	BOOL CanMode3(BOOL bIncludeTricks)	{ return !m_bChosen[2]; }
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeNothing(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeTap(CAbilityAction* pAction);
	bool BeforeLife(CAbilityAction* pAction);

	mutable BOOL m_bChosen[3];
};

//____________________________________________________________________________
//
class CAsinineAnticsCard : public CCard
{
	DECLARE_CARD_CSTOR(CAsinineAnticsCard);

protected:
	bool BeforeRoles(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBackForSecondsCard : public CCard
{
	DECLARE_CARD_CSTOR(CBackForSecondsCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CWoeBargainSupport m_Bargain;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CBecomeBrutesCard : public CCard
{
	DECLARE_CARD_CSTOR(CBecomeBrutesCard);

protected:
	bool BeforeRoles(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBeseechTheMirrorCard : public CCard
{
	DECLARE_CARD_CSTOR(CBeseechTheMirrorCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CWoeBargainSupport m_Bargain;
};

//____________________________________________________________________________
//
class CBraveTheWildsCard : public CCard
{
	DECLARE_CARD_CSTOR(CBraveTheWildsCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool BeforeAnimate(CAbilityAction* pAction);

	CWoeBargainSupport m_Bargain;
};

//____________________________________________________________________________
//
class CCommuneWithNatureCard : public CCard
{
	DECLARE_CARD_CSTOR(CCommuneWithNatureCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCurseOfTheWerefoxCard : public CCard
{
	DECLARE_CARD_CSTOR(CCurseOfTheWerefoxCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCutInCard : public CCard
{
	DECLARE_CARD_CSTOR(CCutInCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEgoDrainCard : public CCard
{
	DECLARE_CARD_CSTOR(CEgoDrainCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);

	CCardFilter m_NonlandFilter;
};

//____________________________________________________________________________
//
class CEriettesWhisperCard : public CCard
{
	DECLARE_CARD_CSTOR(CEriettesWhisperCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExpelTheInterlopersCard : public CCard
{
	DECLARE_CARD_CSTOR(CExpelTheInterlopersCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CFaerieSlumberPartyCard : public CCard
{
	DECLARE_CARD_CSTOR(CFaerieSlumberPartyCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFreezeInPlaceCard : public CCard
{
	DECLARE_CARD_CSTOR(CFreezeInPlaceCard);

protected:
	bool BeforeFreeze(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGracefulTakedownCard : public CCard
{
	DECLARE_CARD_CSTOR(CGracefulTakedownCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIntoTheFaeCourtCard : public CCard
{
	DECLARE_CARD_CSTOR(CIntoTheFaeCourtCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJohannsStopgapCard : public CCard
{
	DECLARE_CARD_CSTOR(CJohannsStopgapCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CWoeBargainSupport m_Bargain;
};

//____________________________________________________________________________
//
class CLichKnightsConquestCard : public CCard
{
	DECLARE_CARD_CSTOR(CLichKnightsConquestCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CRanklesPrankCard : public CCard
{
	DECLARE_CARD_CSTOR(CRanklesPrankCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CReturnFromTheWildsCard : public CCard
{
	DECLARE_CARD_CSTOR(CReturnFromTheWildsCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CReturnTriumphantCard : public CCard
{
	DECLARE_CARD_CSTOR(CReturnTriumphantCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShatterTheOathCard : public CCard
{
	DECLARE_CARD_CSTOR(CShatterTheOathCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSleightOfHandCard : public CCard
{
	DECLARE_CARD_CSTOR(CSleightOfHandCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSongOfTotentanzCard : public CCard
{
	DECLARE_CARD_CSTOR(CSongOfTotentanzCard);

protected:
	bool BeforeRats(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpiderFoodCard : public CCard
{
	DECLARE_CARD_CSTOR(CSpiderFoodCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThunderousDebutCard : public CCard
{
	DECLARE_CARD_CSTOR(CThunderousDebutCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CWoeBargainSupport m_Bargain;
};

//____________________________________________________________________________
//
class CTwistedFealtyCard : public CCard
{
	DECLARE_CARD_CSTOR(CTwistedFealtyCard);

protected:
	bool BeforeControl(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWitchsMarkCard : public CCard
{
	DECLARE_CARD_CSTOR(CWitchsMarkCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CArchonsGloryCard : public CCard
{
	DECLARE_CARD_CSTOR(CArchonsGloryCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CWoeBargainSupport m_Bargain;
};

//____________________________________________________________________________
//
class CBreakTheSpellCard : public CCard
{
	DECLARE_CARD_CSTOR(CBreakTheSpellCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCandyGrappleCard : public CCard
{
	DECLARE_CARD_CSTOR(CCandyGrappleCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);

	CWoeBargainSupport m_Bargain;
};

//____________________________________________________________________________
//
class CFaerieFencingCard : public CCard
{
	DECLARE_CARD_CSTOR(CFaerieFencingCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFarsightRitualCard : public CCard
{
	DECLARE_CARD_CSTOR(CFarsightRitualCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CWoeBargainSupport m_Bargain;
};

//____________________________________________________________________________
//
class CFeedTheCauldronCard : public CCard
{
	DECLARE_CARD_CSTOR(CFeedTheCauldronCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFlickACoinCard : public CCard
{
	DECLARE_CARD_CSTOR(CFlickACoinCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFranticFireboltCard : public CCard
{
	DECLARE_CARD_CSTOR(CFranticFireboltCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGnawingCrescendoCard : public CCard
{
	DECLARE_CARD_CSTOR(CGnawingCrescendoCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeRat(CAbilityAction* pAction);

	int m_nTurn;
};

//____________________________________________________________________________
//
class CIceOutCard : public CCard
{
	DECLARE_CARD_CSTOR(CIceOutCard);

protected:
	CWoeBargainSupport m_Bargain;
};

//____________________________________________________________________________
//
class CKellansLightbladesCard : public CCard
{
	DECLARE_CARD_CSTOR(CKellansLightbladesCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CWoeBargainSupport m_Bargain;
};

//____________________________________________________________________________
//
class CKindledHeroismCard : public CCard
{
	DECLARE_CARD_CSTOR(CKindledHeroismCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLeapingAmbushCard : public CCard
{
	DECLARE_CARD_CSTOR(CLeapingAmbushCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMisleadingMotesCard : public CCard
{
	DECLARE_CARD_CSTOR(CMisleadingMotesCard);

protected:
	bool BeforeLibrary(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CMomentOfValorCard : public CCard
{
	DECLARE_CARD_CSTOR(CMomentOfValorCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMonstrousRageCard : public CCard
{
	DECLARE_CARD_CSTOR(CMonstrousRageCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNotDeadAfterAllCard : public CCard
{
	DECLARE_CARD_CSTOR(CNotDeadAfterAllCard);

protected:
	bool BeforeMark(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CCard* m_pCreature;
	int m_nTurn;
};

//____________________________________________________________________________
//
class CPlungeIntoWinterCard : public CCard
{
	DECLARE_CARD_CSTOR(CPlungeIntoWinterCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CQuickStudyCard : public CCard
{
	DECLARE_CARD_CSTOR(CQuickStudyCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRatOutCard : public CCard
{
	DECLARE_CARD_CSTOR(CRatOutCard);

protected:
	bool BeforeRat(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRowansGrimSearchCard : public CCard
{
	DECLARE_CARD_CSTOR(CRowansGrimSearchCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CWoeBargainSupport m_Bargain;
};

//____________________________________________________________________________
//
class CRowdyResearchCard : public CCard
{
	DECLARE_CARD_CSTOR(CRowdyResearchCard);

protected:
	CSpell* CreateSpell(LPCTSTR strCost);
	bool BeforeDraw(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CRoyalTreatmentCard : public CCard
{
	DECLARE_CARD_CSTOR(CRoyalTreatmentCard);

protected:
	bool BeforeRole(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpellStutterCard : public CCard
{
	DECLARE_CARD_CSTOR(CSpellStutterCard);
};

//____________________________________________________________________________
//
class CStonesplitterBoltCard : public CCard
{
	DECLARE_CARD_CSTOR(CStonesplitterBoltCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CWoeBargainSupport m_Bargain;
};

//____________________________________________________________________________
//
class CStrokeOfMidnightCard : public CCard
{
	DECLARE_CARD_CSTOR(CStrokeOfMidnightCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSuccumbToTheColdCard : public CCard
{
	DECLARE_CARD_CSTOR(CSuccumbToTheColdCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSugarRushCard : public CCard
{
	DECLARE_CARD_CSTOR(CSugarRushCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTakenByNightmaresCard : public CCard
{
	DECLARE_CARD_CSTOR(CTakenByNightmaresCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheEndCard : public CCard
{
	DECLARE_CARD_CSTOR(CTheEndCard);

protected:
	BOOL IsLowLife(BOOL bIncludeTricks);
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTorchTheTowerCard : public CCard
{
	DECLARE_CARD_CSTOR(CTorchTheTowerCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CWoeBargainSupport m_Bargain;
};

//____________________________________________________________________________
//
class CWaterWingsCard : public CCard
{
	DECLARE_CARD_CSTOR(CWaterWingsCard);

protected:
	bool BeforeWings(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWitchstalkerFrenzyCard : public CCard
{
	DECLARE_CARD_CSTOR(CWitchstalkerFrenzyCard);

protected:
	CSpell* CreateSpell(LPCTSTR strCost);
	bool BeforeDamage(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CArchonOfTheWildRoseCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CArchonOfTheWildRoseCard);
};

//____________________________________________________________________________
//
class CArmoryMiceCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArmoryMiceCard);
};

//____________________________________________________________________________
//
class CBesottedKnightCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBesottedKnightCard);

protected:
	bool BeforeBetroth(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CCharmedClothierCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CCharmedClothierCard);

protected:
	bool BeforeRole(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCheekyHouseMouseCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCheekyHouseMouseCard);

protected:
	bool BeforeSqueak(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
	CCardFilter m_BlockerFilter;
};

//____________________________________________________________________________
//
class CCursedCourtierCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCursedCourtierCard);

protected:
	bool BeforeRole(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDiscerningFinancierCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDiscerningFinancierCard);

protected:
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeTreasure(CAbilityAction* pAction);
	bool BeforeGive(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDutifulGriffinCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDutifulGriffinCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_EnchantmentFilter;
};

//____________________________________________________________________________
//
class CFrostbridgeGuardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFrostbridgeGuardCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGallantPieWielderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGallantPieWielderCard);
};

//____________________________________________________________________________
//
class CHeartflameDuelistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHeartflameDuelistCard);

protected:
	bool BeforeSlash(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CKnightOfDovesCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKnightOfDovesCard);

protected:
	bool BeforeBird(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLadyOfLaughterCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CLadyOfLaughterCard);

protected:
	bool SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMoonshakerCavalryCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMoonshakerCavalryCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPestsOfHonorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPestsOfHonorCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPollenShieldHareCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPollenShieldHareCard);

protected:
	bool BeforeRaising(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CProtectiveParentsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CProtectiveParentsCard);

protected:
	bool BeforeRole(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRegalBunnicornCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRegalBunnicornCard);
};

//____________________________________________________________________________
//
class CRimefurReindeerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRimefurReindeerCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSaviorOfTheSleepingCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSaviorOfTheSleepingCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShroudedShepherdCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShroudedShepherdCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeCleave(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CSlumberingKeepguardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSlumberingKeepguardCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpellbookVendorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpellbookVendorCard);

protected:
	bool BeforeRole(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStockpilingCelebrantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStockpilingCelebrantCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTuinvaleGuideCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTuinvaleGuideCard);
};

//____________________________________________________________________________
//
class CUnassumingSageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnassumingSageCard);

protected:
	bool BeforeRole(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWerefoxBodyguardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWerefoxBodyguardCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeGain(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CWoodlandAcolyteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWoodlandAcolyteCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeMend(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CAgathasChampionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAgathasChampionCard);

protected:
	bool SetBargainContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeFight(CAbilityAction* pAction);

	CWoeBargainSupport m_Bargain;
};

//____________________________________________________________________________
//
class CBeanstalkWurmCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBeanstalkWurmCard);

protected:
	bool BeforeBeans(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CBlossomingTortoiseCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBlossomingTortoiseCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBrambleFamiliarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBrambleFamiliarCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeFetch(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CAdventureSupport m_Adventure;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CElvishArchivistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CElvishArchivistCard);

protected:
	bool SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetEnchantmentContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounters(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nArtifactTurn;
	mutable int m_nEnchantmentTurn;
};

//____________________________________________________________________________
//
class CFerociousWerefoxCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFerociousWerefoxCard);

protected:
	bool BeforeGuard(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CGingerbreadHunterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGingerbreadHunterCard);

protected:
	bool BeforeFood(CAbilityAction* pAction);
	bool BeforeSnack(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CGruffTripletsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGruffTripletsCard);

protected:
	bool SetNotTokenContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCopies(CAbilityAction* pAction);
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHamletGluttonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHamletGluttonCard);

protected:
	bool BeforeGain(CAbilityAction* pAction);

	CWoeBargainSupport m_Bargain;
};

//____________________________________________________________________________
//
class CHollowScavengerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHollowScavengerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeRaid(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CHowlingGalefangCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHowlingGalefangCard);
};

//____________________________________________________________________________
//
class CIntrepidTrufflesnoutCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIntrepidTrufflesnoutCard);

protected:
	bool BeforeFood(CAbilityAction* pAction);
	bool BeforeHogWild(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CMosswoodDreadknightCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMosswoodDreadknightCard);

protected:
	bool BeforeWhispers(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CProvisionsMerchantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CProvisionsMerchantCard);

protected:
	bool BeforeFood(CAbilityAction* pAction);
	bool BeforeSacrifice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CQuestingDruidCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CQuestingDruidCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRedtoothGenealogistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRedtoothGenealogistCard);

protected:
	bool BeforeRole(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRedtoothVanguardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRedtoothVanguardCard);

protected:
	bool SetGraveyardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRootriderFaunCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRootriderFaunCard);
};

//____________________________________________________________________________
//
class CSentinelOfLostLoreCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSentinelOfLostLoreCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSkybeastTrackerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkybeastTrackerCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeFood(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStormkeldVanguardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStormkeldVanguardCard);

protected:
	bool BeforeBearDown(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
	CCardFilter m_BlockerFilter;
};

//____________________________________________________________________________
//
class CTanglespanLookoutCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTanglespanLookoutCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTempestHartCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTempestHartCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeScan(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CTerritorialWitchstalkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTerritorialWitchstalkerCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CToadstoolAdmirerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CToadstoolAdmirerCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CToughCookieCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CToughCookieCard);

protected:
	bool BeforeFood(CAbilityAction* pAction);
	bool BeforeAnimate(CAbilityAction* pAction);
	bool BeforeGain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTroublemakerOupheCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTroublemakerOupheCard);

protected:
	bool SetBargainContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeExile(CAbilityAction* pAction);

	CWoeBargainSupport m_Bargain;
};

//____________________________________________________________________________
//
class CVerdantOutriderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVerdantOutriderCard);

protected:
	bool BeforeEvade(CAbilityAction* pAction);

	CCardFilter m_BlockerFilter;
};

//____________________________________________________________________________
//
class CWildwoodMentorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWildwoodMentorCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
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

// Kellan has N or more Auras and Equipment attached to it (another creature its controller controls)
struct WoeKellanAttachmentsComparer : public CardComparer
{
	WoeKellanAttachmentsComparer(const CCard* pKellan, int nCount) : m_pKellan(pKellan), m_nCount(nCount) {}

	virtual bool operator()(const CCard* pCard) const
	{
		if (pCard == m_pKellan || m_pKellan->GetZoneId() != ZoneId::Battlefield)
			return false;
		int nAttached = m_pKellan->GetEnchantCount();
		CGame* pGame = m_pKellan->GetGame();
		for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
		{
			CZone* pBattlefield = pGame->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
			for (int i = 0; i < pBattlefield->GetSize(); ++i)
				if (pBattlefield->GetAt(i)->GetEquippedOn() == m_pKellan)
					++nAttached;
		}
		return nAttached >= m_nCount;
	}

	virtual WoeKellanAttachmentsComparer* Clone() const
	{
		return new WoeKellanAttachmentsComparer(m_pKellan, m_nCount);
	}

protected:
	const CCard* m_pKellan;
	int m_nCount;
};

//____________________________________________________________________________
//
class CBelligerentOfTheBallCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBelligerentOfTheBallCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBellowingBruiserCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBellowingBruiserCard);

protected:
	bool BeforeBeat(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CBoundaryLandsRangerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBoundaryLandsRangerCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeRummage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChargingHooliganCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChargingHooliganCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCharmingScoundrelCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCharmingScoundrelCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CDecadentDragonCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDecadentDragonCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEdgewallPackCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEdgewallPackCard);

protected:
	bool BeforeRat(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEmberethVeteranCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEmberethVeteranCard);

protected:
	bool BeforeRole(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGoddricCloakedRevelerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGoddricCloakedRevelerCard);
};

//____________________________________________________________________________
//
class CGrabbyGiantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGrabbyGiantCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeMine(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CGrandBallGuestCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGrandBallGuestCard);
};

//____________________________________________________________________________
//
class CHarriedSpearguardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHarriedSpearguardCard);

protected:
	bool BeforeRat(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHearthElementalCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHearthElementalCard);

protected:
	bool BeforeStoke(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CImodanesRecruiterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CImodanesRecruiterCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeTroops(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CImodaneThePyrohammerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CImodaneThePyrohammerCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CCreatureCard* pToCreature,
		Damage damage) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKellanTheFaeBloodedCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKellanTheFaeBloodedCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
	CCardFilter m_SearchFilter;
};

//____________________________________________________________________________
//
class CMerryBardsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMerryBardsCard);

protected:
	bool BeforeRole(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMinecartDaredevilCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMinecartDaredevilCard);

protected:
	bool BeforeRide(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class COgreChitterlordCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COgreChitterlordCard);

protected:
	bool BeforeRats(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPicnicRuinerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPicnicRuinerCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeDoubleStrike(CAbilityAction* pAction);
	bool BeforeGoodies(CAbilityAction* pAction);
	void RequestCounter(CPlayer* pController, int nRemaining);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CAdventureSupport m_Adventure;
	CSelectionSupport m_Selection;
	CCountedCardContainer_ m_Targets;
};

//____________________________________________________________________________
//
class CRagingBattleMouseCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRagingBattleMouseCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRatcatcherTraineeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRatcatcherTraineeCard);

protected:
	bool BeforePest(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CRealmScorcherHellkiteCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CRealmScorcherHellkiteCard);

protected:
	bool SetBargainContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeMana(CAbilityAction* pAction);
	void RequestMana(CPlayer* pController, int nRemaining);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeDamage(CAbilityAction* pAction);

	CWoeBargainSupport m_Bargain;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CRedcapGutterDwellerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRedcapGutterDwellerCard);

protected:
	bool BeforeRats(CAbilityAction* pAction);
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CRedcapThiefCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRedcapThiefCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScaldingViperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScaldingViperCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeSteam(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CSkewerSlingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkewerSlingerCard);

protected:
	bool SetBlockContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, BOOL bBlocking,
		CCreatureCard* pOther, int nCount, int nIndex) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTatteredRatterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTatteredRatterCard);

protected:
	bool SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTwoHeadedHunterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTwoHeadedHunterCard);

protected:
	bool BeforeRage(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CUnrulyCatapultCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnrulyCatapultCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAshioksReaperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAshioksReaperCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBarrowNaughtyCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CBarrowNaughtyCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCallousSellSwordCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCallousSellSwordCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeBurn(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CConceitedWitchCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CConceitedWitchCard);

protected:
	bool BeforeRole(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CCruelSomnophageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCruelSomnophageCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CDevouringSugarmawCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDevouringSugarmawCard);

protected:
	bool BeforeUpkeep(CAbilityAction* pAction);
	bool BeforeDinner(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CDreamSpoilersCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDreamSpoilersCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExperimentalConfectionerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CExperimentalConfectionerCard);

protected:
	bool BeforeFood(CAbilityAction* pAction);
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeRat(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFaerieDreamthiefCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CFaerieDreamthiefCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_SelfFilter;
};

//____________________________________________________________________________
//
class CFellHorsemanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFellHorsemanCard);

protected:
	bool BeforeBottom(CAbilityAction* pAction);
	bool BeforeRide(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CGumdropPoisonerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGumdropPoisonerCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
	bool BeforeTreats(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CHighFaeNegotiatorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CHighFaeNegotiatorCard);

protected:
	bool SetBargainContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDrain(CAbilityAction* pAction);

	CWoeBargainSupport m_Bargain;
};

//____________________________________________________________________________
//
class CLordSkittersButcherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLordSkittersButcherCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CLordSkitterSewerKingCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLordSkitterSewerKingCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeRat(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMalevolentWitchkiteCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMalevolentWitchkiteCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CMintstrosityCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMintstrosityCard);

protected:
	bool BeforeFood(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COldFlitterfangCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(COldFlitterfangCard);

protected:
	bool SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeFood(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CScreamPuffCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScreamPuffCard);

protected:
	bool BeforeFood(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpecterOfMortalityCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSpecterOfMortalityCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpellscornCovenCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSpellscornCovenCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CSpitefulHexmageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpitefulHexmageCard);

protected:
	bool BeforeRole(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStingbladeAssassinCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CStingbladeAssassinCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSweettoothWitchCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSweettoothWitchCard);

protected:
	bool BeforeFood(CAbilityAction* pAction);
	bool BeforeLoseLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTangledColonyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTangledColonyCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CCreatureCard* pToCreature,
		Damage damage) const;
	bool BeforeRats(CAbilityAction* pAction);

	mutable int m_nDamageTurn;
	mutable int m_nDamage;
};

//____________________________________________________________________________
//
class CTwistedSewerWitchCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTwistedSewerWitchCard);

protected:
	bool BeforeRoles(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVoraciousVerminCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVoraciousVerminCard);

protected:
	bool BeforeRat(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWarehouseTabbyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWarehouseTabbyCard);

protected:
	bool BeforeRat(CAbilityAction* pAction);
	bool BeforeDeathtouch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWickedVisitorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWickedVisitorCard);

protected:
	bool BeforeLoseLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CAquaticAlchemistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAquaticAlchemistCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeBubble(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CArchiveDragonCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CArchiveDragonCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CBelunasGatekeeperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBelunasGatekeeperCard);

protected:
	bool BeforeDenied(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CDiminisherWitchCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDiminisherWitchCard);

protected:
	bool SetBargainContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeRole(CAbilityAction* pAction);

	CWoeBargainSupport m_Bargain;
};

//____________________________________________________________________________
//
class CElusiveOtterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CElusiveOtterCard);

protected:
	bool BeforeBounty(CAbilityAction* pAction);
	void RequestCounter(CPlayer* pController, int nRemaining);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CAdventureSupport m_Adventure;
	CSelectionSupport m_Selection;
	CCardFilter m_BlockerFilter;
	CCountedCardContainer_ m_Targets;
};

//____________________________________________________________________________
//
class CFrolickingFamiliarCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CFrolickingFamiliarCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeSteam(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CGalvanicGiantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGalvanicGiantCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeStun(CAbilityAction* pAction);
	bool BeforeReading(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CHornedLochWhaleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHornedLochWhaleCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeBreach(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CAdventureSupport m_Adventure;
	CWardSupport m_Ward;
	CSelectionSupport m_Selection;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CIcewroughtSentryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIcewroughtSentryCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIngeniousProdigyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIngeniousProdigyCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CLivingLecternCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLivingLecternCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMerfolkCoralsmithCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMerfolkCoralsmithCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMockingSpriteCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMockingSpriteCard);
};

//____________________________________________________________________________
//
class CObyrasAttendantsCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CObyrasAttendantsCard);

protected:
	bool BeforeParry(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CPicklockPranksterCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CPicklockPranksterCard);

protected:
	bool BeforeFree(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CAdventureSupport m_Adventure;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSleepCursedFaerieCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSleepCursedFaerieCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CSnaremasterSpriteCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSnaremasterSpriteCard);

protected:
	bool BeforeStun(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSplashySpellcasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSplashySpellcasterCard);

protected:
	bool BeforeRole(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStormkeldProwlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStormkeldProwlerCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStorytellerPixieCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CStorytellerPixieCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTalionsMessengerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTalionsMessengerCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTenaciousTomeseekerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTenaciousTomeseekerCard);

protected:
	bool SetBargainContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CWoeBargainSupport m_Bargain;
};

//____________________________________________________________________________
//
class CThreadbindCliqueCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CThreadbindCliqueCard);

protected:
	bool BeforeRip(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CTwiningTwinsCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTwiningTwinsCard);

protected:
	bool BeforeSpiral(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CVantressTransmuterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVantressTransmuterCard);

protected:
	bool BeforeCurse(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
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
class CAgathaOfTheVileCauldronCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAgathaOfTheVileCauldronCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAshPartyCrasherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAshPartyCrasherCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBelunaGrandsquallCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBelunaGrandsquallCard);

protected:
	bool BeforeThrills(CAbilityAction* pAction);

	CAdventureSupport m_Adventure;
};

//____________________________________________________________________________
//
class CErietteOfTheCharmedAppleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CErietteOfTheCharmedAppleCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFaunsbaneTrollCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFaunsbaneTrollCard);

protected:
	bool BeforeRole(CAbilityAction* pAction);
	bool BeforeFight(CAbilityAction* pAction);

	CCardFilter m_AuraFilter;
};

//____________________________________________________________________________
//
class CGretaSweettoothScourgeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGretaSweettoothScourgeCard);

protected:
	bool BeforeFood(CAbilityAction* pAction);
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLikenessLooterCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CLikenessLooterCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNevaStalkedByNightmaresCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNevaStalkedByNightmaresCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CObyraDreamingDuelistCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CObyraDreamingDuelistCard);

protected:
	bool BeforeLoseLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRowanScionOfWarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRowanScionOfWarCard);
};

//____________________________________________________________________________
//
class CRubyDaringTrackerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRubyDaringTrackerCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScarecrowGuideCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScarecrowGuideCard);
};

//____________________________________________________________________________
//
class CSharaeOfNumbingDepthsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSharaeOfNumbingDepthsCard);

protected:
	bool BeforeStun(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSyrArmontTheRedeemerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSyrArmontTheRedeemerCard);

protected:
	bool BeforeRole(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSyrGingerTheMealEnderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSyrGingerTheMealEnderCard);

protected:
	bool SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeGainLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTalionTheKindlyLordCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTalionTheKindlyLordCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDrain(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
	int m_nNumber;
};

//____________________________________________________________________________
//
class CTheGooseMotherCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTheGooseMotherCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeFood(CAbilityAction* pAction);
	bool BeforeSacrifice(CAbilityAction* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
	int m_nX;
};

//____________________________________________________________________________
//
class CTotentanzSwarmPiperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTotentanzSwarmPiperCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeRat(CAbilityAction* pAction);
	bool BeforeDeathtouch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTroyanGutsyExplorerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTroyanGutsyExplorerCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWillScionOfPeaceCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWillScionOfPeaceCard);
};

//____________________________________________________________________________
//
