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

// Comparers (from CardTherosBeyondDeath.h and earlier modules)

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

//____________________________________________________________________________
//
// Triomes: "Land - <three basic types>. ({T}: Add one of three colors.) This land enters tapped. Cycling {3}"
// (as the cycling dual lands of Amonkhet and the tri-lands of Shards of Alara)
class CTriomeBase : public CNonbasicLandCard
{
protected:
	CTriomeBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landType,
		LPCTSTR strMana1, LPCTSTR strMana2, LPCTSTR strMana3);
};

//____________________________________________________________________________
//
class CBondersEnclaveCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CBondersEnclaveCard);

protected:
	BOOL HasPowerFour(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CIndathaTriomeCard : public CTriomeBase
{
	DECLARE_CARD_CSTOR(CIndathaTriomeCard);
};

//____________________________________________________________________________
//
class CKetriaTriomeCard : public CTriomeBase
{
	DECLARE_CARD_CSTOR(CKetriaTriomeCard);
};

//____________________________________________________________________________
//
class CRaugrinTriomeCard : public CTriomeBase
{
	DECLARE_CARD_CSTOR(CRaugrinTriomeCard);
};

//____________________________________________________________________________
//
class CSavaiTriomeCard : public CTriomeBase
{
	DECLARE_CARD_CSTOR(CSavaiTriomeCard);
};

//____________________________________________________________________________
//
class CZagothTriomeCard : public CTriomeBase
{
	DECLARE_CARD_CSTOR(CZagothTriomeCard);
};

//____________________________________________________________________________
//
class CLukkaCoppercoatOutcastCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CLukkaCoppercoatOutcastCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeReveal(CAbilityAction* pAction);
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNarsetOfTheAncientWayCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CNarsetOfTheAncientWayCard);

protected:
	bool BeforeMana(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CVivienMonstersAdvocateCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CVivienMonstersAdvocateCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	bool BeforeBeast(CAbilityAction* pAction);
	void OnCounterSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeNextCreature(CAbilityAction* pAction);
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeSearch(TriggeredAbility::TriggeredActionType* pAction);

	CSelectionSupport m_Selection;
	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CBastionOfRemembranceCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CBastionOfRemembranceCard);

protected:
	bool BeforeSoldier(CAbilityAction* pAction);
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CColossificationCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CColossificationCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDeathsOasisCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDeathsOasisCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(TriggeredAbility::TriggeredActionType* pAction);
	bool BeforeLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEscapeProtocolCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CEscapeProtocolCard);

protected:
	bool BeforeFlicker(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMysticSubdualCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CMysticSubdualCard);
};

//____________________________________________________________________________
//
class COffspringsRevengeCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(COffspringsRevengeCard);

protected:
	bool BeforeCopy(CAbilityAction* pAction);

	CCardFilter m_CreatureFilter;
};

//____________________________________________________________________________
//
class COminousSeasCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(COminousSeasCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPrimalEmpathyCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CPrimalEmpathyCard);

protected:
	bool BeforeEmpathy(CAbilityAction* pAction);
	void OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CReconnaissanceMissionCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CReconnaissanceMissionCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CReptilianReflectionCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CReptilianReflectionCard);

protected:
	bool BeforeAnimate(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSanctuaryLockdownCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSanctuaryLockdownCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);

	CCardFilter m_HumanFilter;
};

//____________________________________________________________________________
//
class CSharkTyphoonCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSharkTyphoonCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeShark(TriggeredAbility::TriggeredActionType* pAction);
	bool BeforeCycleShark(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSolidFootingCard : public CChgPwrTghAttrEnchantCard
{
	DECLARE_CARD_CSTOR(CSolidFootingCard);
};

//____________________________________________________________________________
//
class CSongOfCreationCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSongOfCreationCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTitansNestCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTitansNestCard);

protected:
	bool BeforeSurveil(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWeaponizeTheMonstersCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CWeaponizeTheMonstersCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWhirlwindOfThoughtCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CWhirlwindOfThoughtCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
#include <map>

// Crystals: "{T}: Add one of three colors. Cycling {2}"
class CCrystalBase : public CInPlaySpellCard
{
protected:
	CCrystalBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2, LPCTSTR strMana3);
};

