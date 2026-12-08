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

// Comparers (from CardPhyrexiaAllWillBeOne.h and earlier modules)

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

//____________________________________________________________________________
//
// A Siege of March of the Machine (rule 310.11b): when the last defense counter is removed from it, it's exiled and its back face
// enters the battlefield under its controller's control as another object (the next .rc entry: a CMdfcBackFaceCreatureCard, a
// CMdfcBackFacePermanentCard or a CTransformedPlaneswalkerCard), instead of "you may cast it transformed without paying its mana
// cost" (the engine can't cast a card without paying its cost during a resolution: there are no cast triggers). When the back face
// is a sorcery (Invasion of Alara, Invasion of Kylem), the card applies its effect in OnBackFaceSorcery and stays in exile.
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

//____________________________________________________________________________
//
class CArchangelElspethCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CArchangelElspethCard);

protected:
	bool BeforeSoldier(CAbilityAction* pAction);
	bool BeforeAngel(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChandraHopesBeaconCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CChandraHopesBeaconCard);

protected:
	bool SetCopyContext(CTriggeredCopyCastAbility1::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeMana(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
	void OnManaSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_ManaSelection;
	mutable int m_nCopyTurn;
};

//____________________________________________________________________________
//
class CInvasionOfNewPhyrexiaCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfNewPhyrexiaCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeKnights(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTeferiAkosaOfZhalfirCard : public CTransformedPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CTeferiAkosaOfZhalfirCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeShuffle(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CWrennAndRealmbreakerCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CWrennAndRealmbreakerCard);

protected:
	counted_ptr<CAbility> CreateAbility1(CCard* pCard);
	counted_ptr<CAbility> CreateAbility2(CCard* pCard);
	counted_ptr<CAbility> CreateAbility3(CCard* pCard);
	counted_ptr<CAbility> CreateAbility4(CCard* pCard);
	counted_ptr<CAbility> CreateAbility5(CCard* pCard);
	bool BeforeAnimate(CAbilityAction* pAction);
	bool BeforeMill(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CAstralWingspanCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CAstralWingspanCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBlightedBurgeoningCard : public CCard
{
	DECLARE_CARD_CSTOR(CBlightedBurgeoningCard);

protected:
	counted_ptr<CAbility> CreateEnchantAbility(CCard* pEnchantedCard, CCard* pEnchantCard, ContextValue_& contextValue);
	bool BeforeIncubate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCorruptionOfTowashiCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CCorruptionOfTowashiCard);

protected:
	bool BeforeIncubate(CAbilityAction* pAction);
	bool SetTransformContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CCrystalCarapaceCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CCrystalCarapaceCard);
};

//____________________________________________________________________________
//
class CDisturbingConversionCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CDisturbingConversionCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFailedConversionCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CFailedConversionCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGiftOfCompleationCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGiftOfCompleationCard);

protected:
	bool BeforeIncubate(CAbilityAction* pAction);
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPhyrexianAwakeningCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CPhyrexianAwakeningCard);

protected:
	bool BeforeIncubate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRealmbreakersGraspCard : public CNeoAuraBase
{
	DECLARE_CARD_CSTOR(CRealmbreakersGraspCard);

protected:
	CCardFilter m_CardFilter;
};

//____________________________________________________________________________
//
class CSculptedPerfectionCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSculptedPerfectionCard);

protected:
	bool BeforeIncubate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSealFromExistenceCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSealFromExistenceCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CWardSupport m_Ward;
	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CTangledSkylineCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTangledSkylineCard);

protected:
	bool BeforeIncubate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTributeToTheWorldTreeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTributeToTheWorldTreeCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeTribute(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBeamtownBeatstickCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBeamtownBeatstickCard);

protected:
	bool SetBattleContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlaneswalkerCard* pPlaneswalker,
		Damage damage) const;
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBladedBattleFanCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBladedBattleFanCard);

protected:
	bool BeforeAttach(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFlywheelRacerCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CFlywheelRacerCard);

protected:
	BOOL IsCreature(BOOL bIncludeTricks);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CKorHalberdCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CKorHalberdCard);
};

//____________________________________________________________________________
//
class CMaraudingDreadshipCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMaraudingDreadshipCard);

protected:
	bool BeforeIncubate(CAbilityAction* pAction);

	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CMirranBanesplitterCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMirranBanesplitterCard);

protected:
	bool BeforeAttach(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COzolithTheShatteredSpireCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(COzolithTheShatteredSpireCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);

	static bool s_bAdding;
};

//____________________________________________________________________________
//
class CRamosianGreatswordCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRamosianGreatswordCard);

protected:
	void AddConvokeSpell(LPCTSTR strCost, int nTapped);
};

//____________________________________________________________________________
//
class CRealmbreakerTheInvasionTreeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRealmbreakerTheInvasionTreeCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	bool BeforeSearch(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CCardFilter m_PraetorFilter;
};

//____________________________________________________________________________
//
class CSwordOfOnceAndFutureCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSwordOfOnceAndFutureCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUrnOfGodfireCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CUrnOfGodfireCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAtraxasFallCard : public CCard
{
	DECLARE_CARD_CSTOR(CAtraxasFallCard);
};

