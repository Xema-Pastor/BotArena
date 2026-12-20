#pragma once

//____________________________________________________________________________
//
class CORE_EXPORT CTargetChgLifeTCreatureCard : public CCreatureCard
{
protected:
	CTargetChgLifeTCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
						  LPCTSTR strCostText, Power nPower, Life nToughness,
						  LPCTSTR strChgLifeCost,
						  CardComparer* pComparer,
						  BOOL bTargetPlayer,
						  Life nLifeDelta,
						  PreventableType preventable);

	virtual ~CTargetChgLifeTCreatureCard() {}

protected:
	CActivatedAbility<CTargetChgLifeSpell>* m_pTargetChgLifeAbility;
};

//____________________________________________________________________________
//
class CORE_EXPORT CPumpCreatureCard : public CCreatureCard
{
protected:
	CPumpCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
					  LPCTSTR strCostText, Power nPower, Life nToughness,
					  LPCTSTR strPumpCost,
					  Power nPowerDelta, Life nLifeDelta,
					  CreatureKeyword creatureKeywordToAdd = CreatureKeyword::Null);

	virtual ~CPumpCreatureCard() {}

protected:
	CPumpAbility*	m_pPumpAbility;
};

//____________________________________________________________________________
//
class CORE_EXPORT CRegenerationCreatureCard : public CCreatureCard
{
protected:
	CRegenerationCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
							  LPCTSTR strCostText, Power nPower, Life nToughness,
							  LPCTSTR strRegenerateCost);

	virtual ~CRegenerationCreatureCard() {}

protected:
	CRegenerationAbility* m_pRegenerationAbility;
};

//____________________________________________________________________________
//
class CORE_EXPORT CFirstStrikeCreatureCard : public CCreatureCard
{
protected:
	CFirstStrikeCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
							 LPCTSTR strCostText, Power nPower, Life nToughness);

	virtual ~CFirstStrikeCreatureCard() {}
};

//____________________________________________________________________________
//
class CORE_EXPORT CFlyingCreatureCard : public CCreatureCard
{
protected:
	CFlyingCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
						LPCTSTR strCostText, Power nPower, Life nToughness);

	virtual ~CFlyingCreatureCard() {}
};

//____________________________________________________________________________
//
class CORE_EXPORT CHasteCreatureCard : public CCreatureCard
{
protected:
	CHasteCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
					   LPCTSTR strCostText, Power nPower, Life nToughness);

	virtual ~CHasteCreatureCard() {}
};

//____________________________________________________________________________
//
class CORE_EXPORT CLandwalkCreatureCard : public CCreatureCard
{
protected:
	CLandwalkCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
						  LPCTSTR strCostText, Power nPower, Life nToughness,
						  CreatureKeyword landwalk);

	virtual ~CLandwalkCreatureCard() {}
};

//____________________________________________________________________________
//
class CORE_EXPORT CUnblockableCreatureCard : public CCreatureCard
{
protected:
	CUnblockableCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
							 LPCTSTR strCostText, Power nPower, Life nToughness);

	virtual ~CUnblockableCreatureCard() {}
};

//____________________________________________________________________________
//
class CORE_EXPORT CManaProductionTCreatureCard : public CCreatureCard
{
protected:
	CManaProductionTCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
						   LPCTSTR strCostText, Power nPower, Life nToughness,
						   LPCTSTR strPoolText);

	virtual ~CManaProductionTCreatureCard() {}
};

//____________________________________________________________________________
//
class CORE_EXPORT CFearCreatureCard : public CCreatureCard
{
protected:
	CFearCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
					  LPCTSTR strCostText, Power nPower, Life nToughness,
					  const CCardFilter* pUnblockableCreatures = CCardFilter::GetFilter(_T("artifact creatures or black creatures")));

	virtual ~CFearCreatureCard() {}
};
//____________________________________________________________________________
//
class CORE_EXPORT CDevourCreatureCard : public CCreatureCard
{
protected:
	CDevourCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
						LPCTSTR strCostText, Power nPower, Life nToughness,
						const CCardFilter* pDevourFilter = CCardFilter::GetFilter(_T("creatures")));

	virtual ~CDevourCreatureCard() {}

public:
	void SetDevouredCount(int nDevouredCount);
	int GetDevouredCount() const;
	int				nDevouredGoblins;	//for VoraciousDragon