//____________________________________________________________________________
//
class CIndathaCrystalCard : public CCrystalBase
{
	DECLARE_CARD_CSTOR(CIndathaCrystalCard);
};

//____________________________________________________________________________
//
class CKetriaCrystalCard : public CCrystalBase
{
	DECLARE_CARD_CSTOR(CKetriaCrystalCard);
};

//____________________________________________________________________________
//
class CRaugrinCrystalCard : public CCrystalBase
{
	DECLARE_CARD_CSTOR(CRaugrinCrystalCard);
};

//____________________________________________________________________________
//
class CSavaiCrystalCard : public CCrystalBase
{
	DECLARE_CARD_CSTOR(CSavaiCrystalCard);
};

//____________________________________________________________________________
//
class CZagothCrystalCard : public CCrystalBase
{
	DECLARE_CARD_CSTOR(CZagothCrystalCard);
};

//____________________________________________________________________________
//
class CSleeperDartCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSleeperDartCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeSkip(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpringjawTrapCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSpringjawTrapCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTheOzolithCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTheOzolithCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeMove(CAbilityAction* pAction);

	// The counters of the creatures you control (kept as they change, because they are removed before the leave event)
	mutable std::map<CCard*, std::map<CString, int> > m_Counters;
};

//____________________________________________________________________________
//
class CBoonOfTheWishGiverCard : public CCard
{
	DECLARE_CARD_CSTOR(CBoonOfTheWishGiverCard);
};