//____________________________________________________________________________
//
class CBreachTheMultiverseCard : public CCard
{
	DECLARE_CARD_CSTOR(CBreachTheMultiverseCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	void AskPlayer(CPlayer* pController, int nPlayer);
	void FinishBreach(CPlayer* pController);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CEyesOfGitaxiasCard : public CCard
{
	DECLARE_CARD_CSTOR(CEyesOfGitaxiasCard);

protected:
	bool BeforeResolve(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFurnaceReinsCard : public CCard
{
	DECLARE_CARD_CSTOR(CFurnaceReinsCard);

protected:
	bool BeforeControl(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGlisteningDawnCard : public CCard
{
	DECLARE_CARD_CSTOR(CGlisteningDawnCard);

protected:
	bool BeforeResolve(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGlisteningDelugeCard : public CCard
{
	DECLARE_CARD_CSTOR(CGlisteningDelugeCard);

protected:
	bool BeforeResolve(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIntoTheFireCard : public CCard
{
	DECLARE_CARD_CSTOR(CIntoTheFireCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeCycle(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CLithomanticBarrageCard : public CCard
{
	DECLARE_CARD_CSTOR(CLithomanticBarrageCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNahirisWarcraftingCard : public CCard
{
	DECLARE_CARD_CSTOR(CNahirisWarcraftingCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRalsReinforcementsCard : public CCard
{
	DECLARE_CARD_CSTOR(CRalsReinforcementsCard);

protected:
	bool BeforeResolve(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRenderInertCard : public CCard
{
	DECLARE_CARD_CSTOR(CRenderInertCard);

protected:
	bool BeforeResolve(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSearingBarbCard : public CCard
{
	DECLARE_CARD_CSTOR(CSearingBarbCard);

protected:
	bool BeforeResolve(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStormTheSeedcoreCard : public CCard
{
	DECLARE_CARD_CSTOR(CStormTheSeedcoreCard);

protected:
	bool BeforeResolve(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSunderTheGatewayCard : public CCard
{
	DECLARE_CARD_CSTOR(CSunderTheGatewayCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
	bool BeforeTransform(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSunfallCard : public CCard
{
	DECLARE_CARD_CSTOR(CSunfallCard);

protected:
	bool BeforeResolve(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTemporalCleansingCard : public CCard
{
	DECLARE_CARD_CSTOR(CTemporalCleansingCard);

protected:
	void AddCleansingSpell(LPCTSTR strCost, int nTapped);
	bool BeforeResolve(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CTraumaticRevelationCard : public CCard
{
	DECLARE_CARD_CSTOR(CTraumaticRevelationCard);

protected:
	bool BeforeResolve(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CAerialBoostCard : public CCard
{
	DECLARE_CARD_CSTOR(CAerialBoostCard);

protected:
	void AddConvokeSpell(LPCTSTR strCost, int nTapped);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAngelicInterventionCard : public CCard
{
	DECLARE_CARD_CSTOR(CAngelicInterventionCard);

protected:
	bool BeforeProtect(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CCardFilter m_ColorlessFilter;
};

//____________________________________________________________________________
//
class CArachnoidAdaptationCard : public CCard
{
	DECLARE_CARD_CSTOR(CArachnoidAdaptationCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CArtisticRefusalCard : public CCard
{
	DECLARE_CARD_CSTOR(CArtisticRefusalCard);

protected:
	void AddModeSpells(LPCTSTR strCost, int nTapped);
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAssimilateEssenceCard : public CCard
{
	DECLARE_CARD_CSTOR(CAssimilateEssenceCard);
};

//____________________________________________________________________________
//
class CBurningSunsFuryCard : public CCard
{
	DECLARE_CARD_CSTOR(CBurningSunsFuryCard);

protected:
	void AddConvokeSpell(LPCTSTR strCost, int nTapped);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChangeTheEquationCard : public CCard
{
	DECLARE_CARD_CSTOR(CChangeTheEquationCard);
};

//____________________________________________________________________________
//
class CCollectiveNightmareCard : public CCard
{
	DECLARE_CARD_CSTOR(CCollectiveNightmareCard);

protected:
	void AddConvokeSpell(LPCTSTR strCost, int nTapped);
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CComingInHotCard : public CCard
{
	DECLARE_CARD_CSTOR(CComingInHotCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCorruptedConvictionCard : public CCard
{
	DECLARE_CARD_CSTOR(CCorruptedConvictionCard);
};

//____________________________________________________________________________
//
class CCosmicHungerCard : public CCard
{
	DECLARE_CARD_CSTOR(CCosmicHungerCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCutShortCard : public CCard
{
	DECLARE_CARD_CSTOR(CCutShortCard);

protected:
	void AddConvokeSpell(LPCTSTR strCost, int nTapped);
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDeadlyDerisionCard : public CCard
{
	DECLARE_CARD_CSTOR(CDeadlyDerisionCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CElspethsSmiteCard : public CCard
{
	DECLARE_CARD_CSTOR(CElspethsSmiteCard);
};

//____________________________________________________________________________
//
class CEpharasDispersalCard : public CCard
{
	DECLARE_CARD_CSTOR(CEpharasDispersalCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFertilidsFavorCard : public CCard
{
	DECLARE_CARD_CSTOR(CFertilidsFavorCard);

protected:
	bool BeforeResolve(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFinalFlourishCard : public CCard
{
	DECLARE_CARD_CSTOR(CFinalFlourishCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
	bool BeforeKicked(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CMeetingOfMindsCard : public CCard
{
	DECLARE_CARD_CSTOR(CMeetingOfMindsCard);

protected:
	void AddConvokeSpell(LPCTSTR strCost, int nTapped);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMercilessRepurposingCard : public CCard
{
	DECLARE_CARD_CSTOR(CMercilessRepurposingCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMirrodinAvengedCard : public CCard
{
	DECLARE_CARD_CSTOR(CMirrodinAvengedCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMomentOfTruthCard : public CCard
{
	DECLARE_CARD_CSTOR(CMomentOfTruthCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	void AskCard(CPlayer* pPlayer, int nStage, int nRemaining);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CPileOnCard : public CCard
{
	DECLARE_CARD_CSTOR(CPileOnCard);

protected:
	void AddConvokeSpell(LPCTSTR strCost, int nTapped);
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScrollshiftCard : public CCard
{
	DECLARE_CARD_CSTOR(CScrollshiftCard);

protected:
	bool BeforeFlicker(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSeedOfHopeCard : public CCard
{
	DECLARE_CARD_CSTOR(CSeedOfHopeCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSeeDoubleCard : public CCard
{
	DECLARE_CARD_CSTOR(CSeeDoubleCard);

protected:
	bool BeforeCopyCreature(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShatterTheSourceCard : public CCard
{
	DECLARE_CARD_CSTOR(CShatterTheSourceCard);

protected:
	void AddModeSpells(LPCTSTR strCost, int nTapped);
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStokeTheFlamesCard : public CCard
{
	DECLARE_CARD_CSTOR(CStokeTheFlamesCard);

protected:
	void AddConvokeSpell(LPCTSTR strCost, int nTapped);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSurgeOfSalvationCard : public CCard
{
	DECLARE_CARD_CSTOR(CSurgeOfSalvationCard);

protected:
	bool BeforeHexproof(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTandemTakedownCard : public CCard
{
	DECLARE_CARD_CSTOR(CTandemTakedownCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTranscendentMessageCard : public CCard
{
	DECLARE_CARD_CSTOR(CTranscendentMessageCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnsealTheNecropolisCard : public CCard
{
	DECLARE_CARD_CSTOR(CUnsealTheNecropolisCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVengeantEarthCard : public CCard
{
	DECLARE_CARD_CSTOR(CVengeantEarthCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVolcanicSpiteCard : public CCard
{
	DECLARE_CARD_CSTOR(CVolcanicSpiteCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CWickedSlumberCard : public CCard
{
	DECLARE_CARD_CSTOR(CWickedSlumberCard);

protected:
	void AddConvokeSpell(LPCTSTR strCost, int nTapped);
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CZhalfirinShapecraftCard : public CCard
{
	DECLARE_CARD_CSTOR(CZhalfirinShapecraftCard);

protected:
	bool BeforeShape(CAbilityAction* pAction);
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CInvasionOfAmonkhetCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfAmonkhetCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

class CLazotepConvertCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CLazotepConvertCard);
};

//____________________________________________________________________________
//
class CInvasionOfArcaviosCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfArcaviosCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

class CInvocationOfTheFoundersCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CInvocationOfTheFoundersCard);

protected:
	bool SetCopyContext(CTriggeredCopyCastAbility1::TriggerContextType& triggerContext, CCard* pCard) const;
};

//____________________________________________________________________________
//
class CInvasionOfAzgolCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfAzgolCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

class CAshenReaperCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CAshenReaperCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);

	mutable int m_nDiedTurn;
};

//____________________________________________________________________________
//
class CInvasionOfBelenonCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfBelenonCard);

protected:
	bool BeforeKnight(CAbilityAction* pAction);
};

class CBelenonWarAnthemCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CBelenonWarAnthemCard);
};

//____________________________________________________________________________
//
class CInvasionOfDominariaCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfDominariaCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

class CSerraFaithkeeperCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CSerraFaithkeeperCard);
};

//____________________________________________________________________________
//
class CInvasionOfEldraineCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfEldraineCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
};

class CPrickleFaeriesCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CPrickleFaeriesCard);

protected:
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInvasionOfErgamonCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfErgamonCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

class CTrugaCliffchargerCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CTrugaCliffchargerCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CCardFilter m_SearchFilter;
};

//____________________________________________________________________________
//
class CInvasionOfFioraCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfFioraCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

class CMarchesaResoluteMonarchCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CMarchesaResoluteMonarchCard);

protected:
	bool BeforeRemove(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer,
		Damage damage) const;
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable BOOL m_bDamaged;
};

//____________________________________________________________________________
//
class CInvasionOfIkoriaCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfIkoriaCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSearch(CAbilityAction* pAction);
};

class CZilorthaApexOfIkoriaCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CZilorthaApexOfIkoriaCard);
};

//____________________________________________________________________________
//
class CInvasionOfInnistradCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfInnistradCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

class CDelugeOfTheDeadCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CDelugeOfTheDeadCard);

protected:
	bool BeforeZombies(CAbilityAction* pAction);
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInvasionOfIxalanCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfIxalanCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_PermanentFilter;
};

class CBelligerentRegisaurCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CBelligerentRegisaurCard);

protected:
	bool BeforeIndestructible(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInvasionOfKaladeshCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfKaladeshCard);

protected:
	bool BeforeThopter(CAbilityAction* pAction);
};

class CAetherwingGoldenScaleFlagshipCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CAetherwingGoldenScaleFlagshipCard);

protected:
	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CInvasionOfKamigawaCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfKamigawaCard);

protected:
	bool BeforeStun(CAbilityAction* pAction);
};

class CRooftopSaboteursCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CRooftopSaboteursCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInvasionOfKarsusCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfKarsusCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

class CRefractionElementalCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CRefractionElementalCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CInvasionOfKylemCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfKylemCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	virtual BOOL HasSorceryBackFace() const { return TRUE; }
	virtual void OnBackFaceSorcery(CPlayer* pController);
};

class CValorsReachTagTeamCard : public CCard
{
	DECLARE_CARD_CSTOR(CValorsReachTagTeamCard);
};

//____________________________________________________________________________
//
class CInvasionOfLorwynCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfLorwynCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

class CWinnowingForcesCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CWinnowingForcesCard);
};

//____________________________________________________________________________
//
class CInvasionOfMercadiaCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfMercadiaCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

class CKyrenFlamewrightCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CKyrenFlamewrightCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInvasionOfMoagCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfMoagCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

class CBloomwielderDryadsCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CBloomwielderDryadsCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CInvasionOfMuragandaCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfMuragandaCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

class CPrimordialPlasmCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CPrimordialPlasmCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInvasionOfNewCapennaCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfNewCapennaCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

class CHolyFrazzleCannonCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CHolyFrazzleCannonCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
		AttackSubject attacked) const;
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInvasionOfPyruleaCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfPyruleaCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

class CGargantuanSlabhornCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CGargantuanSlabhornCard);

protected:
	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CInvasionOfRavnicaCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfRavnicaCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

class CGuildpactParagonCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CGuildpactParagonCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_TwoColorsFilter;
};

//____________________________________________________________________________
//
class CInvasionOfRegathaCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfRegathaCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

class CDisciplesOfTheInfernoCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CDisciplesOfTheInfernoCard);
};

//____________________________________________________________________________
//
class CInvasionOfSegoviaCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfSegoviaCard);

protected:
	bool BeforeKrakens(CAbilityAction* pAction);
};

class CCaetusSeaTyrantOfSegoviaCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CCaetusSeaTyrantOfSegoviaCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInvasionOfShandalarCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfShandalarCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

class CLeylineSurgeCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CLeylineSurgeCard);

protected:
	bool BeforePut(CAbilityAction* pAction);

	CCardFilter m_PermanentFilter;
};

//____________________________________________________________________________
//
class CInvasionOfTarkirCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfTarkirCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
	void DealDamage(CCard* pCard, CPlayer* pPlayer, int nDamage);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

class CDefiantThundermawCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CDefiantThundermawCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
		AttackSubject attacked) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInvasionOfTherosCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfTherosCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_SearchFilter;
};

class CEpharaEverShelteringCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CEpharaEverShelteringCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInvasionOfTolvadaCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfTolvadaCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

class CTheBrokenSkyCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CTheBrokenSkyCard);

protected:
	bool BeforeSpirit(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInvasionOfUlgrothaCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfUlgrothaCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

class CGrandmotherRaviSengirCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CGrandmotherRaviSengirCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInvasionOfVrynCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfVrynCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

class COverloadedMageRingCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(COverloadedMageRingCard);
};

//____________________________________________________________________________
//
class CInvasionOfXerexCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfXerexCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);
};

class CVertexPaladinCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CVertexPaladinCard);
};

//____________________________________________________________________________
//
class CInvasionOfZendikarCard : public CMomSiegeBase
{
	DECLARE_CARD_CSTOR(CInvasionOfZendikarCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

class CAwakenedSkyclaveCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CAwakenedSkyclaveCard);
};

//____________________________________________________________________________
//
class CAlabasterHostIntercessorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAlabasterHostIntercessorCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CAlabasterHostSanctifierCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAlabasterHostSanctifierCard);
};

//____________________________________________________________________________
//
class CAttentiveSkywardenCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAttentiveSkywardenCard);

protected:
	bool BeforeTransform(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CBolaSlingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBolaSlingerCard);

protected:
	bool BeforeBackup(CAbilityAction* pAction);
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBoonBringerValkyrieCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CBoonBringerValkyrieCard);

protected:
	bool BeforeBackup(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDuskLegionDuelistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDuskLegionDuelistCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool BeforeDraw(CAbilityAction* pAction);

	int m_nTurn;
};

//____________________________________________________________________________
//
class CEleshNornCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEleshNornCard);

protected:
	bool SetPlayerDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer,
		Damage damage) const;
	bool SetCreatureDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CCreatureCard* pToCreature,
		Damage damage) const;
	bool BeforeLoseLife(CAbilityAction* pAction);
	bool BeforeTransform(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

class CTheArgentEtchingsCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CTheArgentEtchingsCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

//____________________________________________________________________________
//
class CEnduringBondwardenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEnduringBondwardenCard);

protected:
	bool BeforeBackup(CAbilityAction* pAction);
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool BeforeMove(CAbilityAction* pAction);

	int m_nCounters;
};

//____________________________________________________________________________
//
class CEssenceOfOrthodoxyCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CEssenceOfOrthodoxyCard);

protected:
	bool BeforeIncubate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGoldenScaleAeronautCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGoldenScaleAeronautCard);

protected:
	bool BeforeBackup(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGuardianOfGhirapurCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGuardianOfGhirapurCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHeliodTheRadiantDawnCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CHeliodTheRadiantDawnCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeTransform(CAbilityAction* pAction);
};

class CHeliodTheWarpedEclipseCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHeliodTheWarpedEclipseCard);
};

//____________________________________________________________________________
//
class CInfectedDefectorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CInfectedDefectorCard);

protected:
	bool BeforeIncubate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKithkinBillyriderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKithkinBillyriderCard);
};

//____________________________________________________________________________
//
class CKnightErrantOfEosCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKnightErrantOfEosCard);

protected:
	bool BeforeCast(CAbilityAction* pAction);
	bool BeforeConvoked(CAbilityAction* pAction);
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeLook(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	int m_nConvoked;
};

//____________________________________________________________________________
//
class CKnightOfTheNewCoalitionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKnightOfTheNewCoalitionCard);

protected:
	bool BeforeKnight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMonasteryMentorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMonasteryMentorCard);

protected:
	bool BeforeMonk(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNornsInquisitorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNornsInquisitorCard);

protected:
	bool BeforeIncubate(CAbilityAction* pAction);
	bool SetTransformContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPhyrexianCensorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPhyrexianCensorCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

//____________________________________________________________________________
//
class CPhyrexianPegasusCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CPhyrexianPegasusCard);

protected:
	bool BeforeFlying(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CProgenitorExarchCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CProgenitorExarchCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeIncubate(CAbilityAction* pAction);
	bool BeforeTransform(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSeedpodCaretakerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSeedpodCaretakerCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSeraphOfNewCapennaCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CSeraphOfNewCapennaCard);

protected:
	bool BeforeTransform(CAbilityAction* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeSacrifice(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

class CSeraphOfNewPhyrexiaCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSeraphOfNewPhyrexiaCard);
};

//____________________________________________________________________________
//
class CSigiledSentinelCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSigiledSentinelCard);

protected:
	bool BeforeBackup(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSunBlessedGuardianCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CSunBlessedGuardianCard);

protected:
	bool BeforeTransform(CAbilityAction* pAction);
};

class CFurnaceBlessedConquerorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFurnaceBlessedConquerorCard);
};

//____________________________________________________________________________
//
class CSwordswornCavalierCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSwordswornCavalierCard);

protected:
	bool SetKnightContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

//____________________________________________________________________________
//
class CTarkirDuneshaperCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CTarkirDuneshaperCard);

protected:
	bool BeforeTransform(CAbilityAction* pAction);
};

class CBurnishedDunestomperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBurnishedDunestomperCard);
};

//____________________________________________________________________________
//
class CTillerOfFleshCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTillerOfFleshCard);

protected:
	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeIncubate(CAbilityAction* pAction);

	mutable const CStackAbilityAction* m_pLastSpell;
};

//____________________________________________________________________________
//
class CZhalfirinLancerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CZhalfirinLancerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CAncientImperiosaurCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAncientImperiosaurCard);

protected:
	bool BeforeCast(CAbilityAction* pAction);
	bool BeforeConvoked(CAbilityAction* pAction);
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeNothing(CAbilityAction* pAction);

	CWardSupport m_Ward;
	int m_nConvoked;
};

//____________________________________________________________________________
//
class CBondedHerdbeastCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBondedHerdbeastCard);

protected:
	bool BeforeTransform(CAbilityAction* pAction);
};

class CPlatedKilnbeastCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPlatedKilnbeastCard);
};

//____________________________________________________________________________
//
class CChompingKavuCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChompingKavuCard);

protected:
	bool BeforeBackup(CAbilityAction* pAction);

	CCardFilter m_BlockerFilter;
};

//____________________________________________________________________________
//
class CConverterBeastCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CConverterBeastCard);

protected:
	bool BeforeIncubate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCopperHostCrusherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCopperHostCrusherCard);
};

