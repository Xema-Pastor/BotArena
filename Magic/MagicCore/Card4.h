#pragma once
#include <utility>	// std::forward (TModalDoubleFacedCard)

//____________________________________________________________________________
//
class CORE_EXPORT CPlaneswalkerCard : public CInPlaySpellCard
{
	friend class CPlaneswalkerTrait;

protected:
	CPlaneswalkerCard(CGame* pGame, LPCTSTR strCardName, UINT uID,
					  LPCTSTR strCostText, 
					  const PlaneswalkerType& subtype, int nLoyaltyCounter,
					  CardType cardType = CardType::Planeswalker, 
					  AbilityType abilityType = AbilityType::Creature,
					  LPCTSTR strLoyaltyCounter = LOYALTY_COUNTER);	// (a battle: DEFENSE_COUNTER)
	virtual ~CPlaneswalkerCard();

public:
	const PlaneswalkerType& GetSubtype() const;

	Counter* GetLoyaltyCounter();
	const Counter* GetLoyaltyCounter() const;
	// The defending player when it is attacked (its controller; the protector of a battle, rule 310.8d)
	virtual CPlayer* GetDefendingPlayer() const { return GetController(); }
	BOOL GetTurnAbilityUsed() const {return m_bTurnAbilityUsed;}

	OVERRIDE(void, AddAbility)(CAbility* pAbility);

	OVERRIDE(int, GetScore)() const;

	OVERRIDE(void, Move)(CZone* pToZone,
					     const CPlayer* pByPlayer,	// Card moved by this player (NULL if not applicable)
						 MoveType moveType,
						 CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);

	OVERRIDE(void, ResetTurnPropertiesNoFlag)();
	OVERRIDE(void, ResetTurnProperties)();

protected:
	BOOL CanPlay(BOOL bIncludeTricks);

	PlaneswalkerType		m_Subtype;
	Counter*				m_pLoyaltyCounter;
	int						m_nLoyaltyCounter;
	BOOL_					m_bTurnAbilityUsed;
};

//____________________________________________________________________________
//
// Battles (rule 310): Battle - Siege. A battle is a planeswalker for the engine (it's attacked and it's dealt damage as a planeswalker)
// with defense counters instead of loyalty counters and no loyalty abilities. The card class derives from CBattleCard and calls its
// constructor with the defense (and CardType::Null for a battle without battle type):
//	: CBattleCard(pGame, _T("Invasion of X"), nID, _T("2") RED_MANA_TEXT, 4)
// - The protector is chosen as it enters the battlefield and checked as a state-based action: an opponent of its controller for a
//   Siege, its controller for a battle without battle type. GetProtector().
// - It's attacked by the creatures of the players the protector defends against (a Siege, by its own controller).
// - With defense 0 a battle goes to its owner's graveyard; a Siege calls OnSiegeDefeated() (by default, it's exiled: a set with Sieges
//   overrides it to cast or put onto the battlefield their back face), without the stack.
class CORE_EXPORT CBattleCard : public CPlaneswalkerCard
{
protected:
	CBattleCard(CGame* pGame, LPCTSTR strCardName, UINT uID, LPCTSTR strCostText, int nDefense, CardType battleType = CardType::Siege);

public:
	int GetDefense() const;
	BOOL IsSiege() const;

	CPlayer* GetProtector() const;
	void SetProtector(const CPlayer* pPlayer);
	BOOL CanBeProtectedBy(const CPlayer* pPlayer) const;
	void CheckProtector();		// rule 310.10 (a state-based action)

	// Siege (rule 310.11b): "When the last defense counter is removed from this permanent, exile it, then you may cast it transformed
	// without paying its mana cost."
	virtual void OnSiegeDefeated();

	OVERRIDE(CPlayer*, GetDefendingPlayer)() const;

	OVERRIDE(void, AddAbility)(CAbility* pAbility);

	OVERRIDE(void, Move)(CZone* pToZone,
					     const CPlayer* pByPlayer,
						 MoveType moveType,
						 CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);

protected:
	int_ m_nProtector;	// the index of the protector (-1: none)
};

//____________________________________________________________________________
//
class CORE_EXPORT CDoubleFacedPlaneswalkerCard : public CPlaneswalkerCard
{
protected:
	CDoubleFacedPlaneswalkerCard(CGame* pGame, LPCTSTR strCardName, UINT uID, LPCTSTR strCostText, const PlaneswalkerType& subtype, int nLoyaltyCounter,
								LPCTSTR nFlipCardName);	

public:
	void Transform();
	BOOL CanPlaySecondFace(BOOL bIncludeTricks) const;
	BOOL CanPlayFirstFace(BOOL bIncludeTricks) const;

	void AddCardModifier(CCardModifier* pModifier) { m_CardModifiers.Add(pModifier); }

	CCardModifiers		GetCardModifiers()  {return m_CardModifiers;}

	OVERRIDE (DWORD, GetConvertedManaCost)() const;
	OVERRIDE (DWORD, GetManaCost)(CManaCostBase::Color manaCost, BOOL bMax = TRUE);
	OVERRIDE (void, Move)(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);

protected:
	LPCTSTR m_strFlipCardName;

	CCardModifiers m_CardModifiers;

private:
	friend CFaceTransformModifier;
	friend CGraveyardFaceTransformModifier;
	friend class CDayNightSupport;
	void FirstFace();
	void SecondFace();

	int_ p_type;

	OVERRIDE (CString, GetCardName)(BOOL bIncludeDetails = TRUE) const;
	OVERRIDE (CString, GetPrintedCardName)() const;
	OVERRIDE (CString, GetSecondPrintedCardName)() const;
};

//____________________________________________________________________________
//
// Creatures that transform into a planeswalker (Magic Origins, Core Set 2019: "Exile <this>, then return it to the
// battlefield transformed under its owner's control"). A creature card can't become a CPlaneswalkerCard, so the
// planeswalker face is another object, linked to the exiled creature card (as Meld): the card of the back face
// (a CTransformedPlaneswalkerCard, with its own .rc entry, right after the front face's one) is created when the
// creature transforms. While the planeswalker is on the battlefield the creature card waits in exile; when the
// planeswalker leaves the battlefield, the creature card goes to that zone instead and the planeswalker object is
// put away in the _Tokens zone. Outside the battlefield the card is always the front face, as the rules say.
class CTransformedPlaneswalkerCard;

class CORE_EXPORT CPlaneswalkerTransformCreatureCard : public CCreatureCard
{
protected:
	CPlaneswalkerTransformCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType,
									   UINT uID, LPCTSTR strCostText, Power nPower, Life nToughness, LPCTSTR strBackName);

public:
	// Exiles this creature and returns it to the battlefield transformed under its owner's control. Returns the
	// planeswalker, or NULL if the creature wasn't on the battlefield or couldn't be exiled.
	CTransformedPlaneswalkerCard* ExileAndReturnTransformed(const CPlayer* pByPlayer);

	LPCTSTR GetBackName() const { return m_strBackName; }

protected:
	LPCTSTR m_strBackName;
};

class CORE_EXPORT CTransformedPlaneswalkerCard : public CPlaneswalkerCard
{
protected:
	CTransformedPlaneswalkerCard(CGame* pGame, LPCTSTR strCardName, UINT uID, const PlaneswalkerType& subtype, int nLoyaltyCounter,
								 CardType colors);

public:
	void SetFrontFace(CCard* pFrontFace) { m_pFrontFace = pFrontFace; }
	CCard* GetFrontFace() const { return m_pFrontFace; }
	// The mana value of a modal double-faced planeswalker is its own (the back face's), not the front face's (rule 712.8)
	void SetManaValue(int nManaValue) { m_nManaValue = nManaValue; }

	OVERRIDE (DWORD, GetConvertedManaCost)() const;
	OVERRIDE (void, Move)(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);

protected:
	BOOL CanCast(BOOL bIncludeTricks) { return FALSE; }	// the back face is never cast (it only exists on the battlefield)

	CCard* m_pFrontFace;	// the creature card in exile, NULL once the planeswalker has left the battlefield
	int m_nManaValue;		// -1: the front face's mana value (transforming cards)
};

//____________________________________________________________________________
//
// The creature back face of a modal double-faced card whose front face is a creature with other characteristics (Strixhaven's
// Deans: Kianne, Dean of Substance // Imbraham, Dean of Theory) or another kind of card: it enters the battlefield as another
// object, as a planeswalker back face (see CModalDoubleFacedFaces::SetSeparateBackFace). It has its own .rc entry (the next ID
// after the front face's) and is never cast; when it leaves the battlefield, the card goes to that zone.
class CORE_EXPORT CMdfcBackFaceCreatureCard : public CCreatureCard
{
protected:
	CMdfcBackFaceCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
							  Power nPower, Life nToughness, CardType colors);

public:
	void SetFrontFace(CCard* pFrontFace) { m_pFrontFace = pFrontFace; }
	CCard* GetFrontFace() const { return m_pFrontFace; }
	void SetManaValue(int nManaValue) { m_nManaValue = nManaValue; }

	OVERRIDE (DWORD, GetConvertedManaCost)() const;
	OVERRIDE (void, Move)(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);