//____________________________________________________________________________
//
class CCallOfTheDeathDwellerCard : public CCard
{
	DECLARE_CARD_CSTOR(CCallOfTheDeathDwellerCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CChargeOfTheForeverBeastCard : public CCard
{
	DECLARE_CARD_CSTOR(CChargeOfTheForeverBeastCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CCardFilter m_CreatureFilter;
};

//____________________________________________________________________________
//
class CEerieUltimatumCard : public CCard
{
	DECLARE_CARD_CSTOR(CEerieUltimatumCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CExtinctionEventCard : public CCard
{
	DECLARE_CARD_CSTOR(CExtinctionEventCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CForbiddenFriendshipCard : public CCard
{
	DECLARE_CARD_CSTOR(CForbiddenFriendshipCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGenesisUltimatumCard : public CCard
{
	DECLARE_CARD_CSTOR(CGenesisUltimatumCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_PermanentFilter;
};

//____________________________________________________________________________
//
class CGoForBloodCard : public CCard
{
	DECLARE_CARD_CSTOR(CGoForBloodCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGustOfWindCard : public CCard
{
	DECLARE_CARD_CSTOR(CGustOfWindCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	BOOL HasFlyer(BOOL bIncludeTricks);
	BOOL HasNoFlyer(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CInspiredUltimatumCard : public CCard
{
	DECLARE_CARD_CSTOR(CInspiredUltimatumCard);

protected:
	bool BeforeUltimatum(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMemoryLeakCard : public CCard
{
	DECLARE_CARD_CSTOR(CMemoryLeakCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CMigrationPathCard : public CCard
{
	DECLARE_CARD_CSTOR(CMigrationPathCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMonstrousStepCard : public CCard
{
	DECLARE_CARD_CSTOR(CMonstrousStepCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMutualDestructionCard : public CCard
{
	DECLARE_CARD_CSTOR(CMutualDestructionCard);
};

//____________________________________________________________________________
//
class CMythosOfBrokkosCard : public CCard
{
	DECLARE_CARD_CSTOR(CMythosOfBrokkosCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_PermanentFilter;
};

//____________________________________________________________________________
//
class CMythosOfIllunaCard : public CCard
{
	DECLARE_CARD_CSTOR(CMythosOfIllunaCard);

protected:
	bool BeforeCopy(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CMythosOfVadrokCard : public CCard
{
	DECLARE_CARD_CSTOR(CMythosOfVadrokCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COfOneMindCard : public CCard
{
	DECLARE_CARD_CSTOR(COfOneMindCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	BOOL CanReduce(BOOL bIncludeTricks);
	BOOL CantReduce(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CRuinousUltimatumCard : public CCard
{
	DECLARE_CARD_CSTOR(CRuinousUltimatumCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRumblingRockslideCard : public CCard
{
	DECLARE_CARD_CSTOR(CRumblingRockslideCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSurvivorsBondCard : public CCard
{
	DECLARE_CARD_CSTOR(CSurvivorsBondCard);
};

//____________________________________________________________________________
//
class CSwallowWholeCard : public CCard
{
	DECLARE_CARD_CSTOR(CSwallowWholeCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTentativeConnectionCard : public CCard
{
	DECLARE_CARD_CSTOR(CTentativeConnectionCard);

protected:
	BOOL HasMenace(BOOL bIncludeTricks);
	BOOL HasNoMenace(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CUnbreakableBondCard : public CCard
{
	DECLARE_CARD_CSTOR(CUnbreakableBondCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CBackforMoreCard : public CCard
{
	DECLARE_CARD_CSTOR(CBackforMoreCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CBarrierBreachCard : public CCard
{
	DECLARE_CARD_CSTOR(CBarrierBreachCard);
};

//____________________________________________________________________________
//
class CBladeBanishCard : public CCard
{
	DECLARE_CARD_CSTOR(CBladeBanishCard);
};

//____________________________________________________________________________
//
class CBlitzoftheThunderRaptorCard : public CCard
{
	DECLARE_CARD_CSTOR(CBlitzoftheThunderRaptorCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBloodCurdleCard : public CCard
{
	DECLARE_CARD_CSTOR(CBloodCurdleCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CChanneledForceCard : public CCard
{
	DECLARE_CARD_CSTOR(CChanneledForceCard);

protected:
	bool BeforeForce(CAbilityAction* pAction);

	CAbility* m_pSpells[7];
};

//____________________________________________________________________________
//
class CClashofTitansCard : public CCard
{
	DECLARE_CARD_CSTOR(CClashofTitansCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCoordinatedChargeCard : public CCard
{
	DECLARE_CARD_CSTOR(CCoordinatedChargeCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDireTacticsCard : public CCard
{
	DECLARE_CARD_CSTOR(CDireTacticsCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEasyPreyCard : public CCard
{
	DECLARE_CARD_CSTOR(CEasyPreyCard);
};

//____________________________________________________________________________
//
class CFightasOneCard : public CCard
{
	DECLARE_CARD_CSTOR(CFightasOneCard);

protected:
	bool BeforeOne(CAbilityAction* pAction);
	bool BeforeBoth(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFireProphecyCard : public CCard
{
	DECLARE_CARD_CSTOR(CFireProphecyCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CFlameSpillCard : public CCard
{
	DECLARE_CARD_CSTOR(CFlameSpillCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFrostveilAmbushCard : public CCard
{
	DECLARE_CARD_CSTOR(CFrostveilAmbushCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFullyGrownCard : public CCard
{
	DECLARE_CARD_CSTOR(CFullyGrownCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHamperingSnareCard : public CCard
{
	DECLARE_CARD_CSTOR(CHamperingSnareCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHeartlessActCard : public CCard
{
	DECLARE_CARD_CSTOR(CHeartlessActCard);

protected:
	bool BeforeRemove(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHeightenedReflexesCard : public CCard
{
	DECLARE_CARD_CSTOR(CHeightenedReflexesCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKeepSafeCard : public CCard
{
	DECLARE_CARD_CSTOR(CKeepSafeCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_YourPermanents;
};

//____________________________________________________________________________
//
class CLightofHopeCard : public CCard
{
	DECLARE_CARD_CSTOR(CLightofHopeCard);

protected:
	bool BeforeLife(CAbilityAction* pAction);
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMythosofNethroiCard : public CCard
{
	DECLARE_CARD_CSTOR(CMythosofNethroiCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNeutralizeCard : public CCard
{
	DECLARE_CARD_CSTOR(CNeutralizeCard);
};

//____________________________________________________________________________
//
class CRakingClawsCard : public CCard
{
	DECLARE_CARD_CSTOR(CRakingClawsCard);
};

//____________________________________________________________________________
//
class CRamThroughCard : public CCard
{
	DECLARE_CARD_CSTOR(CRamThroughCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShreddedSailsCard : public CCard
{
	DECLARE_CARD_CSTOR(CShreddedSailsCard);
};

//____________________________________________________________________________
//
class CSpontaneousFlightCard : public CCard
{
	DECLARE_CARD_CSTOR(CSpontaneousFlightCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStartlingDevelopmentCard : public CCard
{
	DECLARE_CARD_CSTOR(CStartlingDevelopmentCard);

protected:
	bool BeforeSerpent(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSuddenSpinneretsCard : public CCard
{
	DECLARE_CARD_CSTOR(CSuddenSpinneretsCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSuffocatingFumesCard : public CCard
{
	DECLARE_CARD_CSTOR(CSuffocatingFumesCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThwarttheEnemyCard : public CCard
{
	DECLARE_CARD_CSTOR(CThwarttheEnemyCard);

protected:
	bool BeforePrevent(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnexpectedFangsCard : public CCard
{
	DECLARE_CARD_CSTOR(CUnexpectedFangsCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWilloftheAllHunterCard : public CCard
{
	DECLARE_CARD_CSTOR(CWilloftheAllHunterCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWiltCard : public CCard
{
	DECLARE_CARD_CSTOR(CWiltCard);
};

//____________________________________________________________________________
//
class CZenithFlareCard : public CCard
{
	DECLARE_CARD_CSTOR(CZenithFlareCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CCheckpointOfficerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCheckpointOfficerCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCubwardenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCubwardenCard);
};

//____________________________________________________________________________
//
class CDaysquadMarshalCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDaysquadMarshalCard);

protected:
	bool BeforeSoldier(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDrannithHealerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDrannithHealerCard);

protected:
	bool SetCycleContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforeLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDrannithMagistrateCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDrannithMagistrateCard);

protected:
	CCardFilter m_NotInHandFilter;
};

//____________________________________________________________________________
//
class CFlourishingFoxCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFlourishingFoxCard);

protected:
	bool SetCycleContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGarrisonCatCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGarrisonCatCard);

protected:
	bool BeforeSoldier(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHelicaGliderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHelicaGliderCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CHuntmasterLigerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHuntmasterLigerCard);
};

//____________________________________________________________________________
//
class CImposingVantasaurCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CImposingVantasaurCard);
};

//____________________________________________________________________________
//
class CKeensightMentorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKeensightMentorCard);

protected:
	bool BeforeVigilance(CAbilityAction* pAction);
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLuminousBroodmothCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CLuminousBroodmothCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CMajesticAuricornCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMajesticAuricornCard);
};

//____________________________________________________________________________
//
class CManedServalCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CManedServalCard);
};

//____________________________________________________________________________
//
class CPatagiaTigerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CPatagiaTigerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPerimeterSergeantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPerimeterSergeantCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSavaiSabertoothCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSavaiSabertoothCard);
};

//____________________________________________________________________________
//
class CSnareTacticianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSnareTacticianCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSplendorMareCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSplendorMareCard);

protected:
	bool BeforeLifelink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStormwildCapridorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CStormwildCapridorCard);
};

//____________________________________________________________________________
//
class CValiantRescuerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CValiantRescuerCard);

protected:
	bool SetCycleContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforeSoldier(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CVulpikeetCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CVulpikeetCard);
};

//____________________________________________________________________________
//
class CAlmightyBrushwaggCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAlmightyBrushwaggCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAuspiciousStarrixCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAuspiciousStarrixCard);
};

//____________________________________________________________________________
//
class CBristlingBoarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBristlingBoarCard);
};

//____________________________________________________________________________
//
class CEssenceSymbioteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEssenceSymbioteCard);
};

//____________________________________________________________________________
//
class CExcavationMoleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CExcavationMoleCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExuberantWolfbearCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CExuberantWolfbearCard);

protected:
	bool BeforeBase(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFertilidCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFertilidCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFlycatcherGiraffidCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFlycatcherGiraffidCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CGemrazerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGemrazerCard);
};

//____________________________________________________________________________
//
class CGlowstoneRecluseCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGlowstoneRecluseCard);
};

//____________________________________________________________________________
//
class CGreaterSandwurmCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGreaterSandwurmCard);

protected:
	CCardFilter m_BlockerFilter;
};

//____________________________________________________________________________
//
class CHoneyMammothCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHoneyMammothCard);

protected:
	bool BeforeLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHornbashMentorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHornbashMentorCard);

protected:
	bool BeforeTrample(CAbilityAction* pAction);
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHumbleNaturalistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHumbleNaturalistCard);
};

//____________________________________________________________________________
//
class CIvyElementalCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIvyElementalCard);

protected:
	BOOL Never(BOOL bIncludeTricks) { return FALSE; }
	bool BeforeResolution(CAbilityAction* pAction);
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
	int m_nX;
};

//____________________________________________________________________________
//
class CKoglatheTitanApeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKoglatheTitanApeCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);
	bool BeforeDestroy(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMigratoryGreathornCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMigratoryGreathornCard);
};

//____________________________________________________________________________
//
class CMosscoatGoriakCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMosscoatGoriakCard);
};

//____________________________________________________________________________
//
class CTitanothRexCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTitanothRexCard);

protected:
	bool BeforeTrample(CAbilityAction* pAction);
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CBlisterspitGremlinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBlisterspitGremlinCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCloudpiercerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCloudpiercerCard);
};

//____________________________________________________________________________
//
class CDrannithStingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDrannithStingerCard);

protected:
	bool SetCycleContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const;
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEverquillPhoenixCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CEverquillPhoenixCard);
};

//____________________________________________________________________________
//
class CFerociousTigorillaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFerociousTigorillaCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CFrenziedRaptorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFrenziedRaptorCard);
};

//____________________________________________________________________________
//
class CFrillscareMentorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFrillscareMentorCard);

protected:
	bool BeforeMenace(CAbilityAction* pAction);
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLavaSerpentCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLavaSerpentCard);
};

//____________________________________________________________________________
//
class CMomentumRumblerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMomentumRumblerCard);

protected:
	bool BeforeStrike(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPorcuparrotCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPorcuparrotCard);
};

//____________________________________________________________________________
//
class CPricklyMarmosetCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPricklyMarmosetCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPyroceratopsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPyroceratopsCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRootingMolochCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRootingMolochCard);
};

//____________________________________________________________________________
//
class CSanctuarySmasherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSanctuarySmasherCard);

protected:
	bool BeforeFirstStrike(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpelleaterWolverineCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpelleaterWolverineCard);
};

//____________________________________________________________________________
//
class CYidaroWanderingMonsterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CYidaroWanderingMonsterCard);

protected:
	bool BeforeShuffle(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBlitzLeechCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBlitzLeechCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBootNipperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBootNipperCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CBushmeatPoacherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBushmeatPoacherCard);

protected:
	bool BeforeLife(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CCavernWhispererCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCavernWhispererCard);
};

//____________________________________________________________________________
//
class CChitteringHarvesterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChitteringHarvesterCard);
};

//____________________________________________________________________________
//
class CDirgeBatCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDirgeBatCard);
};

//____________________________________________________________________________
//
class CDurableCoilbugCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDurableCoilbugCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDuskfangMentorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDuskfangMentorCard);

protected:
	bool BeforeLifelink(CAbilityAction* pAction);
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGloomPangolinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGloomPangolinCard);
};

//____________________________________________________________________________
//
class CGrimdancerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGrimdancerCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CHuntedNightmareCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHuntedNightmareCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CInsatiableHemophageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CInsatiableHemophageCard);
};

//____________________________________________________________________________
//
class CLurkingDeadeyeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLurkingDeadeyeCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNightsquadCommandoCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNightsquadCommandoCard);

protected:
	bool SetRaidContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSoldier(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSerratedScorpionCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSerratedScorpionCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVoidBeckonerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVoidBeckonerCard);

protected:
	bool BeforeDeathtouch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWhisperSquadCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWhisperSquadCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CZagothMambaCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CZagothMambaCard);
};

//____________________________________________________________________________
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

//____________________________________________________________________________
//
class CAegisTurtleCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAegisTurtleCard);
};

//____________________________________________________________________________
//
class CArchipelagoreCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArchipelagoreCard);
};

//____________________________________________________________________________
//
class CAvianOddityCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CAvianOddityCard);

protected:
	bool BeforeFlying(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCrystaceanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCrystaceanCard);
};

//____________________________________________________________________________
//
class CDreamtailHeronCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDreamtailHeronCard);
};

//____________________________________________________________________________
//
class CFacetReaderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFacetReaderCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGlimmerbellCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGlimmerbellCard);

protected:
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPhaseDolphinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPhaseDolphinCard);

protected:
	bool BeforeUnblockable(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPollywogSymbioteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPollywogSymbioteCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPouncingShoresharkCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPouncingShoresharkCard);
};

//____________________________________________________________________________
//
class CSeaDasherOctopusCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSeaDasherOctopusCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThievingOtterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThievingOtterCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::PlayerEventCallback, &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVoraciousGreatsharkCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVoraciousGreatsharkCard);

protected:
	// (as Frilled Mystic in Ravnica Allegiance and Mystic Snake in Apocalypse)
	class TriggeredAbility :
		public TTriggeredTargetAbility< CTriggeredAbility<>,
		CWhenSelfInplay, CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback >
	{
		DEFINE_CREATE_TO_CPTR_ONLY;

	protected:
		TriggeredAbility(CCard* pCard)
			: TTriggeredTargetAbility(pCard)
		{
		}

		OVERRIDE(BOOL, ResolveSelection)(CPlayer* pPlayer, CTriggeredAction* pAction)
		{
			if (!__super::ResolveSelection(pPlayer, pAction))
				return FALSE;

			counted_ptr<CActivatedAbility<CCounterSpell>>
				cpAbility(CreateResolutionAbility<CActivatedAbility<CCounterSpell>>(
				pPlayer,
				new SpecificCardComparer(pAction->GetAssociatedCard())));

			std::auto_ptr<CActionContainer> apActions(cpAbility->GetAbilityActions(TRUE, FALSE));
			if (!apActions->GetSize())
				return FALSE;

			return cpAbility->Resolve((CAbilityAction*)(apActions->GetAt(0).GetPointer()));
		}
	};
};

//____________________________________________________________________________
//
class CWingfoldPteronCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWingfoldPteronCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CWingspanMentorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWingspanMentorCard);

protected:
	bool BeforeFlying(CAbilityAction* pAction);
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// Spells of the card type chosen by Umori (the type is kept in a member of the card)
struct ChosenCardTypeComparer : public CardComparer
{
	ChosenCardTypeComparer(const int* pChoice) : m_pChoice(pChoice) {}

	virtual bool operator()(const CCard* value) const;

	virtual ChosenCardTypeComparer* Clone() const
	{
		return new ChosenCardTypeComparer(m_pChoice);
	}

protected:
	const int* m_pChoice;
};

//____________________________________________________________________________
//
class CAdaptiveShimmererCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAdaptiveShimmererCard);
};