//____________________________________________________________________________
//
class CDeeprootWayfinderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDeeprootWayfinderCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CDoomskarWarriorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDoomskarWarriorCard);

protected:
	bool BeforeBackup(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_LookFilter;
};

//____________________________________________________________________________
//
class CFairgroundsTrumpeterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFairgroundsTrumpeterCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);

	int m_nCounterTurn;
};

//____________________________________________________________________________
//
class CGnottvoldHermitCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CGnottvoldHermitCard);

protected:
	bool BeforeTransform(CAbilityAction* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeBase(CAbilityAction* pAction);
};

class CChromeHostHulkCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChromeHostHulkCard);
};

//____________________________________________________________________________
//
class CHerbologyInstructorCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CHerbologyInstructorCard);

protected:
	bool BeforeLife(CAbilityAction* pAction);
	bool BeforeTransform(CAbilityAction* pAction);
	bool BeforeShrink(CAbilityAction* pAction);
};

class CMaladyInvokerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMaladyInvokerCard);
};

//____________________________________________________________________________
//
class CIridescentBlademasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIridescentBlademasterCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKamiOfWhisperedHopesCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKamiOfWhisperedHopesCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	void AddMana(CAbilityAction* pAction, LPCTSTR strMana);
	bool BeforeWhite(CAbilityAction* pAction);
	bool BeforeBlue(CAbilityAction* pAction);
	bool BeforeBlack(CAbilityAction* pAction);
	bool BeforeRed(CAbilityAction* pAction);
	bool BeforeGreen(CAbilityAction* pAction);

	static bool s_bAdding;
};