protected:
	BOOL CanCast(BOOL bIncludeTricks) { return FALSE; }	// the back face is never cast from this object

	CCard* m_pFrontFace;	// the card in exile, NULL once the creature has left the battlefield
	int m_nManaValue;
};

//____________________________________________________________________________
//
// Adventure (Throne of Eldraine, rule 715): an adventurer card can be cast normally or as its Adventure (an instant or
// sorcery with its own name, cost and effect). The card has a CAdventureSupport member and:
//   - creates its Adventure spell (any CSpell, with its cost and effect) and calls SetAdventureSpell: the Adventure is
//     cast only from the hand and, if it resolves, the card is exiled instead of going to the graveyard (if it's
//     countered, it goes to the graveyard);
//   - calls AddCastFromExileSpell with the normal mana cost: while the card is exiled after its Adventure, its owner may
//     cast it normally from exile (not as an Adventure). Exiled by any other way, it can't be cast.
// Find(card) says whether a card "has an Adventure" (Edgewall Innkeeper, Lonesome Unicorn...), and IsAdventureSpell
// whether a spell on the stack is an Adventure (its ability name is ADVENTURE_ABILITY_NAME).
// Limitation: while the Adventure is on the stack the card keeps its normal characteristics (types, colors, mana value).
// Important: the resolution callback of the Adventure spell must return true (use CTargetSpell or CGenericSpell, with
// the effect in the callback). A callback that returns false makes the resolution fail (CAbility::Resolve), and the card
// would go to the graveyard instead of exile. With true, CTargetSpell::ResolveImpl fails only if every target is illegal.
#define ADVENTURE_ABILITY_NAME	_T("Adventure")

class CORE_EXPORT CAdventureSupport
{
public:
	CAdventureSupport(CCard* pCard);
	virtual ~CAdventureSupport();

	// The Adventure support of a card (NULL if the card doesn't have an Adventure)
	static CAdventureSupport* Find(const CCard* pCard);
	// Is the ability an Adventure spell?
	static BOOL IsAdventureSpell(const CAbility* pAbility);

	// The card's Adventure spell (strName: the Adventure's name, for the ability text)
	void SetAdventureSpell(CSpell* pSpell, LPCTSTR strName);
	// The spell that casts the card normally from exile after its Adventure; returns it
	CSpell* AddCastFromExileSpell(LPCTSTR strManaCost);

	// Is the card exiled after its Adventure (so it can be cast from exile)?
	BOOL IsOnAdventure() const;
	LPCTSTR GetAdventureName() const { return m_strName; }

protected:
	BOOL CanCastFromExile(BOOL bIncludeTricks);
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	void OnAdventureResolved(const CAbilityAction* pAction, BOOL bResult);

	CCard* m_pCard;
	CString m_strName;
	BOOL_ m_bOnAdventure;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
	ListenerPtr<ResolutionCompletedEventSource::Listener> m_cpRListener;
};

//____________________________________________________________________________
//
// Predefined tokens (rule 111.10), in Tokens2. Their artifact or enchantment type is a CardType flag (CardType::Food,
// CardType::Treasure...), with the predefined filters "Foods", "Treasures"... "Sacrifice a Food" refers to any Food
// artifact (a token or a card such as Gingerbrute, Artifact Creature - Food Golem), so the filters use the CardType flag,
// never the name. The Treasure (55102, TREASURE_TOKEN_NAME in the module helpers) and the Clue (CLUE_TOKEN_NAME, Card3.h)
// already existed.
// Incubator (a double-faced token, March of the Machine): see CIncubateSupport.
// Not created yet: Junk (play the exiled card this turn) and the Roles (Aura tokens).
#define FOOD_TOKEN_NAME			_T("Food")
#define FOOD_TOKEN_ID			55140
#define GOLD_TOKEN_NAME			_T("Gold")
#define GOLD_TOKEN_ID			55141
#define BLOOD_TOKEN_NAME		_T("Blood")
#define BLOOD_TOKEN_ID			55142
#define POWERSTONE_TOKEN_NAME	_T("Powerstone")
#define POWERSTONE_TOKEN_ID		55143
#define MAP_TOKEN_NAME			_T("Map")
#define MAP_TOKEN_ID			55144
#define LANDER_TOKEN_NAME		_T("Lander")
#define LANDER_TOKEN_ID			55145
#define SHARD_TOKEN_NAME		_T("Shard")
#define SHARD_TOKEN_ID			55146
#define WALKER_TOKEN_NAME		_T("Walker")
#define WALKER_TOKEN_ID			55147
#define INCUBATOR_TOKEN_NAME	_T("Incubator")
#define INCUBATOR_TOKEN_ID		55271
#define INCUBATOR_BACK_FACE_NAME	_T("Phyrexian Token")

//____________________________________________________________________________
//
// Escape (Theros Beyond Death, rule 702.138): "Escape - [cost], Exile N other cards from your graveyard" lets the
// owner cast the card from their graveyard paying that cost instead of its mana cost. The card has a CEscapeSupport member
// (initialized with the card) and:
//   - a permanent card calls AddEscapeSpell(mana cost, N): a copy of its spell, castable only from the graveyard;
//   - an instant or sorcery (or any card whose spell has targets or a callback) builds its escape spell and calls
//     SetEscapeSpell(spell, N) before AddSpell.
// The escape spell is castable only from the graveyard, isn't the main spell, has the additional cost "exile N other
// cards from your graveyard" and the ability name ESCAPE_ABILITY_NAME. An escaped instant or sorcery goes back to the
// graveyard (escape doesn't exile it, unlike Flashback).
// IsEscaped() says whether the permanent escaped (rule 702.138b): it's set when the card moves from its graveyard to the
// stack as a cast (only the escape spell can be cast from the graveyard) and it's kept while the permanent stays on the
// battlefield. The flag is already set when the card enters, before its "enters" triggers check their context (the
// support listens to the card's moves before the card's own abilities), so "When it enters, sacrifice it unless it
// escaped" (Kroxa, Uro) and "When it enters this way" (Pharika's Spawn) check IsEscaped() in their context function.
// SetEscapeCounters(n): "This permanent escapes with N +1/+1 counters on it."
#define ESCAPE_ABILITY_NAME		_T("Escape")

class CORE_EXPORT CEscapeSupport
{
public:
	CEscapeSupport(CCard* pCard);
	virtual ~CEscapeSupport();

	// The Escape support of a card (NULL if the card doesn't have escape)
	static CEscapeSupport* Find(const CCard* pCard);
	// Is the ability an escape spell?
	static BOOL IsEscapeSpell(const CAbility* pAbility);

	// The card's escape spell (built by the card, before AddSpell); nExile: the other cards to exile from the graveyard
	void SetEscapeSpell(CSpell* pSpell, int nExile);
	// A copy of the card's spell with the escape mana cost (permanents); returns it
	CSpell* AddEscapeSpell(LPCTSTR strManaCost, int nExile);
	// "This permanent escapes with N +1/+1 counters on it."
	void SetEscapeCounters(int nCounters) { m_nEscapeCounters = nCounters; }

	// Did the permanent (or the spell on the stack) escape?
	BOOL IsEscaped() const;

protected:
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CCard* m_pCard;
	CCardFilter m_OtherCardsFilter;
	int m_nEscapeCounters;
	BOOL_ m_bCastFromGraveyard;	// the card was cast from its graveyard (it's on the stack)
	BOOL_ m_bEscaped;				// the permanent escaped (it's on the battlefield)
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
// Theros Gods: "Indestructible. As long as your devotion to <color> (or to <color> and <color>) is less than N, <God>
// isn't a creature." The God card is a legendary enchantment (CInPlaySpellCard with CardType::GlobalEnchantment |
// CardType::Legendary) with indestructible, and has a CDevotionGodSupport member:
//     m_God(this, N, _T("Thassa, Deep-Dwelling (God)"), 64xxx, CManaCost::Color::Blue)   (+ m_God.SetSecondColor(...))
// While its controller's devotion is N or more, the God is also a creature: the IsAlsoA token of ATokens (its power,
// toughness, creature type God, colors and indestructible), as the Vehicles and Gideon Blackblade; when the devotion
// drops, the token is removed. The devotion is checked when the God enters and whenever a permanent enters or leaves
// the battlefield (triggers without the stack).
// Limitation: outside the battlefield the card isn't a creature card (as Gideon Blackblade); a change of control of
// another permanent doesn't update the devotion until a permanent enters or leaves.
class CORE_EXPORT CDevotionGodSupport
{
public:
	CDevotionGodSupport(CCard* pCard, int nRequired, LPCTSTR strCreatureToken, UINT uCreatureTokenID, CManaCost::Color color);
	virtual ~CDevotionGodSupport();

	// "devotion to <color> and <color>"
	void SetSecondColor(CManaCost::Color color) { m_Color2 = color; m_bTwoColors = TRUE; }

	// The controller's devotion to the God's color(s)
	int GetDevotion() const;
	// Is the God a creature now?
	BOOL IsCreature() const { return m_apAnimate.get() != NULL; }
	// Checks the devotion and adds or removes the creature
	void Update() const;

protected:
	bool SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);
	void RemoveCreature() const;