protected:
	int				m_nDevouredCount;
};
//____________________________________________________________________________
//
// Ingest (Whenever this creature deals combat damage to a player, that player exiles the top card of his or her library.)
class CORE_EXPORT CIngestCreatureCard : public CCreatureCard
{
protected:
	CIngestCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
						LPCTSTR strCostText, Power nPower, Life nToughness);

	virtual ~CIngestCreatureCard() {}

private:
	bool SetIngestContext(CTriggeredMoveCardAbility::TriggerContextType& triggerContext,
						  CPlayer* pPlayer, Damage damage) const;
};
//____________________________________________________________________________
//
// Rally - Whenever this creature or another Ally enters the battlefield under your control,
// creatures you control gain <keyword> until end of turn.
class CORE_EXPORT CRallyCreatureCard : public CCreatureCard
{
protected:
	CRallyCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
					   LPCTSTR strCostText, Power nPower, Life nToughness,
					   CreatureKeyword::Enum rallyKeyword);

	virtual ~CRallyCreatureCard() {}
};
//____________________________________________________________________________
//
// When this creature enters the battlefield, create N 1/1 colorless Eldrazi Scion creature tokens
// with "Sacrifice this creature: Add {C}."
class CORE_EXPORT CScionMakerCreatureCard : public CCreatureCard
{
protected:
	CScionMakerCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
							LPCTSTR strCostText, Power nPower, Life nToughness,
							int nTokenCount);

	virtual ~CScionMakerCreatureCard() {}
};
//____________________________________________________________________________
//
// Processors: "Put a card an opponent owns from exile into that player's graveyard."
// A card keeps one CProcessCost member per processing cost it has (e.g. "put two cards ... into their owners' graveyards").
// - As a cost or condition: check CanPay(), e.g. from a CPlayableIfTrait or a trigger context function.
// - To pay it: call Pay() when the ability resolves. The player chooses the cards (only if there is a choice);
//   Pay() returns FALSE if there are not enough cards, so the ability or spell does nothing.
class CORE_EXPORT CProcessCost
{
public:
	CProcessCost(CCard* pCard, int nCount = 1);
	virtual ~CProcessCost() {}

	// Number of cards in exile owned by pPlayer's opponents
	static int CountProcessableCards(const CPlayer* pPlayer);

	BOOL CanPay(const CPlayer* pPlayer) const;
	BOOL Pay(CPlayer* pPlayer);

protected:
	void ProcessCard(CCard* pCard, CPlayer* pPlayer);
	void OnCardsSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer, DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);

	CCard* m_pCard;
	int m_nCount;
	CSelectionSupport m_CardSelection;
};
//____________________________________________________________________________
//
// Delirium (Shadows over Innistrad): four or more card types among cards in your graveyard.
// The card types are artifact, creature, enchantment, instant, land, planeswalker, sorcery and tribal.
// For "as long as" effects, use CEnchantment::SetConditionCountCardTypes() (see SetDeliriumCondition()).
CORE_EXPORT int CountCardTypes(const CZone* pZone);
CORE_EXPORT BOOL HasDelirium(const CPlayer* pPlayer);

// Makes the enchantment ability work only while its controller has delirium
CORE_EXPORT void SetDeliriumCondition(CEnchantment* pEnchantment);

// Investigate (Shadows over Innistrad): create a colorless Clue artifact token with
// "{2}, Sacrifice this artifact: Draw a card." (Tokens2 module). For abilities, a CTokenCreationModifier
// with CLUE_TOKEN_NAME and CLUE_TOKEN_ID can also be used as resolution modifier.
#define CLUE_TOKEN_NAME		_T("Clue (A)")
#define CLUE_TOKEN_ID		55085
CORE_EXPORT void Investigate(CGame* pGame, CPlayer* pPlayer, int nCount = 1);

// Meld (Eldritch Moon), see CMeldCreatureCard.
// A nontoken permanent named strCardName that pPlayer both owns and controls, or NULL
CORE_EXPORT CCard* FindMeldPartner(const CPlayer* pPlayer, LPCTSTR strCardName);
// "If you both own and control X and a permanent named Y, exile them, then meld them": exiles both cards
// and, if both are in exile, melds them (one of them must be a CMeldCreatureCard). Returns TRUE if melded.
CORE_EXPORT BOOL ExileAndMeld(CCard* pCard, LPCTSTR strPartnerName, const CPlayer* pPlayer);
//____________________________________________________________________________
//
// Surge (You may cast this spell for its surge cost if you or a teammate has cast another spell this turn.)
// The card adds two spells: the normal one and a copy with the surge cost, then calls SetSpells().
// Note: there are no teams in the game, so only the spells cast by the controller count.
// - WasSurgeCostPaid(): for "if its surge cost was paid". It is set when either spell starts resolving
//   (so it is right for "When this creature enters" triggers) and cleared when the permanent leaves the battlefield.
// - Both spells' resolution started callbacks are used by this class.
class CORE_EXPORT CSurgeSupport
{
public:
	CSurgeSupport(CCard* pCard);
	virtual ~CSurgeSupport() {}