//____________________________________________________________________________
//
class COvergrownPestCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COvergrownPestCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_LookFilter;
};

//____________________________________________________________________________
//
class CPlacidRottentailCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPlacidRottentailCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);

	CCardFilter m_SelfFilter;
};

//____________________________________________________________________________
//
class CPolukranosRebornCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CPolukranosRebornCard);

protected:
	bool BeforeTransform(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeHydras(CAbilityAction* pAction);

	mutable BOOL m_bTransformed;
};

class CPolukranosEngineOfRuinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPolukranosEngineOfRuinCard);
};

//____________________________________________________________________________
//
class CPortentTrackerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPortentTrackerCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
	bool BeforeBattle(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRavenousSailbackCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRavenousSailbackCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CRuinsRecluseCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRuinsRecluseCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSandstalkerMolochCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSandstalkerMolochCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeLook(CAbilityAction* pAction);

	mutable int m_nSpellTurn;
	CCardFilter m_PermanentFilter;
};

//____________________________________________________________________________
//
class CSerpentBladeAssailantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSerpentBladeAssailantCard);

protected:
	bool BeforeBackup(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStreetwiseNegotiatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStreetwiseNegotiatorCard);

protected:
	bool BeforeBackup(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSurrakAndGoreclawCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSurrakAndGoreclawCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTimberlandAncientCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTimberlandAncientCard);
};

