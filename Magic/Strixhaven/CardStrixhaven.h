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

// Learn (Strixhaven, rule 701.48): "You may discard a card. If you do, draw a card. If you didn't discard a card, you may
// reveal a Lesson card you own from outside the game and put it into your hand." Outside the game is the sideboard
// (ZoneId::_Sideboard, filled from the deck's sideboard, as Burning Wish). Member CLearnSupport m_Learn (m_Learn(this)) and
// m_Learn.Learn(player) when the card learns; the player chooses one of the options.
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

// Comparers (from CardKaldheim.h and earlier modules)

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

//____________________________________________________________________________
//
// Lands

// Snarls: "As this land enters, you may reveal a <type 1> or <type 2> card from your hand. If you don't, this land enters
// tapped. {T}: Add {C1} or {C2}." (as Port Town in Shadows over Innistrad; Card.cpp handles the lands named "... Snarl")
class CSnarlBase : public CNonbasicLandCard
{
protected:
	CSnarlBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strFilterName, LPCTSTR strFilterNames, CardType landTypes,
		LPCTSTR strMana1, LPCTSTR strMana2);

	CCardFilter m_CardFilter;
};

// Campuses: "This land enters tapped. {T}: Add {C1} or {C2}. {4}, {T}: Scry 1."
class CCampusBase : public CNonbasicLandCard
{
protected:
	CCampusBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2);

	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAccessTunnelCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CAccessTunnelCard);
};

//____________________________________________________________________________
//
class CArchwayCommonsCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CArchwayCommonsCard);

protected:
	CCard* CreateTemporaryAbility();
	void PreRemoveAbilityCallback(CCard* pCard, CPlayer* pTriggeredPlayer);
};

//____________________________________________________________________________
//
class CFrostboilSnarlCard : public CSnarlBase
{
	DECLARE_CARD_CSTOR(CFrostboilSnarlCard);
};

//____________________________________________________________________________
//
class CFurycalmSnarlCard : public CSnarlBase
{
	DECLARE_CARD_CSTOR(CFurycalmSnarlCard);
};

//____________________________________________________________________________
//
class CNecroblossomSnarlCard : public CSnarlBase
{
	DECLARE_CARD_CSTOR(CNecroblossomSnarlCard);
};

//____________________________________________________________________________
//
class CShineshadowSnarlCard : public CSnarlBase
{
	DECLARE_CARD_CSTOR(CShineshadowSnarlCard);
};

//____________________________________________________________________________
//
class CVineglimmerSnarlCard : public CSnarlBase
{
	DECLARE_CARD_CSTOR(CVineglimmerSnarlCard);
};

//____________________________________________________________________________
//
class CHallOfOraclesCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CHallOfOraclesCard);

protected:
	BOOL CanCounter(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CLoreholdCampusCard : public CCampusBase
{
	DECLARE_CARD_CSTOR(CLoreholdCampusCard);
};

//____________________________________________________________________________
//
class CPrismariCampusCard : public CCampusBase
{
	DECLARE_CARD_CSTOR(CPrismariCampusCard);
};

//____________________________________________________________________________
//
class CQuandrixCampusCard : public CCampusBase
{
	DECLARE_CARD_CSTOR(CQuandrixCampusCard);
};

//____________________________________________________________________________
//
class CSilverquillCampusCard : public CCampusBase
{
	DECLARE_CARD_CSTOR(CSilverquillCampusCard);
};

//____________________________________________________________________________
//
class CWitherbloomCampusCard : public CCampusBase
{
	DECLARE_CARD_CSTOR(CWitherbloomCampusCard);
};

//____________________________________________________________________________
//
class CTheBiblioplexCard : public CNonbasicLandCard
{
	DECLARE_CARD_CSTOR(CTheBiblioplexCard);

protected:
	BOOL CanLook(BOOL bIncludeTricks);
	bool BeforeLook(CAbilityAction* pAction);
	void OnTopSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_Selection;
};

//____________________________________________________________________________
//
// Planeswalkers

class CKasminaEnigmaSageCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CKasminaEnigmaSageCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
	bool BeforeFractal(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMilaCraftyCompanionCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CMilaCraftyCompanionCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback,
						   &CWhenAttackedBlocked::SetAttackingEventCallback > AttackTriggeredAbility;

	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeLoyalty(CAbilityAction* pAction);
	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable int m_nTurn;				// the turn of the last attack trigger (once per combat)
	mutable const CPlayer* m_pAttacker;	// the opponent of that trigger
};

//____________________________________________________________________________
//
class CLukkaWaywardBonderCard : public CTransformedPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CLukkaWaywardBonderCard);

protected:
	bool BeforeRummage(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CProfessorOnyxCard : public CPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CProfessorOnyxCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
	bool BeforeLook(CAbilityAction* pAction);
	bool BeforeSacrifice(CAbilityAction* pAction);
	bool BeforeTorment(CAbilityAction* pAction);

	// -8: each opponent chooses seven times (nRound 1-7) between discarding a card and losing 3 life
	void AskOpponent(CPlayer* pController, int nPlayerIndex, int nRound);
	void OnTormentSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CCardFilter m_GreatestPowerFilter;
	CSelectionSupport m_TormentSelection;
};

//____________________________________________________________________________
//
class CRowanScholarofSparksCard : public TModalDoubleFacedCard<CPlaneswalkerCard>
{
	DECLARE_CARD_CSTOR(CRowanScholarofSparksCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWillScholarofFrostCard : public CTransformedPlaneswalkerCard
{
	DECLARE_CARD_CSTOR(CWillScholarofFrostCard);

protected:
	bool BeforeBase(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// Enchantments

class CDetentionVortexCard : public CCard
{
	DECLARE_CARD_CSTOR(CDetentionVortexCard);

protected:
	CCardFilter m_CardFilter;
};

//____________________________________________________________________________
//
class CDramaticFinaleCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CDramaticFinaleCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeToken(CAbilityAction* pAction);

	mutable int m_nTurn;	// the turn of the last trigger (only once each turn)
};

//____________________________________________________________________________
//
class CLoreholdExcavationCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CLoreholdExcavationCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	bool BeforeToken(CAbilityAction* pAction);

	CCardFilter m_CreatureCardFilter;
};

//____________________________________________________________________________
//
class CSparringRegimenCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSparringRegimenCard);

protected:
	bool BeforeLearn(CAbilityAction* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeCounter(CAbilityAction* pAction);

	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//
// Artifacts

class CLetterOfAcceptanceCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CLetterOfAcceptanceCard);
};