	void SetSpells(CSpell* pNormalSpell, CSpell* pSurgeSpell);

	BOOL WasSurgeCostPaid() const { return m_bSurgeCostPaid; }

protected:
	BOOL CanCastWithSurge(BOOL bIncludeTricks);
	bool OnNormalSpellResolving(CAbilityAction* pAction);
	bool OnSurgeSpellResolving(CAbilityAction* pAction);
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CCard* m_pCard;
	BOOL_ m_bSurgeCostPaid;
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};

//____________________________________________________________________________
//
// Crew N (Kaladesh): "Tap any number of other untapped creatures you control with total power N or greater: This
// Vehicle becomes an artifact creature until end of turn." The vehicle becomes the creature strCreature/uID (an
// IsAlsoA entry with the vehicle's power, toughness and keywords, e.g. in ATokens) until the cleanup step, as
// Tezzeret the Seeker's -5 in Shards of Alara. The cost is CCost::AddCrewCost.
// When the crew ability resolves (Aetherdrift), the Vehicle remembers the creatures that crewed it this turn (CrewedIt) and fires
// CREWED_TRIGGER_ID on itself ("Whenever this Vehicle becomes crewed"; "Whenever this creature crews a Vehicle": a CSpecialTrigger
// with SetTriggerIndex(CREWED_TRIGGER_ID) or SADDLE_TRIGGER_ID and a comparer that checks CrewedOrSaddledBy(vehicle, creature)).
#define CREWED_TRIGGER_ID		60404

class CORE_EXPORT CCrewSupport
{
public:
	CCrewSupport(CCard* pVehicle);
	virtual ~CCrewSupport();

	// The crew support of a Vehicle (NULL if the card isn't a Vehicle), e.g. for "target Vehicle becomes an artifact
	// creature until end of turn" (Peacewalker Colossus)
	static CCrewSupport* Find(const CCard* pCard);

	// Adds the crew ability to the vehicle; returns it (for the abilities that also need a trait, etc.)
	CAbility* AddCrewAbility(int nCrew, LPCTSTR strCreature, UINT uID);

	// The vehicle becomes an artifact creature until end of turn (e.g. "When this Vehicle enters, it becomes an
	// artifact creature until end of turn"). Call AddCrewAbility first: it sets the creature.
	void Animate(CPlayer* pController);

	// Did pCard crew the Vehicle this turn (a crew ability that resolved this turn)?
	BOOL CrewedIt(const CCard* pCard) const;
	// Did pCreature crew the Vehicle pVehicle, or saddle the Mount pVehicle, this turn?
	static BOOL CrewedOrSaddledBy(const CCard* pVehicle, const CCard* pCreature);

protected:
	bool OnCrewResolving(CAbilityAction* pAction);

	CCard* m_pVehicle;
	CString m_strCreature;
	UINT m_uID;
	int m_nCrewedTurn;				// the turn the Vehicle was last crewed (-1: never)
	std::vector<CCard*> m_Crewers;	// the creatures that crewed it that turn
};

//____________________________________________________________________________
//
// "This creature saddles Mounts and crews Vehicles as though its power were N greater" (Aetherdrift, the Pilot tokens) and
// "This creature saddles Mounts and crews Vehicles using its toughness rather than its power" (Interface Ace): the creature has a
// member CCrewerSupport m_Crewer(this, N) or m_Crewer(this, 0, TRUE), which registers it. CCrewCost (the cost of crew and saddle)
// counts the power of each creature with GetCrewPower.
class CORE_EXPORT CCrewerSupport
{
public:
	CCrewerSupport(CCard* pCreature, int nPowerBonus, BOOL bUseToughness = FALSE);
	virtual ~CCrewerSupport();

	// The power the creature pCard (pCreature: its creature card, pCard itself or its IsAlsoA entry) counts to crew and saddle
	static int GetCrewPower(const CCard* pCard, const CCreatureCard* pCreature);

protected:
	CCard* m_pCreature;
	int m_nPowerBonus;
	BOOL m_bUseToughness;
};