//____________________________________________________________________________
//
class CVorinclexCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVorinclexCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool BeforeTransform(CAbilityAction* pAction);
};

class CTheGrandEvolutionCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CTheGrandEvolutionCard);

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
class CWarHistorianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWarHistorianCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
};

//____________________________________________________________________________
//
class CWaryThespianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWaryThespianCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWildwoodEscortCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWildwoodEscortCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAkkiScrapchomperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAkkiScrapchomperCard);

protected:
	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CAxgardArtisanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAxgardArtisanCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool BeforeTreasure(CAbilityAction* pAction);

	int m_nTurn;
};

//____________________________________________________________________________
//
class CBloodfeatherPhoenixCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodfeatherPhoenixCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCragsmasherYetiCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCragsmasherYetiCard);

protected:
	bool BeforeBackup(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEtaliPrimalConquerorCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CEtaliPrimalConquerorCard);

protected:
	bool BeforeTransform(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforePoison(CAbilityAction* pAction);
};

class CEtaliPrimalSicknessCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEtaliPrimalSicknessCard);
};

//____________________________________________________________________________
//
class CFearlessSkaldCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFearlessSkaldCard);

protected:
	bool BeforeBackup(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFurnaceGremlinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFurnaceGremlinCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeIncubate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFurnaceHostChargerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFurnaceHostChargerCard);
};