	CCard* m_pCard;
	int m_nRequired;
	CString m_strCreatureToken;
	UINT m_uCreatureTokenID;
	CManaCost::Color m_Color1;
	CManaCost::Color m_Color2;
	BOOL m_bTwoColors;
	mutable std::auto_ptr<CCardIsAlsoAModifier> m_apAnimate;	// the creature, while the devotion is enough
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
// Modal double-faced cards (Zendikar Rising, Kaldheim, Strixhaven; rule 712): the player chooses which face to cast or play.
// One card object: in every zone but the stack and the battlefield the card has only the characteristics of its front face
// (rule 712.8). The card class derives from TModalDoubleFacedCard<base of the front face> (CCard for an instant or sorcery,
// CCreatureCard, CInPlaySpellCard, CNonbasicLandCard...), which gives it the name, mana value and second-face display of the
// back face while the back face is up.
// - The back face up: the orientation is SecondFace and a card type modifier replaces the whole type with the back face's
//   type (CardType::_All mask; colors included). It goes back to the front face when the card moves to any zone other than
//   the stack, the battlefield or the phased-out zone.
// - A land back face (Zendikar Rising): AddBackFaceLand(bTapped, nLifeCost) adds a land-play ability (CBackFaceLandAbility, as
//   Dryad Arbor's CLandAbility) that turns the card to its back face just before it enters the battlefield. It counts as the
//   land play of the turn. bTapped: it's tapped as it enters; nLifeCost: the life paid for the "untapped" version.
// - A spell back face (Kaldheim, Strixhaven): SetBackFaceSpell(pSpell) for a spell of the card built with the back face's cost
//   and effect; Stack.cpp turns the card to its back face as it's put onto the stack (MDFC_BACK_FACE_ABILITY_NAME), so it has
//   the back face's characteristics on the stack; a permanent back face enters the battlefield that way.
// - The abilities of each face work only with that face up: SetFace(pAbility, bFrontFace) (a CPlayableIfTrait, as Ixalan's
//   transforming cards); triggered abilities check IsBackFaceUp() in their context functions. AddBackFaceManaAbility adds a
//   "{T}: Add <mana>" of the back face.
// - A creature or planeswalker face needs the card class of that kind (CCreatureCard, CPlaneswalkerCard). A creature front face
//   with a planeswalker back face (Valki, God of Lies // Tibalt, Cosmic Impostor) calls SetPlaneswalkerBackFace(): when the back
//   face would enter the battlefield, the card waits in exile and the planeswalker is another object, the card of the back
//   face's .rc entry (a CTransformedPlaneswalkerCard, as CPlaneswalkerTransformCreatureCard), with the back face's mana value;
//   when the planeswalker leaves the battlefield, the card goes to that zone. SetSeparateBackFace() is the same for any back
//   face that the front face's class can't represent (Strixhaven): a creature with other characteristics (the Deans, back face
//   class CMdfcBackFaceCreatureCard) or a planeswalker front face with a planeswalker back face (Rowan // Will). The front
//   face's base class can be CPlaneswalkerCard.
#define MDFC_BACK_FACE_ABILITY_NAME	_T("Back Face")

class CORE_EXPORT CModalDoubleFacedFaces
{
public:
	CModalDoubleFacedFaces(CCard* pCard, LPCTSTR strBackName, CardType backType, int nBackManaValue);
	virtual ~CModalDoubleFacedFaces();

	// The modal double-faced support of a card (NULL if it isn't a modal double-faced card)
	static CModalDoubleFacedFaces* Find(const CCard* pCard);

	BOOL IsBackFaceUp() const;
	LPCTSTR GetBackFaceName() const { return m_strBackName; }
	int GetBackFaceManaValue() const { return m_nBackManaValue; }

	void TurnToBackFace();
	void TurnToFrontFace();

	BOOL CanPlayFrontFace(BOOL bIncludeTricks);
	BOOL CanPlayBackFace(BOOL bIncludeTricks);
	void SetFace(CAbility* pAbility, BOOL bFrontFace);

	// "Play the back face as a land" (returns the ability)
	CAbility* AddBackFaceLand(BOOL bTapped, int nLifeCost = 0);
	// "{T}: Add <mana>" of the back face
	CAbility* AddBackFaceManaAbility(LPCTSTR strMana);
	// A spell that casts the back face (the card is turned to its back face on the stack)
	void SetBackFaceSpell(CSpell* pSpell);
	// The back face enters the battlefield as another object, the card of the next .rc entry: a CTransformedPlaneswalkerCard
	// (Valki // Tibalt, Mila // Lukka, Rowan // Will) or a CMdfcBackFaceCreatureCard (the Deans of Strixhaven)
	void SetSeparateBackFace() { m_bSeparateBack = TRUE; }
	void SetPlaneswalkerBackFace() { m_bSeparateBack = TRUE; }

	// Called by TModalDoubleFacedCard::Move: if a separate back face is entering the battlefield, the card goes to exile and
	// the back face object enters instead (returns TRUE); otherwise returns FALSE
	BOOL EnterAsBackFaceObject(CZone* pToZone, const CPlayer* pByPlayer);

protected:
	void OnMdfcZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CCard* m_pMdfcCard;
	CString m_strBackName;
	int m_nBackManaValue;
	BOOL m_bSeparateBack;
	CCardModifiers m_BackModifiers;
	BOOL_ m_bBackFaceUp;
	ListenerPtr<CardMovementEventSource::Listener> m_cpMdfcListener;
};

//____________________________________________________________________________
//
// The land-play ability of a land back face (see CModalDoubleFacedFaces::AddBackFaceLand)
class CORE_EXPORT CBackFaceLandAbility : public CLandAbility
{
	DEFINE_CREATE_TO_CPTR_ONLY;

protected:
	CBackFaceLandAbility(CCard* pCard, BOOL bTapped, int nLifeCost);
	virtual ~CBackFaceLandAbility() {}

public:
	virtual BOOL IsPlayable(BOOL bIncludeTricks, BOOL bAssumeSufficientMana) const;

protected:
	virtual BOOL ResolveImpl(const CAbilityAction* pAction);

	BOOL m_bTapped;
	int m_nLifeCost;
};

//____________________________________________________________________________
//
// The card class of a modal double-faced card: TModalDoubleFacedCard<base of the front face>. The constructor takes the back
// face's name, type and mana value, followed by the arguments of the base class constructor, e.g.
//	CAkoumWarriorCard::CAkoumWarriorCard(CGame* pGame, UINT nID)
//		: TModalDoubleFacedCard<CCreatureCard>(_T("Akoum Teeth"), CardType::NonbasicLand, 0,
//			pGame, _T("Akoum Warrior"), CardType::Creature, CREATURE_TYPE2(Minotaur, Warrior), nID,
//			_T("5") RED_MANA_TEXT, Power(4), Life(5))
// The back face has its own .rc entry (the next ID) and a display-only card class, so that it can be shown.
template <class BaseCard>
class TModalDoubleFacedCard : public BaseCard, public CModalDoubleFacedFaces
{
protected:
	template <typename... Args>
	TModalDoubleFacedCard(LPCTSTR strBackName, CardType backType, int nBackManaValue, Args&&... args)
		: BaseCard(std::forward<Args>(args)...)
		, CModalDoubleFacedFaces(this, strBackName, backType, nBackManaValue)
	{
		this->SetDoubleNamed(TRUE);
	}

public:
	virtual CString GetPrintedCardName() const
	{
		if (IsBackFaceUp())
			return CString(GetBackFaceName());
		return BaseCard::GetPrintedCardName();
	}

	virtual CString GetSecondPrintedCardName() const
	{
		return CString(GetBackFaceName());
	}

	virtual CString GetCardName(BOOL bIncludeDetails = TRUE) const
	{
		if (IsBackFaceUp())
			return CString(GetBackFaceName()) + BaseCard::GetCardName(bIncludeDetails).Mid(this->GetOriginalPrintedCardName().GetLength());
		return BaseCard::GetCardName(bIncludeDetails);
	}

	virtual DWORD GetConvertedManaCost() const
	{
		if (IsBackFaceUp())
			return (DWORD)GetBackFaceManaValue();
		return BaseCard::GetConvertedManaCost();
	}

	virtual DWORD GetManaCost(CManaCostBase::Color manaCost, BOOL bMax = TRUE)
	{
		if (IsBackFaceUp())
			return 0;
		return BaseCard::GetManaCost(manaCost, bMax);
	}

