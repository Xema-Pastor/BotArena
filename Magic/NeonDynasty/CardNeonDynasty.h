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

// Comparers (from CardCrimsonVow.h and earlier modules)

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

//____________________________________________________________________________
//
class CBoseijuWhoEnduresCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CBoseijuWhoEnduresCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
	CCardFilter m_BasicTypeLandFilter;
};

//____________________________________________________________________________
//
class CEiganjoSeatoftheEmpireCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CEiganjoSeatoftheEmpireCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CMechHangarCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CMechHangarCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COtawaraSoaringCityCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(COtawaraSoaringCityCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CRoadsideReliquaryCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CRoadsideReliquaryCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSecludedCourtyardCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CSecludedCourtyardCard);
};

//____________________________________________________________________________
//
class CSokenzanCrucibleofDefianceCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CSokenzanCrucibleofDefianceCard);

protected:
	bool BeforeSpirits(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CTakenumaAbandonedMireCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CTakenumaAbandonedMireCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
	CCardFilter m_CreaturePlaneswalkerFilter;
};

//____________________________________________________________________________
//
class CUnchartedHavenCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CUnchartedHavenCard);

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
class CKaitoShizukiCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CKaitoShizukiCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	bool SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePhaseOut(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeNinja(CAbilityAction* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
	int_ m_nEnteredTurn;	// the turn it entered the battlefield
};

//____________________________________________________________________________
//
class CTamiyoCompleatedSageCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CTamiyoCompleatedSageCard);

protected:
	bool BeforeCompleated(CAbilityAction* pAction);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeTap(CAbilityAction* pAction);
	bool BeforeCopy(CAbilityAction* pAction);
	bool BeforeNotebook(CAbilityAction* pAction);

	mutable BOOL_ m_bCompleated;	// it was cast paying life for {G/U/P}
};

//____________________________________________________________________________
//
class CTezzeretBetrayerofFleshCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CTezzeretBetrayerofFleshCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeAnimate(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
	CCardFilter m_ArtifactCardFilter;
};

//____________________________________________________________________________
//
class CTheWanderingEmperorCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CTheWanderingEmperorCard);

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	BOOL CanActivateNow(BOOL bIncludeTricks);
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeSamurai(CAbilityAction* pAction);
	bool BeforeExile(CAbilityAction* pAction);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
	int_ m_nEnteredTurn;	// the turn it entered the battlefield
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
// Auras of NEO with "Enchant artifact or creature" and "As long as enchanted permanent is a creature, it gets ..." (as the
// Runes of Kaldheim: the bonus only applies while the enchanted permanent is a creature)
class CNeoAuraBase : public CEnchantCard
{
protected:
	CNeoAuraBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, int nPower, int nToughness,
		CreatureKeyword creatureKeyword, Characteristic characteristic);

	CPwrTghAttrEnchantment* m_pBonus;
};

// Auras "Enchant land you control. Enchanted land is a N/N Spirit creature ... It's still a land." (an IsAlsoA token of ATokens,
// as Skilled Animator)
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

// The Sagas of NEO: chapter III exiles the Saga and returns it transformed (the back face is another object)
class CNeoSagaBase : public CInPlaySpellCard
{
protected:
	CNeoSagaBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, LPCTSTR strBackName);

	bool BeforeTransform(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	CString m_strBackName;
};

//____________________________________________________________________________
//
class CAkkiWarPaintCard : public CNeoAuraBase
{
	DECLARE_CARD_CSTOR(CAkkiWarPaintCard);
};

//____________________________________________________________________________
//
class CAwakenedAwarenessCard : public CNeoAuraBase
{
	DECLARE_CARD_CSTOR(CAwakenedAwarenessCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAzusasManyJourneysCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CAzusasManyJourneysCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
};

class CLikenessoftheSeekerCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CLikenessoftheSeekerCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBefriendingtheMothsCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CBefriendingtheMothsCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

class CImperialMothCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CImperialMothCard);
};

//____________________________________________________________________________
//
class CBeholdtheUnspeakableCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CBeholdtheUnspeakableCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
};

class CVisionoftheUnspeakableCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CVisionoftheUnspeakableCard);
};

//____________________________________________________________________________
//
class CBorntoDriveCard : public CNeoAuraBase
{
	DECLARE_CARD_CSTOR(CBorntoDriveCard);

protected:
	bool BeforePilots(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBoseijuReachesSkywardCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CBoseijuReachesSkywardCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);

	CCardFilter m_ForestFilter;
};

class CBranchofBoseijuCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CBranchofBoseijuCard);
};

//____________________________________________________________________________
//
class CCarefulCultivationCard : public CNeoAuraBase
{
	DECLARE_CARD_CSTOR(CCarefulCultivationCard);

protected:
	counted_ptr<CAbility> CreateManaAbility(CCard* pCard);
	bool BeforeMonk(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CClawingTormentCard : public CNeoAuraBase
{
	DECLARE_CARD_CSTOR(CClawingTormentCard);

protected:
	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeLoseLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCracklingEmergenceCard : public CNeoEmergenceBase
{
	DECLARE_CARD_CSTOR(CCracklingEmergenceCard);
};

//____________________________________________________________________________
//
class CEraofEnlightenmentCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CEraofEnlightenmentCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
};

class CHandofEnlightenmentCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CHandofEnlightenmentCard);
};

