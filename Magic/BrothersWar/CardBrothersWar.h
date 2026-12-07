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

// Comparers (from CardDominariaUnited.h and earlier modules)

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

//____________________________________________________________________________
//
class CArgothSanctumofNatureCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CArgothSanctumofNatureCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeBear(CAbilityAction* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CDemolitionFieldCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CDemolitionFieldCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFortifiedBeachheadCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CFortifiedBeachheadCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforePump(CAbilityAction* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CHallofTagsinCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CHallofTagsinCard);

protected:
	bool BeforePowerstone(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMishrasFoundryCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CMishrasFoundryCard);
};

//____________________________________________________________________________
//
class CTocasiasDigSiteCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CTocasiasDigSiteCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSaheeliFiligreeMasterCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CSaheeliFiligreeMasterCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeThopters(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CTeferiTemporalPilgrimCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CTeferiTemporalPilgrimCard);

protected:
	bool BeforeLoyalty(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeSpirit(CAbilityAction* pAction);
	bool BeforeUltimate(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CArmsRaceCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CArmsRaceCard);

protected:
	bool BeforePut(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CAudacityCard : public CSncAuraBase
{
	DECLARE_CARD_CSTOR(CAudacityCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBitterReunionCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBitterReunionCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeHaste(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDraconicDestinyCard : public CSncAuraBase
{
	DECLARE_CARD_CSTOR(CDraconicDestinyCard);

protected:
	counted_ptr<CAbility> CreatePumpAbility(CCard* pCard);
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIntheTrenchesCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CIntheTrenchesCard);

protected:
	BOOL CanExile(BOOL bIncludeTricks);
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	BOOL m_bUsed;
	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CMeticulousExcavationCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMeticulousExcavationCard);

protected:
	BOOL IsYourTurn(BOOL bIncludeTricks);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMightstonesAnimationCard : public CEnchantCard
{
	DECLARE_CARD_CSTOR(CMightstonesAnimationCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);
	bool BeforeRemove(CAbilityAction* pAction);

	std::auto_ptr<CCardIsAlsoAModifier> m_apAnimate;
	CCard* m_pAnimated;
};

//____________________________________________________________________________
//
class CMilitaryDisciplineCard : public CSncAuraBase
{
	DECLARE_CARD_CSTOR(CMilitaryDisciplineCard);

protected:
	bool BeforeFirstStrike(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMishrasDominationCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CMishrasDominationCard);
};

//____________________________________________________________________________
//
class CPrisonSentenceCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CPrisonSentenceCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);

	CCardFilter m_CardFilter;
};

//____________________________________________________________________________
//
class CStaticNetCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CStaticNetCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeGain(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CTakeFlightCard : public CSncAuraBase
{
	DECLARE_CARD_CSTOR(CTakeFlightCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThranVigilCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CThranVigilCard);

protected:
	bool SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nStackSize;
	mutable int m_nTopActionID;
	mutable int m_nNode;
};

//____________________________________________________________________________
//
class CTocasiasWelcomeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTocasiasWelcomeCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CWeakstonesSubjugationCard : public CNeoAuraBase
{
	DECLARE_CARD_CSTOR(CWeakstonesSubjugationCard);

protected:
	bool BeforeNoUntap(CAbilityAction* pAction);
	bool BeforeTap(CAbilityAction* pAction);
	bool BeforeRemove(CAbilityAction* pAction);

	CCard* m_pSubjugated;
};

//____________________________________________________________________________
//
// Unearth (The Brothers' War, as Shards of Alara): "[Cost]: Return this card from your graveyard to the battlefield. It gains
// haste. Exile it at the beginning of the next end step or if it would leave the battlefield. Unearth only as a sorcery."
// Member CBroUnearthSupport m_Unearth (m_Unearth(this)) and m_Unearth.AddUnearth(cost). The card returns with MoveType::Unearth
// and ReplacementKeyword::Unearth (the core exiles it if it would leave the battlefield).
class CBroUnearthSupport
{
public:
	CBroUnearthSupport(CCard* pCard);

	CAbility* AddUnearth(LPCTSTR strCost);

protected:
	bool BeforeUnearth(CAbilityAction* pAction);

	CCard* m_pCard;
};

//____________________________________________________________________________
//
class CAeronautsWingsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CAeronautsWingsCard);
};

//____________________________________________________________________________
//
class CDredgingClawCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDredgingClawCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeAttach(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEnergyRefractorCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CEnergyRefractorCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGoblinFirebombCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CGoblinFirebombCard);
};

