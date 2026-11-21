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

// Comparers (from CardThroneOfEldraine.h)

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

//____________________________________________________________________________
//
class CLabyrinthOfSkophosCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CLabyrinthOfSkophosCard);

protected:
	bool BeforeRemove(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAshiokNightmareMuseCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CAshiokNightmareMuseCard);

protected:
	bool BeforeNightmare(CAbilityAction* pAction);
	bool BeforeBounce(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAshiokSculptorOfFearsCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CAshiokSculptorOfFearsCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeSteal(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCalixDestinysHandCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CCalixDestinysHandCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturnAll(CAbilityAction* pAction);
	void OnEnchantmentMoved(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CCardFilter m_EnchantmentFilter;
	std::vector<std::pair<CCard*, CCard*>> m_Exiled;	// (the enchantment, the card exiled until it leaves the battlefield)
	ListenerPtr<CardMovementEventSource::Listener> m_cpEnchantmentListener;
};

//____________________________________________________________________________
//
class CElspethSunsNemesisCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CElspethSunsNemesisCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeSoldiers(CAbilityAction* pAction);
	bool BeforeLife(CAbilityAction* pAction);

	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
//
class CElspethUndauntedHeroCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CElspethUndauntedHeroCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool BeforeUltimate(CAbilityAction* pAction);

	CCardFilter m_HopliteFilter;
};

//____________________________________________________________________________
//
class CAspectOfLampreyCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CAspectOfLampreyCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAspectOfManticoreCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CAspectOfManticoreCard);

protected:
	bool BeforeFirstStrike(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCommandingPresenceCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CCommandingPresenceCard);

protected:
	bool BeforeSoldier(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDreadfulApathyCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CDreadfulApathyCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CElspethConquersDeathCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CElspethConquersDeathCard);

public:
	// Chapter II: the tax is active during this turn and the next one (until your next turn, in a two-player game)
	BOOL IsTaxActive() const;

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	CCardFilter m_ReturnFilter;
	int m_nTaxTurn;
};

//____________________________________________________________________________
//
class CElspethsNightmareCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CElspethsNightmareCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSagaSupport m_Saga;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CEnigmaticIncarnationCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CEnigmaticIncarnationCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
	void OnEnchantmentSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CCardFilter m_SearchFilter;	// rebuilt with the mana value on each search
};

//____________________________________________________________________________
//
class CEscapeVelocityCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CEscapeVelocityCard);

protected:
	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
//
class CHeliodsPunishmentCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CHeliodsPunishmentCard);

protected:
	counted_ptr<CAbility> CreateTaskAbility(CCard* pCard);
	bool BeforeTask(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHydrasGrowthCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CHydrasGrowthCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeDouble(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIchthyomorphosisCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CIchthyomorphosisCard);

protected:
	void OnResolutionCompleted(const CAbilityAction* pAbilityAction, BOOL bResult);
	bool BeforeLeave(CAbilityAction* pAction);

	ListenerPtr<ResolutionCompletedEventSource::Listener> m_cpEventListener;
	CPowerModifier m_PowerModifier;
	CLifeModifier m_LifeModifier;
	CCountedCardContainer_ m_Enchanted;
};

//____________________________________________________________________________
//
class CImpendingDoomCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CImpendingDoomCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDamage(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CInevitableEndCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CInevitableEndCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeSacrifice(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CIroassBlessingCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CIroassBlessingCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKioraBestsTheSeaGodCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CKioraBestsTheSeaGodCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

//____________________________________________________________________________
//
class CMantleOfTheWolfCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CMantleOfTheWolfCard);

protected:
	bool BeforeWolves(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMedomaisProphecyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMedomaisProphecyCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);
	bool BeforeChapter4(CAbilityAction* pAction);
	void OnNameSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDraw(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	CSelectionSupport m_Selection;
	std::vector<CString> m_Names;		// the names offered in chapter II
	CString m_strChosenName;
	int m_nChapter3Turn;
	mutable BOOL m_bUsed;
};

//____________________________________________________________________________
//
class CMinionsReturnCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CMinionsReturnCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CMiresGraspCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CMiresGraspCard);
};