//____________________________________________________________________________
//
class CFableoftheMirrorBreakerCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CFableoftheMirrorBreakerCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
};

class CReflectionofKikiJikiCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CReflectionofKikiJikiCard);

protected:
	bool BeforeCopy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFavorofJukaiCard : public CNeoAuraBase
{
	DECLARE_CARD_CSTOR(CFavorofJukaiCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGiftofWrathCard : public CNeoAuraBase
{
	DECLARE_CARD_CSTOR(CGiftofWrathCard);

protected:
	bool BeforeSpirit(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGraftedGrowthCard : public CCard
{
	DECLARE_CARD_CSTOR(CGraftedGrowthCard);

protected:
	counted_ptr<CAbility> CreateEnchantAbility(CCard* pEnchantedCard, CCard* pEnchantCard, ContextValue_& contextValue);
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHarmoniousEmergenceCard : public CNeoEmergenceBase
{
	DECLARE_CARD_CSTOR(CHarmoniousEmergenceCard);
};

//____________________________________________________________________________
//
class CHidetsuguConsumesAllCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CHidetsuguConsumesAllCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
};

class CVesseloftheAllConsumingCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CVesseloftheAllConsumingCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool SetPlayerDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforePlayerDamage(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable std::map<const CPlayer*, int> m_DamageThisTurn;	// the damage dealt to each player this turn
};

//____________________________________________________________________________
//
class CHistoriansWisdomCard : public CNeoAuraBase
{
	DECLARE_CARD_CSTOR(CHistoriansWisdomCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIntercessorsArrestCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CIntercessorsArrestCard);

protected:
	CCardFilter m_CardFilter;
};

//____________________________________________________________________________
//
class CInventiveIterationCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CInventiveIterationCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);

	CCardFilter m_ArtifactCardFilter;
};

class CLivingBreakthroughCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CLivingBreakthroughCard);
};

//____________________________________________________________________________
//
class CInvigoratingHotSpringCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CInvigoratingHotSpringCard);
};

//____________________________________________________________________________
//
class CJuganDefendstheTempleCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CJuganDefendstheTempleCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
};

class CRemnantoftheRisingStarCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CRemnantoftheRisingStarCard);
};

//____________________________________________________________________________
//
class CKumanoFacesKakkazanCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CKumanoFacesKakkazanCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool SetCreatureContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	mutable int m_nCounterTurn;	// the turn of chapter II (-1 once the creature got its counter)
};

class CEtchingofKumanoCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CEtchingofKumanoCard);
};

//____________________________________________________________________________
//
class CLifeofToshiroUmezawaCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CLifeofToshiroUmezawaCard);

protected:
	bool BeforeChapter(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

class CMemoryofToshiroCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CMemoryofToshiroCard);
};

//____________________________________________________________________________
//
class CMichikosReignofTruthCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CMichikosReignofTruthCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

class CPortraitofMichikoCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CPortraitofMichikoCard);
};

//____________________________________________________________________________
//
class COkibaReckonerRaidCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(COkibaReckonerRaidCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

class CNezumiRoadCaptainCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CNezumiRoadCaptainCard);
};

//____________________________________________________________________________
//
class CRoaringEarthCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CRoaringEarthCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShortCircuitCard : public CNeoAuraBase
{
	DECLARE_CARD_CSTOR(CShortCircuitCard);
};

//____________________________________________________________________________
//
class CTalesofMasterSeshiroCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CTalesofMasterSeshiroCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

class CSeshirosLivingLegacyCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CSeshirosLivingLegacyCard);
};

//____________________________________________________________________________
//
class CTamiyosCompleationCard : public CEnchantCard
{
	DECLARE_CARD_CSTOR(CTamiyosCompleationCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
	bool BeforeRemove(CAbilityAction* pAction);

	CCard* m_pFrozen;	// the permanent that doesn't untap
};

//____________________________________________________________________________
//
class CTeachingsoftheKirinCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CTeachingsoftheKirinCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
};

class CKirinTouchedOrochiCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CKirinTouchedOrochiCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheFallofLordKondaCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CTheFallofLordKondaCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
};

class CFragmentofKondaCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CFragmentofKondaCard);

public:
	OVERRIDE (void, Move)(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);

protected:
	bool SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	int m_nToZone;	// 1 while it's moving from the battlefield to a graveyard (it goes to the _Tokens zone, see CMdfcBackFaceCreatureCard)
};

//____________________________________________________________________________
//
class CTheKamiWarCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CTheKamiWarCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
};

class COKagachiMadeManifestCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(COKagachiMadeManifestCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CTheLongReachofNightCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CTheLongReachofNightCard);