//____________________________________________________________________________
//
class CLevitatingStatueCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CLevitatingStatueCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMaskoftheJadecrafterCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMaskoftheJadecrafterCard);

protected:
	bool BeforeGolem(CAbilityAction* pAction);

	CBroUnearthSupport m_Unearth;
};

//____________________________________________________________________________
//
class CPortaltoPhyrexiaCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CPortaltoPhyrexiaCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
	bool BeforeReanimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSlagstoneRefineryCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSlagstoneRefineryCard);

protected:
	bool BeforePowerstone(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSupplyDropCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSupplyDropCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSymmetryMatrixCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSymmetryMatrixCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheMightstoneandWeakstoneCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheMightstoneandWeakstoneCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CTransmograntAltarCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTransmograntAltarCard);
};

//____________________________________________________________________________
//
class CTransmograntsCrownCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTransmograntsCrownCard);

protected:
	bool BeforeEquip(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	CCard* m_pEquipped;
};

//____________________________________________________________________________
//
class CUrzasSylexCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CUrzasSylexCard);

protected:
	bool BeforeWipe(CAbilityAction* pAction);
	void RequestLands(int nPlayer);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void DestroyTheRest();
	bool BeforeSearch(CAbilityAction* pAction);

	std::vector<CCard*> m_Kept;
	CPlayer* m_pActivator;
	CCardFilter m_PlaneswalkerFilter;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CVeteransPowerbladeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CVeteransPowerbladeCard);
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CAwakentheWoodsCard : public CCard
{
	DECLARE_CARD_CSTOR(CAwakentheWoodsCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBrotherhoodsEndCard : public CCard
{
	DECLARE_CARD_CSTOR(CBrotherhoodsEndCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBushwhackCard : public CCard
{
	DECLARE_CARD_CSTOR(CBushwhackCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool BeforeFight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDreamsofSteelandOilCard : public CCard
{
	DECLARE_CARD_CSTOR(CDreamsofSteelandOilCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
	void RequestCard(CPlayer* pOpponent, CPlayer* pController, ZoneId zoneId, DWORD dwStep);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CEmergencyWeldCard : public CCard
{
	DECLARE_CARD_CSTOR(CEmergencyWeldCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEpicConfrontationCard : public CCard
{
	DECLARE_CARD_CSTOR(CEpicConfrontationCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExcavationExplosionCard : public CCard
{
	DECLARE_CARD_CSTOR(CExcavationExplosionCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFadefromHistoryCard : public CCard
{
	DECLARE_CARD_CSTOR(CFadefromHistoryCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFallajiExcavationCard : public CCard
{
	DECLARE_CARD_CSTOR(CFallajiExcavationCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFatefulHandoffCard : public CCard
{
	DECLARE_CARD_CSTOR(CFatefulHandoffCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CForgingtheAnchorCard : public CCard
{
	DECLARE_CARD_CSTOR(CForgingtheAnchorCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_ArtifactFilter;
};

//____________________________________________________________________________
//
class CGixsCaressCard : public CCard
{
	DECLARE_CARD_CSTOR(CGixsCaressCard);

protected:
	bool BeforePowerstone(CAbilityAction* pAction);

	CCardFilter m_NonlandFilter;
};

//____________________________________________________________________________
//
class CGixsCommandCard : public CStxCommandBase
{
	DECLARE_CARD_CSTOR(CGixsCommandCard);

protected:
	virtual BOOL ModeHasTargets(int nMode) const { return nMode == 0; }
	virtual CardComparer* NewModeComparer(int nMode) const;
	virtual BOOL ModeTargetsPlayers(int nMode) const { return FALSE; }
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);

	CCardFilter m_CreatureCardFilter;
	CCardFilter m_GreatestPowerFilter;
};

//____________________________________________________________________________
//
class CGruesomeRealizationCard : public CCard
{
	DECLARE_CARD_CSTOR(CGruesomeRealizationCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInvoluntaryCooldownCard : public CCard
{
	DECLARE_CARD_CSTOR(CInvoluntaryCooldownCard);

protected:
	bool BeforeStun(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKaylasCommandCard : public CStxCommandBase
{
	DECLARE_CARD_CSTOR(CKaylasCommandCard);

protected:
	virtual BOOL ModeHasTargets(int nMode) const { return FALSE; }
	virtual CardComparer* NewModeComparer(int nMode) const { return FALSE_CARD_COMPARER; }
	virtual BOOL ModeTargetsPlayers(int nMode) const { return FALSE; }
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const {}
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CCardFilter m_PlainsFilter;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CKaylasReconstructionCard : public CCard
{
	DECLARE_CARD_CSTOR(CKaylasReconstructionCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_CardFilter;
};

//____________________________________________________________________________
//
class CLayDownArmsCard : public CCard
{
	DECLARE_CARD_CSTOR(CLayDownArmsCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLegionstoAshesCard : public CCard
{
	DECLARE_CARD_CSTOR(CLegionstoAshesCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMassProductionCard : public CCard
{
	DECLARE_CARD_CSTOR(CMassProductionCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMishrasCommandCard : public CStxCommandBase
{
	DECLARE_CARD_CSTOR(CMishrasCommandCard);

protected:
	virtual CardComparer* NewModeComparer(int nMode) const;
	virtual BOOL ModeTargetsPlayers(int nMode) const { return nMode == 0; }
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNoOneLeftBehindCard : public CCard
{
	DECLARE_CARD_CSTOR(CNoOneLeftBehindCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CObliteratingBoltCard : public CCard
{
	DECLARE_CARD_CSTOR(CObliteratingBoltCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COvertheTopCard : public CCard
{
	DECLARE_CARD_CSTOR(COvertheTopCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPowerstoneFractureCard : public CCard
{
	DECLARE_CARD_CSTOR(CPowerstoneFractureCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CRazetotheGroundCard : public CCard
{
	DECLARE_CARD_CSTOR(CRazetotheGroundCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRecommissionCard : public CCard
{
	DECLARE_CARD_CSTOR(CRecommissionCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRepairandRechargeCard : public CCard
{
	DECLARE_CARD_CSTOR(CRepairandRechargeCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShootDownCard : public CCard
{
	DECLARE_CARD_CSTOR(CShootDownCard);
};

//____________________________________________________________________________
//
class CSiblingRivalryCard : public CCard
{
	DECLARE_CARD_CSTOR(CSiblingRivalryCard);

protected:
	bool BeforeControl(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSplittingthePowerstoneCard : public CCard
{
	DECLARE_CARD_CSTOR(CSplittingthePowerstoneCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);

	CCardFilter m_NonlegendaryFilter;
	CCardFilter m_LegendaryFilter;
	CSpell* m_pLegendarySpell;
};

//____________________________________________________________________________
//
class CTheFallofKroogCard : public CCard
{
	DECLARE_CARD_CSTOR(CTheFallofKroogCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTitaniasCommandCard : public CStxCommandBase
{
	DECLARE_CARD_CSTOR(CTitaniasCommandCard);

protected:
	virtual BOOL ModeHasTargets(int nMode) const { return nMode == 0; }
	virtual CardComparer* NewModeComparer(int nMode) const { return FALSE_CARD_COMPARER; }
	virtual BOOL ModeTargetsPlayers(int nMode) const { return nMode == 0; }
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAshnodsInterventionCard : public CCard
{
	DECLARE_CARD_CSTOR(CAshnodsInterventionCard);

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
class CCalamitysWakeCard : public CCard
{
	DECLARE_CARD_CSTOR(CCalamitysWakeCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDeadlyRiposteCard : public CCard
{
	DECLARE_CARD_CSTOR(CDeadlyRiposteCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDefabricateCard : public CCard
{
	DECLARE_CARD_CSTOR(CDefabricateCard);
};

//____________________________________________________________________________
//
class CDesynchronizeCard : public CCard
{
	DECLARE_CARD_CSTOR(CDesynchronizeCard);

protected:
	bool BeforeLibrary(CAbilityAction* pAction);

	CSncTopOrBottomSupport m_TopOrBottom;
};

//____________________________________________________________________________
//
class CFlowofKnowledgeCard : public CCard
{
	DECLARE_CARD_CSTOR(CFlowofKnowledgeCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFogofWarCard : public CCard
{
	DECLARE_CARD_CSTOR(CFogofWarCard);

protected:
	bool BeforeGain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGaeasGiftCard : public CCard
{
	DECLARE_CARD_CSTOR(CGaeasGiftCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGofortheThroatCard : public CCard
{
	DECLARE_CARD_CSTOR(CGofortheThroatCard);
};

//____________________________________________________________________________
//
class CHostileNegotiationsCard : public CCard
{
	DECLARE_CARD_CSTOR(CHostileNegotiationsCard);

protected:
	bool BeforePiles(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	std::vector<CCard*> m_Piles[2];
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CHurkylsFinalMeditationCard : public CCard
{
	DECLARE_CARD_CSTOR(CHurkylsFinalMeditationCard);

protected:
	BOOL IsYourTurn(BOOL bIncludeTricks);
	BOOL IsNotYourTurn(BOOL bIncludeTricks);
	bool BeforeBounce(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLoransEscapeCard : public CCard
{
	DECLARE_CARD_CSTOR(CLoransEscapeCard);

protected:
	bool BeforeProtect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMachineOverMatterCard : public CCard
{
	DECLARE_CARD_CSTOR(CMachineOverMatterCard);

protected:
	BOOL ControlsArtifactCreature(BOOL bIncludeTricks);
	BOOL NoArtifactCreature(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CMishrasOnslaughtCard : public CCard
{
	DECLARE_CARD_CSTOR(CMishrasOnslaughtCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMomentofDefianceCard : public CCard
{
	DECLARE_CARD_CSTOR(CMomentofDefianceCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COverwhelmingRemorseCard : public CCard
{
	DECLARE_CARD_CSTOR(COverwhelmingRemorseCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CPyrrhicBlastCard : public CCard
{
	DECLARE_CARD_CSTOR(CPyrrhicBlastCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScatterRayCard : public CCard
{
	DECLARE_CARD_CSTOR(CScatterRayCard);
};

//____________________________________________________________________________
//
class CSternLessonCard : public CCard
{
	DECLARE_CARD_CSTOR(CSternLessonCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTawnossTinkeringCard : public CCard
{
	DECLARE_CARD_CSTOR(CTawnossTinkeringCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnionoftheThirdPathCard : public CCard
{
	DECLARE_CARD_CSTOR(CUnionoftheThirdPathCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnleashShellCard : public CCard
{
	DECLARE_CARD_CSTOR(CUnleashShellCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUrzasCommandCard : public CStxCommandBase
{
	DECLARE_CARD_CSTOR(CUrzasCommandCard);

protected:
	virtual BOOL ModeHasTargets(int nMode) const { return FALSE; }
	virtual CardComparer* NewModeComparer(int nMode) const { return FALSE_CARD_COMPARER; }
	virtual BOOL ModeTargetsPlayers(int nMode) const { return FALSE; }
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const {}
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUrzasRebuffCard : public CCard
{
	DECLARE_CARD_CSTOR(CUrzasRebuffCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWastefulHarvestCard : public CCard
{
	DECLARE_CARD_CSTOR(CWastefulHarvestCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CWhirlingStrikeCard : public CCard
{
	DECLARE_CARD_CSTOR(CWhirlingStrikeCard);
};

//____________________________________________________________________________
//
class CAeronautCavalryCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAeronautCavalryCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAirliftChaplainCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAirliftChaplainCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CAmbushParatrooperCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAmbushParatrooperCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGreatDesertProspectorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGreatDesertProspectorCard);

protected:
	bool BeforePowerstones(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLoranDiscipleofHistoryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLoranDiscipleofHistoryCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLoranoftheThirdPathCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLoranoftheThirdPathCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMyrelShieldofArgiveCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMyrelShieldofArgiveCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);

	CCardFilter m_PermanentFilter;
	CDuringYourTurnSupport m_DuringYourTurn;
};

//____________________________________________________________________________
//
class CPhalanxVanguardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPhalanxVanguardCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPowerstoneEngineerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPowerstoneEngineerCard);

protected:
	bool BeforePowerstone(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRecruitmentOfficerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRecruitmentOfficerCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_CreatureFilter;
};

//____________________________________________________________________________
//
class CRescueRetrieverCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRescueRetrieverCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSiegeVeteranCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSiegeVeteranCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSurvivorofKorlisCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSurvivorofKorlisCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);

	CCardFilter m_SelfFilter;
};

//____________________________________________________________________________
//
class CThopterArchitectCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThopterArchitectCard);

protected:
	bool BeforeFlying(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWarlordsEliteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWarlordsEliteCard);

protected:
	CCardFilter m_TapFilter;
};

//____________________________________________________________________________
//
class CYotianMedicCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CYotianMedicCard);
};

//____________________________________________________________________________
//
class CAlloyAnimistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAlloyAnimistCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CArgothianOpportunistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArgothianOpportunistCard);

protected:
	bool BeforePowerstone(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CArgothianSpriteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArgothianSpriteCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);

	CCardFilter m_BlockerFilter;
};

//____________________________________________________________________________
//
class CBlanchwoodProwlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBlanchwoodProwlerCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CBurrowingRazormawCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBurrowingRazormawCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCitanulStalwartCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCitanulStalwartCard);

protected:
	CCardFilter m_TapFilter;
};

//____________________________________________________________________________
//
class CGaeasCourserCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGaeasCourserCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGnarlrootPallbearerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGnarlrootPallbearerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGwennaEyesofGaeaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGwennaEyesofGaeaCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHoardingRecluseCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHoardingRecluseCard);

protected:
	bool BeforeBottom(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPerimeterPatrolCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPerimeterPatrolCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSarinthSteelseekerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSarinthSteelseekerCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CTeethingWurmletCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTeethingWurmletCard);

protected:
	bool BeforeGain(CAbilityAction* pAction);

	int m_nCounterTurn;
};

//____________________________________________________________________________
//
// Meld pair of Argoth, Sanctum of Nature: Titania, Voice of Gaea is the host card (see CMeldCreatureCard, as Hanweir Garrison)
class CTitaniaVoiceofGaeaCard : public CMeldCreatureCard
{
	DECLARE_CARD_CSTOR(CTitaniaVoiceofGaeaCard);

protected:
	bool SetLandsContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeGain(CAbilityAction* pAction);
	bool SetMeldContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeMeld(CAbilityAction* pAction);
	bool SetMeldedEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturnLands(CAbilityAction* pAction);
	bool BeforeAnimate(CAbilityAction* pAction);
	bool SetStatsContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	void UpdateStats() const;

	mutable int m_nTurn;
	mutable int m_nStackSize;
	mutable int m_nTopActionID;
	mutable int m_nNode;
	mutable CPowerModifier m_PowerModifier;
	mutable CLifeModifier m_LifeModifier;
	mutable BOOL m_bApplied;
};

// Melded face of Titania, Voice of Gaea and Argoth, Sanctum of Nature: its abilities are in CTitaniaVoiceofGaeaCard
class CTitaniaGaeaIncarnateCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CTitaniaGaeaIncarnateCard);
};

//____________________________________________________________________________
//
class CTomakulHonorGuardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTomakulHonorGuardCard);

protected:
	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CConscriptedInfantryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CConscriptedInfantryCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDwarvenForgeChanterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDwarvenForgeChanterCard);

protected:
	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CFallajiChaindancerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFallajiChaindancerCard);

protected:
	bool BeforeDoubleStrike(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGiantCindermawCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGiantCindermawCard);
};

//____________________________________________________________________________
//
class CGoblinBlastRunnerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGoblinBlastRunnerCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	void ApplyBonus() const;

	mutable int m_nSacrificeTurn;
	mutable int m_nBonusTurn;
};

//____________________________________________________________________________
//
class CHornedStoneseekerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHornedStoneseekerCard);

protected:
	bool BeforePowerstone(CAbilityAction* pAction);
	bool BeforeSacrifice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMishraExcavationProdigyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMishraExcavationProdigyCard);

protected:
	bool SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
		CPlayer* pByPlayer) const;
	bool BeforeMana(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CPenregonStrongbullCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPenregonStrongbullCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRocHunterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRocHunterCard);
};

//____________________________________________________________________________
//
class CSardianCliffstomperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSardianCliffstomperCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
};

//____________________________________________________________________________
//
class CTomakulScrapsmithCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTomakulScrapsmithCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CTyrantofKherRidgesCard : public CPumpCreatureCard
{
	DECLARE_CARD_CSTOR(CTyrantofKherRidgesCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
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
class CAshnodFleshMechanistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAshnodFleshMechanistCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
	bool BeforeZombie(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
	CCardFilter m_CreatureCardFilter;
};

//____________________________________________________________________________
//
class CBattlefieldButcherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBattlefieldButcherCard);

protected:
	bool BeforeLoseLife(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CCarrionLocustCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CCarrionLocustCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDisciplesofGixCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDisciplesofGixCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_ArtifactFilter;
};

//____________________________________________________________________________
//
class CGixianInfiltratorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGixianInfiltratorCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGixianPuppeteerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGixianPuppeteerCard);

protected:
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeDrain(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDraws;
};

//____________________________________________________________________________
//
class CGixianSkullflayerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGixianSkullflayerCard);

protected:
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGixYawgmothPraetorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGixYawgmothPraetorCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGnawingVerminCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGnawingVerminCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGurglingAnointerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGurglingAnointerCard);

protected:
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDraws;
};

//____________________________________________________________________________
//
class CKillZoneAcrobatCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKillZoneAcrobatCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CMiserysShadowCard : public CPumpCreatureCard
{
	DECLARE_CARD_CSTOR(CMiserysShadowCard);
};

//____________________________________________________________________________
//
class CRavenousGigamoleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRavenousGigamoleCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CThraxodemonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThraxodemonCard);

protected:
	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CTrenchStalkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTrenchStalkerCard);

protected:
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	void ApplyBonus() const;

	mutable int m_nTurn;
	mutable int m_nDraws;
	mutable int m_nBonusTurn;
};

//____________________________________________________________________________
//
class CAirMarshalCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAirMarshalCard);
};

//____________________________________________________________________________
//
class CDrafnaFounderofLatNamCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDrafnaFounderofLatNamCard);
};

//____________________________________________________________________________
//
class CFallajiArchaeologistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFallajiArchaeologistCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CGeologyEnthusiastCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGeologyEnthusiastCard);

protected:
	bool BeforePowerstone(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHurkylMasterWizardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHurkylMasterWizardCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeReveal(CAbilityAction* pAction);
	void RequestType(CPlayer* pController, int nType);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void PutRestOnBottom(CPlayer* pController);

	mutable int m_nTurn;
	mutable int m_nTypes;
	int m_nRevealTypes;
	std::vector<CCard*> m_Revealed;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CKeeperoftheCadenceCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKeeperoftheCadenceCard);

protected:
	bool BeforeBottom(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKoilosRocCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CKoilosRocCard);

protected:
	bool BeforePowerstone(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLatNamAdeptCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLatNamAdeptCard);

protected:
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeCounter(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDraws;
};

//____________________________________________________________________________
//
class CRetrievalAgentCard : public CPumpCreatureCard
{
	DECLARE_CARD_CSTOR(CRetrievalAgentCard);
};

//____________________________________________________________________________
//
class CSkystrikeOfficerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSkystrikeOfficerCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);

	CCardFilter m_SoldierFilter;
};

//____________________________________________________________________________
//
class CThirdPathSavantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThirdPathSavantCard);
};

//____________________________________________________________________________
//
class CThopterMechanicCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThopterMechanicCard);

protected:
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeThopter(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDraws;
};

//____________________________________________________________________________
//
class CUrzaPowerstoneProdigyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUrzaPowerstoneProdigyCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
	bool SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
		CPlayer* pByPlayer) const;
	bool BeforePowerstone(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CWingCommandoCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CWingCommandoCard);
};

//____________________________________________________________________________
//
class CZephyrSentinelCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CZephyrSentinelCard);

protected:
	bool BeforeBounce(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CArbalestEngineersCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArbalestEngineersCard);

protected:
	bool BeforeMode(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CArgivianAvengerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArgivianAvengerCard);

protected:
	bool BeforeFlying(CAbilityAction* pAction);
	bool BeforeVigilance(CAbilityAction* pAction);
	bool BeforeDeathtouch(CAbilityAction* pAction);
	bool BeforeHaste(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CArtificersDragonCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CArtificersDragonCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CBroUnearthSupport m_Unearth;
};

//____________________________________________________________________________
//
class CAshnodsHarvesterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAshnodsHarvesterCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);

	CBroUnearthSupport m_Unearth;
};

//____________________________________________________________________________
//
class CAutonomousAssemblerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAutonomousAssemblerCard);

protected:
	CPrototypeSupport m_Prototype;
};

//____________________________________________________________________________
//
class CBatteryBearerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBatteryBearerCard);

protected:
	counted_ptr<CAbility> CreateManaAbility(CCard* pCard);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBladecoilSerpentCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBladecoilSerpentCard);

protected:
	bool SetBlueContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetBlackContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetRedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	int CountPairs(CManaPool::Color color) const;
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeDiscard(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBlitzAutomatonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBlitzAutomatonCard);

protected:
	CPrototypeSupport m_Prototype;
};

//____________________________________________________________________________
//
class CBoulderbranchGolemCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBoulderbranchGolemCard);

protected:
	bool BeforeGain(CAbilityAction* pAction);

	CPrototypeSupport m_Prototype;
};

//____________________________________________________________________________
//
class CCityscapeLevelerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCityscapeLevelerCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);

	CBroUnearthSupport m_Unearth;
};

//____________________________________________________________________________
//
class CClayChampionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CClayChampionCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool BeforeCounters(CAbilityAction* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CClayRevenantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CClayRevenantCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCoastalBulwarkCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCoastalBulwarkCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCombatCourierCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCombatCourierCard);

protected:
	CBroUnearthSupport m_Unearth;
};

//____________________________________________________________________________
//
class CCombatThresherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCombatThresherCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CPrototypeSupport m_Prototype;
};

//____________________________________________________________________________
//
class CCradleClearcutterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCradleClearcutterCard);

protected:
	bool BeforeMana(CAbilityAction* pAction);

	CPrototypeSupport m_Prototype;
};

//____________________________________________________________________________
//
class CDeathbloomRitualistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDeathbloomRitualistCard);

protected:
	void AddGraveyardMana(CPlayer* pPlayer, LPCTSTR strMana);
	bool BeforeWhite(CAbilityAction* pAction);
	bool BeforeBlue(CAbilityAction* pAction);
	bool BeforeBlack(CAbilityAction* pAction);
	bool BeforeRed(CAbilityAction* pAction);
	bool BeforeGreen(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDepthChargeColossusCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDepthChargeColossusCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);

	CPrototypeSupport m_Prototype;
};

//____________________________________________________________________________
//
class CEvangelofSynthesisCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEvangelofSynthesisCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
	bool SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
		CPlayer* pByPlayer) const;
	bool BeforePump(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nDraws;
};

//____________________________________________________________________________
//
class CFallajiDragonEngineCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFallajiDragonEngineCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CPrototypeSupport m_Prototype;
};

//____________________________________________________________________________
//
class CFallajiVanguardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFallajiVanguardCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGoringWarplowCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGoringWarplowCard);

protected:
	CPrototypeSupport m_Prototype;
};

//____________________________________________________________________________
//
class CHajarLoyalBodyguardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHajarLoyalBodyguardCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHarbinVanguardAviatorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CHarbinVanguardAviatorCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHaywireMiteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHaywireMiteCard);

protected:
	bool BeforeGain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHeavyweightDemolisherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHeavyweightDemolisherCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);

	CBroUnearthSupport m_Unearth;
};

//____________________________________________________________________________
//
class CHerooftheDunesCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHerooftheDunesCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIronCrawCrusherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIronCrawCrusherCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CPrototypeSupport m_Prototype;
};

//____________________________________________________________________________
//
class CJunkyardGeniusCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJunkyardGeniusCard);

protected:
	bool BeforePowerstone(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CLiberatorUrzasBattlethopterCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CLiberatorUrzasBattlethopterCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMineWorkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMineWorkerCard);

protected:
	bool BeforeGain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMishraClaimedbyGixCard : public CMeldCreatureCard
{
	DECLARE_CARD_CSTOR(CMishraClaimedbyGixCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDrain(CAbilityAction* pAction);
	bool SetMeldedEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetMeldedAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const;
	bool BeforeModes(CAbilityAction* pAction);
	void ProcessModes(CPlayer* pController, int nModes);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
// Melded face of Mishra, Claimed by Gix and Phyrexian Dragon Engine: its abilities are in CMishraClaimedbyGixCard
class CMishraLosttoPhyrexiaCard : public CDoubleFacedCreatureCard
{
	DECLARE_CARD_CSTOR(CMishraLosttoPhyrexiaCard);
};

//____________________________________________________________________________
//
class CMishrasJuggernautCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMishrasJuggernautCard);

protected:
	CBroUnearthSupport m_Unearth;
};

//____________________________________________________________________________
//
class CPerennialBehemothCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPerennialBehemothCard);

protected:
	CBroUnearthSupport m_Unearth;
};

//____________________________________________________________________________
//
class CPhyrexianDragonEngineCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPhyrexianDragonEngineCard);

protected:
	bool SetGraveyardEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeWheel(CAbilityAction* pAction);

	CBroUnearthSupport m_Unearth;
};

//____________________________________________________________________________
//
class CPhyrexianFleshgorgerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPhyrexianFleshgorgerCard);

protected:
	bool SetWardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	CPrototypeSupport m_Prototype;
	mutable CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CPlatoonDispenserCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPlatoonDispenserCard);

protected:
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeDraw(CAbilityAction* pAction);

	CBroUnearthSupport m_Unearth;
};

//____________________________________________________________________________
//
class CPowerPlantWorkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPowerPlantWorkerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CQueenKaylabinKroogCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CQueenKaylabinKroogCard);

protected:
	bool BeforeWheel(CAbilityAction* pAction);
	void RequestManaValue(CPlayer* pController, int nManaValue);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	std::vector<CCard*> m_Discarded;
	std::vector<CCard*> m_Chosen;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CRazorlashTransmograntCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRazorlashTransmograntCard);

protected:
	BOOL CanReduce(BOOL bIncludeTricks);
	BOOL CantReduce(BOOL bIncludeTricks);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CReconstructedThopterCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CReconstructedThopterCard);

protected:
	CBroUnearthSupport m_Unearth;
};

//____________________________________________________________________________
//
class CRootwireAmalgamCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRootwireAmalgamCard);

protected:
	bool BeforeGolem(CAbilityAction* pAction);

	CPrototypeSupport m_Prototype;
};

//____________________________________________________________________________
//
class CRustGoliathCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRustGoliathCard);

protected:
	CPrototypeSupport m_Prototype;
};

//____________________________________________________________________________
//
class CSarinthGreatwurmCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSarinthGreatwurmCard);

protected:
	bool BeforePowerstone(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScrapworkCohortCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScrapworkCohortCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);

	CBroUnearthSupport m_Unearth;
};

//____________________________________________________________________________
//
class CScrapworkMuttCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScrapworkMuttCard);