//____________________________________________________________________________
//
// Saddle N (Outlaws of Thunder Junction, rule 702.171): "Tap any number of other untapped creatures you control with total power N
// or more: This Mount becomes saddled until end of turn. Saddle only as a sorcery." As Crew: the cost is CCost::AddCrewCost. The
// Mount has a CSaddleSupport member (initialized with the card) and calls AddSaddleAbility(N).
// The Mount is saddled until end of turn or until it leaves the battlefield. It remembers the creatures that saddled it this turn
// (SaddledIt, GetSaddlers: "a creature that saddled it this turn"). Becoming saddled fires SADDLE_TRIGGER_ID on the Mount
// ("Whenever this creature becomes saddled": a CSpecialTrigger with SetTriggerIndex, as "whenever you exert");
// GetSaddledCountThisTurn() is 1 the first time each turn. "Whenever this creature attacks while saddled": an attack trigger whose
// context checks IsSaddled().
#define SADDLE_ABILITY_NAME		_T("Saddle")
#define SADDLE_TRIGGER_ID		60367

class CORE_EXPORT CSaddleSupport
{
public:
	CSaddleSupport(CCard* pMount);
	virtual ~CSaddleSupport();

	// The saddle support of a Mount (NULL if the card doesn't have saddle)
	static CSaddleSupport* Find(const CCard* pCard);
	// Is the card a saddled Mount?
	static BOOL IsCardSaddled(const CCard* pCard);

	// Adds the saddle ability to the Mount; returns it
	CAbility* AddSaddleAbility(int nSaddle);

	// Is the Mount saddled (this turn, on the battlefield)?
	BOOL IsSaddled() const;
	// Did pCard saddle the Mount this turn?
	BOOL SaddledIt(const CCard* pCard) const;
	// The creatures that saddled the Mount this turn and are still on the battlefield
	void GetSaddlers(std::vector<CCard*>& saddlers) const;
	// The number of times the Mount became saddled this turn
	int GetSaddledCountThisTurn() const;

	// The Mount becomes saddled (the saddle ability, or an effect); pSaddlers: the creatures that saddled it (may be NULL)
	void Saddle(const std::vector<CCard*>* pSaddlers);

protected:
	bool OnSaddleResolving(CAbilityAction* pAction);
	void OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType);

	CCard* m_pMount;
	int m_nSaddledTurn;				// the turn the Mount was saddled (-1: not saddled)
	int m_nSaddledCount;			// the number of times it became saddled that turn
	std::vector<CCard*> m_Saddlers;	// the creatures that saddled it that turn
	ListenerPtr<CardMovementEventSource::Listener> m_cpAListener;
};
//____________________________________________________________________________
//
// Aftermath (Amonkhet): a split card whose first half is cast only from the hand and whose second half
// ("Aftermath") is cast only from the graveyard. A card cast with the second half is exiled when it leaves the
// stack, as with Flashback (see CStack). The card adds one spell for each half (as Far // Away in Dragon's Maze)
// and calls SetFirstHalf and SetSecondHalf.
#define AFTERMATH_ABILITY_NAME	_T("Aftermath")

class CORE_EXPORT CAftermathSupport
{
public:
	// "Cast this spell only from your hand"
	static void SetFirstHalf(CSpell* pSpell);
	// "Aftermath (Cast this spell only from your graveyard. Then exile it.)". strName: the half's name, for the
	// ability text (e.g. "Leave")
	static void SetSecondHalf(CSpell* pSpell, LPCTSTR strName);
};

//____________________________________________________________________________
//
// Embalm (Amonkhet): "{cost}, Exile this card from your graveyard: Create a token that's a copy of it, except it's a
// white Zombie <types> with no mana cost. Embalm only as a sorcery."
// Eternalize (Hour of Devastation): the same, except the token is a 4/4 black Zombie.
// The card keeps a CEmbalmSupport member and calls AddEmbalmAbility or AddEternalizeAbility.
// Note: the token keeps the printed mana cost (only matters for its mana value).
class CORE_EXPORT CEmbalmSupport
{
public:
	CEmbalmSupport(CCard* pCard);
	virtual ~CEmbalmSupport() {}

	CAbility* AddEmbalmAbility(LPCTSTR strCost);
	CAbility* AddEternalizeAbility(LPCTSTR strCost);

	// Creates the token copy of pCard for pController (also for other effects, e.g. "create a token that's a copy
	// of it, except it's a white Zombie"). bEternalize: a 4/4 black Zombie instead of a white one.
	static void CreateZombieCopy(CCard* pCard, CPlayer* pController, BOOL bEternalize);

protected:
	CAbility* AddAbility(LPCTSTR strCost, BOOL bEternalize);
	bool OnEmbalmResolving(CAbilityAction* pAction);
	bool OnEternalizeResolving(CAbilityAction* pAction);