	virtual void Move(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement = CardPlacement::Top,
		BOOL can_dredge = TRUE)
	{
		// A separate back face enters the battlefield as another object (see SetSeparateBackFace)
		if (EnterAsBackFaceObject(pToZone, pByPlayer))
			return;
		BaseCard::Move(pToZone, pByPlayer, moveType, cardPlacement, can_dredge);
	}
};

//____________________________________________________________________________
//
// Foretell (Kaldheim, rule 702.143): "During your turn, you may pay {2} and exile this card from your hand face down. Cast it on a
// later turn for its foretell cost." The card has a CForetellSupport member (initialized with the card) and:
//   - a permanent card calls AddForetoldSpell(foretell cost): a copy of its spell, castable only from exile after it was foretold;
//   - an instant or sorcery (or any card whose spell has targets or a callback) builds its foretold spell (the foretell cost)
//     and calls SetForetoldSpell(spell) before AddSpell.
// Either call also adds the foretell ability: an activated ability ({2}) playable only from the hand during its owner's turn
// (FORETELL_ABILITY_NAME), that exiles the card and marks it as foretold. The foretold spell (FORETOLD_ABILITY_NAME) can be cast
// only from exile, on a later turn, while the card is still foretold.
// IsForetold() says whether the spell on the stack (or the permanent it became) was foretold ("If this spell was foretold":
// Poison the Cup, Haunting Voyage, Starnheim Unleashed). CountForetold(player): "each foretold card you own in exile" (Alrund,
// Niko Defies Destiny). Foretelling fires FORETELL_TRIGGER_ID on the card ("Whenever you foretell a card": a CSpecialTrigger
// with SetTriggerIndex, as "whenever you exert").
// Limitations: foretelling uses the stack (it's a special action in the rules) and the card isn't face down in exile; cards
// can't give foretell to other cards (Dream Devourer).
#define FORETELL_ABILITY_NAME	_T("Foretell")
#define FORETOLD_ABILITY_NAME	_T("Foretold")
#define FORETELL_TRIGGER_ID		60360

class CORE_EXPORT CForetellSupport
{
public:
	CForetellSupport(CCard* pCard);
	virtual ~CForetellSupport();

	// The Foretell support of a card (NULL if the card doesn't have foretell)
	static CForetellSupport* Find(const CCard* pCard);
	// Is the ability a foretold spell (cast from exile for its foretell cost)?
	static BOOL IsForetoldSpell(const CAbility* pAbility);
	// The number of foretold cards pPlayer owns in exile
	static int CountForetold(const CPlayer* pPlayer);

	// The card's foretold spell (built by the card with the foretell cost, before AddSpell)
	void SetForetoldSpell(CSpell* pSpell);
	// A copy of the card's spell with the foretell cost (permanents); returns it
	CSpell* AddForetoldSpell(LPCTSTR strManaCost);

	// Is the card foretold (exiled by its foretell ability, so it can be cast later)?
	BOOL IsForetoldCard() const;
	// Was the spell on the stack (or the permanent it became) foretold?
	BOOL IsForetold() const;

protected:
	void AddForetellAbility();
	BOOL CanForetell(BOOL bIncludeTricks);
	BOOL CanCastForetold(BOOL bIncludeTricks);
	bool BeforeForetell(CAbilityAction* pAction);
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CCard* m_pCard;
	BOOL m_bAbilityAdded;
	int m_nForetoldTurn;			// the turn the card was foretold (it can't be cast that turn)
	BOOL_ m_bForetoldCard;			// the card is foretold in exile
	BOOL_ m_bCastForetold;			// the card was cast foretold (it's on the stack)
	BOOL_ m_bForetoldPermanent;		// the permanent was cast foretold (it's on the battlefield)
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
// Boast (Kaldheim, rule 702.142): "Boast - [cost]: [effect]. (Activate only if this creature attacked this turn and only once
// each turn.)" The card builds its boast ability (any activated ability) and, before AddAbility, calls m_Boast.SetBoastAbility(
// pAbility) on its CBoastSupport member (initialized with the card): the ability is named BOAST_ABILITY_NAME and can be activated
// only if the creature attacked this turn and hasn't boasted this turn yet (twice during its controller's turn if they control
// Birgi, God of Storytelling, checked by name, as Enhanced Surveillance).
// CStack calls OnBoastActivated when a boast ability is put onto the stack: it counts the activation and fires BOAST_TRIGGER_ID on
// the card ("Whenever you activate a boast ability": a CSpecialTrigger with SetTriggerIndex, as "whenever you exert"; Frenzied
// Raider, Birgi).
#define BOAST_ABILITY_NAME		_T("Boast")
#define BOAST_TRIGGER_ID		60361

class CORE_EXPORT CBoastSupport
{
public:
	CBoastSupport(CCard* pCard);
	virtual ~CBoastSupport();

	// The Boast support of a card (NULL if the card doesn't have boast)
	static CBoastSupport* Find(const CCard* pCard);
	// Is the ability a boast ability?
	static BOOL IsBoastAbility(const CAbility* pAbility);

	// The card's boast ability (built by the card, before AddAbility)
	void SetBoastAbility(CAbility* pAbility);
	// Called by CStack when the boast ability is activated
	void OnBoastActivated();

	// The number of times the creature can boast this turn (1, or 2 with Birgi during its controller's turn)
	int GetBoastLimit() const;

protected:
	BOOL CanBoast(BOOL bIncludeTricks);

	CCard* m_pCard;
	int m_nBoastTurn;		// the turn of the last activations
	int m_nBoastCount;		// the activations during that turn
};

//____________________________________________________________________________
//
// Ward (rule 702.21, Strixhaven onwards): "Whenever this permanent becomes the target of a spell or ability an opponent
// controls, counter that spell or ability unless that player pays [cost]."
//
//	.h:   CWardSupport m_Ward;
//	.cpp: , m_Ward(this)
//		m_Ward.SetManaCost(_T("2"));					// Ward {2}
//		m_Ward.SetLifeCost(3);							// Ward-Pay 3 life
//		m_Ward.SetDiscardCost(1, &m_Filter);			// Ward-Discard a (creature) card
//		m_Ward.SetSacrificeCost(2, &m_Filter);			// Ward-Sacrifice two (legendary) permanents
//		m_Ward.SetCostCallback(CWardSupport::CostCallback(this, &C::AddWardCost));	// Ward X, any other cost
//
// The ward trigger fires when the top of the stack is a spell or ability of an opponent that targets the permanent (the
// event is fired again when a targeted triggered ability is put on the stack, so its earlier target selection is
// ignored). It remembers that stack action by its action ID (as Stifle). While the ward trigger is on the stack, only the
// targeting player can pay its denial cost (as Mana Leak), which removes the trigger; when it resolves, it counters the
// spell (CStack::CounterSpell, which respects "can't be countered") or removes the ability from the stack.
// Limitation: the cost (Ward X) is calculated when the ability triggers, not when it resolves (rule 702.21b).
#define WARD_ABILITY_NAME		_T("Ward")

class CORE_EXPORT CWardSupport
{
public:
	// Adds any other cost to the denial cost (Ward X...). pPayer is the targeting player.
	typedef FastDelegate< void (CCost& cost, CCard* pWardCard, CPlayer* pPayer) > CostCallback;

	CWardSupport(CCard* pCard);
	virtual ~CWardSupport();

	// The Ward support of a card (NULL if the card doesn't have ward)
	static CWardSupport* Find(const CCard* pCard);

	void SetManaCost(LPCTSTR strManaCost)						{ m_strManaCost = strManaCost; }
	void SetLifeCost(int nLife)									{ m_nLife = nLife; }
	void SetDiscardCost(int nCount, const CCardFilter* pFilter)	{ m_nDiscardCount = nCount; m_pDiscardFilter = pFilter; }
	void SetSacrificeCost(int nCount, const CCardFilter* pFilter)	{ m_nSacrificeCount = nCount; m_pSacrificeFilter = pFilter; }
	// Ward only while the permanent is a creature (a land animated by an IsAlsoA token: Hall of Storm Giants)
	void SetCreatureOnly(BOOL bCreatureOnly)						{ m_bCreatureOnly = bCreatureOnly; }
	// Ward for the creature this Aura enchants, not for the Aura itself (the Royal Role of Wilds of Eldraine)
	void SetEnchantedCreature(BOOL bEnchantedCreature)			{ m_bEnchantedCreature = bEnchantedCreature; }
	// Ward only while the permanent is face down (Disguise and Cloak, Murders at Karlov Manor)
	void SetFaceDownOnly(BOOL bFaceDownOnly)					{ m_bFaceDownOnly = bFaceDownOnly; }
	// The permanent the ward protects: the card, or the creature it enchants (NULL if it doesn't enchant any)
	CCard* GetProtectedCard() const;
	void SetCostCallback(CostCallback callback)					{ m_CostCallback = callback; }

	// The stack action (spell or ability) with that action ID, or NULL if it isn't on the stack anymore
	static const CStackAbilityAction* FindStackAction(CGame* pGame, int nActionID);
	// Does the stack action target the card?
	static BOOL TargetsCard(const CStackAbilityAction* pAction, const CCard* pCard);

protected:
	bool SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pByPlayer) const;
	void SetupDenial(CTriggeredAbility<>::TriggeredActionType* pAction);
	bool BeforeCounter(CTriggeredAbility<>::TriggeredActionType* pAction);