//____________________________________________________________________________
//
class CAlertHeedbonderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAlertHeedbonderCard);

protected:
	bool BeforeLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBoneyardLurkerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBoneyardLurkerCard);
};

//____________________________________________________________________________
//
class CBrokkosApexofForeverCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBrokkosApexofForeverCard);
};

//____________________________________________________________________________
//
class CChevillBaneofMonstersCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CChevillBaneofMonstersCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > DiesTriggeredAbility;

	bool SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeBounty(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(DiesTriggeredAbility::TriggeredActionType* pAction);

	mutable std::set<CCard*> m_Bounties;
};

//____________________________________________________________________________
//
class CCrystallineGiantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCrystallineGiantCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCunningNightbonderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCunningNightbonderCard);

protected:
	CCardFilter m_FlashFilter;
};

//____________________________________________________________________________
//
class CFarfinderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFarfinderCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFiendArtisanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFiendArtisanCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CFrondlandFelidarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFrondlandFelidarCard);

protected:
	counted_ptr<CAbility> CreateTapAbility(CCard* pCard);
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGeneralKudroofDrannithCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGeneralKudroofDrannithCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	CCardFilter m_HumanFilter;
};

//____________________________________________________________________________
//
class CGeneralsEnforcerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGeneralsEnforcerCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CGyrudaDoomofDepthsCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGyrudaDoomofDepthsCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CIllunaApexofWishesCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIllunaApexofWishesCard);
};