protected:
	bool BeforeChapter(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

class CAnimusofNightsReachCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CAnimusofNightsReachCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheModernAgeCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CTheModernAgeCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

class CVectorGliderCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CVectorGliderCard);
};

//____________________________________________________________________________
//
class CTheRestorationofEiganjoCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CTheRestorationofEiganjoCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);

	CCardFilter m_PlainsFilter;
};

class CArchitectofRestorationCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CArchitectofRestorationCard);

protected:
	bool BeforeSpirit(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheShatteredStatesEraCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CTheShatteredStatesEraCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
};

class CNamelessConquerorCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CNamelessConquerorCard);
};

//____________________________________________________________________________
//
class CTouchtheSpiritRealmCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTouchtheSpiritRealmCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeChannel(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CTributetoHorobiCard : public CNeoSagaBase
{
	DECLARE_CARD_CSTOR(CTributetoHorobiCard);

protected:
	bool BeforeRats(CAbilityAction* pAction);
};

class CEchoofDeathsWailCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CEchoofDeathsWailCard);

protected:
	bool BeforeGainControl(CAbilityAction* pAction);
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CTwistedEmbraceCard : public CNeoAuraBase
{
	DECLARE_CARD_CSTOR(CTwistedEmbraceCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// The creature equipped with Eater of Virtue while a card exiled with it has a keyword
struct EaterKeywordComparer : public CardComparer
{
	EaterKeywordComparer(CCard* pEater, const CCountedCardContainer_* pExiled, CreatureKeyword creatureKeyword, CardKeyword cardKeyword)
		: m_pEater(pEater), m_pExiled(pExiled), m_CreatureKeyword(creatureKeyword), m_CardKeyword(cardKeyword) {}

	virtual bool operator()(const CCard* value) const
	{
		if (m_pEater->GetEquippedOn() != value)
			return false;
		for (int i = 0; i < m_pExiled->GetSize(); ++i)
		{
			CCard* pCard = m_pExiled->GetAt(i);
			if (pCard->GetZoneId() != ZoneId::Exile)
				continue;
			if (m_CreatureKeyword != CreatureKeyword::Null && CreatureKeywordComparer(m_CreatureKeyword, false)(pCard))
				return true;
			if (m_CardKeyword != CardKeyword::Null && CardKeywordComparer(m_CardKeyword, false)(pCard))
				return true;
		}
		return false;
	}

	virtual EaterKeywordComparer* Clone() const
	{
		return new EaterKeywordComparer(m_pEater, m_pExiled, m_CreatureKeyword, m_CardKeyword);
	}

protected:
	CCard* m_pEater;
	const CCountedCardContainer_* m_pExiled;
	CreatureKeyword m_CreatureKeyword;
	CardKeyword m_CardKeyword;
};

// A nontoken creature controlled by the controller of Mirror Box with at least N other creatures with its name
struct MirrorBoxNameComparer : public CardComparer
{
	MirrorBoxNameComparer(CCard* pBox, int nCount) : m_pBox(pBox), m_nCount(nCount) {}

	virtual bool operator()(const CCard* value) const
	{
		if (!value->GetCardType().IsCreature() || value->GetCardType().IsToken() || !m_pBox->GetController())
			return false;
		CString strName(value->GetCardName());
		int nCount = 0;
		CZone* pBattlefield = m_pBox->GetController()->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard != value && pCard->GetCardType().IsCreature() && strName == CString(pCard->GetCardName()))
				++nCount;
		}
		return nCount >= m_nCount;
	}

	virtual MirrorBoxNameComparer* Clone() const
	{
		return new MirrorBoxNameComparer(m_pBox, m_nCount);
	}

protected:
	CCard* m_pBox;
	int m_nCount;
};

//____________________________________________________________________________
//
class CAncestralKatanaCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CAncestralKatanaCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeAttach(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBronzeCudgelsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBronzeCudgelsCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	int m_nTurn;
	int m_nCount;	// the times the ability has resolved this turn
};

//____________________________________________________________________________
//
class CDragonsparkReactorCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDragonsparkReactorCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool BeforeDamage(CAbilityAction* pAction);

	int m_nCharges;	// the charge counters while it was on the battlefield (they're removed as it's sacrificed)
};

//____________________________________________________________________________
//
class CEaterofVirtueCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CEaterofVirtueCard);

protected:
	bool BeforeEquip(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeExile(CAbilityAction* pAction);
	void AddKeywordAbility(CreatureKeyword creatureKeyword, CardKeyword cardKeyword);

	CCountedCardContainer_ m_Exiled;	// the cards exiled with Eater of Virtue
	CCard* m_pEquipped;					// the last creature it was attached to
};

//____________________________________________________________________________
//
class CEcologistsTerrariumCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CEcologistsTerrariumCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEnormousEnergyBladeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CEnormousEnergyBladeCard);

protected:
	bool BeforeEquip(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMirrorBoxCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMirrorBoxCard);
};

//____________________________________________________________________________
//
class CMnemonicSphereCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMnemonicSphereCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMoonsnarePrototypeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMoonsnarePrototypeCard);

protected:
	bool BeforeChannel(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CCardFilter m_TapFilter;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CNetworkTerminalCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CNetworkTerminalCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);

	CCardFilter m_TapFilter;
};

//____________________________________________________________________________
//
class CNinjasKunaiCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CNinjasKunaiCard);

protected:
	bool BeforeEquip(CAbilityAction* pAction);
	counted_ptr<CAbility> CreateKunaiAbility(CCard* pCard);

	CCardFilter m_KunaiFilter;
};

//____________________________________________________________________________
//
class COniCultAnvilCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(COniCultAnvilCard);

protected:
	bool SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeConstruct(CAbilityAction* pAction);
	bool BeforeDrain(CAbilityAction* pAction);

	mutable int m_nTurn;	// the turn the ability triggered
};

//____________________________________________________________________________
//
class CAnchortoRealityCard : public CCard
{
	DECLARE_CARD_CSTOR(CAnchortoRealityCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
	CCardFilter m_SearchFilter;
};

//____________________________________________________________________________
//
class CBanishingSlashCard : public CCard
{
	DECLARE_CARD_CSTOR(CBanishingSlashCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBrilliantRestorationCard : public CCard
{
	DECLARE_CARD_CSTOR(CBrilliantRestorationCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCommunewithSpiritsCard : public CCard
{
	DECLARE_CARD_CSTOR(CCommunewithSpiritsCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_Filter;
};

//____________________________________________________________________________
//
class CEiganjoUprisingCard : public CCard
{
	DECLARE_CARD_CSTOR(CEiganjoUprisingCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExplosiveEntryCard : public CCard
{
	DECLARE_CARD_CSTOR(CExplosiveEntryCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExplosiveSingularityCard : public CCard
{
	DECLARE_CARD_CSTOR(CExplosiveSingularityCard);

protected:
	void AddSingularitySpell(LPCTSTR strCost, int nTapped);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFarewellCard : public CCard
{
	DECLARE_CARD_CSTOR(CFarewellCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CImperialOathCard : public CCard
{
	DECLARE_CARD_CSTOR(CImperialOathCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInvokeDespairCard : public CCard
{
	DECLARE_CARD_CSTOR(CInvokeDespairCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_EnchantmentFilter;
	CCardFilter m_PlaneswalkerFilter;
};

//____________________________________________________________________________
//
class CInvokeJusticeCard : public CCard
{
	DECLARE_CARD_CSTOR(CInvokeJusticeCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	void RequestCounter(CPlayer* pPlayer, int nRemaining);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CInvoketheAncientsCard : public CCard
{
	DECLARE_CARD_CSTOR(CInvoketheAncientsCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CInvoketheWindsCard : public CCard
{
	DECLARE_CARD_CSTOR(CInvoketheWindsCard);
};

//____________________________________________________________________________
//
class CKaitosPursuitCard : public CCard
{
	DECLARE_CARD_CSTOR(CKaitosPursuitCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLuckyOfferingCard : public CCard
{
	DECLARE_CARD_CSTOR(CLuckyOfferingCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMaliciousMalfunctionCard : public CCard
{
	DECLARE_CARD_CSTOR(CMaliciousMalfunctionCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COkibaSalvageCard : public CCard
{
	DECLARE_CARD_CSTOR(COkibaSalvageCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CReckonerShakedownCard : public CCard
{
	DECLARE_CARD_CSTOR(CReckonerShakedownCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSoulTransferCard : public CCard
{
	DECLARE_CARD_CSTOR(CSoulTransferCard);

protected:
	BOOL CanChooseBoth(BOOL bIncludeTricks);
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeBoth(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpinningWheelKickCard : public CCard
{
	DECLARE_CARD_CSTOR(CSpinningWheelKickCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// The Marches of NEO: "As an additional cost to cast this spell, you may exile any number of <color> cards from your hand. This
// spell costs {2} less to cast for each card exiled this way." One version of the spell for each number of cards exiled (0 to
// 3), with the exile cost; X of the effect is the X paid plus 2 for each card exiled.
class CNeoMarchBase : public CCard
{
protected:
	CNeoMarchBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType color);

	void SetMarchSpell(CSpell* pSpell, int nExiled);
	int GetMarchX(CAbilityAction* pAction) const;

	CCardFilter m_ExileFilter;
	CSpell* m_pSpells[4];
};

//____________________________________________________________________________
//
class CAmbitiousAssaultCard : public CCard
{
	DECLARE_CARD_CSTOR(CAmbitiousAssaultCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAssassinsInkCard : public CCard
{
	DECLARE_CARD_CSTOR(CAssassinsInkCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CBoonofBoseijuCard : public CCard
{
	DECLARE_CARD_CSTOR(CBoonofBoseijuCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDebttotheKamiCard : public CCard
{
	DECLARE_CARD_CSTOR(CDebttotheKamiCard);

protected:
	bool BeforeCreature(CAbilityAction* pAction);
	bool BeforeEnchantment(CAbilityAction* pAction);

	CCardFilter m_EnchantmentFilter;
};

//____________________________________________________________________________
//
class CDiscovertheImpossibleCard : public CCard
{
	DECLARE_CARD_CSTOR(CDiscovertheImpossibleCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDisruptionProtocolCard : public CCard
{
	DECLARE_CARD_CSTOR(CDisruptionProtocolCard);
};

//____________________________________________________________________________
//
class CFlameDischargeCard : public CCard
{
	DECLARE_CARD_CSTOR(CFlameDischargeCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKamisFlareCard : public CCard
{
	DECLARE_CARD_CSTOR(CKamisFlareCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLethalExploitCard : public CCard
{
	DECLARE_CARD_CSTOR(CLethalExploitCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLighttheWayCard : public CCard
{
	DECLARE_CARD_CSTOR(CLighttheWayCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMarchofBurgeoningLifeCard : public CNeoMarchBase
{
	DECLARE_CARD_CSTOR(CMarchofBurgeoningLifeCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMarchofOtherworldlyLightCard : public CNeoMarchBase
{
	DECLARE_CARD_CSTOR(CMarchofOtherworldlyLightCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMarchofSwirlingMistCard : public CNeoMarchBase
{
	DECLARE_CARD_CSTOR(CMarchofSwirlingMistCard);

protected:
	bool BeforePhaseOut(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMarchofWretchedSorrowCard : public CNeoMarchBase
{
	DECLARE_CARD_CSTOR(CMarchofWretchedSorrowCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMastersRebukeCard : public CCard
{
	DECLARE_CARD_CSTOR(CMastersRebukeCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPlanarIncisionCard : public CCard
{
	DECLARE_CARD_CSTOR(CPlanarIncisionCard);

protected:
	bool BeforeFlicker(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRealityHeistCard : public CCard
{
	DECLARE_CARD_CSTOR(CRealityHeistCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
	CCardFilter m_ArtifactCardFilter;
};

//____________________________________________________________________________
//
class CReckonersBargainCard : public CCard
{
	DECLARE_CARD_CSTOR(CReckonersBargainCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CRegentsAuthorityCard : public CCard
{
	DECLARE_CARD_CSTOR(CRegentsAuthorityCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRepeltheVileCard : public CCard
{
	DECLARE_CARD_CSTOR(CRepeltheVileCard);
};

//____________________________________________________________________________
//
class CReturntoActionCard : public CCard
{
	DECLARE_CARD_CSTOR(CReturntoActionCard);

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
class CSeasonofRenewalCard : public CCard
{
	DECLARE_CARD_CSTOR(CSeasonofRenewalCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeReturnBoth(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSeismicWaveCard : public CCard
{
	DECLARE_CARD_CSTOR(CSeismicWaveCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStoryweaveCard : public CCard
{
	DECLARE_CARD_CSTOR(CStoryweaveCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
	bool BeforeLore(CAbilityAction* pAction);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	mutable int m_nTurn;	// the turn of the lore counters mode (-1 once the creature got its counters)
};

//____________________________________________________________________________
//
class CSuitUpCard : public CCard
{
	DECLARE_CARD_CSTOR(CSuitUpCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTamiyosSafekeepingCard : public CCard
{
	DECLARE_CARD_CSTOR(CTamiyosSafekeepingCard);

protected:
	bool BeforeProtect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVoltageSurgeCard : public CCard
{
	DECLARE_CARD_CSTOR(CVoltageSurgeCard);

protected:
	bool BeforeDamage2(CAbilityAction* pAction);
	bool BeforeDamage4(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWanderersInterventionCard : public CCard
{
	DECLARE_CARD_CSTOR(CWanderersInterventionCard);
};

//____________________________________________________________________________
//
class CWhenWeWereYoungCard : public CCard
{
	DECLARE_CARD_CSTOR(CWhenWeWereYoungCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CYouAreAlreadyDeadCard : public CCard
{
	DECLARE_CARD_CSTOR(CYouAreAlreadyDeadCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// "Whenever a Samurai or Warrior you control attacks alone, <effect>" (NEO): the attacking creature is in nValue1 of the trigger
// context (GetTriggerValue1)
class CSamuraiAloneSupport
{
public:
	CSamuraiAloneSupport(CCard* pCard) : m_pCard(pCard) {}

	void AddTrigger(CAbility::ResolutionStartedCallback callback, BOOL bOptional);
	bool SetAloneContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;

protected:
	CCard* m_pCard;
};

// The creature equipped with Lion Sash while Lion Sash has at least N +1/+1 counters
struct LionSashBonusComparer : public CardComparer
{
	LionSashBonusComparer(CCard* pSash, int nCount) : m_pSash(pSash), m_nCount(nCount) {}

	virtual bool operator()(const CCard* value) const
	{
		if (!value->GetCardType().IsCreature() || !EquippedByComparer(m_pSash)(value))
			return false;
		const Counter* pCounter = m_pSash->GetCounterContainer()->GetCounter(_T("+1/+1"));
		return pCounter && pCounter->GetCount() >= m_nCount;
	}

	virtual LionSashBonusComparer* Clone() const
	{
		return new LionSashBonusComparer(m_pSash, m_nCount);
	}

protected:
	CCard* m_pSash;
	int m_nCount;
};

//____________________________________________________________________________
//
class CAotheDawnSkyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAotheDawnSkyCard);

protected:
	bool BeforeDies(CAbilityAction* pAction);
	void RequestPick(CPlayer* pPlayer, int nBudget);
	void FinishPick(CPlayer* pPlayer);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CCountedCardContainer_ m_Looked;	// the top seven cards looked at
};

//____________________________________________________________________________
//
class CBladeBlizzardKitsuneCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBladeBlizzardKitsuneCard);
};

//____________________________________________________________________________
//
class CCloudsteelKirinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCloudsteelKirinCard);

protected:
	CReconfigureSupport m_Reconfigure;
};

//____________________________________________________________________________
//
class CEiganjoExemplarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEiganjoExemplarCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CSamuraiAloneSupport m_Alone;
};

//____________________________________________________________________________
//
class CGoldenTailDiscipleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGoldenTailDiscipleCard);
};

//____________________________________________________________________________
//
class CGoShintaiofSharedPurposeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGoShintaiofSharedPurposeCard);

protected:
	bool BeforeSpirits(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHotshotMechanicCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHotshotMechanicCard);
};

//____________________________________________________________________________
//
class CImperialSubduerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CImperialSubduerCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);

	CSamuraiAloneSupport m_Alone;
};

//____________________________________________________________________________
//
class CKitsuneAceCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKitsuneAceCard);

protected:
	bool SetVehicleContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CKyodaiSoulofKamigawaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKyodaiSoulofKamigawaCard);

protected:
	bool BeforeProtect(CAbilityAction* pAction);
	bool BeforeRemove(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);

	CCard* m_pProtected;	// the permanent that gained indestructible
};

//____________________________________________________________________________
//
class CLionSashCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLionSashCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);

	CReconfigureSupport m_Reconfigure;
};

//____________________________________________________________________________
//
class CMothriderPatrolCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMothriderPatrolCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNorikaYamazakithePoetCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNorikaYamazakithePoetCard);
};

//____________________________________________________________________________
//
class CSelflessSamuraiCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSelflessSamuraiCard);

protected:
	bool BeforeLifelink(CAbilityAction* pAction);
	bool BeforeIndestructible(CAbilityAction* pAction);

	CSamuraiAloneSupport m_Alone;
};

//____________________________________________________________________________
//
class CSevenTailMentorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSevenTailMentorCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSkyBlessedSamuraiCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkyBlessedSamuraiCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CSpiritedCompanionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpiritedCompanionCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSunbladeSamuraiCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSunbladeSamuraiCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_PlainsFilter;
};

//____________________________________________________________________________
//
class CBambooGroveArcherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBambooGroveArcherCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBearerofMemoryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBearerofMemoryCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBlossomPrancerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBlossomPrancerCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_Filter;
};

//____________________________________________________________________________
//
class CCoilingStalkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCoilingStalkerCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFangofShigekiCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFangofShigekiCard);
};

//____________________________________________________________________________
//
class CGenerousVisitorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGenerousVisitorCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGeothermalKamiCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGeothermalKamiCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_EnchantmentFilter;
};

//____________________________________________________________________________
//
class CGoShintaiofBoundlessVigorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGoShintaiofBoundlessVigorCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGreaterTanukiCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGreaterTanukiCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHeiroftheAncientFangCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHeiroftheAncientFangCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
};

//____________________________________________________________________________
//
class CJukaiPreserverCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJukaiPreserverCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJukaiTraineeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJukaiTraineeCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKamiofTransienceCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKamiofTransienceCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool SetEnchantmentContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeReturn(CAbilityAction* pAction);

	mutable int m_nEnchantmentTurn;	// the turn an enchantment was put into your graveyard from the battlefield
};

//____________________________________________________________________________
//
class CKappaTechWreckerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKappaTechWreckerCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKodamaoftheWestTreeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKodamaoftheWestTreeCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKuratheBoundlessSkyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKuratheBoundlessSkyCard);

protected:
	bool BeforeDies(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class COrochiMergeKeeperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COrochiMergeKeeperCard);

protected:
	BOOL IsModified(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CShigekiJukaiVisionaryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShigekiJukaiVisionaryCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
	bool BeforeChannel(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpringLeafAvengerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpringLeafAvengerCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWeaverofHarmonyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWeaverofHarmonyCard);
};

//____________________________________________________________________________
//
class CWebspinnerCuffCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWebspinnerCuffCard);

protected:
	CReconfigureSupport m_Reconfigure;
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CAkkiEmberKeeperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAkkiEmberKeeperCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSpirit(CAbilityAction* pAction);

	mutable std::set<CCard*> m_WithCounters;	// your creatures with counters (they're removed before the creature leaves)
};

//____________________________________________________________________________
//
class CAkkiRoninCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAkkiRoninCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);

	CSamuraiAloneSupport m_Alone;
};

//____________________________________________________________________________
//
class CAtsushitheBlazingSkyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAtsushitheBlazingSkyCard);

protected:
	bool BeforeTreasures(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBronzeplateBoarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBronzeplateBoarCard);

protected:
	CReconfigureSupport m_Reconfigure;
};

//____________________________________________________________________________
//
class CGoroGoroDiscipleofRyuseiCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGoroGoroDiscipleofRyuseiCard);

protected:
	bool BeforeHaste(CAbilityAction* pAction);
	bool BeforeDragon(CAbilityAction* pAction);
	BOOL ControlsAttackingModified(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CGoShintaiofAncientWarsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGoShintaiofAncientWarsCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHeikoYamazakitheGeneralCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHeikoYamazakitheGeneralCard);
};

//____________________________________________________________________________
//
class CIronhoofBoarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIronhoofBoarCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKamiofIndustryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKamiofIndustryCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLizardBladesCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLizardBladesCard);

protected:
	CReconfigureSupport m_Reconfigure;
};

//____________________________________________________________________________
//
class COgreHeadHelmCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COgreHeadHelmCard);

protected:
	bool SetEquippedDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeSacrifice(CAbilityAction* pAction);

	CReconfigureSupport m_Reconfigure;
};

//____________________________________________________________________________
//
class CPeerlessSamuraiCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPeerlessSamuraiCard);
};

//____________________________________________________________________________
//
class CRabbitBatteryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRabbitBatteryCard);

protected:
	CReconfigureSupport m_Reconfigure;
};

//____________________________________________________________________________
//
class CReinforcedRoninCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CReinforcedRoninCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScrapWelderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScrapWelderCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilters[6];	// an artifact with mana value X (1 to 6)
};

//____________________________________________________________________________
//
class CScrapyardSteelbreakerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScrapyardSteelbreakerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CCardFilter m_OtherArtifactFilter;
};

//____________________________________________________________________________
//
class CSimianSlingCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSimianSlingCard);

protected:
	bool SetEquippedBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature) const;
	bool BeforeDamage(CAbilityAction* pAction);

	CReconfigureSupport m_Reconfigure;
};

//____________________________________________________________________________
//
class CSokenzanSmelterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSokenzanSmelterCard);

protected:
	bool BeforeConstruct(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThunderingRaijuCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThunderingRaijuCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTowashiSongshaperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTowashiSongshaperCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTwinshotSniperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTwinshotSniperCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnstoppableOgreCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnstoppableOgreCard);

protected:
	bool BeforeCantBlock(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUpriserRenegadeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUpriserRenegadeCard);
};

//____________________________________________________________________________
//
class CBitingPalmNinjaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBitingPalmNinjaCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforeReveal(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CBladeoftheOniCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBladeoftheOniCard);

protected:
	CReconfigureSupport m_Reconfigure;
};

//____________________________________________________________________________
//
class CChainflailCentipedeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChainflailCentipedeCard);

protected:
	bool SetEquippedAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeSelfPump(CAbilityAction* pAction);
	bool BeforeEquippedPump(CAbilityAction* pAction);

	CReconfigureSupport m_Reconfigure;
};

//____________________________________________________________________________
//
class CDocksideChefCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDocksideChefCard);

protected:
	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CDokuchiShadowWalkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDokuchiShadowWalkerCard);
};

//____________________________________________________________________________
//
class CDokuchiSilencerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDokuchiSilencerCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);

	CCardFilter m_CreatureCardFilter;
};

//____________________________________________________________________________
//
class CGoShintaiofHiddenCrueltyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGoShintaiofHiddenCrueltyCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGravelighterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGravelighterCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHidetsuguDevouringChaosCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHidetsuguDevouringChaosCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInkriseInfiltratorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CInkriseInfiltratorCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJunjitheMidnightSkyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJunjitheMidnightSkyCard);

protected:
	bool BeforeDies(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CKamiofRestlessShadowsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKamiofRestlessShadowsCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CKamiofTerribleSecretsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKamiofTerribleSecretsCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLeechGauntletCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLeechGauntletCard);

protected:
	CReconfigureSupport m_Reconfigure;
};

//____________________________________________________________________________
//
class CMukotaiAmbusherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMukotaiAmbusherCard);
};

//____________________________________________________________________________
//
class CNashiMoonSagesScionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNashiMoonSagesScionCard);
};

//____________________________________________________________________________
//
class CNezumiBladeblesserCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNezumiBladeblesserCard);
};

//____________________________________________________________________________
//
class CNezumiProwlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNezumiProwlerCard);

protected:
	bool BeforeKeywords(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTatsunariToadRiderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTatsunariToadRiderCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeKeimi(CAbilityAction* pAction);
	bool BeforeEvasion(CAbilityAction* pAction);

	CCardFilter m_BlockerFilter;
};

//____________________________________________________________________________
//
class CUndercityScroungerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUndercityScroungerCard);

protected:
	BOOL CreatureDiedThisTurn(BOOL bIncludeTricks);
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnforgivingOneCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnforgivingOneCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVirusBeetleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVirusBeetleCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAcquisitionOctopusCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAcquisitionOctopusCard);

protected:
	bool SetEquippedDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeDraw(CAbilityAction* pAction);

	CReconfigureSupport m_Reconfigure;
};

//____________________________________________________________________________
//
class CArmguardFamiliarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArmguardFamiliarCard);

protected:
	CWardSupport m_Ward;
	CReconfigureSupport m_Reconfigure;
};

//____________________________________________________________________________
//
class CCovertTechnicianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCovertTechnicianCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforePut(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFuturistOperativeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFuturistOperativeCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGoShintaiofLostWisdomCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGoShintaiofLostWisdomCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGuardiansofOboroCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGuardiansofOboroCard);
};

//____________________________________________________________________________
//
class CJinGitaxiasProgressTyrantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJinGitaxiasProgressTyrantCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeCounter(CAbilityAction* pAction);

	mutable int m_nCounterTurn;	// the turn the counter ability triggered
};

//____________________________________________________________________________
//
class CKairitheSwirlingSkyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKairitheSwirlingSkyCard);

protected:
	bool BeforeDies(CAbilityAction* pAction);
	void RequestBounce(CPlayer* pPlayer, int nBudget);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CWardSupport m_Ward;
	CSelectionSupport m_Selection;
	CCardFilter m_InstantSorceryFilter;
};

//____________________________________________________________________________
//
class CMirrorshellCrabCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMirrorshellCrabCard);

protected:
	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CMoonCircuitHackerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMoonCircuitHackerCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nEnteredTurn;
};

//____________________________________________________________________________
//
class CMoonfolkPuzzlemakerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMoonfolkPuzzlemakerCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMoonsnareSpecialistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMoonsnareSpecialistCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNetworkDisruptorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNetworkDisruptorCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CProsperousThiefCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CProsperousThiefCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeTreasure(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nStep;	// the combat damage step (first strike or regular) of the last trigger
};

//____________________________________________________________________________
//
class CReplicationSpecialistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CReplicationSpecialistCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCopy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSaibaTrespassersCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSaibaTrespassersCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSkyswimmerKoiCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkyswimmerKoiCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTameshiRealityArchitectCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTameshiRealityArchitectCard);

protected:
	bool SetReturnContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	mutable int m_nTurn;	// the turn the draw ability triggered
};

//____________________________________________________________________________
//
class CThousandFacedShadowCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThousandFacedShadowCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCopy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAsariCaptainCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAsariCaptainCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CSamuraiAloneSupport m_Alone;
};

//____________________________________________________________________________
//
class CAutomatedArtificerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAutomatedArtificerCard);
};

//____________________________________________________________________________
//
class CCircuitMenderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCircuitMenderCard);

protected:
	bool BeforeGainLife(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CColossalSkyturtleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CColossalSkyturtleCard);

protected:
	bool BeforeReturnCard(CAbilityAction* pAction);
	bool BeforeBounce(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CDramatistsPuppetCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDramatistsPuppetCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEnthusiasticMechanautCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEnthusiasticMechanautCard);
};

//____________________________________________________________________________
//
class CGloomshriekerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGloomshriekerCard);

protected:
	bool SetExileContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGreasefangOkibaBossCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGreasefangOkibaBossCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIronApprenticeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIronApprenticeCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounters(CAbilityAction* pAction);

	std::map<CString, int> m_Counters;	// its counters while it's on the battlefield (they're removed before it dies)
};

//____________________________________________________________________________
//
class CJukaiNaturalistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJukaiNaturalistCard);
};