	CCard* m_pCard;
	CCardFilter m_ThisCardFilter;
};

//____________________________________________________________________________
//
// Exert (Amonkhet): "You may exert this creature as it attacks. When you do, <effect>. (An exerted creature won't
// untap during your next untap step.)"
// The choice is made as an optional attack trigger. Exerting fires EXERT_TRIGGER_ID on the creature (for "whenever
// you exert a creature", with a CSpecialTrigger listening to the controller).
// - AddExertAbility: for effects without targets; the callback (optional) runs after exerting. Returns the ability
//   (e.g. to set its text).
// - For effects with targets, the card adds its own optional attack trigger and calls Exert() when it resolves.
class CORE_EXPORT CExertSupport
{
public:
	CExertSupport(CCard* pCreature);
	virtual ~CExertSupport() {}

	CAbility* AddExertAbility(LPCTSTR strText, CAbility::ResolutionStartedCallback callback = CAbility::ResolutionStartedCallback());

	// The creature won't untap during its controller's next untap step; fires EXERT_TRIGGER_ID
	static void Exert(CCard* pCreature);

protected:
	bool OnExertResolving(CAbilityAction* pAction);

	CCard* m_pCreature;
	CAbility::ResolutionStartedCallback m_Callback;
};

//____________________________________________________________________________
//
// Explore (Ixalan): "Reveal the top card of your library. Put that card into your hand if it's a land. Otherwise, put
// a +1/+1 counter on this creature, then put the card back or put it into your graveyard."
// Exploring fires EXPLORE_TRIGGER_ID on the creature (for "whenever a creature you control explores", with a
// CSpecialTrigger listening to the controller, as Exert).
// - AddExploreEnterAbility: "When this creature enters, it explores." The callback (optional) runs after exploring.
// - Explore: for other effects (e.g. "whenever this creature attacks, it explores").
class CORE_EXPORT CExploreSupport
{
public:
	CExploreSupport(CCard* pCreature);
	virtual ~CExploreSupport() {}

	CAbility* AddExploreEnterAbility(CAbility::ResolutionStartedCallback callback = CAbility::ResolutionStartedCallback());

	// The creature explores (its controller reveals the top card of their library); fires EXPLORE_TRIGGER_ID
	static void Explore(CCard* pCreature);

protected:
	bool OnExploreResolving(CAbilityAction* pAction);

	CCard* m_pCreature;
	CAbility::ResolutionStartedCallback m_Callback;
};

//____________________________________________________________________________
//
// Ascend (Rivals of Ixalan): "Any time you control ten or more permanents and you don't have the city's blessing, you
// get the city's blessing for the rest of the game." The city's blessing is kept by the player (CPlayer::
// HasCityBlessing). It isn't a triggered ability: it's checked by CZone::AddCard every time a card enters a battlefield,
// before the "enters" events fire, so the entering permanent already sees the blessing.
// - Permanents with ascend have a member CAscendSupport m_Ascend(this), which registers them (see HasAscend).
// - Instants and sorceries with ascend call CheckSpell(controller) when they resolve, before checking the blessing.
// The permanents are counted without the animation tokens (IsAlsoA) of crewed Vehicles and animated cards.
class CORE_EXPORT CAscendSupport
{
public:
	CAscendSupport(CCard* pPermanent);
	virtual ~CAscendSupport();

	// Does the card have ascend (as a permanent)?
	static BOOL HasAscend(const CCard* pCard);

	// The number of permanents the player controls
	static int CountPermanents(CPlayer* pPlayer);

	// Gives the city's blessing to the player if they control ten or more permanents and one of them has ascend
	static void CheckPermanents(CPlayer* pPlayer);

	// Ascend on a resolving instant or sorcery: gives the city's blessing if the player controls ten or more permanents.
	// Returns whether the player has the city's blessing.
	static BOOL CheckSpell(CPlayer* pPlayer);

protected:
	CCard* m_pPermanent;
};