	CCard* m_pCard;
	CString m_strManaCost;
	int m_nLife;
	int m_nDiscardCount;
	const CCardFilter* m_pDiscardFilter;
	int m_nSacrificeCount;
	const CCardFilter* m_pSacrificeFilter;
	CostCallback m_CostCallback;
	BOOL m_bCreatureOnly;
	BOOL m_bEnchantedCreature;
	BOOL m_bFaceDownOnly;
};

//____________________________________________________________________________
//
// Dungeons and "venture into the dungeon" (Adventures in the Forgotten Realms, rule 309).
// A dungeon is a card of the Effects module (a CEffectCard in its owner's _Effects zone, as the emblems) with a member
// CDungeonSupport m_Dungeon(this, DUNGEON_ID_...) and one m_Dungeon.AddRoom / AddRoomTarget for each room: its index (0 is the
// topmost room), its name, the indexes of the rooms below it (-1 if there's none: the bottommost room) and the callback of its
// room ability. Each room ability is a real triggered ability (it uses the stack and chooses its targets when it triggers): it
// listens to DUNGEON_ROOM_TRIGGER_ID + index, fired on the dungeon card when the venture marker enters the room (as the Saga
// chapters). AddRoomTarget returns the CTargeting (creatures by default); its callback does the effect and returns false.
// - CDungeonSupport::Venture(player): "venture into the dungeon". Without a dungeon, the player chooses one of the three AFR
//   dungeons (it's created in their _Effects zone) and enters its first room; otherwise the venture marker moves to the next
//   room (the player chooses when there are two). The choice uses the player's selection (CPlayer::RequestDungeonSelection).
// - When the ability of the bottommost room resolves (or the player ventures while the marker is on it), the player completes
//   the dungeon: CPlayer::AddCompletedDungeon, DUNGEON_COMPLETED_TRIGGER_ID is fired on the dungeon and the dungeon is exiled.
// - Each venture fires VENTURE_TRIGGER_ID on the dungeon card ("whenever you venture into the dungeon": a CSpecialTrigger with
//   SetTriggerIndex and SetFromControllerOnly, as "whenever you exert"). "Whenever you complete a dungeon":
//   DUNGEON_COMPLETED_TRIGGER_ID in the same way.
// - "If you've completed a dungeon": HasCompletedDungeon(player); "if you haven't completed Tomb of Annihilation":
//   HasCompleted(player, DUNGEON_ID_TOMB_OF_ANNIHILATION); "for each different dungeon you've completed":
//   CountDifferentCompletedDungeons(player).
// - Hama Pashar, Ruin Seeker ("Room abilities of dungeons you own trigger an additional time") and Keen-Eared Sentry ("Each
//   opponent can't venture into the dungeon more than once each turn") are checked by name.
// Limitations: the venture marker isn't shown (a message says which room the player enters); the dungeon is completed when the
// last room ability resolves, not when it leaves the stack otherwise (countered).
#define VENTURE_TRIGGER_ID				60362	// fired on the dungeon card each time its owner ventures into it
#define DUNGEON_COMPLETED_TRIGGER_ID	60363	// fired on the dungeon card when its owner completes it
#define DUNGEON_ROOM_TRIGGER_ID			60370	// + the room index (60370-60389)

#define DUNGEON_ID_LOST_MINE_OF_PHANDELVER	0
#define DUNGEON_ID_DUNGEON_OF_THE_MAD_MAGE	1
#define DUNGEON_ID_TOMB_OF_ANNIHILATION		2
#define DUNGEON_ID_COUNT					3

#define LOST_MINE_OF_PHANDELVER_NAME		_T("Lost Mine of Phandelver")
#define LOST_MINE_OF_PHANDELVER_TOKEN_ID	61173
#define DUNGEON_OF_THE_MAD_MAGE_NAME		_T("Dungeon of the Mad Mage")
#define DUNGEON_OF_THE_MAD_MAGE_TOKEN_ID	61174
#define TOMB_OF_ANNIHILATION_NAME			_T("Tomb of Annihilation")
#define TOMB_OF_ANNIHILATION_TOKEN_ID		61175

// The context of the player's dungeon selections (dwContext1 of CPlayer::RequestDungeonSelection)
#define DUNGEON_SELECTION_DUNGEON		1	// choose the dungeon to enter
#define DUNGEON_SELECTION_ROOM			2	// choose the next room (dwContext2: the dungeon card)

class CORE_EXPORT CDungeonSupport
{
public:
	CDungeonSupport(CCard* pDungeon, int nDungeonId);
	virtual ~CDungeonSupport();

	// The dungeon support of a card (NULL if the card isn't a dungeon)
	static CDungeonSupport* Find(const CCard* pCard);

	// Room abilities (nNext1 and nNext2: the rooms below it, -1 if there's none)
	CAbility* AddRoom(int nRoom, LPCTSTR strName, int nNext1, int nNext2, CAbility::ResolutionStartedCallback callback);
	CTargeting* AddRoomTarget(int nRoom, LPCTSTR strName, int nNext1, int nNext2, CAbility::ResolutionStartedCallback callback,
		Characteristic characteristic);

	// "Venture into the dungeon"
	static void Venture(CPlayer* pPlayer);
	// Called by CPlayer when the player chooses a dungeon or a room
	static void OnSelection(CPlayer* pPlayer, const std::vector<SelectionEntry>& selection, DWORD dwContext1, DWORD dwContext2);

	// The dungeon the player is in (NULL if none)
	static CCard* GetDungeon(CPlayer* pPlayer);
	// Has the player completed a dungeon (any) / that dungeon?
	static BOOL HasCompletedDungeon(const CPlayer* pPlayer);
	static BOOL HasCompleted(const CPlayer* pPlayer, int nDungeonId);
	// The number of dungeons the player has completed, and of different dungeons
	static int CountCompletedDungeons(const CPlayer* pPlayer);
	static int CountDifferentCompletedDungeons(const CPlayer* pPlayer);

	// The name and token ID of a dungeon
	static LPCTSTR GetDungeonName(int nDungeonId);
	static UINT GetDungeonTokenId(int nDungeonId);

	int GetDungeonId() const	{ return m_nDungeonId; }
	int GetCurrentRoom() const	{ return m_nRoom; }		// -1: the venture marker isn't on the dungeon

protected:
	struct Room
	{
		CAbility* pAbility;
		int nRoom;
		CString strName;
		int nNext1;
		int nNext2;
		CAbility::ResolutionStartedCallback callback;
	};

	const Room* FindRoom(int nRoom) const;
	void AddRoomAbility(CAbility* pAbility, int nRoom, LPCTSTR strName, int nNext1, int nNext2, CAbility::ResolutionStartedCallback callback);
	void EnterRoom(int nRoom);
	void Complete();
	bool OnRoomResolving(CAbilityAction* pAction);

	CCard* m_pDungeon;
	int m_nDungeonId;
	int_ m_nRoom;
	std::vector<Room> m_Rooms;
};

//____________________________________________________________________________
//
// Rolling dice (Adventures in the Forgotten Realms). CDiceSupport::RollDie(player, sides, source) rolls a die and returns its
// result; it fires DIE_ROLL_TRIGGER_ID on the source card ("whenever you roll one or more dice": a CSpecialTrigger with
// SetTriggerIndex and SetFromControllerOnly; GetLastResult(player) in its context function gives the result).
// Barbarian Class and Pixie Guide ("if you would roll one or more dice, instead roll that many dice plus one and ignore the
// lowest roll") are checked by name. While the computer is thinking (no random numbers), the result is the average.
#define DIE_ROLL_TRIGGER_ID		60364

class CORE_EXPORT CDiceSupport
{
public:
	static int RollDie(CPlayer* pPlayer, int nSides, CCard* pSource);
	// The result of the last die the player rolled (0 if none)
	static int GetLastResult(const CPlayer* pPlayer);
};

//____________________________________________________________________________
//
// Day and night (Innistrad: Midnight Hunt, rules 702.145 and 730). The game's designation is CGame::GetDayNight()
// (DAY_NIGHT_NEITHER, DAY_NIGHT_DAY or DAY_NIGHT_NIGHT), part of the game state; once it's day or night it never goes back
// to neither.
// - A double-faced permanent with daybound (front face) and nightbound (back face) has a member CDayNightSupport m_DayNight
//   (m_DayNight(this)). The card is a CDoubleFacedCreatureCard or a CDoubleFacedPlaneswalkerCard.
// - As it enters the battlefield (CZone::AddCard, before the "enters" events): if it's neither day nor night it becomes day;
//   if it's night it enters transformed (without the transform trigger: its front face's "enters" abilities don't trigger).
// - "If it's neither day nor night, it becomes day as this creature enters" (cards that aren't double-faced): a member
//   CDayNightSupport m_DayNight(this, FALSE).
// - CheckUntapStep (called by CUntapNode after phasing, rule 730.2): if it's day and the previous turn's active player cast no
//   spells, it becomes night; if it's night and they cast two or more spells, it becomes day.
// - BecomeDay / BecomeNight ("it becomes day / night"): sets the designation, transforms the daybound and nightbound
//   permanents (immediately, without the stack) and, if day became night or night became day, fires DAY_NIGHT_TRIGGER_ID
//   ("whenever day becomes night or night becomes day": a CSpecialTrigger with SetTriggerIndex(DAY_NIGHT_TRIGGER_ID); the
//   source card is any card, so don't filter it).
// - Permanents with daybound or nightbound can't transform except due to those abilities (CFaceTransformModifier ignores them).
// Limitation: the designation isn't shown in the interface (a message says when it changes).
#define DAY_NIGHT_TRIGGER_ID	60365

#define DAY_NIGHT_NEITHER		0
#define DAY_NIGHT_DAY			1
#define DAY_NIGHT_NIGHT			2

class CORE_EXPORT CDayNightSupport
{
public:
	CDayNightSupport(CCard* pCard, BOOL bDaybound = TRUE);
	virtual ~CDayNightSupport();