//____________________________________________________________________________
//
class CNaomiPillarofOrderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNaomiPillarofOrderCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSamurai(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPapercraftDecoyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPapercraftDecoyCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPatchworkAutomatonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPatchworkAutomatonCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CRaiyuuStormsEdgeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRaiyuuStormsEdgeCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);

	CSamuraiAloneSupport m_Alone;
};

//____________________________________________________________________________
//
class CReitoSentinelCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CReitoSentinelCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	bool BeforeBottom(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRisonaAsariCommanderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRisonaAsariCommanderCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforeAddCounter(CAbilityAction* pAction);
	bool SetDamageToYouContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeRemoveCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRunawayTrashBotCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRunawayTrashBotCard);
};

//____________________________________________________________________________
//
class CSatsukitheLivingLoreCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSatsukitheLivingLoreCard);

protected:
	bool BeforeLore(CAbilityAction* pAction);
	bool BeforeDies(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSearchlightCompanionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSearchlightCompanionCard);

protected:
	bool BeforeSpirit(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShrineStewardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShrineStewardCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_AuraShrineFilter;
};

//____________________________________________________________________________
//
class CSilverFurMasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSilverFurMasterCard);
};

//____________________________________________________________________________
//
class CTowashiGuideBotCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTowashiGuideBotCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);

	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CWalkingSkyscraperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWalkingSkyscraperCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