//____________________________________________________________________________
//
// Sagas (Dominaria): an enchantment with chapter abilities (rule 714). The Saga gets a lore counter as it enters and
// as its controller's precombat (first) main phase begins (turn-based actions, without the stack: SetSkipStack).
// Each chapter ability is a real triggered ability (it uses the stack and chooses its targets when it triggers): it
// listens to SAGA_CHAPTER_TRIGGER_ID + N, which AddLoreCounters fires on the Saga for each chapter N whose number the
// lore counters reach (from less than N to at least N). When the final chapter ability resolves, the Saga is
// sacrificed if it still has at least as many lore counters as its final chapter number.
// - Member CSagaSupport m_Saga(this, nFinalChapter) and m_Saga.AddChapter(N, callback) for each chapter ("I, II" adds
//   two chapters). AddChapterTarget returns the CTargeting (creatures by default) and its callback returns false.
// - CSagaSupport::Find(card) says whether a card is a Saga (also in the hand, for HistoricComparer).
#define LORE_COUNTER		_T("lore counter")

class CORE_EXPORT CSagaSupport
{
public:
	CSagaSupport(CCard* pSaga, int nFinalChapter);
	virtual ~CSagaSupport();

	static CSagaSupport* Find(const CCard* pCard);

	CAbility* AddChapter(int nChapter, CAbility::ResolutionStartedCallback callback);
	CTargeting* AddChapterTarget(int nChapter, CAbility::ResolutionStartedCallback callback, Characteristic characteristic);

	// Puts lore counters on the Saga and triggers the chapters they reach (from nFirstChapter: read ahead skips the others)
	void AddLoreCounters(int nCount, int nFirstChapter = 1);

	// Read ahead (Dominaria United, rule 714.3b): as the Saga enters, its controller chooses a chapter number; it enters with
	// that many lore counters and only that chapter triggers
	void SetReadAhead() { m_bReadAhead = TRUE; }
	int GetLoreCounters() const;
	int GetFinalChapter() const { return m_nFinalChapter; }

protected:
	// (the turn-based actions skip the stack: BeforeResolveSelectionCallback, not ResolutionStartedCallback)
	bool OnEntering(CTriggeredAbility<>::TriggeredActionType* pAction);
	bool OnMainPhase(CTriggeredAbility<>::TriggeredActionType* pAction);
	void OnReadAheadSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
		DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5);
	bool SetMainPhaseContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const;
	bool OnChapterResolving(CAbilityAction* pAction);
	void AddChapterAbility(CAbility* pAbility, int nChapter, CAbility::ResolutionStartedCallback callback);

	struct Chapter
	{
		CAbility* pAbility;
		int nChapter;
		CAbility::ResolutionStartedCallback callback;
	};

	CCard* m_pSaga;
	int m_nFinalChapter;
	std::vector<Chapter> m_Chapters;
	BOOL m_bReadAhead;
	CSelectionSupport m_ReadAheadSelection;
};

//____________________________________________________________________________
//
// Historic (Dominaria, rule 700.6): a card or permanent with the legendary supertype, the artifact card type or the
// Saga subtype (for "whenever you cast a historic spell", a CWhenSpellCast with this comparer)
struct CORE_EXPORT HistoricComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const;

	virtual HistoricComparer* Clone() const
	{
		return new HistoricComparer();
	}
};

//____________________________________________________________________________
//
// "Hexproof from [quality]" (Dominaria): the permanent can't be the target of spells or abilities with that quality
// that its opponents control. Member CHexproofFromSupport m_HexproofFrom(this, comparer) (e.g. a CardTypeComparer of a
// color); CTargeting::TargetAllowed (Target.cpp) checks IsHexproofFrom.
class CORE_EXPORT CHexproofFromSupport
{
public:
	CHexproofFromSupport(CCard* pCard, CardComparer* pComparer);
	virtual ~CHexproofFromSupport();

	// Can't pTarget be the target of a spell or ability of pSource (a card of another controller)?
	static BOOL IsHexproofFrom(const CCard* pTarget, const CCard* pSource);

protected:
	CCard* m_pCard;
	CCardFilter m_SourceFilter;
};

//____________________________________________________________________________
//
class CORE_EXPORT CChancellorCreatureCard : public CCreatureCard
{
protected:
	CChancellorCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
						LPCTSTR strCostText, Power nPower, Life nToughness);

	virtual ~CChancellorCreatureCard() {}

public:
	BOOL_ bIsRevealed;
	void RevealAtBeginning();

protected:
	int EffectUID;
	CString EffectName;
};

//____________________________________________________________________________
//
class CTokenCreature : public CCreatureCard
{
protected:
	CTokenCreature(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
				   LPCTSTR strCostText, Power nPower, Life nToughness)
		: CCreatureCard(pGame, strCardName, cardType, creatureType, uID, strCostText, nPower, nToughness)
	, bCounterWatching(FALSE)
	, bVariable(FALSE)
	, IsCopied(0)
	{
	}