//____________________________________________________________________________
//
class CMogissFavorCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CMogissFavorCard);

protected:
	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
//
class COmenOfTheDeadCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(COmenOfTheDeadCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COmenOfTheForgeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(COmenOfTheForgeCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COmenOfTheHuntCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(COmenOfTheHuntCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COmenOfTheSeaCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(COmenOfTheSeaCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COmenOfTheSunCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(COmenOfTheSunCard);

protected:
	bool BeforeSoldiers(CAbilityAction* pAction);
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSentinelsEyesCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CSentinelsEyesCard);

protected:
	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
//
class CSetessanTrainingCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CSetessanTrainingCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStaggeringInsightCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CStaggeringInsightCard);
};

//____________________________________________________________________________
//
class CStarlitMantleCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CStarlitMantleCard);

protected:
	bool BeforeHexproof(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheAkroanWarCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheAkroanWarCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	CCard* m_pStolen;	// the creature controlled while this Saga remains on the battlefield
};

//____________________________________________________________________________
//
class CTheBindingOfTheTitansCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheBindingOfTheTitansCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);
	void OnCardsSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSagaSupport m_Saga;
	CSelectionSupport m_Selection;
	CCardFilter m_ReturnFilter;
};

//____________________________________________________________________________
//
class CTheBirthOfMeletisCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheBirthOfMeletisCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	CCardFilter m_PlainsFilter;
};

//____________________________________________________________________________
//
class CTheFirstIroanGamesCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheFirstIroanGamesCard);

protected:
	bool BeforeChapter1(CAbilityAction* pAction);
	bool BeforeChapter2(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);
	bool BeforeChapter4(CAbilityAction* pAction);

	CSagaSupport m_Saga;
};

//____________________________________________________________________________
//
class CTheTriumphOfAnaxCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheTriumphOfAnaxCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeChapter4(CAbilityAction* pAction);
	void OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSagaSupport m_Saga;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CTreacherousBlessingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTreacherousBlessingCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeLoseLife(CAbilityAction* pAction);
	bool BeforeSacrifice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTymaretCallsTheDeadCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTymaretCallsTheDeadCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	bool BeforeChapter3(CAbilityAction* pAction);

	CSagaSupport m_Saga;
	CCardFilter m_ExileFilter;
};

//____________________________________________________________________________
//
class CWarbriarBlessingCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CWarbriarBlessingCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWolfwillowHavenCard : public CCard
{
	DECLARE_CARD_CSTOR(CWolfwillowHavenCard);

protected:
	counted_ptr<CAbility> CreateEnchantAbility(CCard* pEnchantedCard, CCard* pEnchantCard, ContextValue_& contextValue);
	BOOL IsYourTurn(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CAltarOfThePantheonCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CAltarOfThePantheonCard);

protected:
	bool BeforeLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBronzeSwordCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBronzeSwordCard);
};

//____________________________________________________________________________
//
class CEntrancingLyreCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CEntrancingLyreCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfOrientationChanged,
						   CWhenSelfOrientationChanged::EventCallback, &CWhenSelfOrientationChanged::SetUntapEventCallback > UntapTriggeredAbility;

	bool BeforeTap(CAbilityAction* pAction);
	bool SetUntapContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeLeave(CAbilityAction* pAction);
	void Release() const;

	mutable CCountedCardContainer_ m_Locked;	// the creatures that don't untap while this artifact remains tapped
	CCardKeywordModifier m_NoUntapModifier;
};

//____________________________________________________________________________
//
class CMirrorShieldCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CMirrorShieldCard);
};

//____________________________________________________________________________
//
class CNyxLotusCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CNyxLotusCard);