//____________________________________________________________________________
//
class CPestilentCauldronCard : public TModalDoubleFacedCard<CInPlaySpellCard>
{
	DECLARE_CARD_CSTOR(CPestilentCauldronCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
	BOOL CanExile(BOOL bIncludeTricks);
	bool BeforeExile(CAbilityAction* pAction);
	void OnExileSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeBurst(CAbilityAction* pAction);

	CSelectionSupport m_ExileSelection;
};

//____________________________________________________________________________
//
class CRestorativeBurstCard : public CCard
{
	DECLARE_CARD_CSTOR(CRestorativeBurstCard);
};

//____________________________________________________________________________
//
class CPoetsQuillCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CPoetsQuillCard);

protected:
	bool BeforeLearn(CAbilityAction* pAction);

	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//
class CSpellSatchelCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CSpellSatchelCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStrixhavenStadiumCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CStrixhavenStadiumCard);

protected:
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > DamageTriggeredAbility;

	bool BeforePointCounter(CAbilityAction* pAction);
	bool SetDamagedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeRemove(CAbilityAction* pAction);
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const;
	bool BeforeAdd(DamageTriggeredAbility::TriggeredActionType* pAction);
};

//____________________________________________________________________________
//
class CTeamPennantCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CTeamPennantCard);
};