//____________________________________________________________________________
//
class CJeganthatheWellspringCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CJeganthatheWellspringCard);
};

//____________________________________________________________________________
//
class CJubilantSkybonderCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CJubilantSkybonderCard);
};

//____________________________________________________________________________
//
class CKaheeratheOrphanguardCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKaheeratheOrphanguardCard);
};

//____________________________________________________________________________
//
class CKerugatheMacrosageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKerugatheMacrosageCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKinnanBonderProdigyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKinnanBonderProdigyCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredSpecialProdManaAbility, CWhenTappedForMana > ManaTriggeredAbility;

	bool SetManaContext(CTriggeredSpecialProdManaAbility::TriggerContextType& triggerContext,
		const CManaProductionAbilityAction* pManaAction) const;
	bool BeforeLook(CAbilityAction* pAction);

	ManaTriggeredAbility* m_pManaAbility;
	CCardFilter m_NonHumanFilter;
};

//____________________________________________________________________________
//
class CLabyrinthRaptorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLabyrinthRaptorCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::BlockedByEventCallback, &CWhenAttackedBlocked::SetBlockedEachTimeEventCallback > TriggeredAbility;

	bool SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pAttacker, CCreatureCard* pBlocker) const;
	bool BeforeSacrifice(TriggeredAbility::TriggeredActionType* pAction);
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLoreDrakkisCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLoreDrakkisCard);
};