	virtual ~CTokenCreature() {}

public:
	void SetUID(UINT pInt) {m_uID=pInt;}
	UINT GetUID() {return m_uID;}
	void SetTokenFullName(LPCTSTR pName) {m_strCardName = pName;}
	LPCTSTR GetTokenFullName() {return m_strCardName;}

	bool IsCounterWatching() {return bCounterWatching == TRUE;}
	bool IsVariable() {return bVariable == TRUE;}

	OVERRIDE (void, Move)(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);
	// values for special tokens
	int_ IsCopied;
	CCard* pPreviousCard;
	CCard* pOriginatingCard;

	SingleCreatureType pCreatureType;
	void SetPrintedCardName(LPCTSTR PrintedCardName) { m_strPrintedCardName = PrintedCardName; };
	CString strVariableName;

protected:
	UINT	m_uID;
	LPCTSTR m_strCardName;

	BOOL bCounterWatching;
	BOOL bVariable;
};

//____________________________________________________________________________
//
class CCounterWatchingTokenCreature : public CTokenCreature
{
protected:
	CCounterWatchingTokenCreature(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
				   LPCTSTR strCostText, Power nPower, Life nToughness)
		: CTokenCreature(pGame, strCardName, cardType, creatureType, uID, strCostText, nPower, nToughness)
	{
		bCounterWatching = TRUE;
	}

	virtual ~CCounterWatchingTokenCreature() {}
};

//____________________________________________________________________________
//
class CVariableTokenCreature : public CTokenCreature
{
protected:
	CVariableTokenCreature(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
				   LPCTSTR strCostText, Power nPower, Life nToughness)
		: CTokenCreature(pGame, strCardName, cardType, creatureType, uID, strCostText, nPower, nToughness)
	{
		bVariable = TRUE;
	}

	virtual ~CVariableTokenCreature() {}
};

//____________________________________________________________________________
//
class CORE_EXPORT CFlipCreatureCard : public CCreatureCard
{
protected:
	CFlipCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
					  LPCTSTR strCostText, Power nPower, Life nToughness,
					  Power nPower2, Life nToughness2, LPCTSTR nFlipCardName);	

public:
	void Flip();
	BOOL CanPlayFlipped(BOOL bIncludeTricks);
	BOOL CanPlayUnflipped(BOOL bIncludeTricks);

	void AddCardModifier(CCardModifier* pModifier) { m_CardModifiers.Add(pModifier); }
	void AddCreatureModifier(CCreatureModifier* pModifier) { m_CreatureModifiers.Add(pModifier); }

	CCreatureModifiers	GetCreatureModifiers()  {return m_CreatureModifiers;}
	CCardModifiers		GetCardModifiers()  {return m_CardModifiers;}

	OVERRIDE (CString, GetCardName)(BOOL bIncludeDetails = TRUE) const;
	OVERRIDE (void, Move)(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);

protected:
	LPCTSTR m_strFlipCardName;
	Power m_nPowerDelta;
	Life m_nLifeDelta;
	bool b_AddLegendary; //TODO Move to card code

	CCreatureModifiers	m_CreatureModifiers;
	CCardModifiers		m_CardModifiers;

private:
	OVERRIDE (CString, GetPrintedCardName)() const;
	OVERRIDE (CString, GetSecondPrintedCardName)() const;
};

//____________________________________________________________________________
//
class CORE_EXPORT CDoubleFacedCreatureCard : public CCreatureCard
{
protected:
	CDoubleFacedCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
					  LPCTSTR strCostText, Power nPower, Life nToughness,
					  Power nPower2, Life nToughness2, LPCTSTR nFlipCardName);	

public:
	void Transform();
	BOOL CanPlaySecondFace(BOOL bIncludeTricks) const;
	BOOL CanPlayFirstFace(BOOL bIncludeTricks) const;

	void AddCardModifier(CCardModifier* pModifier) { m_CardModifiers.Add(pModifier); }
	void AddCreatureModifier(CCreatureModifier* pModifier) { m_CreatureModifiers.Add(pModifier); }

	CCreatureModifiers	GetCreatureModifiers()  {return m_CreatureModifiers;}
	CCardModifiers		GetCardModifiers()  {return m_CardModifiers;}

	OVERRIDE (DWORD, GetConvertedManaCost)() const;
	OVERRIDE (DWORD, GetManaCost)(CManaCostBase::Color manaCost, BOOL bMax = TRUE);
	OVERRIDE (CString, GetCardName)(BOOL bIncludeDetails = TRUE) const;
	OVERRIDE (void, Move)(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);