protected:
	bool BeforeWhite(CAbilityAction* pAction);
	bool BeforeBlue(CAbilityAction* pAction);
	bool BeforeBlack(CAbilityAction* pAction);
	bool BeforeRed(CAbilityAction* pAction);
	bool BeforeGreen(CAbilityAction* pAction);
	void AddDevotionMana(CPlayer* pPlayer, CManaCost::Color color, LPCTSTR strMana);
};

//____________________________________________________________________________
//
class CShadowspearCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CShadowspearCard);

protected:
	bool BeforeLose(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSoulGuideLanternCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSoulGuideLanternCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeExileGraveyards(CAbilityAction* pAction);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CThunderingChariotCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CThunderingChariotCard);

protected:
	CCrewSupport m_Crew;
};

//____________________________________________________________________________
//
class CWingsOfHubrisCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CWingsOfHubrisCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAgonizingRemorseCard : public CCard
{
	DECLARE_CARD_CSTOR(CAgonizingRemorseCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CAllureOfTheUnknownCard : public CCard
{
	DECLARE_CARD_CSTOR(CAllureOfTheUnknownCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void PutRevealedIntoHand(CPlayer* pController);

	CSelectionSupport m_Selection;
	CCountedCardContainer_ m_Revealed;
};

//____________________________________________________________________________
//
class CDeathbellowWarCryCard : public CCard
{
	DECLARE_CARD_CSTOR(CDeathbellowWarCryCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CCardFilter m_MinotaurFilter;
};

//____________________________________________________________________________
//
class CFruitOfTizerusCard : public CCard
{
	DECLARE_CARD_CSTOR(CFruitOfTizerusCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
//
class CFuneralRitesCard : public CCard
{
	DECLARE_CARD_CSTOR(CFuneralRitesCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKlothyssDesignCard : public CCard
{
	DECLARE_CARD_CSTOR(CKlothyssDesignCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNyleasInterventionCard : public CCard
{
	DECLARE_CARD_CSTOR(CNyleasInterventionCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPurphorossInterventionCard : public CCard
{
	DECLARE_CARD_CSTOR(CPurphorossInterventionCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRelentlessPursuitCard : public CCard
{
	DECLARE_CARD_CSTOR(CRelentlessPursuitCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CCardFilter m_CreatureLandFilter;
};

//____________________________________________________________________________
//
class CRiseToGloryCard : public CCard
{
	DECLARE_CARD_CSTOR(CRiseToGloryCard);
};

//____________________________________________________________________________
//
class CSatyrsCunningCard : public CCard
{
	DECLARE_CARD_CSTOR(CSatyrsCunningCard);

protected:
	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
//
class CSeaGodsScornCard : public CCard
{
	DECLARE_CARD_CSTOR(CSeaGodsScornCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShatterTheSkyCard : public CCard
{
	DECLARE_CARD_CSTOR(CShatterTheSkyCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSleepOfTheDeadCard : public CCard
{
	DECLARE_CARD_CSTOR(CSleepOfTheDeadCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
//
class CStormsWrathCard : public CCard
{
	DECLARE_CARD_CSTOR(CStormsWrathCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSweetOblivionCard : public CCard
{
	DECLARE_CARD_CSTOR(CSweetOblivionCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
//
class CUnderworldFiresCard : public CCard
{
	DECLARE_CARD_CSTOR(CUnderworldFiresCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChainToMemoryCard : public CCard
{
	DECLARE_CARD_CSTOR(CChainToMemoryCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CClingToDustCard : public CCard
{
	DECLARE_CARD_CSTOR(CClingToDustCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);

	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
//
class CDenyTheDivineCard : public CCard
{
	DECLARE_CARD_CSTOR(CDenyTheDivineCard);
};

//____________________________________________________________________________
//
class CDragToTheUnderworldCard : public CCard
{
	DECLARE_CARD_CSTOR(CDragToTheUnderworldCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CEatToExtinctionCard : public CCard
{
	DECLARE_CARD_CSTOR(CEatToExtinctionCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CErebossInterventionCard : public CCard
{
	DECLARE_CARD_CSTOR(CErebossInterventionCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
	bool BeforeExile(CAbilityAction* pAction);
	void OnCardsSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CFatefulEndCard : public CCard
{
	DECLARE_CARD_CSTOR(CFatefulEndCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFinalDeathCard : public CCard
{
	DECLARE_CARD_CSTOR(CFinalDeathCard);
};

//____________________________________________________________________________
//
class CFinalFlareCard : public CCard
{
	DECLARE_CARD_CSTOR(CFinalFlareCard);

protected:
	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CFlickerOfFateCard : public CCard
{
	DECLARE_CARD_CSTOR(CFlickerOfFateCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGlimpseOfFreedomCard : public CCard
{
	DECLARE_CARD_CSTOR(CGlimpseOfFreedomCard);

protected:
	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
//
class CHeliodsInterventionCard : public CCard
{
	DECLARE_CARD_CSTOR(CHeliodsInterventionCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
	bool BeforeLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInspireAweCard : public CCard
{
	DECLARE_CARD_CSTOR(CInspireAweCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKarametrasBlessingCard : public CCard
{
	DECLARE_CARD_CSTOR(CKarametrasBlessingCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMemoryDrainCard : public CCard
{
	DECLARE_CARD_CSTOR(CMemoryDrainCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMysticRepealCard : public CCard
{
	DECLARE_CARD_CSTOR(CMysticRepealCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPhalanxTacticsCard : public CCard
{
	DECLARE_CARD_CSTOR(CPhalanxTacticsCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPharikasLibationCard : public CCard
{
	DECLARE_CARD_CSTOR(CPharikasLibationCard);

protected:
	bool BeforeCreature(CAbilityAction* pAction);
	bool BeforeEnchantment(CAbilityAction* pAction);

	CCardFilter m_EnchantmentFilter;
};

//____________________________________________________________________________
//
class CSternDismissalCard : public CCard
{
	DECLARE_CARD_CSTOR(CSternDismissalCard);
};

//____________________________________________________________________________
//
class CThassasInterventionCard : public CCard
{
	DECLARE_CARD_CSTOR(CThassasInterventionCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThirstForMeaningCard : public CCard
{
	DECLARE_CARD_CSTOR(CThirstForMeaningCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CCardFilter m_EnchantmentFilter;
};

//____________________________________________________________________________
//
class CTriumphantSurgeCard : public CCard
{
	DECLARE_CARD_CSTOR(CTriumphantSurgeCard);

protected:
	bool BeforeResolution(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// "<This creature>'s power and/or toughness are each equal to your devotion to <color>" (the Demigods of Theros Beyond
// Death): base power and toughness set again whenever a permanent enters or leaves the battlefield (as CDevotionGodSupport)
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

//____________________________________________________________________________
//
class CAlseidOfLifesBountyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAlseidOfLifesBountyCard);

protected:
	bool BeforeProtection(CAbilityAction* pAction);
	void OnColorSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CArchonOfFallingStarsCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CArchonOfFallingStarsCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_EnchantmentFilter;
};

//____________________________________________________________________________
//
class CArchonOfSunsGraceCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CArchonOfSunsGraceCard);

protected:
	bool BeforePegasus(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCaptivatingUnicornCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCaptivatingUnicornCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDaxosBlessedByTheSunCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDaxosBlessedByTheSunCard);

protected:
	bool SetOtherContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeLife(CAbilityAction* pAction);

	CDevotionStatSupport m_Devotion;
};

//____________________________________________________________________________
//
class CDaybreakChimeraCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDaybreakChimeraCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CEidolonOfInspirationCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEidolonOfInspirationCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEidolonOfObstructionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEidolonOfObstructionCard);
};

//____________________________________________________________________________
//
class CElspethsDevoteeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CElspethsDevoteeCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFavoredOfIroasCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFavoredOfIroasCard);

protected:
	bool BeforeDoubleStrike(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGloryBearersCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGloryBearersCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attackSubject) const;
	bool BeforePump(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CGraspingGiantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGraspingGiantCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::BlockEventCallback, &CWhenSelfAttackedBlocked::SetBlockedEachTimeEventCallback > TriggeredAbility;

	bool SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCreatureCard* pCreature1, CCreatureCard* pCreature2, int n1, int n2) const;
	bool BeforeExile(TriggeredAbility::TriggeredActionType* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CHeliodsPilgrimCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHeliodsPilgrimCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_AuraFilter;
};

//____________________________________________________________________________
//
class CHeliodSunCrownedCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CHeliodSunCrownedCard);

protected:
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeLifelink(CAbilityAction* pAction);

	CDevotionGodSupport m_God;
};

//____________________________________________________________________________
//
class CHeroOfThePrideCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHeroOfThePrideCard);

protected:
	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHeroOfTheWindsCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CHeroOfTheWindsCard);

protected:
	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLagonnaBandStorytellerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLagonnaBandStorytellerCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CLeoninOfTheLostPrideCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLeoninOfTheLostPrideCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CNyxbornCourserCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNyxbornCourserCard);
};

//____________________________________________________________________________
//
class CPiousWayfarerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPiousWayfarerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CReverentHopliteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CReverentHopliteCard);

protected:
	bool BeforeSoldiers(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRumblingSentryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRumblingSentryCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSunlitHopliteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSunlitHopliteCard);

protected:
	CDuringYourTurnSupport m_DuringYourTurn;
};

//____________________________________________________________________________
//
class CSunmanePegasusCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSunmanePegasusCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTaranikaAkroanVeteranCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTaranikaAkroanVeteranCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTranscendentEnvoyCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTranscendentEnvoyCard);
};

//____________________________________________________________________________
//
class CVictorysEnvoyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVictorysEnvoyCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CArastaOfTheEndlessWebCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArastaOfTheEndlessWebCard);

protected:
	bool BeforeSpider(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChainwebAracnirCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChainwebAracnirCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
//
class CDestinySpinnerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDestinySpinnerCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);

	CCardFilter m_SpellFilter;
};

//____________________________________________________________________________
//
class CDryadOfTheIlysianGroveCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDryadOfTheIlysianGroveCard);

protected:
	counted_ptr<CAbility> CreateAbility1(CCard* pCard);
	counted_ptr<CAbility> CreateAbility2(CCard* pCard);
	counted_ptr<CAbility> CreateAbility3(CCard* pCard);
	counted_ptr<CAbility> CreateAbility4(CCard* pCard);
	counted_ptr<CAbility> CreateAbility5(CCard* pCard);
};

//____________________________________________________________________________
//
class CHyraxTowerScoutCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHyraxTowerScoutCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIlysianCaryatidCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIlysianCaryatidCard);

protected:
	BOOL HasPowerFour(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CLoathsomeChimeraCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLoathsomeChimeraCard);

protected:
	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
//
class CMossViperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMossViperCard);
};

//____________________________________________________________________________
//
class CNessianBoarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNessianBoarCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::BlockEventCallback, &CWhenSelfAttackedBlocked::SetBlockedEachTimeEventCallback > TriggeredAbility;

	bool SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCreatureCard* pCreature1, CCreatureCard* pCreature2, int n1, int n2) const;
	bool BeforeDraw(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CNessianHornbeetleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNessianHornbeetleCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNessianWandererCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNessianWandererCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNexusWardensCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNexusWardensCard);

protected:
	bool BeforeLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNyleaKeenEyedCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CNyleaKeenEyedCard);

protected:
	bool BeforeReveal(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CDevotionGodSupport m_God;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CNyleasForerunnerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNyleasForerunnerCard);
};

//____________________________________________________________________________
//
class CNyleasHuntmasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNyleasHuntmasterCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNyxbloomAncientCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNyxbloomAncientCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredSpecialProdManaAbility, CWhenTappedForMana > ManaTriggeredAbility;

	bool SetManaContext1(CTriggeredSpecialProdManaAbility::TriggerContextType& triggerContext,
		const CManaProductionAbilityAction* pManaAction) const;
	bool SetManaContext2(CTriggeredSpecialProdManaAbility::TriggerContextType& triggerContext,
		const CManaProductionAbilityAction* pManaAction) const;

	ManaTriggeredAbility* m_pManaAbility1;
	ManaTriggeredAbility* m_pManaAbility2;
};

//____________________________________________________________________________
//
class CNyxbornColossusCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNyxbornColossusCard);
};

//____________________________________________________________________________
//
class CNyxHeraldCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNyxHeraldCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPheresBandBrawlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPheresBandBrawlerCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRenataCalledToTheHuntCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRenataCalledToTheHuntCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;

	CDevotionStatSupport m_Devotion;
};

//____________________________________________________________________________
//
class CSetessanChampionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSetessanChampionCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSetessanPetitionerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSetessanPetitionerCard);

protected:
	bool BeforeLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSetessanSkirmisherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSetessanSkirmisherCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSkolaGrovedancerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkolaGrovedancerCard);

protected:
	bool BeforeLife(CAbilityAction* pAction);
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTreeshakerChimeraCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTreeshakerChimeraCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVoraciousTyphonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVoraciousTyphonCard);

protected:
	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
//
class CAnaxHardenedInTheForgeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAnaxHardenedInTheForgeCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSatyrs(TriggeredAbility::TriggeredActionType* pAction);

	CDevotionStatSupport m_Devotion;
};

//____________________________________________________________________________
//
class CArenaTricksterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArenaTricksterCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeCounter(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CBloodAspirantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodAspirantCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CCarelessCelebrantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCarelessCelebrantCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDreamshaperShamanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDreamshaperShamanCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_NonlandFilter;
};

//____________________________________________________________________________
//
class CDreamstalkerManticoreCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDreamstalkerManticoreCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDamage(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CFlummoxedCyclopsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFlummoxedCyclopsCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attackSubject) const;
};

//____________________________________________________________________________
//
class CHeroesOfTheRevelCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHeroesOfTheRevelCard);

protected:
	bool BeforeSatyr(CAbilityAction* pAction);
	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHeroOfTheGamesCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHeroOfTheGamesCard);

protected:
	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIncendiaryOracleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIncendiaryOracleCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, Damage damage) const;
};

//____________________________________________________________________________
//
class CIrreverentRevelersCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIrreverentRevelersCard);

protected:
	bool BeforeMode(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNyxbornBruteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNyxbornBruteCard);
};

//____________________________________________________________________________
//
class COreadOfMountainsBlazeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COreadOfMountainsBlazeCard);
};

//____________________________________________________________________________
//
class COxOfAgonasCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COxOfAgonasCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);

	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
//
class CPhoenixOfAshCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CPhoenixOfAshCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
//
class CPurphorosBronzeBloodedCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CPurphorosBronzeBloodedCard);

protected:
	bool BeforePut(CAbilityAction* pAction);

	CDevotionGodSupport m_God;
	CCardFilter m_PutFilter;
};

//____________________________________________________________________________
//
class CSkophosMazeWardenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkophosMazeWardenCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSkophosWarleaderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkophosWarleaderCard);

protected:
	bool BeforePump(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CStampedeRiderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStampedeRiderCard);

protected:
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTectonicGiantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTectonicGiantCard);

protected:
	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTerrorOfMountVelusCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTerrorOfMountVelusCard);

protected:
	bool BeforeDoubleStrike(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnderworldRageHoundCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnderworldRageHoundCard);

protected:
	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CAphemiaTheCacophonyCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAphemiaTheCacophonyCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);

	CCardFilter m_EnchantmentFilter;
};

//____________________________________________________________________________
//
class CBlightBreathCatoblepasCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBlightBreathCatoblepasCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDemonOfLoathingCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDemonOfLoathingCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::PlayerEventCallback, &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforeSacrifice(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CDiscordantPiperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDiscordantPiperCard);

protected:
	bool BeforeGoat(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEnemyOfEnlightenmentCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CEnemyOfEnlightenmentCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CErebosBleakHeartedCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CErebosBleakHeartedCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeShrink(CAbilityAction* pAction);

	CDevotionGodSupport m_God;
	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CGravebreakerLamiaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGravebreakerLamiaCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGrimPhysicianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGrimPhysicianCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLampadOfDeathsVigilCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLampadOfDeathsVigilCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMindwrackHarpyCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMindwrackHarpyCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMireTritonCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMireTritonCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNightmareShepherdCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CNightmareShepherdCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCopy(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CNyxbornMarauderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNyxbornMarauderCard);
};

//____________________________________________________________________________
//
class CPharikasSpawnCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPharikasSpawnCard);

protected:
	bool SetEscapedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSacrifice(CAbilityAction* pAction);

	CEscapeSupport m_Escape;
	CCardFilter m_NonGorgonFilter;
};

//____________________________________________________________________________
//
class CRageScarredBerserkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRageScarredBerserkerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScavengingHarpyCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CScavengingHarpyCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CSoulreaperOfMogisCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSoulreaperOfMogisCard);
};

//____________________________________________________________________________
//
class CTempleThiefCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTempleThiefCard);

protected:
	CCardFilter m_BlockerFilter;
};

//____________________________________________________________________________
//
class CTymaretChosenFromDeathCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTymaretChosenFromDeathCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CDevotionStatSupport m_Devotion;
	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CUnderworldChargerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnderworldChargerCard);

protected:
	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
//
class CUnderworldSentinelCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnderworldSentinelCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
};