	// Does the card have daybound / nightbound?
	static BOOL HasDaybound(const CCard* pCard);

	static BOOL IsDay(const CGame* pGame);
	static BOOL IsNight(const CGame* pGame);
	static BOOL IsNeither(const CGame* pGame);

	// "It becomes day / night". pSource: the card that does it (the source of DAY_NIGHT_TRIGGER_ID; any card if NULL)
	static void BecomeDay(CGame* pGame, CCard* pSource = NULL);
	static void BecomeNight(CGame* pGame, CCard* pSource = NULL);

	// The day/night check of the untap step (rule 730.2)
	static void CheckUntapStep(CGame* pGame);

	// Called by CZone::AddCard as a card enters the battlefield (before the "enters" events): day/night and entering
	// transformed (daybound at night, disturb)
	static void OnEnteringBattlefield(CCard* pCard);

protected:
	static void SetDayNight(CGame* pGame, int nDayNight, CCard* pSource);
	static void TransformTo(CCard* pCard, BOOL bBackFace, BOOL bFireTransformTrigger);
	friend class CDisturbSupport;

	CCard* m_pCard;
	BOOL m_bDaybound;
};

//____________________________________________________________________________
//
// Disturb (Innistrad: Midnight Hunt, rule 702.146): "You may cast this card transformed from your graveyard by paying [cost]
// rather than its mana cost." The card (a CDoubleFacedCreatureCard) has a member CDisturbSupport m_Disturb (m_Disturb(this))
// and calls m_Disturb.AddDisturbSpell(cost): a spell castable only from the graveyard, named DISTURB_ABILITY_NAME.
// - Stack.cpp marks the card when it's cast with disturb; the resolving spell enters the battlefield with its back face up
//   (CDayNightSupport::OnEnteringBattlefield, without the transform trigger).
// - "If it would be put into a graveyard from anywhere, exile it instead" (the back face): CCard::Move exiles a card cast with
//   disturb that would go to a graveyard from the stack (countered) or the battlefield.
// - IsCastWithDisturb(card): the permanent (or spell) was cast with disturb.
// Limitation: on the stack the spell has the front face's characteristics.
#define DISTURB_ABILITY_NAME	_T("Disturb")

class CORE_EXPORT CDisturbSupport
{
public:
	CDisturbSupport(CCard* pCard);
	virtual ~CDisturbSupport();

	// The disturb support of a card (NULL if the card doesn't have disturb)
	static CDisturbSupport* Find(const CCard* pCard);

	// Disturb [cost]
	CSpell* AddDisturbSpell(LPCTSTR strCost);

	// Was the card (on the stack or on the battlefield) cast with disturb?
	static BOOL IsCastWithDisturb(const CCard* pCard);

	// Called by Stack.cpp as the card is cast with disturb, and by CZone::AddCard as it moves to another zone
	static void OnCast(CCard* pCard);
	static void OnZoneChanged(CCard* pCard, ZoneId toZone);

protected:
	CCard* m_pCard;
	BOOL_ m_bDisturbed;
};

//____________________________________________________________________________
//
// Prototype (The Brothers' War, rules 702.160 and 718): "Prototype [cost] - [power]/[toughness]". The card (a CCreatureCard) has a
// member CPrototypeSupport m_Prototype (m_Prototype(this)) and calls m_Prototype.AddPrototypeSpell(cost, Power(p), Life(t)): a
// second creature spell named PROTOTYPE_ABILITY_NAME. It isn't an alternative cost (as the back face of a modal double-faced card):
// the spell is cast "prototyped".
// - Stack.cpp marks the card when it's cast prototyped: on the stack and on the battlefield it has the prototype's mana value
//   (CCard::GetConvertedManaCost), the colors of the prototype cost and its base power and toughness (rule 718.3b). The
//   characteristics are given again as the card enters the battlefield (the zone change resets them).
// - In any other zone the mark is removed and the card has its normal characteristics again (rule 718.4).
// - IsPrototyped(card): the spell or permanent was cast prototyped.
// Limitation: a copy of a prototyped spell or permanent has the normal characteristics (rules 718.3c and 718.3d).
#define PROTOTYPE_ABILITY_NAME	_T("Prototype")

class CORE_EXPORT CPrototypeSupport
{
public:
	CPrototypeSupport(CCreatureCard* pCard);
	virtual ~CPrototypeSupport();

	// The prototype support of a card (NULL if the card doesn't have prototype)
	static CPrototypeSupport* Find(const CCard* pCard);

	// Prototype [cost] - [power]/[toughness]
	CSpell* AddPrototypeSpell(LPCTSTR strCost, Power nPower, Life nToughness);

	// Was the card (on the stack or on the battlefield) cast prototyped?
	static BOOL IsPrototyped(const CCard* pCard);

	// The mana value of the prototype cost
	DWORD GetPrototypeManaValue() const;

	// Called by Stack.cpp as the card is cast prototyped, and by CZone::AddCard as it moves to another zone
	static void OnCast(CCard* pCard);
	static void OnZoneChanged(CCard* pCard, ZoneId toZone);
	static void OnEnteringBattlefield(CCard* pCard);

protected:
	void ApplyCharacteristics() const;

	CCreatureCard* m_pCard;
	CSpell* m_pSpell;
	int m_nPower;
	int m_nToughness;
	BOOL_ m_bPrototyped;
};

//____________________________________________________________________________
//
// Reconfigure (Kamigawa: Neon Dynasty, rule 702.151): "Reconfigure [cost]" means "[Cost]: Attach this permanent to another target
// creature you control. Activate only as a sorcery" and "[Cost]: Unattach this permanent. Activate only if this permanent is
// attached to a creature and only as a sorcery". While it's attached it isn't a creature (rule 702.151b): a temporary card type
// entry removes Creature (it's discarded as the card changes zones). The card is a CCreatureCard with
// CardType::_ArtifactCreature | CardType::Equipment and a member CReconfigureSupport m_Reconfigure (m_Reconfigure(this));
// AddReconfigureAbilities(cost) adds the two abilities and returns the equip ability that attaches the card (it's never activated:
// reconfigure isn't an equip ability), for the bonuses of the equipped creature (AddCreatureModifier / AddCardModifier).
// There is no state of its own (for the AI): the state is whether the card is a creature and the creature its equip ability is
// attached to. When that creature leaves the battlefield, the card becomes a creature again.
// Limitation: it keeps its creature subtypes while attached.
class CEquipAbility;

class CORE_EXPORT CReconfigureSupport
{
public:
	CReconfigureSupport(CCreatureCard* pCard);
	virtual ~CReconfigureSupport();

	// The reconfigure support of a card (NULL if the card doesn't have reconfigure)
	static CReconfigureSupport* Find(const CCard* pCard);

	// Reconfigure [cost]: adds the two abilities; returns the equip ability (for the bonuses)
	CEquipAbility* AddReconfigureAbilities(LPCTSTR strCost);

	// The creature it's attached to (NULL if it isn't attached)
	CCreatureCard* GetAttachedCreature() const;
	BOOL IsAttached() const { return GetAttachedCreature() != NULL; }

	// Attaches the card to the creature (it stops being a creature) / unattaches it (it becomes a creature again)
	void Attach(CCreatureCard* pCreature);
	void Unattach();

protected:
	BOOL CanUnattach(BOOL bIncludeTricks);
	BOOL CanNeverActivate(BOOL bIncludeTricks) { return FALSE; }
	bool BeforeAttach(CAbilityAction* pAction);
	bool BeforeUnattach(CAbilityAction* pAction);
	bool SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
		CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const;
	void BecomeCreature() const;

	CCreatureCard* m_pCard;
	CEquipAbility* m_pEquip;
};

//____________________________________________________________________________
//

//____________________________________________________________________________
//
// Toxic (Phyrexia: All Will Be One): a card with toxic ("a creature with toxic", with a creature comparer)
struct CORE_EXPORT ToxicComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const;

	virtual ToxicComparer* Clone() const
	{
		return new ToxicComparer();
	}
};

//____________________________________________________________________________
//
// Incubate (March of the Machine, rule 701.53): "Incubate N" creates an Incubator token with N +1/+1 counters on it. The
// Incubator token (Tokens2, INCUBATOR_TOKEN_ID) is a double-faced token: its front face is a colorless Incubator artifact with
// "{2}: Transform this token." and its back face is a 0/0 colorless Phyrexian artifact creature named "Phyrexian Token".
// The token is a CTokenCreature without the creature type (as the Treasure); Transform gives it the creature type and the
// creature type Phyrexian, removes the Incubator type, turns the orientation to its second face (its name is the back face's) and
// fires TRANSFORM_TRIGGER_ID. It's the same object: it keeps its counters (their power and toughness are applied once it's a
// creature), its Auras and Equipment and doesn't get summoning sickness.
// Limitation: a token that's a copy of an Incubator isn't double-faced.
class CORE_EXPORT CIncubateSupport
{
public:
	// Incubate N: creates the Incubator token(s) with N +1/+1 counters and returns the (first) token
	static CCard* Incubate(CCard* pSource, CPlayer* pPlayer, int nCount);