//____________________________________________________________________________
//
class CHangarScroungerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHangarScroungerCard);

protected:
	bool BeforeBackup(CAbilityAction* pAction);
	bool BeforeLoot(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CHarriedArtisanCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CHarriedArtisanCard);

protected:
	bool BeforeTransform(CAbilityAction* pAction);
};

class CPhyrexianSkyflayerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CPhyrexianSkyflayerCard);
};

//____________________________________________________________________________
//
class CKarsusDepthguardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKarsusDepthguardCard);
};

//____________________________________________________________________________
//
class CKhenraSpellspearCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CKhenraSpellspearCard);

protected:
	bool BeforeTransform(CAbilityAction* pAction);
};

class CGitaxianSpellstalkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGitaxianSpellstalkerCard);
};

//____________________________________________________________________________
//
class COnakkeJavelineerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COnakkeJavelineerCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COrthionHeroOfLavabrinkCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COrthionHeroOfLavabrinkCard);

protected:
	void CreateCopies(CAbilityAction* pAction, int nCount);
	bool BeforeCopy(CAbilityAction* pAction);
	bool BeforeFiveCopies(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPyreticPranksterCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CPyreticPranksterCard);

protected:
	bool BeforeTransform(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSacrifice(CAbilityAction* pAction);

	mutable BOOL m_bTransformed;
	CCardFilter m_SacrificeFilter;
};

class CGlisteningGoremongerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGlisteningGoremongerCard);
};

//____________________________________________________________________________
//
class CRampagingRaptorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRampagingRaptorCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRedcapHeelslasherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRedcapHeelslasherCard);

protected:
	bool BeforeBackup(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScrappyBruiserCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScrappyBruiserCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShivanBranchBurnerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CShivanBranchBurnerCard);
};

//____________________________________________________________________________
//
class CThrashingFrontlinerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThrashingFrontlinerCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTrailblazingHistorianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTrailblazingHistorianCard);

protected:
	bool BeforeHaste(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUrabraskCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUrabraskCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDamage(CAbilityAction* pAction);
	BOOL CanTransform(BOOL bIncludeTricks);
	bool BeforeTransform(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nSpells;
};

class CTheGreatWorkCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CTheGreatWorkCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

//____________________________________________________________________________
//
class CVoldarenThrillseekerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVoldarenThrillseekerCard);

protected:
	bool BeforeBackup(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWarTrainedSlasherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWarTrainedSlasherCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeDouble(CAbilityAction* pAction);
};

//____________________________________________________________________________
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
class CAetherbladeAgentCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CAetherbladeAgentCard);

protected:
	bool BeforeTransform(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

class CGitaxianMindstingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGitaxianMindstingerCard);
};

//____________________________________________________________________________
//
class CArchpriestOfShadowsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArchpriestOfShadowsCard);

protected:
	bool BeforeBackup(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAyaraWidowOfTheRealmCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CAyaraWidowOfTheRealmCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeTransform(CAbilityAction* pAction);
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

class CAyaraFurnaceQueenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAyaraFurnaceQueenCard);
};

//____________________________________________________________________________
//
class CBlightreaperThallidCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CBlightreaperThallidCard);

protected:
	bool BeforeTransform(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSaproling(CAbilityAction* pAction);

	mutable BOOL m_bTransformed;
};

class CBlightsowerThallidCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBlightsowerThallidCard);
};

//____________________________________________________________________________
//
class CBloatedProcessorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBloatedProcessorCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeIncubate(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CCompleatedHuntmasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCompleatedHuntmasterCard);

protected:
	bool BeforeIncubate(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CConsumingAetherbornCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CConsumingAetherbornCard);

protected:
	bool BeforeBackup(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDregRecyclerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDregRecyclerCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CEtchedFamiliarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEtchedFamiliarCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEtchedHostDoombringerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEtchedHostDoombringerCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFlittingGuerrillaCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CFlittingGuerrillaCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CGloomfangMaulerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGloomfangMaulerCard);

protected:
	bool BeforeBackup(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGraftedButcherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGraftedButcherCard);

protected:
	bool BeforeMenace(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CIchorDrinkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIchorDrinkerCard);

protected:
	bool BeforeIncubate(CAbilityAction* pAction);

	CCardFilter m_SelfFilter;
};

//____________________________________________________________________________
//
class CIchorShadeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIchorShadeCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);

	mutable int m_nDiedTurn;
};

//____________________________________________________________________________
//
class CInjectorCrocodileCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CInjectorCrocodileCard);

protected:
	bool BeforeIncubate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNezumiFreewheelerCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CNezumiFreewheelerCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	bool BeforeTransform(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

class CHideousFleshwheelerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHideousFleshwheelerCard);
};

//____________________________________________________________________________
//
class CNezumiInformantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNezumiInformantCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPhyrexianGargantuaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPhyrexianGargantuaCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScornBladeBerserkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScornBladeBerserkerCard);

protected:
	bool BeforeBackup(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSeerOfStolenSightCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSeerOfStolenSightCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSheoldredCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSheoldredCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
	BOOL CanTransform(BOOL bIncludeTricks);
	bool BeforeTransform(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

class CTheTrueScripturesCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CTheTrueScripturesCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

//____________________________________________________________________________
//
class CTenuredOilcasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTenuredOilcasterCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTerrorOfTowashiCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTerrorOfTowashiCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCaptiveWeirdCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CCaptiveWeirdCard);

protected:
	bool BeforeTransform(CAbilityAction* pAction);
};

class CCompleatedConjurerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCompleatedConjurerCard);
};

//____________________________________________________________________________
//
class CChromeHostSeedsharkCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CChromeHostSeedsharkCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeIncubate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExpeditionLookoutCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CExpeditionLookoutCard);
};

//____________________________________________________________________________
//
class CFaerieMastermindCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CFaerieMastermindCard);

protected:
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeEachDraws(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDraws;
};

//____________________________________________________________________________
//
class CFurtiveAnalystCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFurtiveAnalystCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHaloChargedSkaabCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHaloChargedSkaabCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);

	CCardFilter m_Filter;
};