//____________________________________________________________________________
//
class CVenomousHierophantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVenomousHierophantCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWoeStriderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWoeStriderCard);

protected:
	bool BeforeGoat(CAbilityAction* pAction);
	bool BeforeScry(CAbilityAction* pAction);

	CEscapeSupport m_Escape;
	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CAliriosEnrapturedCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAliriosEnrapturedCard);

protected:
	bool BeforeReflection(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBrineGiantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBrineGiantCard);

protected:
	std::list<CCountReduction> m_Reductions;
};

//____________________________________________________________________________
//
class CCallapheBelovedOfTheSeaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCallapheBelovedOfTheSeaCard);

protected:
	CDevotionStatSupport m_Devotion;
};

//____________________________________________________________________________
//
class CEidolonOfPhilosophyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEidolonOfPhilosophyCard);
};

//____________________________________________________________________________
//
class CEliteInstructorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEliteInstructorCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNadirKrakenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNadirKrakenCard);

protected:
	bool BeforeTentacle(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNaiadOfHiddenCovesCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNaiadOfHiddenCovesCard);
};

//____________________________________________________________________________
//
class CNyxbornSeaguardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNyxbornSeaguardCard);
};

//____________________________________________________________________________
//
class CRiptideTurtleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRiptideTurtleCard);
};