protected:
	bool BeforeRummage(CAbilityAction* pAction);

	CBroUnearthSupport m_Unearth;
};

//____________________________________________________________________________
//
class CScrapworkRagerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScrapworkRagerCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CBroUnearthSupport m_Unearth;
};

//____________________________________________________________________________
//
class CSimianSimulacrumCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSimianSimulacrumCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);

	CBroUnearthSupport m_Unearth;
};

//____________________________________________________________________________
//
class CSkitterbeamBattalionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkitterbeamBattalionCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCopies(CAbilityAction* pAction);

	CPrototypeSupport m_Prototype;
};

//____________________________________________________________________________
//
class CSkyfisherSpiderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkyfisherSpiderCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
	bool BeforeGain(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CSpectrumSentinelCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpectrumSentinelCard);

protected:
	bool SetLandContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeGain(CAbilityAction* pAction);

	CCardFilter m_MulticoloredFilter;
};

//____________________________________________________________________________
//
class CSpotterThopterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpotterThopterCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);

	CPrototypeSupport m_Prototype;
};

//____________________________________________________________________________
//
class CSteelExemplarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSteelExemplarCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
class CSteelSeraphCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSteelSeraphCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CPrototypeSupport m_Prototype;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CStoneRetrievalUnitCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStoneRetrievalUnitCard);

protected:
	bool BeforePowerstone(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSuChiCaveGuardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSuChiCaveGuardCard);

protected:
	bool BeforeMana(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CSurgeEngineCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSurgeEngineCard);

protected:
	BOOL HasNoDefender(BOOL bIncludeTricks);
	BOOL CanDraw(BOOL bIncludeTricks);
	bool BeforeUnblockable(CAbilityAction* pAction);
	bool BeforeBlue(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);

	BOOL m_bDrew;
};

//____________________________________________________________________________
//
class CSwiftgearDrakeCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSwiftgearDrakeCard);

protected:
	bool BeforeBottom(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTerisianMindbreakerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTerisianMindbreakerCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);

	CBroUnearthSupport m_Unearth;
};

//____________________________________________________________________________
//
class CTerrorBallistaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTerrorBallistaCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
	CBroUnearthSupport m_Unearth;
};

//____________________________________________________________________________
//
class CThirdPathIconoclastCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThirdPathIconoclastCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThranSpiderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThranSpiderCard);

protected:
	bool BeforePowerstones(CAbilityAction* pAction);
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTocasiaDigSiteMentorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTocasiaDigSiteMentorCard);

protected:
	counted_ptr<CAbility> CreateSurveilAbility(CCard* pCard);
	bool BeforeSurveil(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CCardFilter m_SelfFilter;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CTocasiasOnuletCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTocasiasOnuletCard);

protected:
	bool BeforeGain(CAbilityAction* pAction);

	CBroUnearthSupport m_Unearth;
};

//____________________________________________________________________________
//
class CTowerWorkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTowerWorkerCard);

protected:
	BOOL HasWorkers(BOOL bIncludeTricks);
	BOOL HasNoWorkers(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CUrzaLordProtectorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUrzaLordProtectorCard);
};

//____________________________________________________________________________
//
class CUrzaPrinceofKroogCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUrzaPrinceofKroogCard);
};

//____________________________________________________________________________
//
class CWoodcallerAutomatonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWoodcallerAutomatonCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeAnimate(CAbilityAction* pAction);

	CPrototypeSupport m_Prototype;
};

//____________________________________________________________________________
//
class CYotianDissidentCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CYotianDissidentCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CYotianFrontlinerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CYotianFrontlinerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CBroUnearthSupport m_Unearth;
};

//____________________________________________________________________________
//
class CYotianTacticianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CYotianTacticianCard);
};

//____________________________________________________________________________
//