protected:
	LPCTSTR m_strDFCardName;
	Power m_nPowerDelta;
	Life m_nLifeDelta;

	CCreatureModifiers	m_CreatureModifiers;
	CCardModifiers		m_CardModifiers;

	friend CFaceTransformModifier;
	friend CGraveyardFaceTransformModifier;
	friend class CDayNightSupport;
	void FirstFace();
	void SecondFace(BOOL bFireTransformTrigger = TRUE);	// melding is not transforming: no transform trigger

private:
	OVERRIDE (CString, GetPrintedCardName)() const;
	OVERRIDE (CString, GetSecondPrintedCardName)() const;
};

//____________________________________________________________________________
//
// Meld (Eldritch Moon): two cards a player both owns and controls are exiled and melded into one permanent,
// represented by both cards. The meld pair has a host card: a double-faced creature whose second face is
// the melded permanent; the other card stays in exile, linked to the host, while they are melded.
// When the melded permanent leaves the battlefield, both cards go to the same zone (the host returns to its
// first face, as any double-faced card). Its mana value is the total of the mana values of both cards.
// The abilities of the melded permanent go in the host class, gated with CanPlaySecondFace (as transform cards).
class CORE_EXPORT CMeldCreatureCard : public CDoubleFacedCreatureCard
{
protected:
	CMeldCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
					  LPCTSTR strCostText, Power nPower, Life nToughness,
					  Power nMeldedPower, Life nMeldedToughness, LPCTSTR strMeldedCardName);

public:
	// Both cards must be in exile: puts the host onto the battlefield as the melded permanent under its owner's control
	void MeldWith(CCard* pPartner);
	CCard* GetMeldedCard() const { return m_pMeldedCard; }

	OVERRIDE (DWORD, GetConvertedManaCost)() const;
	OVERRIDE (void, Move)(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);

protected:
	CCard* m_pMeldedCard;	// the other card of the melded permanent (in exile), NULL if not melded
};

//____________________________________________________________________________
//
class CORE_EXPORT CMorphCreatureCard : public CCreatureCard
{
protected:
	CMorphCreatureCard(CGame* pGame, LPCTSTR strCardName, CardType cardType, const CreatureType& creatureType, UINT uID,
					  LPCTSTR strCostText, Power nPower, Life nToughness, LPCTSTR unMorphstrCardName);	

public:
	void Morph();
	void UnMorph();

	CAbility* GetMorphAbility() {return m_nMorphAbility;}

	BOOL CanPlayMorph(BOOL bIncludeTricks);
	BOOL CanPlayUnMorph(BOOL bIncludeTricks);

	void AddCreatureType(SingleCreatureType pType);
	void AddCardKeyword(CardKeyword pKeyword);
	void AddCreatureKeyword(CreatureKeyword pKeyword);

	void AddCardModifier(CCardModifier* pModifier) { m_CardModifiers.Add(pModifier); }
	void AddCreatureModifier(CCreatureModifier* pModifier) { m_CreatureModifiers.Add(pModifier); }

	CCreatureModifiers	GetCreatureModifiers()  {return m_CreatureModifiers;}
	CCardModifiers		GetCardModifiers()		{return m_CardModifiers;}

	int GetMorphNumber() const {return m_number;}

	OVERRIDE (DWORD, GetConvertedManaCost)() const;
	OVERRIDE (DWORD, GetManaCost)(CManaCostBase::Color manaCost, BOOL bMax = TRUE);
	OVERRIDE (CString, GetCardName)(BOOL bIncludeDetails = TRUE) const;
	OVERRIDE (void, Move)(CZone* pToZone, const CPlayer* pByPlayer, MoveType moveType, CardPlacement cardPlacement = CardPlacement::Top, BOOL can_dredge = TRUE);

protected:
	LPCTSTR m_strMorphCardName;
	Power m_nPowerDelta;
	Life m_nLifeDelta;

	CCreatureModifiers	m_CreatureModifiers;
	CCardModifiers		m_CardModifiers;

	void RevertMorph();

private:
	int_ p_type;
	int_ m_number;

	OVERRIDE (CString, GetSecondCardName)(BOOL bIncludeDetails = TRUE) const;
	OVERRIDE (CString, GetPrintedCardName)() const;
	OVERRIDE (CString, GetSecondPrintedCardName)() const;

	CAbility* m_nMorphAbility;
};

//____________________________________________________________________________
//