//____________________________________________________________________________
//
class CSageOfMysteriesCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSageOfMysteriesCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSerpentOfYawningDepthsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSerpentOfYawningDepthsCard);

protected:
	CCardFilter m_BlockerFilter;
};

//____________________________________________________________________________
//
class CShimmerwingChimeraCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CShimmerwingChimeraCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShoalKrakenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CShoalKrakenCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSphinxMindbreakerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSphinxMindbreakerCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStingingLionfishCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStingingLionfishCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeTap(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CSwimmerInNightmaresCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSwimmerInNightmaresCard);
};

//____________________________________________________________________________
//
class CThassaDeepDwellingCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CThassaDeepDwellingCard);

protected:
	bool BeforeFlicker(CAbilityAction* pAction);
	bool BeforeTap(CAbilityAction* pAction);

	CDevotionGodSupport m_God;
};

//____________________________________________________________________________
//
class CThassasOracleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThassasOracleCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThrenodySingerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CThrenodySingerCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThryxTheSuddenStormCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CThryxTheSuddenStormCard);

protected:
	CCardFilter m_SpellFilter;
};

//____________________________________________________________________________
//
class CToweringWaveMysticCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CToweringWaveMysticCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, Damage damage) const;
	bool BeforeMill(CAbilityAction* pAction);

	mutable int m_nDamage;
};