//____________________________________________________________________________
//
class CInterdisciplinaryMascotCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CInterdisciplinaryMascotCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CJinGitaxiasCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJinGitaxiasCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDraw(CAbilityAction* pAction);
	BOOL CanTransform(BOOL bIncludeTricks);
	bool BeforeTransform(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

class CTheGreatSynthesisCard : public CMdfcBackFacePermanentCard
{
	DECLARE_CARD_CSTOR(CTheGreatSynthesisCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

//____________________________________________________________________________
//
class COculusWhelpCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(COculusWhelpCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COmenHawkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COmenHawkerCard);
};

//____________________________________________________________________________
//
class COracleOfTragedyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COracleOfTragedyCard);

protected:
	bool BeforeMode(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COrderOfTheMirrorCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(COrderOfTheMirrorCard);

protected:
	bool BeforeTransform(CAbilityAction* pAction);
	bool SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCreatureCard* pCreature, CCreatureCard* pBlocker, int nCount, int nIndex) const;
	bool BeforeShrink(CAbilityAction* pAction);
};

class COrderOfTheAlabasterHostCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COrderOfTheAlabasterHostCard);
};

//____________________________________________________________________________
//
class CPreeningChampionCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CPreeningChampionCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CProtocolKnightCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CProtocolKnightCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRefereeSquadCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRefereeSquadCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRonaHeraldOfInvasionCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CRonaHeraldOfInvasionCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeUntap(CAbilityAction* pAction);
	bool BeforeLoot(CAbilityAction* pAction);
	bool BeforeTransform(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const;
	bool BeforeExile(CAbilityAction* pAction);
};

class CRonaTolarianObliteratorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRonaTolarianObliteratorCard);
};

//____________________________________________________________________________
//
class CSaibaCryptomancerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSaibaCryptomancerCard);

protected:
	bool BeforeBackup(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSkyclaveAerialistCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CSkyclaveAerialistCard);

protected:
	bool BeforeTransform(CAbilityAction* pAction);
	bool BeforeLook(CAbilityAction* pAction);
};

class CSkyclaveInvaderCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSkyclaveInvaderCard);
};

//____________________________________________________________________________
//
class CThunderheadSquadronCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CThunderheadSquadronCard);
};

//____________________________________________________________________________
//
class CTidalTerrorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTidalTerrorCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CXerexStrobeKnightCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CXerexStrobeKnightCard);

protected:
	BOOL CastTwoSpells(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CZephyrSingerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CZephyrSingerCard);

protected:
	bool BeforeMainResolution(CAbilityAction* pAction);
	bool BeforeConvokedResolution(CAbilityAction* pAction);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounters(CAbilityAction* pAction);

	CCountedCardContainer_ m_Convoked;
};

//____________________________________________________________________________
//
class CZephyrWinderCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CZephyrWinderCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBaralAndKariZevCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBaralAndKariZevCard);

protected:
	bool SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeRagavan(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CBorborygmosAndFblthpCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBorborygmosAndFblthpCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeLibrary(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CBotanicalBrawlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBotanicalBrawlerCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool BeforeCounter(CAbilityAction* pAction);

	int m_nTurn;
	std::vector<const CCard*> m_Countered;
};

//____________________________________________________________________________
//
class CDjeruAndHazoretCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDjeruAndHazoretCard);
};

//____________________________________________________________________________
//
class CDranaAndLinvalaCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDranaAndLinvalaCard);
};

//____________________________________________________________________________
//
class CElvishVatkeeperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CElvishVatkeeperCard);

protected:
	bool BeforeIncubate(CAbilityAction* pAction);
	bool BeforeTransform(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGhaltaAndMavrenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGhaltaAndMavrenCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CGlissaHeraldOfPredationCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGlissaHeraldOfPredationCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CHaloHopperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHaloHopperCard);
};

//____________________________________________________________________________
//
class CHidetsuguAndKairiCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CHidetsuguAndKairiCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJoyfulStormsculptorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJoyfulStormsculptorCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKoglaAndYidaroCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKoglaAndYidaroCard);

protected:
	bool BeforeMode(CAbilityAction* pAction);
	bool BeforeChannel(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKroxaAndKunorosCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKroxaAndKunorosCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMarshalOfZhalfirCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMarshalOfZhalfirCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMutagenConnoisseurCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMutagenConnoisseurCard);
};

//____________________________________________________________________________
//
class COmnathLocusOfAllCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COmnathLocusOfAllCard);

protected:
	bool SetMainContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPhyrexianArchivistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPhyrexianArchivistCard);

protected:
	bool BeforeBottom(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CQuintoriusLoremasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CQuintoriusLoremasterCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRampagingGeodermCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRampagingGeodermCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRankleAndTorbranCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CRankleAndTorbranCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CStormclawRagerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStormclawRagerCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CThaliaAndTheGitrogMonsterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThaliaAndTheGitrogMonsterCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_EnterTappedFilter;
	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CYargleAndMultaniCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CYargleAndMultaniCard);
};

//____________________________________________________________________________
//
class CZimoneAndDinaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CZimoneAndDinaCard);

protected:
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeDrain(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
	void DrawAndPutLand(CPlayer* pController);

	CCardFilter m_SacrificeFilter;
	mutable int m_nTurn;
	mutable int m_nDraws;
};

//____________________________________________________________________________
//
class CZurgoAndOjutaiCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CZurgoAndOjutaiCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeNothing(CAbilityAction* pAction);
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