	static BOOL IsIncubatorToken(const CCard* pCard);	// an Incubator token, either face up
	static BOOL IsTransformed(const CCard* pCard);		// an Incubator token with its back face up (a Phyrexian Token)
	static BOOL CanTransform(const CCard* pCard);		// an Incubator token on the battlefield with its front face up
	static void Transform(CCard* pCard);
};

//____________________________________________________________________________
//
// The noncreature back face (an artifact or an enchantment) of a card that enters the battlefield as another object, as
// CMdfcBackFaceCreatureCard: the back faces of the Sieges (March of the Machine) and the Sagas on the back of the Praetors. It has
// its own .rc entry (the next ID after the front face's) and is never cast; when it leaves the battlefield, the card goes to that
// zone.
class CORE_EXPORT CMdfcBackFacePermanentCard : public CInPlaySpellCard
{
protected:
	CMdfcBackFacePermanentCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, UINT uID, CardType colors);

public:
	void SetFrontFace(CCard* pFrontFace) { m_pFrontFace = pFrontFace; }
	CCard* GetFrontFace() const { return m_pFrontFace; }
	void SetManaValue(int nManaValue) { m_nManaValue = nManaValue; }

	OVERRIDE (DWORD, GetConvertedManaCost)() const;
	OVERRIDE (void, Move)(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);

protected:
	BOOL CanCast(BOOL bIncludeTricks) { return FALSE; }	// the back face is never cast from this object

	CCard* m_pFrontFace;	// the card in exile, NULL once the permanent has left the battlefield
	int m_nManaValue;
};

//____________________________________________________________________________
//
// The land back face of a card that enters the battlefield as another object, as CMdfcBackFacePermanentCard (The Lost Caverns
// of Ixalan: the back faces of the Craft artifacts and of the Ojer gods). It has its own .rc entry (the next ID after the front
// face's) and is never played; when it leaves the battlefield, the card goes to that zone.
class CORE_EXPORT CMdfcBackFaceLandCard : public CNonbasicLandCard
{
protected:
	CMdfcBackFaceLandCard(CGame* pGame, LPCTSTR strCardName, UINT uID, CardType landType = CardType::NonbasicLand);

public:
	void SetFrontFace(CCard* pFrontFace) { m_pFrontFace = pFrontFace; }
	CCard* GetFrontFace() const { return m_pFrontFace; }
	void SetManaValue(int nManaValue) { m_nManaValue = nManaValue; }

	OVERRIDE (DWORD, GetConvertedManaCost)() const;
	OVERRIDE (void, Move)(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);

protected:
	CCard* m_pFrontFace;	// the card in exile, NULL once the permanent has left the battlefield
	int m_nManaValue;
};

//____________________________________________________________________________
//
// Discover N (The Lost Caverns of Ixalan, rule 701.57). A card that discovers has a member CDiscoverSupport m_Discover
// (m_Discover(this)), which adds a hidden triggered ability (CTriggeredDiscoverAbility, as cascade) that works in any zone (the
// stack, the battlefield, the graveyard, exile). m_Discover.Discover(N) fires it (DISCOVER_TRIGGER_ID): it uses the stack and
// discovers for the card's controller. SetDiscoveredCallback: called after discovering with the discovered card (NULL if
// none), for "if the discovered card's mana value..." (Hit the Mother Lode).
// Limitation: the discovered card can't be cast with an alternative cost (as cascade); if it isn't cast, it goes to the hand.
#define DISCOVER_TRIGGER_ID		60366

class CORE_EXPORT CDiscoverSupport
{
public:
	CDiscoverSupport(CCard* pCard);

	void Discover(int nValue);
	void SetDiscoveredCallback(CTriggeredDiscoverAbility::DiscoveredCallback callback);

protected:
	bool SetDiscoverContext(CTriggeredDiscoverAbility::TriggerContextType& triggerContext, CCard* pCard, int nValue) const;

	CCard* m_pCard;
	CTriggeredDiscoverAbility* m_pAbility;
	int m_nPendingValue;	// N, read by the context function when Discover fires the ability
};

//____________________________________________________________________________
//
// Suspect (Murders at Karlov Manor, rule 701.60). A suspected permanent has the flag CardFlag::Suspected (removed when it changes
// zones), menace and "can't block". Suspect and Unsuspect do nothing if it already is / isn't suspected.
class CORE_EXPORT CSuspectSupport
{
public:
	static BOOL IsSuspected(const CCard* pCard);
	static void Suspect(CCard* pCard);
	static void Unsuspect(CCard* pCard);

protected:
	static void ApplyFlag(CCard* pCard, BOOL bAdd);
};

//____________________________________________________________________________
//
// Disguise (Murders at Karlov Manor, rule 702.168): as Morph (CMorphCreatureCard: cast face down for {3} as a 2/2 colorless
// creature, turned face up for the disguise cost, UNMORPH_TRIGGER_ID), and the face-down permanent has ward {2}.
// AddDisguiseCost: another disguise cost (one for each combination of hybrid mana).
class CORE_EXPORT CDisguiseCreatureCard : public CMorphCreatureCard
{
protected:
	CDisguiseCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
		LPCTSTR strCostText, Power nPower, Life nToughness, LPCTSTR strDisguiseCost);

public:
	void AddDisguiseCost(LPCTSTR strDisguiseCost);

protected:
	CWardSupport m_FaceDownWard;
};

//____________________________________________________________________________
//
// Cloak (Murders at Karlov Manor, rule 701.58): put a card onto the battlefield face down as a 2/2 creature with ward {2}; it can
// be turned face up for its mana cost if it's a creature card. A card with disguise or morph (CMorphCreatureCard) is put onto
// the battlefield face down itself. Any other card is exiled and a "Cloaked" token (Tokens2, a CCloakedPermanent) linked to it
// enters instead: turning it face up puts the card onto the battlefield (with the token's +1/+1 counters, and haste if the token
// was under its controller's control since the start of the turn); when the token leaves the battlefield to a graveyard, a hand
// or a library, the card goes there.
// Limitations: a cloaked card with disguise or morph is turned face up only for its disguise or morph cost; a turned face up
// token's card is a new object (Auras, Equipment and other counters are lost).
#define CLOAKED_TOKEN_NAME		_T("Cloaked")
#define CLOAKED_TOKEN_ID		55298
// Manifest (Duskmourn: House of Horror, rule 701.40): as Cloak, without ward {2} (the "Manifested" token of Tokens2)
#define MANIFESTED_TOKEN_NAME	_T("Manifested")
#define MANIFESTED_TOKEN_ID		55320

class CORE_EXPORT CCloakedPermanent
{
public:
	CCloakedPermanent() : m_pCloakedCard(NULL), m_pTurnFaceUpAbility(NULL) {}
	virtual ~CCloakedPermanent() {}

	CCard* GetCloakedCard() const						{ return m_pCloakedCard; }
	void SetCloakedCard(CCard* pCard)					{ m_pCloakedCard = pCard; }
	CAbility* GetTurnFaceUpAbility() const				{ return m_pTurnFaceUpAbility; }

protected:
	CCard* m_pCloakedCard;				// the card in exile, NULL once turned face up or gone
	CAbility* m_pTurnFaceUpAbility;		// its cost is the cloaked card's mana cost
};

class CORE_EXPORT CCloakSupport
{
public:
	// Cloaks the card for pController: returns the face-down permanent (the card or the token), NULL if it couldn't
	static CCard* Cloak(CCard* pCard, CPlayer* pController);
	// Manifests the card for pController (as Cloak, without ward {2}): returns the face-down permanent, NULL if it couldn't
	static CCard* Manifest(CCard* pCard, CPlayer* pController);
	// A face-down permanent (morph, disguise or cloak)
	static BOOL IsFaceDown(const CCard* pCard);
	// A Cloaked token whose card can be turned face up (a creature card)
	static BOOL CanTurnFaceUp(const CCard* pPermanent);
	// Turns a face-down permanent face up (a token: puts its card onto the battlefield; returns the face-up permanent)
	static CCard* TurnFaceUp(CCard* pPermanent);
};