//____________________________________________________________________________
//
class CTritonWaveriderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTritonWaveriderCard);

protected:
	bool BeforeFlying(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVexingGullCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CVexingGullCard);
};

//____________________________________________________________________________
//
class CWavebreakHippocampCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWavebreakHippocampCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CWitnessOfTomorrowsCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CWitnessOfTomorrowsCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CAcolyteOfAfflictionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAcolyteOfAfflictionCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);

	CCardFilter m_PermanentFilter;
};

//____________________________________________________________________________
//
class CAshioksForerunnerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAshioksForerunnerCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAthreosShroudVeiledCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CAthreosShroudVeiledCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	bool BeforeCoin(CAbilityAction* pAction);
	bool SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(TriggeredAbility::TriggeredActionType* pAction);

	CDevotionGodSupport m_God;
	mutable std::set<CCard*> m_Coins;
};

//____________________________________________________________________________
//
class CBronzehideLionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBronzehideLionCard);

protected:
	bool BeforeIndestructible(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDalakosCrafterOfWondersCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDalakosCrafterOfWondersCard);
};

//____________________________________________________________________________
//
class CDevourerOfMemoryCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDevourerOfMemoryCard);

protected:
	bool SetMillContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeMill(CAbilityAction* pAction);

	mutable BOOL m_bPending;
};