//____________________________________________________________________________
//
class CLurrusoftheDreamDenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLurrusoftheDreamDenCard);
};

//____________________________________________________________________________
//
class CLutritheSpellchaserCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLutritheSpellchaserCard);
};

//____________________________________________________________________________
//
class CMysteriousEggCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMysteriousEggCard);
};

//____________________________________________________________________________
//
class CNecropantherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNecropantherCard);
};

//____________________________________________________________________________
//
class CNethroiApexofDeathCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNethroiApexofDeathCard);
};

//____________________________________________________________________________
//
class CParcelbeastCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CParcelbeastCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CProudWildbonderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CProudWildbonderCard);
};

//____________________________________________________________________________
//
class CQuartzwoodCrasherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CQuartzwoodCrasherCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeToken(TriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CRegalLeosaurCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRegalLeosaurCard);
};

//____________________________________________________________________________
//
class CRielletheEverwiseCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRielletheEverwiseCard);

protected:
	bool SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CSavaiThundermaneCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSavaiThundermaneCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSkullProphetCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSkullProphetCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSkycatSovereignCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSkycatSovereignCard);
};

//____________________________________________________________________________
//
class CSlitherwispCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSlitherwispCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSnapdaxApexoftheHuntCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSnapdaxApexoftheHuntCard);
};

//____________________________________________________________________________
//
class CSonorousHowlbonderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSonorousHowlbonderCard);
};

//____________________________________________________________________________
//
class CSpriteDragonCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSpriteDragonCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTrumpetingGnarrCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTrumpetingGnarrCard);
};

//____________________________________________________________________________
//
class CUmoritheCollectorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUmoritheCollectorCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
	int m_nChoice;
};

//____________________________________________________________________________
//
class CVadrokApexofThunderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVadrokApexofThunderCard);
};

//____________________________________________________________________________
//
class CYorionSkyNomadCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CYorionSkyNomadCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
class CZirdatheDawnwakerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CZirdatheDawnwakerCard);

protected:
	bool BeforeCantBlock(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