//____________________________________________________________________________
//
class CZephyrBootsCard : public CInPlaySpellCard
{
	DECLARE_CARD_CSTOR(CZephyrBootsCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// Sorceries

// Commands ("Choose two -" of four modes with targets): one CDoubleTargetSpell for each pair of modes; the callback finds
// the pair of the spell that was cast (as Channeled Force)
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

//____________________________________________________________________________
//
class CAcademicProbationCard : public CCard
{
	DECLARE_CARD_CSTOR(CAcademicProbationCard);

protected:
	bool BeforeProbation(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAetherHelixCard : public CCard
{
	DECLARE_CARD_CSTOR(CAetherHelixCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBasicConjurationCard : public CCard
{
	DECLARE_CARD_CSTOR(CBasicConjurationCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);

	CCardFilter m_CreatureCardFilter;
};

//____________________________________________________________________________
//
class CBlotOutTheSkyCard : public CCard
{
	DECLARE_CARD_CSTOR(CBlotOutTheSkyCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBodyOfResearchCard : public CCard
{
	DECLARE_CARD_CSTOR(CBodyOfResearchCard);

protected:
	bool BeforeFractal(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CConfrontThePastCard : public CCard
{
	DECLARE_CARD_CSTOR(CConfrontThePastCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeRemove(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CContainmentBreachCard : public CCard
{
	DECLARE_CARD_CSTOR(CContainmentBreachCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCrackleWithPowerCard : public CCard
{
	DECLARE_CARD_CSTOR(CCrackleWithPowerCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	const CAbility* m_pSpells[4];	// the versions with X = 1 to 4
};

//____________________________________________________________________________
//
class CCramSessionCard : public CCard
{
	DECLARE_CARD_CSTOR(CCramSessionCard);

protected:
	bool BeforeLearn(CAbilityAction* pAction);

	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//
class CCullingRitualCard : public CCard
{
	DECLARE_CARD_CSTOR(CCullingRitualCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
	void OnManaSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_ManaSelection;
};

//____________________________________________________________________________
//
class CCulminationOfStudiesCard : public CCard
{
	DECLARE_CARD_CSTOR(CCulminationOfStudiesCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDeadlyBrewCard : public CCard
{
	DECLARE_CARD_CSTOR(CDeadlyBrewCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CDevastatingMasteryCard : public CCard
{
	DECLARE_CARD_CSTOR(CDevastatingMasteryCard);

protected:
	bool BeforeDestroy(CAbilityAction* pAction);
	bool BeforeMastery(CAbilityAction* pAction);

	CCardFilter m_NonlandFilter;
};

//____________________________________________________________________________
//
class CDevouringTendrilsCard : public CCard
{
	DECLARE_CARD_CSTOR(CDevouringTendrilsCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDraconicInterventionCard : public CCard
{
	DECLARE_CARD_CSTOR(CDraconicInterventionCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDragonsApproachCard : public CCard
{
	DECLARE_CARD_CSTOR(CDragonsApproachCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	BOOL CanSearch(BOOL bIncludeTricks);
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_DragonFilter;
};

//____________________________________________________________________________
//
class CElementalMasterpieceCard : public CCard
{
	DECLARE_CARD_CSTOR(CElementalMasterpieceCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CElementalSummoningCard : public CCard
{
	DECLARE_CARD_CSTOR(CElementalSummoningCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEmergentSequenceCard : public CCard
{
	DECLARE_CARD_CSTOR(CEmergentSequenceCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEnvironmentalSciencesCard : public CCard
{
	DECLARE_CARD_CSTOR(CEnvironmentalSciencesCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEssenceInfusionCard : public CCard
{
	DECLARE_CARD_CSTOR(CEssenceInfusionCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExhilaratingElocutionCard : public CCard
{
	DECLARE_CARD_CSTOR(CExhilaratingElocutionCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExpandedAnatomyCard : public CCard
{
	DECLARE_CARD_CSTOR(CExpandedAnatomyCard);

protected:
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExponentialGrowthCard : public CCard
{
	DECLARE_CARD_CSTOR(CExponentialGrowthCard);

protected:
	bool BeforeDouble(CAbilityAction* pAction);

	const CAbility* m_pSpells[4];	// the versions with X = 1 to 4
};

//____________________________________________________________________________
//
class CFerventMasteryCard : public CCard
{
	DECLARE_CARD_CSTOR(CFerventMasteryCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool BeforeMastery(CAbilityAction* pAction);
	void SearchAndDiscard(CPlayer* pController);
};

//____________________________________________________________________________
//
class CFieldTripCard : public CCard
{
	DECLARE_CARD_CSTOR(CFieldTripCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_BasicForestFilter;
	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//
class CFractalSummoningCard : public CCard
{
	DECLARE_CARD_CSTOR(CFractalSummoningCard);

protected:
	bool BeforeFractal(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGoBlankCard : public CCard
{
	DECLARE_CARD_CSTOR(CGoBlankCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGoldenRatioCard : public CCard
{
	DECLARE_CARD_CSTOR(CGoldenRatioCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGuidingVoiceCard : public CCard
{
	DECLARE_CARD_CSTOR(CGuidingVoiceCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);

	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//
class CHumiliateCard : public CCard
{
	DECLARE_CARD_CSTOR(CHumiliateCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
	void OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CCardFilter m_NonlandFilter;
	CSelectionSupport m_CreatureSelection;
};

//____________________________________________________________________________
//
class CHuntForSpecimensCard : public CCard
{
	DECLARE_CARD_CSTOR(CHuntForSpecimensCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);

	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//
class CIgneousInspirationCard : public CCard
{
	DECLARE_CARD_CSTOR(CIgneousInspirationCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);

	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//
class CIlluminateHistoryCard : public CCard
{
	DECLARE_CARD_CSTOR(CIlluminateHistoryCard);

protected:
	bool BeforeDiscard(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIngeniousMasteryCard : public CCard
{
	DECLARE_CARD_CSTOR(CIngeniousMasteryCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeMastery(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CInklingSummoningCard : public CCard
{
	DECLARE_CARD_CSTOR(CInklingSummoningCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIntroductionToAnnihilationCard : public CCard
{
	DECLARE_CARD_CSTOR(CIntroductionToAnnihilationCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CIntroductionToProphecyCard : public CCard
{
	DECLARE_CARD_CSTOR(CIntroductionToProphecyCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLeylineInvocationCard : public CCard
{
	DECLARE_CARD_CSTOR(CLeylineInvocationCard);

protected:
	bool BeforeFractal(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMageDuelCard : public CCard
{
	DECLARE_CARD_CSTOR(CMageDuelCard);

protected:
	BOOL CanReduce(BOOL bIncludeTricks);
	bool BeforeFight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMageHuntersOnslaughtCard : public CCard
{
	DECLARE_CARD_CSTOR(CMageHuntersOnslaughtCard);
};

//____________________________________________________________________________
//
class CMascotExhibitionCard : public CCard
{
	DECLARE_CARD_CSTOR(CMascotExhibitionCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMascotInterceptionCard : public CCard
{
	DECLARE_CARD_CSTOR(CMascotInterceptionCard);

protected:
	bool BeforeControl(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMentorsGuidanceCard : public CCard
{
	DECLARE_CARD_CSTOR(CMentorsGuidanceCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMultipleChoiceCard : public CCard
{
	DECLARE_CARD_CSTOR(CMultipleChoiceCard);

protected:
	bool BeforeX1(CAbilityAction* pAction);
	bool BeforeX2(CAbilityAction* pAction);
	bool BeforeX3(CAbilityAction* pAction);
	bool BeforeX4(CAbilityAction* pAction);
	void ScryAndDraw(CPlayer* pController);
	void ReturnCreature(CPlayer* pPlayer);

	CCardFilter m_CreatureFilter;
};

//____________________________________________________________________________
//
class CNecroticFumesCard : public CCard
{
	DECLARE_CARD_CSTOR(CNecroticFumesCard);
};

//____________________________________________________________________________
//
class CPestSummoningCard : public CCard
{
	DECLARE_CARD_CSTOR(CPestSummoningCard);

protected:
	bool BeforeTokens(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPigmentStormCard : public CCard
{
	DECLARE_CARD_CSTOR(CPigmentStormCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CReconstructHistoryCard : public CCard
{
	DECLARE_CARD_CSTOR(CReconstructHistoryCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_ArtifactFilter;
	CCardFilter m_EnchantmentFilter;
	CCardFilter m_InstantFilter;
	CCardFilter m_SorceryFilter;
	CCardFilter m_PlaneswalkerFilter;
};

//____________________________________________________________________________
//
class CReduceToMemoryCard : public CCard
{
	DECLARE_CARD_CSTOR(CReduceToMemoryCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRipApartCard : public CCard
{
	DECLARE_CARD_CSTOR(CRipApartCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRiseOfExtusCard : public CCard
{
	DECLARE_CARD_CSTOR(CRiseOfExtusCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);

	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//
class CSecretRendezvousCard : public CCard
{
	DECLARE_CARD_CSTOR(CSecretRendezvousCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSerpentineCurveCard : public CCard
{
	DECLARE_CARD_CSTOR(CSerpentineCurveCard);

protected:
	bool BeforeFractal(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSilverquillCommandCard : public CStxCommandBase
{
	DECLARE_CARD_CSTOR(CSilverquillCommandCard);

protected:
	virtual CardComparer* NewModeComparer(int nMode) const;
	virtual BOOL ModeTargetsPlayers(int nMode) const;
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);

	CCardFilter m_CreatureFilter;
};

//____________________________________________________________________________
//
class CSolveTheEquationCard : public CCard
{
	DECLARE_CARD_CSTOR(CSolveTheEquationCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSpiritSummoningCard : public CCard
{
	DECLARE_CARD_CSTOR(CSpiritSummoningCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStartFromScratchCard : public CCard
{
	DECLARE_CARD_CSTOR(CStartFromScratchCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTeachingsOfTheArchaicsCard : public CCard
{
	DECLARE_CARD_CSTOR(CTeachingsOfTheArchaicsCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTemptedByTheOriqCard : public CCard
{
	DECLARE_CARD_CSTOR(CTemptedByTheOriqCard);

protected:
	bool BeforeControl(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CThrillingDiscoveryCard : public CCard
{
	DECLARE_CARD_CSTOR(CThrillingDiscoveryCard);

protected:
	bool BeforeDiscovery(CAbilityAction* pAction);
	void OnDiscardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_DiscardSelection;
};

//____________________________________________________________________________
//
class CVerdantMasteryCard : public CCard
{
	DECLARE_CARD_CSTOR(CVerdantMasteryCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool BeforeMastery(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWitherbloomCommandCard : public CStxCommandBase
{
	DECLARE_CARD_CSTOR(CWitherbloomCommandCard);

protected:
	virtual CardComparer* NewModeComparer(int nMode) const;
	virtual BOOL ModeTargetsPlayers(int nMode) const;
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);

	CCardFilter m_LandCardFilter;
};

//____________________________________________________________________________
//
// Instants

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

//____________________________________________________________________________
//
class CAcademicDisputeCard : public CCard
{
	DECLARE_CARD_CSTOR(CAcademicDisputeCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);

	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//
class CArcaneSubtractionCard : public CCard
{
	DECLARE_CARD_CSTOR(CArcaneSubtractionCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);

	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//
class CEnthusiasticStudyCard : public CCard
{
	DECLARE_CARD_CSTOR(CEnthusiasticStudyCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);

	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//

//____________________________________________________________________________
//
class CBeamingDefianceCard : public CCard
{
	DECLARE_CARD_CSTOR(CBeamingDefianceCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBigPlayCard : public CCard
{
	DECLARE_CARD_CSTOR(CBigPlayCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CChargeThroughCard : public CCard
{
	DECLARE_CARD_CSTOR(CChargeThroughCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CClosingStatementCard : public CCard
{
	DECLARE_CARD_CSTOR(CClosingStatementCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);
	BOOL IsYourEndStep(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CCrushingDisappointmentCard : public CCard
{
	DECLARE_CARD_CSTOR(CCrushingDisappointmentCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCurateCard : public CCard
{
	DECLARE_CARD_CSTOR(CCurateCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEurekaMomentCard : public CCard
{
	DECLARE_CARD_CSTOR(CEurekaMomentCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CExplosiveWelcomeCard : public CCard
{
	DECLARE_CARD_CSTOR(CExplosiveWelcomeCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFlunkCard : public CCard
{
	DECLARE_CARD_CSTOR(CFlunkCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CFortifyingDraughtCard : public CCard
{
	DECLARE_CARD_CSTOR(CFortifyingDraughtCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHarnessInfinityCard : public CCard
{
	DECLARE_CARD_CSTOR(CHarnessInfinityCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHeatedDebateCard : public CCard
{
	DECLARE_CARD_CSTOR(CHeatedDebateCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMortalitySpearCard : public CCard
{
	DECLARE_CARD_CSTOR(CMortalitySpearCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);
	BOOL GainedLife(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CResculptCard : public CCard
{
	DECLARE_CARD_CSTOR(CResculptCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSquareUpCard : public CCard
{
	DECLARE_CARD_CSTOR(CSquareUpCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSuddenBreakthroughCard : public CCard
{
	DECLARE_CARD_CSTOR(CSuddenBreakthroughCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTeachByExampleCard : public CCard
{
	DECLARE_CARD_CSTOR(CTeachByExampleCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTendThePestsCard : public CCard
{
	DECLARE_CARD_CSTOR(CTendThePestsCard);

protected:
	bool BeforeEffect(CAbilityAction* pAction);
};

//____________________________________________________________________________
//

//____________________________________________________________________________
//
class CBalefulMasteryCard : public CCard
{
	DECLARE_CARD_CSTOR(CBalefulMasteryCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeMastery(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBuryInBooksCard : public CCard
{
	DECLARE_CARD_CSTOR(CBuryInBooksCard);

protected:
	bool BeforeBury(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCreativeOutburstCard : public CCard
{
	DECLARE_CARD_CSTOR(CCreativeOutburstCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDecisiveDenialCard : public CCard
{
	DECLARE_CARD_CSTOR(CDecisiveDenialCard);

protected:
	bool BeforeFight(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDefendTheCampusCard : public CCard
{
	DECLARE_CARD_CSTOR(CDefendTheCampusCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDivideByZeroCard : public CCard
{
	DECLARE_CARD_CSTOR(CDivideByZeroCard);

protected:
	bool BeforeLearn(CAbilityAction* pAction);

	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//
class CExpelCard : public CCard
{
	DECLARE_CARD_CSTOR(CExpelCard);
};

//____________________________________________________________________________
//
class CFirstDayOfClassCard : public CCard
{
	DECLARE_CARD_CSTOR(CFirstDayOfClassCard);

protected:
	bool BeforeLearn(CAbilityAction* pAction);
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);

	CLearnSupport m_Learn;
	int m_nTurn;	// the turn it resolved
};

//____________________________________________________________________________
//
class CFractureCard : public CCard
{
	DECLARE_CARD_CSTOR(CFractureCard);
};

//____________________________________________________________________________
//
class CInfuseWithVitalityCard : public CCard
{
	DECLARE_CARD_CSTOR(CInfuseWithVitalityCard);

protected:
	bool BeforeVitality(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CCard* m_pTarget;	// the creature that gained the ability, until the end of the turn m_nTurn
	int m_nTurn;
};

//____________________________________________________________________________
//
class CLashOfMaliceCard : public CCard
{
	DECLARE_CARD_CSTOR(CLashOfMaliceCard);
};

//____________________________________________________________________________
//
class CLoreholdCommandCard : public CStxCommandBase
{
	DECLARE_CARD_CSTOR(CLoreholdCommandCard);

protected:
	virtual BOOL ModeHasTargets(int nMode) const;
	virtual CardComparer* NewModeComparer(int nMode) const;
	virtual BOOL ModeTargetsPlayers(int nMode) const;
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);

	CCardFilter m_PermanentFilter;
};

//____________________________________________________________________________
//
class CMagmaOpusCard : public CCard
{
	DECLARE_CARD_CSTOR(CMagmaOpusCard);

protected:
	bool BeforeOpus(CAbilityAction* pAction);
	void OnTapSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool BeforeTreasure(CAbilityAction* pAction);

	CSelectionSupport m_TapSelection;
};

//____________________________________________________________________________
//
class CMakeYourMarkCard : public CCard
{
	DECLARE_CARD_CSTOR(CMakeYourMarkCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeToken(CAbilityAction* pAction);

	CCard* m_pTarget;
	int m_nTurn;
};

//____________________________________________________________________________
//
class CPlumbTheForbiddenCard : public CCard
{
	DECLARE_CARD_CSTOR(CPlumbTheForbiddenCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	const CAbility* m_pSpells[4];	// the versions sacrificing 0 to 3 creatures
};

//____________________________________________________________________________
//
class CPopQuizCard : public CCard
{
	DECLARE_CARD_CSTOR(CPopQuizCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//
class CPracticalResearchCard : public CCard
{
	DECLARE_CARD_CSTOR(CPracticalResearchCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	void OnDiscardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_DiscardSelection;
};

//____________________________________________________________________________
//
class CPrismariCommandCard : public CStxCommandBase
{
	DECLARE_CARD_CSTOR(CPrismariCommandCard);

protected:
	virtual CardComparer* NewModeComparer(int nMode) const;
	virtual BOOL ModeTargetsPlayers(int nMode) const;
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CProfessorsWarningCard : public CCard
{
	DECLARE_CARD_CSTOR(CProfessorsWarningCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeIndestructible(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CQuandrixCommandCard : public CStxCommandBase
{
	DECLARE_CARD_CSTOR(CQuandrixCommandCard);

protected:
	virtual BOOL ModeAvailable(int nMode) const;
	virtual CardComparer* NewModeComparer(int nMode) const;
	virtual BOOL ModeTargetsPlayers(int nMode) const;
	virtual void SetupModeTargeting(CTargeting* pTargeting, int nMode) const;
	virtual LPCTSTR GetModeText(int nMode) const;
	virtual void ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRejectCard : public CCard
{
	DECLARE_CARD_CSTOR(CRejectCard);
};

//____________________________________________________________________________
//
class CRushedRebirthCard : public CCard
{
	DECLARE_CARD_CSTOR(CRushedRebirthCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeSearch(CAbilityAction* pAction);

	CCard* m_pTarget;
	int m_nTurn;
	int m_nManaValue;	// the creature's mana value
};

//____________________________________________________________________________
//
class CSemestersEndCard : public CCard
{
	DECLARE_CARD_CSTOR(CSemestersEndCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeReturn(CAbilityAction* pAction);

	CCountedCardContainer_ m_Exiled;
	int m_nTurn;
};

//____________________________________________________________________________
//
class CShowOfConfidenceCard : public CCard
{
	DECLARE_CARD_CSTOR(CShowOfConfidenceCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSnowDayCard : public CCard
{
	DECLARE_CARD_CSTOR(CSnowDayCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CStudyBreakCard : public CCard
{
	DECLARE_CARD_CSTOR(CStudyBreakCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);

	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//
class CTangletrapCard : public CCard
{
	DECLARE_CARD_CSTOR(CTangletrapCard);
};

//____________________________________________________________________________
//
class CTestOfTalentsCard : public CCard
{
	DECLARE_CARD_CSTOR(CTestOfTalentsCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUmbralJukeCard : public CCard
{
	DECLARE_CARD_CSTOR(CUmbralJukeCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
	bool BeforeToken(CAbilityAction* pAction);

	CCardFilter m_SacrificeFilter;
};

//____________________________________________________________________________
//
class CVanishingVerseCard : public CCard
{
	DECLARE_CARD_CSTOR(CVanishingVerseCard);
};

//____________________________________________________________________________
//
// White creatures

class CAgelessGuardianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAgelessGuardianCard);
};

//____________________________________________________________________________
//
class CCleverLumimancerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCleverLumimancerCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCombatProfessorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CCombatProfessorCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDuelingCoachCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDuelingCoachCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEagerFirstYearCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEagerFirstYearCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEliteSpellbinderCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CEliteSpellbinderCard);
};

//____________________________________________________________________________
//
class CLeoninLightscribeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLeoninLightscribeCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMavindaStudentsAdvocateCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMavindaStudentsAdvocateCard);
};

//____________________________________________________________________________
//
class CPilgrimOfTheAgesCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPilgrimOfTheAgesCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
	bool BeforeReturn(CAbilityAction* pAction);

	CCardFilter m_BasicPlainsFilter;
};

//____________________________________________________________________________
//
class CPillardropRescuerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CPillardropRescuerCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CProfessorOfSymbologyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CProfessorOfSymbologyCard);

protected:
	bool BeforeLearn(CAbilityAction* pAction);

	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//
class CSelflessGlyphweaverCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CSelflessGlyphweaverCard);

protected:
	bool BeforeIndestructible(CAbilityAction* pAction);
	bool BeforeVanity(CAbilityAction* pAction);
	void OnKeepSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void DestroyAllBut(CCard* pKept, CPlayer* pController);

	CSelectionSupport m_KeepSelection;
};

//____________________________________________________________________________
//
class CDeadlyVanityCard : public CCard
{
	DECLARE_CARD_CSTOR(CDeadlyVanityCard);
};

//____________________________________________________________________________
//
class CShaileDeanOfRadianceCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CShaileDeanOfRadianceCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounters(CAbilityAction* pAction);

	mutable int m_nTurn;						// the turn of m_Entered
	mutable std::vector<CCard*> m_Entered;		// the creatures that entered under your control that turn
};

//____________________________________________________________________________
//
class CEmbroseDeanOfShadowCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CEmbroseDeanOfShadowCard);

protected:
	bool BeforeDamage(CAbilityAction* pAction);
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDraw(CAbilityAction* pAction);

	mutable std::map<CCard*, int> m_Counters;
};

//____________________________________________________________________________
//
class CStarPupilCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStarPupilCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool BeforeCounters(CAbilityAction* pAction);

	int m_nCounters;	// its +1/+1 counters (the engine removes them before the dies event)
};

//____________________________________________________________________________
//
class CStonebindersFamiliarCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStonebindersFamiliarCard);

protected:
	bool SetExileContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);

	mutable int m_nTurn;	// the turn of the last trigger (only once each turn)
};

//____________________________________________________________________________
//
class CStoneriseSpiritCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CStoneriseSpiritCard);
};

//____________________________________________________________________________
//
class CStrictProctorCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CStrictProctorCard);
};

//____________________________________________________________________________
//
class CThunderousOratorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CThunderousOratorCard);

protected:
	bool BeforeKeywords(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// Green creatures

class CAccomplishedAlchemistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAccomplishedAlchemistCard);

protected:
	void AddLifeMana(CPlayer* pPlayer, LPCTSTR strMana);
	bool BeforeWhite(CAbilityAction* pAction);
	bool BeforeBlue(CAbilityAction* pAction);
	bool BeforeBlack(CAbilityAction* pAction);
	bool BeforeRed(CAbilityAction* pAction);
	bool BeforeGreen(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CAugmenterPugilistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CAugmenterPugilistCard);
};

//____________________________________________________________________________
//
class CEchoingEquationCard : public CCard
{
	DECLARE_CARD_CSTOR(CEchoingEquationCard);
};

//____________________________________________________________________________
//
class CBayouGroffCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBayouGroffCard);
};

//____________________________________________________________________________
//
class CBlexVexingPestCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CBlexVexingPestCard);

protected:
	bool BeforeLife(CAbilityAction* pAction);
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSearchForBlexCard : public CCard
{
	DECLARE_CARD_CSTOR(CSearchForBlexCard);
};

//____________________________________________________________________________
//
class CBookwurmCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBookwurmCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
	bool BeforeLibrary(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDragonsguardEliteCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDragonsguardEliteCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool BeforeDouble(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CGnarledProfessorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CGnarledProfessorCard);

protected:
	bool BeforeLearn(CAbilityAction* pAction);

	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//
class CHonorTrollCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHonorTrollCard);

protected:
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeGainLife(CTriggeredAbility<>::TriggeredActionType* pAction);

	static bool s_bGaining;	// the extra life is being gained (it doesn't trigger any Honor Troll again)
};

//____________________________________________________________________________
//
class CKarokWranglerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKarokWranglerCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKianneDeanOfSubstanceCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CKianneDeanOfSubstanceCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeFractal(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CImbrahamDeanOfTheoryCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CImbrahamDeanOfTheoryCard);

protected:
	bool BeforeExile(CAbilityAction* pAction);

	CCardFilter m_StudyFilter;
};

//____________________________________________________________________________
//
class CMasterSymmetristCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMasterSymmetristCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeTrample(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COvergrownArchCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COvergrownArchCard);

protected:
	bool BeforeLife(CAbilityAction* pAction);
	bool BeforeLearn(CAbilityAction* pAction);

	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//
class CProfessorOfZoomancyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CProfessorOfZoomancyCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRecklessAmplimancerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRecklessAmplimancerCard);

protected:
	bool BeforeDouble(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CScurridColonyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CScurridColonyCard);
};

//____________________________________________________________________________
//
class CSpinedKarokCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpinedKarokCard);
};

//____________________________________________________________________________
//
class CSpringmaneCervinCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpringmaneCervinCard);

protected:
	bool BeforeLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// Red creatures

class CArdentDustspeakerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArdentDustspeakerCard);
};

//____________________________________________________________________________
//
class CBloodAgeGeneralCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodAgeGeneralCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CConspiracyTheoristCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CConspiracyTheoristCard);

protected:
	bool BeforeRummage(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CEfreetFlamepainterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CEfreetFlamepainterCard);
};

//____________________________________________________________________________
//
class CFlamescrollCelebrantCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CFlamescrollCelebrantCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
	bool BeforeSilence(CAbilityAction* pAction);

	CCardFilter m_PlaneswalkerFilter;
};

//____________________________________________________________________________
//
class CRevelInSilenceCard : public CCard
{
	DECLARE_CARD_CSTOR(CRevelInSilenceCard);
};

//____________________________________________________________________________
//
class CFumingEffigyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CFumingEffigyCard);

protected:
	bool SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeDamage(CAbilityAction* pAction);

	// One trigger for the cards that leave together (the same turn, step and stack)
	mutable int m_nTurn;
	mutable int m_nStackSize;
	mutable int m_nTopActionID;
	mutable int m_nNode;
};

//____________________________________________________________________________
//
class CHallMonitorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHallMonitorCard);
};

//____________________________________________________________________________
//
class CIllustriousHistorianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CIllustriousHistorianCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);

	CCardFilter m_ThisCardFilter;
};

//____________________________________________________________________________
//
class CPillardropWardenCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPillardropWardenCard);
};

//____________________________________________________________________________
//
class CPlarggDeanOfChaosCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CPlarggDeanOfChaosCard);
};

//____________________________________________________________________________
//
class CAugustaDeanOfOrderCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CAugustaDeanOfOrderCard);

protected:
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool BeforeUntap(CAbilityAction* pAction);
	void OnTapSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_TapSelection;
};

//____________________________________________________________________________
//
class CRetrieverPhoenixCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CRetrieverPhoenixCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeLearn(CAbilityAction* pAction);

	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//
class CStormKilnArtistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStormKilnArtistCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTomeShredderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTomeShredderCard);
};

//____________________________________________________________________________
//
class CTwinscrollShamanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTwinscrollShamanCard);
};

//____________________________________________________________________________
//
// Black creatures

class CArrogantPoetCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArrogantPoetCard);

protected:
	bool BeforeFlying(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBrackishTrudgeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBrackishTrudgeCard);

protected:
	BOOL GainedLife(BOOL bIncludeTricks);
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCallousBloodmageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCallousBloodmageCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnModeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_ModeSelection;
};

//____________________________________________________________________________
//
class CEyetwitchCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CEyetwitchCard);

protected:
	bool BeforeLearn(CAbilityAction* pAction);

	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//
class CLeechFanaticCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLeechFanaticCard);

protected:
	CDuringYourTurnSupport m_DuringYourTurn;
};

//____________________________________________________________________________
//
class CMageHunterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMageHunterCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeLoseLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CNoviceDissectorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CNoviceDissectorCard);

protected:
	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class COriqLoremageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COriqLoremageCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPromisingDuskmageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPromisingDuskmageCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool BeforeDraw(CAbilityAction* pAction);

	int m_nCounters;	// its +1/+1 counters (the engine removes them before the dies event)
};

//____________________________________________________________________________
//
class CSedgemoorWitchCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSedgemoorWitchCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CSpecterOfTheFensCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSpecterOfTheFensCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTenuredInkcasterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CTenuredInkcasterCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
	bool SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const;
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CUnwillingIngredientCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CUnwillingIngredientCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);

	CCardFilter m_ThisCardFilter;
};

//____________________________________________________________________________
//
class CValentinDeanOfTheVeinCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CValentinDeanOfTheVeinCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeToken(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CLisetteDeanOfTheRootCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CLisetteDeanOfTheRootCard);

protected:
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeCounters(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// Blue creatures

class CArchmageEmeritusCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CArchmageEmeritusCard);

protected:
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBurrogBefuddlerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBurrogBefuddlerCard);

protected:
	bool BeforeShrink(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDreamStrixCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CDreamStrixCard);

protected:
	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pByPlayer) const;
	bool BeforeSacrifice(CAbilityAction* pAction);
	bool BeforeLearn(CAbilityAction* pAction);

	CLearnSupport m_Learn;
};

//____________________________________________________________________________
//
class CFrostTricksterCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CFrostTricksterCard);

protected:
	bool BeforeTap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJadziOracleOfArcaviosCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CJadziOracleOfArcaviosCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeReveal(CAbilityAction* pAction);
	bool BeforeJourney(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CJourneyToTheOracleCard : public CCard
{
	DECLARE_CARD_CSTOR(CJourneyToTheOracleCard);
};

//____________________________________________________________________________
//
class CKelpieGuideCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKelpieGuideCard);

protected:
	BOOL ControlsEightLands(BOOL bIncludeTricks);
};

//____________________________________________________________________________
//
class CSoothsayerAdeptCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSoothsayerAdeptCard);

protected:
	bool BeforeLoot(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSymmetrySageCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSymmetrySageCard);

protected:
	bool BeforeBasePower(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CTorrentSculptorCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CTorrentSculptorCard);

protected:
	bool SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeExile(CAbilityAction* pAction);
	bool BeforeSonata(CAbilityAction* pAction);

	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CFlamethrowerSonataCard : public CCard
{
	DECLARE_CARD_CSTOR(CFlamethrowerSonataCard);
};

//____________________________________________________________________________
//
class CUvildaDeanOfPerfectionCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CUvildaDeanOfPerfectionCard);
};

//____________________________________________________________________________
//
class CNassariDeanOfExpressionCard : public CMdfcBackFaceCreatureCard
{
	DECLARE_CARD_CSTOR(CNassariDeanOfExpressionCard);
};

//____________________________________________________________________________
//
class CVortexRunnerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVortexRunnerCard);
};

//____________________________________________________________________________
//
class CWaterfallAerialistCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CWaterfallAerialistCard);

protected:
	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CWormholeSerpentCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWormholeSerpentCard);
};

//____________________________________________________________________________
//
// Multicolored and colorless creatures

class CBeledrosWitherbloomCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CBeledrosWitherbloomCard);

protected:
	bool BeforeToken(CAbilityAction* pAction);
	bool BeforeUntap(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBiblioplexAssistantCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBiblioplexAssistantCard);

protected:
	bool BeforeTop(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBiomathematicianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBiomathematicianCard);

protected:
	bool BeforeFractal(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CBladeHistorianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBladeHistorianCard);
};

//____________________________________________________________________________
//
class CBloodResearcherCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CBloodResearcherCard);

protected:
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCampusGuideCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCampusGuideCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CCodieVociferousCodexCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCodieVociferousCodexCard);

protected:
	CCardFilter m_PermanentCardFilter;
};

//____________________________________________________________________________
//
class CCogworkArchivistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CCogworkArchivistCard);

protected:
	bool BeforeBottom(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDaemogothTitanCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDaemogothTitanCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDaemogothWoeEaterCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDaemogothWoeEaterCard);

protected:
	bool BeforeSacrifice(CAbilityAction* pAction);
	bool SetSacrificedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeEffects(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CDinaSoulSteeperCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CDinaSoulSteeperCard);

protected:
	bool SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		const CPlayer* pPlayer, Life nFromLife, Life nToLife) const;
	bool BeforeDrain(CAbilityAction* pAction);
	bool BeforePump(CAbilityAction* pAction);

	CCardFilter m_OtherCreatureFilter;
};

//____________________________________________________________________________
//
class CElementalExpressionistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CElementalExpressionistCard);

protected:
	bool BeforeMark(CAbilityAction* pAction);
	bool SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeExile(CAbilityAction* pAction);

	mutable std::vector<CCard*> m_Marked;	// the creatures that gained the abilities during the turn m_nTurn
	mutable int m_nTurn;
};

//____________________________________________________________________________
//
class CExtusOriqOverlordCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CExtusOriqOverlordCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
	bool BeforeAvatar(CAbilityAction* pAction);

	CCardFilter m_CreatureFilter;
};

//____________________________________________________________________________
//
class CAwakenTheBloodAvatarCard : public CCard
{
	DECLARE_CARD_CSTOR(CAwakenTheBloodAvatarCard);
};

//____________________________________________________________________________
//
class CGalazethPrismariCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CGalazethPrismariCard);

protected:
	bool BeforeTreasure(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CHofriGhostforgeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CHofriGhostforgeCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCopy(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CKillianInkDuelistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CKillianInkDuelistCard);
};

//____________________________________________________________________________
//
class CLoreholdApprenticeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLoreholdApprenticeCard);
};

//____________________________________________________________________________
//
class CLoreholdPledgemageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CLoreholdPledgemageCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMaelstromMuseCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CMaelstromMuseCard);
};

//____________________________________________________________________________
//
class CManifestationSageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CManifestationSageCard);

protected:
	bool BeforeFractal(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CMolderingKarokCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CMolderingKarokCard);
};

//____________________________________________________________________________
//
class CNeedlethornDrakeCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CNeedlethornDrakeCard);
};

//____________________________________________________________________________
//
class COggyarBattleSeerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(COggyarBattleSeerCard);

protected:
	bool BeforeScry(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class COwlinShieldmageCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(COwlinShieldmageCard);

protected:
	CWardSupport m_Ward;
};

//____________________________________________________________________________
//
class CPrismariApprenticeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPrismariApprenticeCard);

protected:
	bool SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeUnblockable(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CPrismariPledgemageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CPrismariPledgemageCard);

protected:
	bool BeforeAttack(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CQuandrixApprenticeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CQuandrixApprenticeCard);

protected:
	bool BeforeLook(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CQuandrixCultivatorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CQuandrixCultivatorCard);

protected:
	bool BeforeSearch(CAbilityAction* pAction);

	CCardFilter m_LandFilter;
};

//____________________________________________________________________________
//
class CQuandrixPledgemageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CQuandrixPledgemageCard);

protected:
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CQuintoriusFieldHistorianCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CQuintoriusFieldHistorianCard);

protected:
	bool SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeToken(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nStackSize;
	mutable int m_nTopActionID;
	mutable int m_nNode;
};

//____________________________________________________________________________
//
class CRadiantScrollwielderCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRadiantScrollwielderCard);
};

//____________________________________________________________________________
//
class CReflectiveGolemCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CReflectiveGolemCard);

protected:
	bool SetCopyContext(CTriggeredCopyCastAbility1::TriggerContextType& triggerContext, CCard* pCard) const;
};

//____________________________________________________________________________
//
class CRelicSlothCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRelicSlothCard);
};

//____________________________________________________________________________
//
class CReturnedPastcallerCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CReturnedPastcallerCard);

protected:
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CRoothaMercurialArtistCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CRoothaMercurialArtistCard);
};

//____________________________________________________________________________
//
class CShadewingLaureateCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CShadewingLaureateCard);

protected:
	bool SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeCounter(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CShadrixSilverquillCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CShadrixSilverquillCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnModesSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	void ApplyMode(int nMode, CPlayer* pPlayer);

	CSelectionSupport m_ModeSelection;
};

//____________________________________________________________________________
//
class CSilverquillApprenticeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSilverquillApprenticeCard);

protected:
	bool BeforePump(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CSilverquillPledgemageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSilverquillPledgemageCard);

protected:
	bool BeforeChoose(CAbilityAction* pAction);
	void OnKeywordSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CSelectionSupport m_KeywordSelection;
};

//____________________________________________________________________________
//
class CSilverquillSilencerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSilverquillSilencerCard);
};

//____________________________________________________________________________
//
class CSpectacleMageCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CSpectacleMageCard);
};

//____________________________________________________________________________
//
class CSpitefulSquadCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CSpitefulSquadCard);

protected:
	bool SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value);
	bool BeforeCounters(CAbilityAction* pAction);

	int m_nCounters;
};

//____________________________________________________________________________
//
class CStoneboundMentorCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CStoneboundMentorCard);

protected:
	bool SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	bool BeforeScry(CAbilityAction* pAction);

	mutable int m_nTurn;
	mutable int m_nStackSize;
	mutable int m_nTopActionID;
	mutable int m_nNode;
};

//____________________________________________________________________________
//
class CTanazirQuandrixCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CTanazirQuandrixCard);

protected:
	bool BeforeDouble(CAbilityAction* pAction);
	bool BeforeBase(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CVelomachusLoreholdCard : public CFlyingCreatureCard
{
	DECLARE_CARD_CSTOR(CVelomachusLoreholdCard);
};

//____________________________________________________________________________
//
class CVenerableWarsingerCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CVenerableWarsingerCard);

protected:
	bool SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const;
	bool BeforeReturn(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWanderingArchaicCard : public TModalDoubleFacedCard<CCreatureCard>
{
	DECLARE_CARD_CSTOR(CWanderingArchaicCard);

protected:
	bool SetCopyContext(CTriggeredCopyCastAbility1::TriggerContextType& triggerContext, CCard* pCard) const;
	bool BeforeExplore(CAbilityAction* pAction);

	CCardFilter m_ExploreFilter;
};

//____________________________________________________________________________
//
class CExploreTheVastlandsCard : public CCard
{
	DECLARE_CARD_CSTOR(CExploreTheVastlandsCard);
};

//____________________________________________________________________________
//
class CWitherbloomApprenticeCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWitherbloomApprenticeCard);

protected:
	bool BeforeDrain(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CWitherbloomPledgemageCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CWitherbloomPledgemageCard);

protected:
	bool BeforeLife(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
class CZimoneQuandrixProdigyCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CZimoneQuandrixProdigyCard);

protected:
	bool BeforeLand(CAbilityAction* pAction);
	bool BeforeDraw(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
// Colorless creatures

class CExcavatedWallCard : public CCreatureCard
{
	DECLARE_CARD_CSTOR(CExcavatedWallCard);

protected:
	bool BeforeMill(CAbilityAction* pAction);
};

//____________________________________________________________________________
//