//____________________________________________________________________________
//
class CDreamTrawlerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDreamTrawlerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeHexproof(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEutropiaTheTwiceFavoredCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEutropiaTheTwiceFavoredCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGalliaOfTheEndlessDanceCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGalliaOfTheEndlessDanceCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attackSubject) const;
	bool BeforeDiscard(TriggeredAbility::TriggeredActionType* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CHeroOfTheNyxbornCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHeroOfTheNyxbornCard);

protected:
	bool BeforeSoldier(CAbilityAction* pAction);
	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKlothysGodOfDestinyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CKlothysGodOfDestinyCard);

protected:
	bool SetMainContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CDevotionGodSupport m_God;
	CSelectionSupport m_Selection;
	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CKroxaTitanOfDeathsHungerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKroxaTitanOfDeathsHungerCard);

protected:
	bool SetNotEscapedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSacrifice(CAbilityAction* pAction);
	bool BeforeDiscard(CAbilityAction* pAction);

	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
//
class CKunorosHoundOfAthreosCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKunorosHoundOfAthreosCard);

protected:
	CCardFilter m_GraveyardFilter;
};

//____________________________________________________________________________
//
class CMischievousChimeraCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMischievousChimeraCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDamage(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CPolukranosUnchainedCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPolukranosUnchainedCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);

	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
//
class CSionaCaptainOfThePyleasCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSionaCaptainOfThePyleasCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
	bool SetAuraContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSoldier(CAbilityAction* pAction);

	CCardFilter m_AuraFilter;
};

//____________________________________________________________________________
//
class CSlaughterPriestOfMogisCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSlaughterPriestOfMogisCard);

protected:
	bool SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeFirstStrike(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CThaumaturgesFamiliarCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CThaumaturgesFamiliarCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUroTitanOfNaturesWrathCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUroTitanOfNaturesWrathCard);

protected:
	bool SetNotEscapedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSacrifice(CAbilityAction* pAction);
	bool BeforeGrow(CAbilityAction* pAction);

	CEscapeSupport m_Escape;
};

//____________________________________________________________________________
//
class CWardenOfTheChainedCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWardenOfTheChainedCard);
};

//____________________________________________________________________________
//