//____________________________________________________________________________
//
// Plot (Outlaws of Thunder Junction, rule 702.170): "You may pay [cost] and exile this card from your hand. Cast it as a sorcery on
// a later turn without paying its mana cost. Plot only as a sorcery." As Foretell (CForetellSupport). The card has a CPlotSupport
// member (initialized with the card) and:
//   - a permanent card calls AddPlot(plot cost): adds the plot ability and a copy of its spell without mana cost (the plotted
//     spell), castable only from exile after it was plotted;
//   - an instant or sorcery (or any card whose spell has targets or a callback) builds its plotted spell with the cost
//     PLOTTED_SPELL_COST and calls AddPlot(plot cost, spell) before AddSpell.
// The plot ability (PLOT_ABILITY_NAME) is activated only from the hand, as a sorcery; while its owner controls Doc Aurlock, Grizzled
// Genius (checked by name) there is also a version {2} cheaper. Plotting fires PLOT_TRIGGER_ID on the card, in exile ("When this
// card becomes plotted": a CSpecialTrigger with SetTriggerIndex and SetTriggerinZone(ZoneId::Exile)). The plotted spell
// (PLOTTED_ABILITY_NAME) is cast only from exile, as a sorcery, on a later turn, while the card is plotted.
// MakePlotted: another effect exiles the card and it becomes plotted ("It becomes plotted"); only cards with a CPlotSupport can
// be cast later.
// Limitations: plotting uses the stack (it's a special action in the rules); the engine can't give plot to other cards.
#define PLOT_ABILITY_NAME		_T("Plot")
#define PLOTTED_ABILITY_NAME	_T("Plotted")
#define PLOTTED_SPELL_COST		_T("0")
#define PLOT_TRIGGER_ID			60368

class CORE_EXPORT CPlotSupport
{
public:
	CPlotSupport(CCard* pCard);
	virtual ~CPlotSupport();

	// The Plot support of a card (NULL if the card can't be plotted)
	static CPlotSupport* Find(const CCard* pCard);
	// Is the ability a plotted spell (cast from exile without paying its mana cost)?
	static BOOL IsPlottedSpell(const CAbility* pAbility);
	// Is the card plotted (in exile)?
	static BOOL IsCardPlotted(const CCard* pCard);
	// The number of plotted cards pPlayer owns in exile
	static int CountPlotted(const CPlayer* pPlayer);

	// Permanents: the plot ability and a copy of the card's spell without mana cost; returns the plotted spell
	CSpell* AddPlot(LPCTSTR strPlotCost);
	// Instants and sorceries: the plot ability; pPlottedSpell is built by the card (cost PLOTTED_SPELL_COST), before AddSpell
	void AddPlot(LPCTSTR strPlotCost, CSpell* pPlottedSpell);

	// Is the card plotted (exiled by its plot ability or by another effect, so it can be cast later)?
	BOOL IsPlottedCard() const;
	// Was the spell on the stack (or the permanent it became) cast plotted?
	BOOL IsCastPlotted() const;

	// "It becomes plotted": exiles the card (if it isn't in exile) and it becomes plotted; returns FALSE if it couldn't be exiled
	BOOL MakePlotted(CPlayer* pByPlayer);

protected:
	void AddPlotAbility(LPCTSTR strPlotCost, BOOL bDocAurlock);
	void SetPlottedSpell(CSpell* pSpell);
	BOOL CanPlot(BOOL bIncludeTricks);
	BOOL CanPlotDocAurlock(BOOL bIncludeTricks);
	BOOL CanCastPlotted(BOOL bIncludeTricks);
	bool BeforePlot(CAbilityAction* pAction);
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CCard* m_pCard;
	int m_nPlottedTurn;				// the turn the card was plotted (it can't be cast that turn)
	BOOL_ m_bPlottedCard;			// the card is plotted in exile
	BOOL_ m_bCastPlotted;			// the card was cast plotted (it's on the stack)
	BOOL_ m_bPlottedPermanent;		// the permanent was cast plotted (it's on the battlefield)
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
// Crime (Outlaws of Thunder Junction, rule 700.13): "Targeting opponents, anything they control, and/or cards in their graveyards is
// a crime." CStack::AddAction calls OnTargets when a spell or ability with targets is put onto the stack (one crime for each spell
// or ability). It counts the crimes of each player this turn and fires CRIME_TRIGGER_ID on the spell's card or the ability's
// source ("Whenever you commit a crime": a CSpecialTrigger with SetTriggerIndex and a CardControllerComparer, as "whenever you
// foretell a card").
#define CRIME_TRIGGER_ID		60369

class CORE_EXPORT CCrimeSupport
{
public:
	// A spell or ability of pController (its card pSource) with these targets was put onto the stack (pGroup2 may be NULL)
	static void OnTargets(CCard* pSource, CPlayer* pController, const CSubjectGroup* pGroup1, const CSubjectGroup* pGroup2);
	// Are these targets a crime of pController?
	static BOOL IsCrime(const CPlayer* pController, const CSubjectGroup& group);
	// "If you've committed a crime this turn"
	static BOOL HasCommittedCrimeThisTurn(const CPlayer* pPlayer);
	// The number of crimes pPlayer committed this turn
	static int CountCrimesThisTurn(const CPlayer* pPlayer);
};

//____________________________________________________________________________
//
// Expend (Bloomburrow): "You expend N as you spend your Nth total mana to cast spells during a turn." CStack::AddAction calls
// OnSpellCast with the mana paid for each spell cast (copies are not cast). It adds it to the total of the player this turn and
// fires EXPEND_4_TRIGGER_ID / EXPEND_8_TRIGGER_ID on the spell's card when the total reaches 4 / 8 ("Whenever you expend 4": a
// CSpecialTrigger with SetTriggerIndex and a CardControllerComparer, as "whenever you commit a crime").
#define EXPEND_4_TRIGGER_ID		60397
#define EXPEND_8_TRIGGER_ID		60398

class CORE_EXPORT CExpendSupport
{
public:
	// pController cast the spell pSpell paying nMana mana
	static void OnSpellCast(CCard* pSpell, CPlayer* pController, int nMana);
	// The total mana pPlayer spent to cast spells this turn
	static int GetManaSpentThisTurn(const CPlayer* pPlayer);
};

//____________________________________________________________________________
//
// Speed (Aetherdrift, rule 702.179). The speed is kept by the player: CPlayer::GetSpeed (0 = no speed, 1 to 4), HasMaxSpeed (4).
// "Start your engines!" (702.179a, "If you have no speed, it starts at 1.") is a static ability: the permanents with it have a member
// CSpeedSupport m_Speed(this), which registers them; CZone::AddCard calls OnEnteringBattlefield every time a card enters a
// battlefield, before the "enters" events (as Ascend), and the controller gets speed 1 if they had none.
// The inherent triggered ability of speed ("Whenever one or more opponents lose life during your turn, if your speed is less than 4,
// increase your speed by 1. This ability triggers only once each turn.") is CPlayer::IncreaseSpeed, called by CPlayer::SetLife,
// without the stack. "Max speed - [ability]": the card checks HasMaxSpeed (a comparer for static abilities, a CPlayableIfTrait for
// activated abilities, the context function for triggered abilities).
class CORE_EXPORT CSpeedSupport
{
public:
	CSpeedSupport(CCard* pPermanent);
	virtual ~CSpeedSupport();

	// Does the card have "Start your engines!"?
	static BOOL HasStartYourEngines(const CCard* pCard);
	// pCard entered the battlefield of pController: "Start your engines!"
	static void OnEnteringBattlefield(CCard* pCard, CPlayer* pController);

	// The speed of the player (0 if pPlayer is NULL or has no speed) and "you have max speed"
	static int GetSpeed(const CPlayer* pPlayer);
	static BOOL HasMaxSpeed(const CPlayer* pPlayer);

protected:
	CCard* m_pPermanent;
};

//____________________________________________________________________________
//
// Exhaust (Aetherdrift, rule 702.177): "Exhaust - [cost]: [effect]. (Activate each exhaust ability only once.)" The card builds its
// exhaust ability (any activated ability) and, before AddAbility, calls m_Exhaust.SetExhaustAbility(pAbility) on its
// CExhaustSupport member (initialized with the card): the ability is named EXHAUST_ABILITY_NAME and can be activated only if it
// wasn't activated since the card became this object (one exhaust ability per card; the mark is removed when the card changes
// zones). Elvish Refueler (checked by name, as Birgi): "During your turn, as long as you haven't activated an exhaust ability this
// turn, you may activate exhaust abilities as though they haven't been activated."
// CStack calls OnExhaustActivated when an exhaust ability is put onto the stack: it marks the card, remembers that its controller
// activated an exhaust ability this turn (CPlayer::HasActivatedExhaustThisTurn) and fires EXHAUST_TRIGGER_ID on the card
// ("Whenever you activate an exhaust ability": a CSpecialTrigger with SetTriggerIndex and a CardControllerComparer, as "whenever
// you activate a boast ability").
#define EXHAUST_ABILITY_NAME	_T("Exhaust")
#define EXHAUST_TRIGGER_ID		60405

class CORE_EXPORT CExhaustSupport
{
public:
	CExhaustSupport(CCard* pCard);
	virtual ~CExhaustSupport();

	// The Exhaust support of a card (NULL if the card doesn't have exhaust)
	static CExhaustSupport* Find(const CCard* pCard);
	// Is the ability an exhaust ability?
	static BOOL IsExhaustAbility(const CAbility* pAbility);

	// The card's exhaust ability (built by the card, before AddAbility)
	void SetExhaustAbility(CAbility* pAbility);
	// Called by CStack when the exhaust ability is activated
	void OnExhaustActivated(CPlayer* pController);
	// Was the exhaust ability activated (since the card became this object)?
	BOOL IsExhausted() const						{ return m_bExhausted; }

protected:
	BOOL CanExhaust(BOOL bIncludeTricks);
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CCard* m_pCard;
	BOOL_ m_bExhausted;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};
