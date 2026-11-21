#include "stdafx.h"
#include "CardTherosBeyondDeath.h"

#define new DEBUG_NEW

#define DEFINE_CARD(C)	\
	if (!_tcslen(strCardName))	\
	{ cardClassNames.push_back(_T(#C)); }	\
	else	\
	if (!_tcsicmp(strCardName, _T(#C))) { cpCard = counted_ptr<CCard>(new C(pGame, uID)); break; }

//____________________________________________________________________________
//
// Helpers (from Ixalan, see no_vale/PATRONES_MOTOR.md)

#define SAGA_CHAPTER(n, C, f)	m_Saga.AddChapter(n, CAbility::ResolutionStartedCallback(this, &C::f))
#define ELEMENTAL_BIRD_A_TOKEN_NAME		_T("Elemental Bird (A)")
#define ELEMENTAL_BIRD_A_TOKEN_ID		55137
#define AJANIS_PRIDEMATE_TOKEN_NAME		_T("Ajani's Pridemate")
#define AJANIS_PRIDEMATE_TOKEN_ID		55138
#define CHANDRA_AWAKENED_EMBLEM_NAME	_T("Chandra, Awakened Inferno Emblem")
#define CHANDRA_AWAKENED_EMBLEM_ID		61162
#define ELEMENTAL_S_TOKEN_NAME			_T("Elemental (S)")
#define ELEMENTAL_S_TOKEN_ID			62052
#define DEMON_E_TOKEN_NAME		_T("Demon (E)")
#define DEMON_E_TOKEN_ID		55048
#define GOLEM_F_TOKEN_NAME		_T("Golem (F)")
#define GOLEM_F_TOKEN_ID		55139
#define SPIRIT_S_TOKEN_NAME		_T("Spirit (S)")
#define SPIRIT_S_TOKEN_ID		55076
#define ELEMENTAL_AZ_TOKEN_NAME		_T("Elemental (AZ)")
#define ELEMENTAL_AZ_TOKEN_ID		64140
#define TREASURE_TOKEN_NAME		_T("Treasure")
#define TREASURE_TOKEN_ID		55102
#define DINOSAUR_A_TOKEN_NAME	_T("Dinosaur (A)")
#define DINOSAUR_A_TOKEN_ID		55103
#define PIRATE_A_TOKEN_NAME		_T("Pirate (A)")
#define PIRATE_A_TOKEN_ID		55104
#define ILLUSION_C_TOKEN_NAME	_T("Illusion (C)")
#define ILLUSION_C_TOKEN_ID		55105
#define VAMPIRE_E_TOKEN_NAME	_T("Vampire (E)")
#define VAMPIRE_E_TOKEN_ID		55106
#define MERFOLK_A_TOKEN_NAME	_T("Merfolk (A)")
#define MERFOLK_A_TOKEN_ID		55107
#define LANDMARK_COUNTER	_T("landmark counter")
#define CHARGE_COUNTER		_T("charge counter")
#define ELEMENTAL_AW_TOKEN_NAME	_T("Elemental (AW)")
#define ELEMENTAL_AW_TOKEN_ID	64128
#define HUATLI_RADIANT_CHAMPION_EMBLEM_NAME	_T("Huatli, Radiant Champion Emblem")
#define HUATLI_RADIANT_CHAMPION_EMBLEM_ID	61151
#define VRASKA_SCHEMING_GORGON_EFFECT_NAME	_T("Vraska, Scheming Gorgon Effect")
#define VRASKA_SCHEMING_GORGON_EFFECT_ID	61152
#define SAPROLING_TOKEN_NAME	_T("Saproling (K)")
#define SAPROLING_TOKEN_ID		62002
#define ELEMENTAL_ZC_TOKEN_NAME	_T("Elemental (ZC)")
#define ELEMENTAL_ZC_TOKEN_ID	55108
#define PREY_COUNTER	_T("prey counter")
#define SOLDIER_O_TOKEN_NAME	_T("Soldier (O)")
#define SOLDIER_O_TOKEN_ID		62060
#define SILVER_COUNTER		_T("silver counter")
#define CONSTRUCT_C_TOKEN_NAME	_T("Construct (C)")
#define CONSTRUCT_C_TOKEN_ID	55109
#define TEFERI_HERO_EFFECT_NAME	_T("Teferi, Hero of Dominaria Effect")
#define TEFERI_HERO_EFFECT_ID	61153
#define TEFERI_HERO_EMBLEM_NAME	_T("Teferi, Hero of Dominaria Emblem")
#define TEFERI_HERO_EMBLEM_ID	61154
#define KNIGHT_E_TOKEN_NAME				_T("Knight (E)")
#define KNIGHT_E_TOKEN_ID				55046
#define CLERIC_C_TOKEN_NAME				_T("Cleric (C)")
#define CLERIC_C_TOKEN_ID				55110
#define DEMON_F_TOKEN_NAME				_T("Demon (F)")
#define DEMON_F_TOKEN_ID				55111
#define NIGHTMARE_HORROR_A_TOKEN_NAME	_T("Nightmare Horror (A)")
#define NIGHTMARE_HORROR_A_TOKEN_ID		55112
#define ANIMATED_ARTIFACT_A_TOKEN_NAME	_T("Animated Artifact (A)")
#define ANIMATED_ARTIFACT_A_TOKEN_ID	64000
#define AIM_COUNTER						_T("aim counter")
#define WEATHERLIGHT_VEHICLE_NAME	_T("Weatherlight (Vehicle)")
#define WEATHERLIGHT_VEHICLE_ID		64129
#define ELEMENTAL_AX_TOKEN_NAME	_T("Elemental (AX)")
#define ELEMENTAL_AX_TOKEN_ID	64130
#define ELEMENTAL_Y_TOKEN_NAME		_T("Elemental (Y)")
#define ELEMENTAL_Y_TOKEN_ID		55063
#define KAROX_BLADEWING_TOKEN_NAME	_T("Karox Bladewing")
#define KAROX_BLADEWING_TOKEN_ID	55113
#define ZOMBIE_KNIGHT_TOKEN_NAME	_T("Zombie Knight")
#define ZOMBIE_KNIGHT_TOKEN_ID		55114
#define KNIGHT_E_TOKEN_NAME		_T("Knight (E)")
#define KNIGHT_E_TOKEN_ID		55046
#define AJANI_ADVERSARY_EMBLEM_NAME		_T("Ajani, Adversary of Tyrants Emblem")
#define AJANI_ADVERSARY_EMBLEM_ID		61155
#define TEZZERET_ARTIFICE_EMBLEM_NAME	_T("Tezzeret, Artifice Master Emblem")
#define TEZZERET_ARTIFICE_EMBLEM_ID		61156
#define VIVIEN_REID_EMBLEM_NAME			_T("Vivien Reid Emblem")
#define VIVIEN_REID_EMBLEM_ID			61157
#define THOPTER_D_TOKEN_NAME			_T("Thopter (D)")
#define THOPTER_D_TOKEN_ID				55053
#define DRAGON_J_TOKEN_NAME				_T("Dragon (J)")
#define DRAGON_J_TOKEN_ID				55062
#define AVATAR_A_TOKEN_NAME		_T("Avatar (A)")
#define AVATAR_A_TOKEN_ID		55115
#define ZOMBIE_P_TOKEN_NAME		_T("Zombie (P)")
#define ZOMBIE_P_TOKEN_ID		55009
#define BAT_A_TOKEN_NAME		_T("Bat (A)")
#define BAT_A_TOKEN_ID			2803
#define OX_A_TOKEN_NAME			_T("Ox (A)")
#define OX_A_TOKEN_ID			55116
#define GOLD_COUNTER			_T("gold counter")
#define CAT_G_TOKEN_NAME		_T("Cat (G)")
#define CAT_G_TOKEN_ID			55098
#define ANGEL_M_TOKEN_NAME		_T("Angel (M)")
#define ANGEL_M_TOKEN_ID		55117
#define BEAST_O_TOKEN_NAME			_T("Beast (O)")
#define BEAST_O_TOKEN_ID			55037
#define ELF_WARRIOR_D_TOKEN_NAME	_T("Elf Warrior (D)")
#define ELF_WARRIOR_D_TOKEN_ID		55052
#define GOBLIN_C_TOKEN_NAME		_T("Goblin (C)")
#define GOBLIN_C_TOKEN_ID		2702
#define RAL_IZZET_VICEROY_EMBLEM_NAME		_T("Ral, Izzet Viceroy Emblem")
#define RAL_IZZET_VICEROY_EMBLEM_ID			61158
#define VRASKA_GOLGARI_QUEEN_EMBLEM_NAME	_T("Vraska, Golgari Queen Emblem")
#define VRASKA_GOLGARI_QUEEN_EMBLEM_ID		61159
#define DOMRI_CHAOS_BRINGER_EMBLEM_NAME	_T("Domri, Chaos Bringer Emblem")
#define DOMRI_CHAOS_BRINGER_EMBLEM_ID	61160
#define ZOMBIE_P_TOKEN_NAME		_T("Zombie (P)")
#define ZOMBIE_P_TOKEN_ID		55009
#define SPIRIT_C_TOKEN_NAME		_T("Spirit (C)")
#define SPIRIT_C_TOKEN_ID		2815
#define GROWTH_COUNTER			_T("growth counter")
#define BEAST_S_TOKEN_NAME			_T("Beast (S)")
#define BEAST_S_TOKEN_ID			55122
#define FROG_LIZARD_A_TOKEN_NAME	_T("Frog Lizard (A)")
#define FROG_LIZARD_A_TOKEN_ID		55123
#define SPHINX_B_TOKEN_NAME			_T("Sphinx (B)")
#define SPHINX_B_TOKEN_ID			55124
#define GOBLIN_C_TOKEN_NAME			_T("Goblin (C)")
#define GOBLIN_C_TOKEN_ID			2702
#define CENTAUR_E_TOKEN_NAME		_T("Centaur (E)")
#define CENTAUR_E_TOKEN_ID			55125
#define HUMAN_C_TOKEN_NAME		_T("Human (C)")
#define HUMAN_C_TOKEN_ID		62013
#define OOZE_G_TOKEN_NAME		_T("Ooze (G)")
#define OOZE_G_TOKEN_ID			55126
#define ILLUSION_D_TOKEN_NAME	_T("Illusion (D)")
#define ILLUSION_D_TOKEN_ID		55127
#define ELEMENTAL_AK_TOKEN_NAME		_T("Elemental AK")
#define ELEMENTAL_AK_TOKEN_ID		64041
#define PROLIFERATE_TRIGGER_INDEX	7701		// index of the special trigger of CProliferateSupport (per card)
#define CITIZEN_A_TOKEN_NAME		_T("Citizen (A)")
#define CITIZEN_A_TOKEN_ID			64131
#define ZOMBIE_ARMY_A_TOKEN_NAME		_T("Zombie Army (A)")
#define ZOMBIE_ARMY_A_TOKEN_ID			55128
#define WIZARD_A_TOKEN_NAME				_T("Wizard (A)")
#define WIZARD_A_TOKEN_ID				55129
#define WALL_C_TOKEN_NAME				_T("Wall (C)")
#define WALL_C_TOKEN_ID					55130
#define ASSASSIN_A_TOKEN_NAME			_T("Assassin (A)")
#define ASSASSIN_A_TOKEN_ID				55131
#define SPIRIT_T_TOKEN_NAME				_T("Spirit (T)")
#define SPIRIT_T_TOKEN_ID				55132
#define WOLF_K_TOKEN_NAME				_T("Wolf (K)")
#define WOLF_K_TOKEN_ID					55004
#define ZOMBIE_P_TOKEN_NAME				_T("Zombie (P)")
#define ZOMBIE_P_TOKEN_ID				55009
#define DRAGON_H_TOKEN_NAME				_T("Dragon (H)")
#define DRAGON_H_TOKEN_ID				55027
#define DEVIL_A_TOKEN_NAME				_T("Devil (A)")
#define DEVIL_A_TOKEN_ID				55079
#define SERVO_A_TOKEN_NAME				_T("Servo (A)")
#define SERVO_A_TOKEN_ID				55090
#define ANIMATED_GIDEON_BLACKBLADE_NAME	_T("Animated Gideon Blackblade")
#define ANIMATED_GIDEON_BLACKBLADE_ID	64132
#define ANIMATED_GIDEON_OATHSWORN_NAME	_T("Animated Gideon, the Oathsworn")
#define ANIMATED_GIDEON_OATHSWORN_ID	64133
#define DRAGON_AF_TOKEN_NAME			_T("Dragon (AF)")
#define DRAGON_AF_TOKEN_ID				64134
#define ELEMENTAL_AY_TOKEN_NAME			_T("Elemental (AY)")
#define ELEMENTAL_AY_TOKEN_ID			64135
#define ANIMATED_ARTIFACT_B_TOKEN_NAME	_T("Animated Artifact B")
#define ANIMATED_ARTIFACT_B_TOKEN_ID	64058
#define NISSA_WHO_SHAKES_EMBLEM_NAME	_T("Nissa, Who Shakes the World Emblem")
#define NISSA_WHO_SHAKES_EMBLEM_ID		61161
#define MIZZIUM_TANK_VEHICLE_NAME			_T("Mizzium Tank (Vehicle)")
#define MIZZIUM_TANK_VEHICLE_ID				64136
#define PARHELION_II_VEHICLE_NAME			_T("Parhelion II (Vehicle)")
#define PARHELION_II_VEHICLE_ID				64137
#define SILENT_SUBMERSIBLE_VEHICLE_NAME		_T("Silent Submersible (Vehicle)")
#define SILENT_SUBMERSIBLE_VEHICLE_ID		64138
#define SOLDIER_U_TOKEN_NAME		_T("Soldier (U)")
#define SOLDIER_U_TOKEN_ID			55133
#define CITIZEN_B_TOKEN_NAME		_T("Citizen (B)")
#define CITIZEN_B_TOKEN_ID			55134
#define ANGEL_M_TOKEN_NAME			_T("Angel (M)")
#define ANGEL_M_TOKEN_ID			55117
#define VITU_GHAZI_A_TOKEN_NAME		_T("Vitu-Ghazi (A)")
#define VITU_GHAZI_A_TOKEN_ID		64139
#define ZOMBIE_WARRIOR_A_TOKEN_NAME		_T("Zombie Warrior (A)")
#define ZOMBIE_WARRIOR_A_TOKEN_ID		55135
#define VOJA_TOKEN_NAME				_T("Voja, Friend to Elves")
#define VOJA_TOKEN_ID				55136
#define DWARF_A_TOKEN_NAME		_T("Dwarf (A)")
#define DWARF_A_TOKEN_ID		55148
#define WOLF_M_TOKEN_NAME				_T("Wolf (M)")
#define WOLF_M_TOKEN_ID					55149
#define ELK_A_TOKEN_NAME				_T("Elk (A)")
#define ELK_A_TOKEN_ID					64141
#define GARRUK_CURSED_EMBLEM_NAME		_T("Garruk, Cursed Huntsman Emblem")
#define GARRUK_CURSED_EMBLEM_ID			61163
#define FAERIE_A_TOKEN_NAME				_T("Faerie (A)")
#define FAERIE_A_TOKEN_ID				55150
#define HUMAN_WARRIOR_A_TOKEN_NAME		_T("Human Warrior (A)")
#define HUMAN_WARRIOR_A_TOKEN_ID		55151
#define HUMAN_CLERIC_B_TOKEN_NAME		_T("Human Cleric (B)")
#define HUMAN_CLERIC_B_TOKEN_ID			55152
#define HUMAN_ROGUE_A_TOKEN_NAME		_T("Human Rogue (A)")
#define HUMAN_ROGUE_A_TOKEN_ID			55153
#define MOUSE_A_TOKEN_NAME				_T("Mouse (A)")
#define MOUSE_A_TOKEN_ID				55154
#define ENCHANTED_CARRIAGE_VEHICLE_NAME	_T("Enchanted Carriage (Vehicle)")
#define ENCHANTED_CARRIAGE_VEHICLE_ID	64142
#define GIANT_AC_TOKEN_NAME				_T("Giant (AC)")
#define GIANT_AC_TOKEN_ID				55155
#define BOAR_C_TOKEN_NAME				_T("Boar (C)")
#define BOAR_C_TOKEN_ID					55156
#define HUMAN_A_TOKEN_NAME				_T("Human (A)")
#define HUMAN_A_TOKEN_ID				2948
#define BEAR_A_TOKEN_NAME				_T("Bear (A)")
#define BEAR_A_TOKEN_ID					2830
#define RAT_A_TOKEN_NAME				_T("Rat (A)")
#define RAT_A_TOKEN_ID					2745
#define GOAT_A_TOKEN_NAME				_T("Goat (A)")
#define GOAT_A_TOKEN_ID					2847

// "{T}: Add <mana>." (colorless with _T("1"))
static void AddTapManaAbility(CCard* pCard, LPCTSTR strMana)
{
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(pCard, _T(""), AbilityType::Activated, strMana));
	cpAbility->AddTapCost();
	pCard->AddAbility(cpAbility.GetPointer());
}

// "{T}: Add {C}."
static void AddColorlessManaAbility(CCard* pCard)
{
	AddTapManaAbility(pCard, _T("1"));
}

// Search pPlayer's library for up to nMax cards that pass pFilter, put them onto the battlefield (tapped if bTapped),
// then shuffle (as Harvest Season's search in Amonkhet)
static void SearchToBattlefield(CGame* pGame, CPlayer* pPlayer, int nMax, const CCardFilter* pFilter, BOOL bTapped)
{
	CCountedCardContainer cards;
	CZoneModifier pModifier = CZoneModifier(pGame, ZoneId::Library, SpecialNumber::All,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer, &cards);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(nMax), // up to N cards
		CZoneModifier::RoleType::PrimaryPlayer, // select by
		CZoneModifier::RoleType::AllPlayers, // reveal to
		pFilter, // what cards
		ZoneId::Battlefield, // if selected, move cards to
		CZoneModifier::RoleType::PrimaryPlayer, // under this player's control
		CardPlacement::Top, // placement
		MoveType::Others, // move type
		CZoneModifier::RoleType::PrimaryPlayer); // order selected cards by this player
	pModifier.ApplyTo(pPlayer);

	if (bTapped)
	{
		CCardOrientationModifier pTapModifier = CCardOrientationModifier(TRUE);
		for (int i = 0; i < cards.GetSize(); ++i)
			if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
				pTapModifier.ApplyTo(cards.GetAt(i));
	}

	pPlayer->GetZoneById(ZoneId::Library)->Shuffle();
}

// The creatures on the battlefield controlled by pPlayer (bControlled) or by the other players (!bControlled)
static void GetCreatures(CGame* pGame, CPlayer* pPlayer, BOOL bControlled, CCountedCardContainer& creatures)
{
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
	{
		CPlayer* pOwner = pGame->GetPlayer(ip);
		if ((pOwner == pPlayer) != (bControlled == TRUE))
			continue;

		CZone* pBattlefield = pOwner->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard->GetCardType().IsCreature() && dynamic_cast<CCreatureCard*>(pCard))
				creatures.AddCard(pCard, CardPlacement::Top);
		}
	}
}

// The creature gets +N/+N (and the keyword, if any) until end of turn (as Aether Revolt)
static void PumpCreature(CCard* pCard, int nPower, int nToughness, CreatureKeyword keyword = CreatureKeyword::Null)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return;

	CPowerModifier pPowerModifier = CPowerModifier(Power(nPower));
	pPowerModifier.ApplyTo(pCreature);
	CLifeModifier pLifeModifier = CLifeModifier(Life(nToughness), pCreature, PreventableType::NotPreventable, DamageType::NotDealingDamage);
	pLifeModifier.ApplyTo(pCreature);

	if (keyword != CreatureKeyword::Null)
	{
		CCreatureKeywordModifier pModifier;
		pModifier.GetModifier().SetToAdd(keyword);
		pModifier.GetModifier().SetOneTurnOnly(TRUE);
		pModifier.ApplyTo(pCreature);
	}
}

// "pSource deals nDamage damage to pTarget" (a creature)
static void DealDamageToCreature(CCard* pSource, CCard* pTarget, int nDamage)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pTarget);
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield || nDamage <= 0)
		return;

	CLifeModifier pModifier = CLifeModifier(Life(-nDamage), pSource, PreventableType::Preventable,
		DamageType::AbilityDamage | DamageType::NonCombatDamage);
	pModifier.ApplyTo(pCreature);
}

static void GainLife(CCard* pSource, CPlayer* pPlayer, int nLife)
{
	CLifeModifier pModifier = CLifeModifier(Life(nLife), pSource, PreventableType::NotPreventable, DamageType::NotDealingDamage);
	pModifier.ApplyTo(pPlayer);
}

static void DrawCards(CGame* pGame, CPlayer* pPlayer, int nCount)
{
	CDrawCardModifier pModifier = CDrawCardModifier(pGame, MinimumValue(nCount), MaximumValue(nCount));
	pModifier.ApplyTo(pPlayer);
}

// The player discards nCount cards of their choice (as Amonkhet)
static void DiscardCards(CGame* pGame, CPlayer* pPlayer, int nCount)
{
	int nHand = pPlayer->GetZoneById(ZoneId::Hand)->GetSize();
	if (nCount > nHand)
		nCount = nHand;
	if (nCount <= 0)
		return;

	CZoneModifier pModifier = CZoneModifier(pGame,
		ZoneId::Hand, SpecialNumber::All,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(nCount), MaximumValue(nCount), // select cards to discard
		CZoneModifier::RoleType::PrimaryPlayer, // select by
		CZoneModifier::RoleType::PrimaryPlayer, // reveal to
		CCardFilter::GetFilter(_T("cards")), // what cards
		ZoneId::Graveyard, // if selected, move cards to
		CZoneModifier::RoleType::PrimaryPlayer, // select by this player
		CardPlacement::Top, // put selected cards on
		MoveType::Discard, // move type
		CZoneModifier::RoleType::PrimaryPlayer); // order selected cards by this player
	pModifier.ApplyTo(pPlayer);
}

// Create nCount Treasure tokens for pPlayer
static void CreateTreasure(CGame* pGame, CPlayer* pPlayer, int nCount)
{
	CTokenCreationModifier pModifier = CTokenCreationModifier(pGame, TREASURE_TOKEN_NAME, TREASURE_TOKEN_ID, nCount);
	pModifier.ApplyTo(pPlayer);
}

// "When this enters, <effect>" with the effect in a resolution callback (as Aether Revolt)
template <class T>
static void AddEnterTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), bool bOptional = false)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(bOptional ? TriggeredAbility::OptionalType::Optional : TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// "When this leaves the battlefield, <effect>" (as Aether Revolt)
template <class T>
static void AddLeaveTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	cpAbility->AddAbilityTag(AbilityTag(ZoneId::Exile, ZoneId::Battlefield));
	pCard->AddAbility(cpAbility.GetPointer());
}

// "At the beginning of <your upkeep / your end step>, <effect>" (the condition in a context function)
template <class T>
static CAbility* AddStepTrigger(T* pCard, NodeId node, bool bOptional,
	bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, CNode*) const, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, node));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(bOptional ? TriggeredAbility::OptionalType::Optional : TriggeredAbility::OptionalType::Required);
	if (context)
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(pCard, context));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

// Exiles the card (until this permanent leaves the battlefield) and remembers it (as Aether Revolt)
static void ExileUntilLeaves(CCountedCardContainer_& exiled, CCard* pCard, CPlayer* pByPlayer)
{
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;

	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pByPlayer);
	pModifier.ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Exile && !pCard->GetCardType().IsToken())
		exiled.AddCard(pCard, CardPlacement::Top);
}

// Returns the exiled cards to the battlefield under their owners' control (as Aether Revolt)
static void ReturnExiled(CCountedCardContainer_& exiled, CPlayer* pByPlayer)
{
	while (exiled.GetSize() > 0)
	{
		CCard* pCard = exiled.GetAt(0);
		exiled.RemoveCard(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile)
		{
			CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pByPlayer);
			pModifier.ApplyTo(pCard);
		}
	}
}

// Mill N cards (as Kaladesh)
static void Mill(CPlayer* pPlayer, int nCount)
{
	CZone* pLibrary = pPlayer->GetZoneById(ZoneId::Library);
	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Library, ZoneId::Graveyard, TRUE, MoveType::Others);

	for (int i = 0; i < nCount && pLibrary->GetSize() > 0; ++i)
		pModifier.ApplyTo(pLibrary->GetAt(pLibrary->GetSize() - 1));
}

// Raid: "if you attacked this turn" (as Khans of Tarkir)
static BOOL HasRaid(CPlayer* pPlayer)
{
	return pPlayer->GetAttackCount() >= 1;
}

// "Look at the top N cards of your library. You may reveal a <filter> card from among them and put it into your hand.
// Put the rest on the bottom of your library in any order." (as Mitotic Manipulation in Mirrodin Besieged)
static void LookTopToHand(CGame* pGame, CPlayer* pPlayer, int nCount, const CCardFilter* pFilter)
{
	CZone* pLibrary = pPlayer->GetZoneById(ZoneId::Library);
	if (nCount > pLibrary->GetSize())
		nCount = pLibrary->GetSize();
	if (nCount <= 0)
		return;

	CZoneModifier pModifier = CZoneModifier(pGame, ZoneId::Library, nCount, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(1), // up to one card
		CZoneModifier::RoleType::PrimaryPlayer, // select by
		CZoneModifier::RoleType::AllPlayers, // reveal to
		pFilter, // what cards
		ZoneId::Hand, // if selected, move cards to
		CZoneModifier::RoleType::PrimaryPlayer, // select by this player
		CardPlacement::Top, // placement
		MoveType::Others, // move type
		CZoneModifier::RoleType::PrimaryPlayer); // order selected cards by this player

	// the rest go to the bottom of the library
	pModifier.SetReorderInformation(
		true,
		ZoneId::Library,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Bottom);

	pModifier.ApplyTo(pPlayer);
}

// The number of creatures pPlayer controls
static int CountCreatures(CGame* pGame, CPlayer* pPlayer)
{
	CCountedCardContainer creatures;
	GetCreatures(pGame, pPlayer, TRUE, creatures);
	return creatures.GetSize();
}

// Exiles every card in every graveyard (as Hour of Devastation)
static void ExileAllGraveyards(CGame* pGame, CPlayer* pByPlayer)
{
	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pByPlayer);
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
	{
		CZone* pGraveyard = pGame->GetPlayer(ip)->GetZoneById(ZoneId::Graveyard);

		// Copy the cards first: the zone changes while they are moved
		CCountedCardContainer cards;
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
			cards.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);

		for (int i = 0; i < cards.GetSize(); ++i)
			if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
				pModifier.ApplyTo(cards.GetAt(i));
	}
}

static int CountCounters(const CCard* pCard, LPCTSTR strCounter)
{
	const Counter* pCounter = pCard->GetCounterContainer()->GetCounter(strCounter);
	return pCounter ? pCounter->GetCount() : 0;
}

// "pCard1 fights pCard2" (each deals damage equal to its power to the other, as Amonkhet)
static void Fight(CCard* pCard1, CCard* pCard2)
{
	CCreatureCard* pCreature1 = dynamic_cast<CCreatureCard*>(pCard1);
	CCreatureCard* pCreature2 = dynamic_cast<CCreatureCard*>(pCard2);
	if (!pCreature1 || !pCreature2 || pCreature1 == pCreature2 ||
		pCreature1->GetZoneId() != ZoneId::Battlefield || pCreature2->GetZoneId() != ZoneId::Battlefield)
		return;

	int nPower1 = GET_INTEGER(pCreature1->GetPower());
	int nPower2 = GET_INTEGER(pCreature2->GetPower());
	DealDamageToCreature(pCreature1, pCreature2, nPower1);
	DealDamageToCreature(pCreature2, pCreature1, nPower2);
}

// Searches pPlayer's graveyard and then library for a card named strName and puts it into their hand (shuffling the
// library if it was searched), as Amonkhet
static void SearchNamedCardToHand(CPlayer* pPlayer, LPCTSTR strName)
{
	ZoneId zones[] = { ZoneId::Graveyard, ZoneId::Library };
	for (int z = 0; z < _countof(zones); ++z)
	{
		CZone* pZone = pPlayer->GetZoneById(zones[z]);
		for (int i = 0; i < pZone->GetSize(); ++i)
		{
			CCard* pCard = pZone->GetAt(i);
			if (pCard->GetPrintedCardName() == strName)
			{
				CMoveCardModifier pModifier = CMoveCardModifier(zones[z], ZoneId::Hand, TRUE, MoveType::Others);
				pModifier.ApplyTo(pCard);
				if (zones[z] == ZoneId::Library)
					pZone->Shuffle();
				return;
			}
		}
	}
	pPlayer->GetZoneById(ZoneId::Library)->Shuffle();
}

// "Cast only if <condition>" (pCard's member returning BOOL, as Amonkhet)
template <class T>
static void AddPlayableIf(T* pCard, CAbility* pAbility, BOOL (T::*condition)(BOOL))
{
	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(pAbility, CPlayableIfTrait::PlayableCallback(pCard, condition)));
	pAbility->Add(cpTrait.GetPointer());
}

// The X of the spell (the extra mana paid)
static int GetX(CAbilityAction* pAction)
{
	int nX = pAction->GetCostConfigEntry().GetExtraValue();
	return nX < 0 ? -nX : nX;
}

// A damage spell to any target (creatures and players; it can't target planeswalkers)
static CTargetChgLifeSpell* AddDamageSpell(CCard* pCard, LPCTSTR strCost, int nDamage, CardComparer* pComparer, BOOL bPlayers)
{
	counted_ptr<CTargetChgLifeSpell> cpSpell(
		::CreateObject<CTargetChgLifeSpell>(pCard, AbilityType::Instant,
			strCost,
			pComparer, bPlayers,
			Life(-nDamage), PreventableType::Preventable));

	cpSpell->SetDamageType(DamageType::SpellDamage | DamageType::NonCombatDamage);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->AddAbilityTag(AbilityTag::DamageSource);
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// A destroy spell
static CTargetMoveCardSpell* AddDestroySpell(CCard* pCard, LPCTSTR strCost, CardComparer* pComparer)
{
	counted_ptr<CTargetMoveCardSpell> cpSpell(
		::CreateObject<CTargetMoveCardSpell>(pCard, AbilityType::Instant,
			strCost,
			pComparer,
			ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// A spell on target creature (bOwn: a creature you control) whose callback does the effect
template <class T>
static CTargetSpell* AddCreatureSpell(T* pCard, LPCTSTR strCost, BOOL bOwn, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(pCard, AbilityType::Instant,
			strCost,
			new AnyCreatureComparer, FALSE));

	if (bOwn)
		cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// The card gains the card keyword until end of turn
static void GainCardKeyword(CCard* pCard, CardKeyword keyword)
{
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CCardKeywordModifier pModifier = CCardKeywordModifier(keyword, TRUE);
		pModifier.ApplyTo(pCard);
	}
}

// Enrage: "Whenever this creature is dealt damage, <effect>" (as Jackal Pup in Tempest; the context function checks that
// the damaged creature is this one)
template <class T>
static void AddEnrageTrigger(T* pCard,
	bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, CCard*, CCreatureCard*, Damage) const,
	bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::CreatureEventCallback, &CWhenDamageDealt::SetCreatureEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(pCard, context));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// "Whenever this creature attacks, <effect>"
template <class T>
static void AddSelfAttackTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), bool bOptional = false)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(bOptional ? TriggeredAbility::OptionalType::Optional : TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// "When this creature enters, <effect on another target creature>" (the callback does the effect and returns false)
template <class T>
static CTargeting* AddEnterTargetTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), bool bOptional, Characteristic characteristic)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(bOptional ? TriggeredAbility::OptionalType::Optional : TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return &cpAbility->GetTargeting();
}

// "This creature has <keyword> as long as you control a Dinosaur" (as Thresher Lizard in Amonkhet)
static void AddDinosaurKeyword(CCard* pCard, CreatureKeyword keyword)
{
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(pCard,
			new SpecificCardComparer(pCard),
			Power(+0), Life(+0), keyword));

	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->SetConditionWork();
	cpAbility->GetConditionFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Dinosaur), false));
	cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	cpAbility->SetConditionValue(1);
	pCard->AddAbility(cpAbility.GetPointer());
}

// "Pay N life: This creature gains <keyword> until end of turn."
template <class T>
static void AddPayLifeKeywordAbility(T* pCard, int nLife, LPCTSTR strText, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(pCard,
			_T("")));

	cpAbility->AddPayLifeDeltaCost(Life(-nLife));
	cpAbility->SetAbilityText(strText);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
	pCard->AddAbility(cpAbility.GetPointer());
}

// Create a 1/1 white Vampire token with lifelink
static void CreateVampire(CGame* pGame, CPlayer* pPlayer, int nCount)
{
	CTokenCreationModifier pModifier = CTokenCreationModifier(pGame, VAMPIRE_E_TOKEN_NAME, VAMPIRE_E_TOKEN_ID, nCount);
	pModifier.ApplyTo(pPlayer);
}

// "Whenever a creature you control explores, <effect>" (listens to EXPLORE_TRIGGER_ID, as Shadowed Caravel)
template <class T>
static void AddWheneverExploresTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->GetTrigger().SetTriggerIndex(EXPLORE_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer());
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(pCard));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// Puts a +1/+1 counter on the card (if it's on the battlefield)
static void AddPlusCounter(CCard* pCard, int nCount = 1)
{
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CCardCounterModifier pModifier = CCardCounterModifier(_T("+1/+1"), nCount);
		pModifier.ApplyTo(pCard);
	}
}

// "pSource deals nDamage damage to each opponent of pPlayer"
static void DamageEachOpponent(CCard* pSource, CPlayer* pPlayer, int nDamage)
{
	CGame* pGame = pSource->GetGame();
	CLifeModifier pModifier = CLifeModifier(Life(-nDamage), pSource, PreventableType::Preventable,
		DamageType::AbilityDamage | DamageType::NonCombatDamage);
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
		if (pGame->GetPlayer(ip) != pPlayer)
			pModifier.ApplyTo(pGame->GetPlayer(ip));
}

// "pSource deals nDamage damage to the target of the action" (a creature or a player)
static void DealDamageToTarget(CCard* pSource, CAbilityAction* pAction, int nDamage)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
	{
		CLifeModifier pModifier = CLifeModifier(Life(-nDamage), pSource, PreventableType::Preventable,
			DamageType::AbilityDamage | DamageType::NonCombatDamage);
		pModifier.ApplyTo(pPlayer);
	}
	else
		DealDamageToCreature(pSource, pAction->GetAssociatedCard(), nDamage);
}

// "This creature gets +N/+0 and has <keyword> as long as you control another <type>"
static void AddAnotherTypeBonus(CCard* pCard, const CreatureType& type, int nPower, CreatureKeyword keyword)
{
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(pCard,
			new SpecificCardComparer(pCard),
			Power(nPower), Life(+0), keyword));

	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->SetConditionWork();
	cpAbility->GetConditionFilter().AddComparer(new AndCardComparer(new CreatureTypeComparer(type, false),
		new NegateCardComparer(new SpecificCardComparer(pCard))));
	cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	cpAbility->SetConditionValue(1);
	pCard->AddAbility(cpAbility.GetPointer());
}

// "{cost}: This creature gets +N/+0 until end of turn." (the callback pumps the creature)
template <class T>
static void AddPumpAbility(T* pCard, LPCTSTR strCost, LPCTSTR strText, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(pCard,
			strCost));

	cpAbility->SetAbilityText(strText);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
	pCard->AddAbility(cpAbility.GetPointer());
}

static BOOL ControlsDinosaur(CPlayer* pPlayer)
{
	CCardFilter dinosaurs(_T("a Dinosaur"), _T("Dinosaurs"), new CreatureTypeComparer(CREATURE_TYPE(Dinosaur), false));
	return dinosaurs.CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0;
}

// "When this creature dies, <effect>" (as Amonkhet)
template <class T>
static void AddDiesTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// Each opponent of pPlayer loses nLife life (bGain: and pPlayer gains that much)
static void DrainOpponents(CCard* pSource, CPlayer* pPlayer, int nLife, BOOL bGain)
{
	if (nLife <= 0)
		return;

	CGame* pGame = pSource->GetGame();
	CLifeModifier pModifier = CLifeModifier(Life(-nLife), pSource, PreventableType::NotPreventable, DamageType::NotDealingDamage);
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
		if (pGame->GetPlayer(ip) != pPlayer)
			pModifier.ApplyTo(pGame->GetPlayer(ip));

	if (bGain)
		GainLife(pSource, pPlayer, nLife);
}

// "Draw a card. If you do, discard a card."
static void Loot(CGame* pGame, CPlayer* pPlayer)
{
	DrawCards(pGame, pPlayer, 1);
	DiscardCards(pGame, pPlayer, 1);
}

// "This creature gets +N/+0 and has <keyword> as long as you control a <planeswalker type> planeswalker"
static void AddPlaneswalkerBonus(CCard* pCard, PlaneswalkerType type, int nPower, CreatureKeyword keyword)
{
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(pCard,
			new SpecificCardComparer(pCard),
			Power(nPower), Life(+0), keyword));

	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->SetConditionWork();
	cpAbility->GetConditionFilter().AddComparer(new PlaneswalkerTypeComparer(type));
	cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	cpAbility->SetConditionValue(1);
	pCard->AddAbility(cpAbility.GetPointer());
}

// "Other <type> creatures you control get +N/+N and have <keyword>"
static void AddOtherTypeLord(CCard* pCard, const CreatureType& type, int nBonus, CreatureKeyword keyword)
{
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(pCard,
			new AndCardComparer(new CreatureTypeComparer(type, false), new NegateCardComparer(new SpecificCardComparer(pCard))),
			Power(nBonus), Life(nBonus), keyword));

	cpAbility->SetAffectControllerCardsOnly();
	pCard->AddAbility(cpAbility.GetPointer());
}

// A loyalty ability on target player (the callback does the effect and returns false)
template <class T>
static void AddPlayerLoyaltyAbility(T* pCard, int nLoyalty, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(pCard,
			_T(""),
			FALSE_CARD_COMPARER, TRUE));

	cpAbility->GetCost().AddCounterCost(pCard->GetLoyaltyCounter(), nLoyalty);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// A loyalty ability without targets (the callback does the effect)
template <class T>
static void AddLoyaltyAbility(T* pCard, int nLoyalty, LPCTSTR strText, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(pCard,
			_T("")));

	cpAbility->GetCost().AddCounterCost(pCard->GetLoyaltyCounter(), nLoyalty);
	cpAbility->SetAbilityText(strText);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// "pSource deals nDamage damage to pPlayer"
static void DealDamageToPlayer(CCard* pSource, CPlayer* pPlayer, int nDamage)
{
	if (!pPlayer || nDamage <= 0)
		return;

	CLifeModifier pModifier = CLifeModifier(Life(-nDamage), pSource, PreventableType::Preventable,
		DamageType::AbilityDamage | DamageType::NonCombatDamage);
	pModifier.ApplyTo(pPlayer);
}

// "{T}: Add one mana of any color." on a land
static void AddAnyColorManaAbility(CCard* pCard)
{
	AddTapManaAbility(pCard, WHITE_MANA_TEXT);
	AddTapManaAbility(pCard, BLUE_MANA_TEXT);
	AddTapManaAbility(pCard, BLACK_MANA_TEXT);
	AddTapManaAbility(pCard, RED_MANA_TEXT);
	AddTapManaAbility(pCard, GREEN_MANA_TEXT);
}

// "At the beginning of your end step, if you didn't attack with a creature this turn, sacrifice this Aura."
static void SacrificeSelf(CCard* pCard, CPlayer* pController)
{
	if (pCard->GetZoneId() != ZoneId::Battlefield)
		return;

	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pController);
	pModifier.ApplyTo(pCard);
}

// A triggered ability with a target at the beginning of a step of your turn (as Tezzeret the Schemer Emblem)
template <class T>
static CTargeting* AddStepTargetTrigger(T* pCard, NodeId node,
	bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, CNode*) const, bool (T::*callback)(CAbilityAction*),
	Characteristic characteristic)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, node));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	if (context)
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(pCard, context));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return &cpAbility->GetTargeting();
}

// The creature has first strike, double strike, vigilance, or haste
static BOOL HasMettleKeyword(CCreatureCard* pCreature)
{
	CCreatureKeyword* pKeyword = pCreature->GetCreatureKeyword();
	return pKeyword->FirstStrike() || pKeyword->DoubleStrike() || pKeyword->Vigilance() || pKeyword->Haste();
}

// "Whenever this creature attacks, <effect on target creature>" (the callback does the effect and returns false)
template <class T>
static CTargeting* AddSelfAttackTargetTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), Characteristic characteristic)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
								 CWhenSelfAttackedBlocked::AttackEventCallback,
								 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return &cpAbility->GetTargeting();
}

// Enrage with a target: "Whenever this creature is dealt damage, <effect on target creature>" (the context checks that
// the damaged creature is this one; the callback does the effect and returns false)
template <class T>
static CTargeting* AddEnrageTargetTrigger(T* pCard,
	bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, CCard*, CCreatureCard*, Damage) const,
	bool (T::*callback)(CAbilityAction*), Characteristic characteristic)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenDamageDealt,
								 CWhenDamageDealt::CreatureEventCallback, &CWhenDamageDealt::SetCreatureEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(pCard, context));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return &cpAbility->GetTargeting();
}

// "This creature gets +N/+0 and has <keyword> as long as you have the city's blessing"
static void AddBlessingBonus(CCard* pCard, int nPower, CreatureKeyword keyword)
{
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(pCard,
			new AndCardComparer(new SpecificCardComparer(pCard), new CityBlessingComparer),
			Power(nPower), Life(+0), keyword));

	pCard->AddAbility(cpAbility.GetPointer());
}

// "Whenever another <type> you control enters, <effect>" (the callback does the effect; bTarget: on a target creature
// of the type that you control, and the callback returns false)
template <class T>
static void AddAnotherTypeEntersTrigger(T* pCard, const CreatureType& type, BOOL bTarget, bool (T::*callback)(CAbilityAction*))
{
	if (bTarget)
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard,
			ZoneId::_AllZones, ZoneId::Battlefield));

		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(type, false));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CreatureTypeComparer(type, false));
		cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
		pCard->AddAbility(cpAbility.GetPointer());
	}
	else
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard,
			ZoneId::_AllZones, ZoneId::Battlefield));

		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(type, false));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
		pCard->AddAbility(cpAbility.GetPointer());
	}
}

// Search the library for a card, then shuffle and put it on top (the library is shuffled first; the same result)
static void SearchToTop(CGame* pGame, CPlayer* pPlayer, const CCardFilter* pFilter)
{
	pPlayer->GetZoneById(ZoneId::Library)->Shuffle();

	CZoneModifier pModifier = CZoneModifier(pGame, ZoneId::Library, SpecialNumber::All,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(1), // a card
		CZoneModifier::RoleType::PrimaryPlayer, // select by
		CZoneModifier::RoleType::AllPlayers, // reveal to
		pFilter, // what cards
		ZoneId::Library, // if selected, move cards to
		CZoneModifier::RoleType::PrimaryPlayer, // select by this player
		CardPlacement::Top, // placement
		MoveType::Others, // move type
		CZoneModifier::RoleType::PrimaryPlayer); // order selected cards by this player
	pModifier.ApplyTo(pPlayer);
}

// The number of permanents of the type that the player controls
static int CountType(CPlayer* pPlayer, const CreatureType& type)
{
	CCardFilter filter(_T("a creature"), _T("creatures"), new CreatureTypeComparer(type, false));
	return filter.CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
}

// "Whenever another creature you control dies, <effect>" (the context, optional, checks a condition)
template <class T>
static void AddAnotherCreatureDiesTrigger(T* pCard,
	bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, CCard*, CZone*, CZone*, CPlayer*, MoveType) const,
	bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard,
		ZoneId::Battlefield, ZoneId::Graveyard));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	if (context)
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(pCard, context));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// "pSource deals nDamage damage to each creature" (bWithoutFlying: only to the creatures without flying)
static void DamageEachCreature(CCard* pSource, int nDamage, BOOL bWithoutFlying)
{
	CGame* pGame = pSource->GetGame();
	CCountedCardContainer creatures;
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = pGame->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pBattlefield->GetAt(i));
			if (pCreature && pCreature->GetCardType().IsCreature() && (!bWithoutFlying || !pCreature->GetCreatureKeyword()->Flying()))
				creatures.AddCard(pCreature, CardPlacement::Top);
		}
	}

	for (int i = 0; i < creatures.GetSize(); ++i)
		DealDamageToCreature(pSource, creatures.GetAt(i), nDamage);
}

// The player chooses nCount cards matching the filter in a zone and moves them (MinimumValue = MaximumValue = the
// number available, up to nCount)
static void ChooseAndMove(CGame* pGame, CPlayer* pPlayer, ZoneId fromZone, int nMin, int nMax, const CCardFilter* pFilter,
	ZoneId toZone, MoveType moveType)
{
	int nAvailable = pFilter->CountIncluded(pPlayer->GetZoneById(fromZone)->GetCardContainer());
	if (nMax > nAvailable)
		nMax = nAvailable;
	if (nMin > nMax)
		nMin = nMax;
	if (nMax <= 0)
		return;

	CZoneModifier pModifier = CZoneModifier(pGame, fromZone, SpecialNumber::All,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(nMin), MaximumValue(nMax),
		CZoneModifier::RoleType::PrimaryPlayer, // select by
		CZoneModifier::RoleType::AllPlayers, // reveal to
		pFilter, // what cards
		toZone, // if selected, move cards to
		CZoneModifier::RoleType::PrimaryPlayer, // select by this player
		CardPlacement::Top, // placement
		moveType, // move type
		CZoneModifier::RoleType::PrimaryPlayer); // order selected cards by this player
	pModifier.ApplyTo(pPlayer);
}

// Unequips the Equipment before a new equip ability resolves (the granted ability belongs to the old creature, as
// Cranial Plating in Fifth Dawn)
static void UnequipAll(CCard* pEquipment)
{
	for (int i = 0; i < pEquipment->GetAbilityCount(); ++i)
	{
		CEquipAbility* pEquipAbility = dynamic_cast<CEquipAbility*>(pEquipment->GetAbility(i));
		if (pEquipAbility)
			pEquipAbility->Unequip();
	}
}

// A sorcery with a resolution callback
template <class T>
static CGenericSpell* AddSorcery(T* pCard, LPCTSTR strCost, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CGenericSpell> cpSpell(
		::CreateObject<CGenericSpell>(pCard, AbilityType::Sorcery, strCost));

	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// A sorcery that destroys (or exiles) a target
static CTargetMoveCardSpell* AddMoveSorcery(CCard* pCard, LPCTSTR strCost, CardComparer* pComparer, ZoneId toZone, MoveType moveType)
{
	counted_ptr<CTargetMoveCardSpell> cpSpell(
		::CreateObject<CTargetMoveCardSpell>(pCard, AbilityType::Sorcery,
			strCost,
			pComparer,
			ZoneId::Battlefield, toZone, TRUE, moveType));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// A damage sorcery
static CTargetChgLifeSpell* AddDamageSorcery(CCard* pCard, LPCTSTR strCost, int nDamage, CardComparer* pComparer, BOOL bPlayers)
{
	counted_ptr<CTargetChgLifeSpell> cpSpell(
		::CreateObject<CTargetChgLifeSpell>(pCard, AbilityType::Sorcery,
			strCost,
			pComparer, bPlayers,
			Life(-nDamage), PreventableType::Preventable));

	cpSpell->SetDamageType(DamageType::SpellDamage | DamageType::NonCombatDamage);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// The player controls a creature of the type
static BOOL ControlsType(CPlayer* pPlayer, const CreatureType& type)
{
	CCardFilter filter(_T("a creature"), _T("creatures"), new CreatureTypeComparer(type, false));
	return filter.CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0;
}

// The target creature of a spell, if it's still on the battlefield
static CCard* GetTargetCreature(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	return pCard && pCard->GetZoneId() == ZoneId::Battlefield ? pCard : NULL;
}

// "Whenever you cast a historic spell, <effect>" (rule 700.6, HistoricComparer)
template <class T>
static void AddHistoricCastTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new HistoricComparer);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// "Whenever you cast a historic spell, <effect on target creature>" (the callback returns false)
template <class T>
static CTargeting* AddHistoricCastTargetTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), Characteristic characteristic)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new HistoricComparer);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return &cpAbility->GetTargeting();
}

// "Double this creature's power and toughness until end of turn" (rule 701.10b-c: +X/+Y with its current power and
// toughness; a negative value gives -X instead)
static void DoublePowerToughness(CCreatureCard* pCreature)
{
	int nPower = (int)pCreature->GetPower();
	int nToughness = (int)pCreature->GetToughness();
	if (nPower != 0 || nToughness != 0)
		PumpCreature(pCreature, nPower, nToughness);
}

// The creature enters with nCounters +1/+1 counters if it was cast with its kicker (as AEther Figment in Zendikar)
static void PutKickerCounters(CCard* pCard, CZone* pFromZone, CZone* pToZone, MoveType moveType, const CManaCost& kickerCost, int nCounters)
{
	if (!pFromZone || !pToZone)
		return;

	if (pFromZone->GetZoneId() != ZoneId::Battlefield && pToZone->GetZoneId() == ZoneId::Battlefield && moveType == MoveType::Cast &&
		pCard->GetLastCastingCostConfigEntry().HasOptionalManaCost(kickerCost))
	{
		CCardCounterModifier pModifier = CCardCounterModifier(_T("+1/+1"), nCounters);
		pModifier.ApplyTo(pCard);
	}
}

// "When this creature enters, if <condition>, <effect>" with the condition in the context function (as Gatekeeper of
// Malakir in Zendikar)
template <class T>
static void AddEnterIfTrigger(T* pCard,
	bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, CZone*, CZone*, CPlayer*, MoveType) const,
	bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(pCard, context));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// "When this creature enters, target player <effect>" (the callback does the effect and returns false)
template <class T>
static void AddEnterTargetPlayerTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), Characteristic characteristic)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// Search pPlayer's library for up to nMax cards that pass pFilter, reveal them, put them into the hand, then shuffle
// (as SearchToBattlefield)
static void SearchToHand(CGame* pGame, CPlayer* pPlayer, int nMax, const CCardFilter* pFilter)
{
	CCountedCardContainer cards;
	CZoneModifier pModifier = CZoneModifier(pGame, ZoneId::Library, SpecialNumber::All,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer, &cards);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(nMax),
		CZoneModifier::RoleType::PrimaryPlayer,
		CZoneModifier::RoleType::AllPlayers,
		pFilter,
		ZoneId::Hand,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top,
		MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pPlayer);
	pPlayer->GetZoneById(ZoneId::Library)->Shuffle();
}

// "<N>: You get an emblem with <text>"
static void AddEmblemLoyaltyAbility(CPlaneswalkerCard* pCard, int nLoyalty, LPCTSTR strName, UINT uID, LPCTSTR strText)
{
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(pCard,
			_T("")));

	cpAbility->GetCost().AddCounterCost(pCard->GetLoyaltyCounter(), nLoyalty);
	cpAbility->GetResolutionModifier().CPlayerModifiers::push_back(
		new CTokenCreationModifier(pCard->GetGame(), strName, uID, 1, FALSE, ZoneId::_Effects));
	cpAbility->SetAbilityText(strText);
	pCard->AddAbility(cpAbility.GetPointer());
}

// "<N>: Put <n> +1/+1 counters on each of up to <nMax> target creatures"
static void AddCountersLoyaltyAbility(CPlaneswalkerCard* pCard, int nLoyalty, int nCounters, int nMax)
{
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(pCard,
			_T(""),
			new AnyCreatureComparer, FALSE));

	cpAbility->GetCost().AddCounterCost(pCard->GetLoyaltyCounter(), nLoyalty);
	cpAbility->GetTargeting()->SetSubjectCount(0, nMax);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardCounterModifier(_T("+1/+1"), nCounters));
	pCard->AddAbility(cpAbility.GetPointer());
}

// The creatures pPlayer controls get +N/+N (and the keyword) until end of turn
static void PumpCreatures(CGame* pGame, CPlayer* pPlayer, int nPower, int nToughness, CreatureKeyword keyword = CreatureKeyword::Null)
{
	CCountedCardContainer creatures;
	GetCreatures(pGame, pPlayer, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		PumpCreature(creatures.GetAt(i), nPower, nToughness, keyword);
}

// The number of Demons with different names that pPlayer controls
static int CountDifferentDemons(CPlayer* pPlayer)
{
	std::vector<CString> names;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!CreatureTypeComparer(CREATURE_TYPE(Demon), false)(pCard))
			continue;

		CString strName = pCard->GetCardName(FALSE);
		if (std::find(names.begin(), names.end(), strName) == names.end())
			names.push_back(strName);
	}
	return (int)names.size();
}

// Destroys every permanent on the battlefield that passes the comparer
static void DestroyAll(CGame* pGame, const CardComparer& comparer)
{
	CCountedCardContainer cards;
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = pGame->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (comparer(pBattlefield->GetAt(i)))
				cards.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	}

	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			pModifier.ApplyTo(cards.GetAt(i));
}

// A sorcery on target creature (the callback does the effect and returns false)
template <class T>
static CTargetSpell* AddCreatureSorcery(T* pCard, LPCTSTR strCost, Characteristic characteristic, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(pCard, AbilityType::Sorcery,
			strCost,
			new AnyCreatureComparer, FALSE));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(characteristic);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// A sorcery on target player (the callback does the effect and returns false)
template <class T>
static CTargetSpell* AddPlayerSorcery(T* pCard, LPCTSTR strCost, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(pCard, AbilityType::Sorcery,
			strCost,
			FALSE_CARD_COMPARER, TRUE));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// An instant on target creature (the callback does the effect and returns false)
template <class T>
static CTargetSpell* AddCreatureInstant(T* pCard, LPCTSTR strCost, Characteristic characteristic, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(pCard, AbilityType::Instant,
			strCost,
			new AnyCreatureComparer, FALSE));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(characteristic);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// The creatures of a type that pPlayer controls
static void GetCreaturesOfType(CGame* pGame, CPlayer* pPlayer, const CreatureType& type, CCountedCardContainer& creatures)
{
	CCountedCardContainer all;
	GetCreatures(pGame, pPlayer, TRUE, all);
	for (int i = 0; i < all.GetSize(); ++i)
		if (CreatureTypeComparer(type, false)(all.GetAt(i)))
			creatures.AddCard(all.GetAt(i), CardPlacement::Top);
}

// The cost of a spell: nGeneric generic mana plus the colored part ("" when there's no generic mana left, as Aether Revolt)
static CString MakeCost(int nGeneric, LPCTSTR strColored)
{
	CString strCost;
	if (nGeneric > 0)
		strCost.Format(_T("%d"), nGeneric);
	strCost += strColored;
	return strCost.IsEmpty() ? CString(_T("0")) : strCost;	// a free spell costs {0} (as Lotus Petal)
}

// Convoke (Your creatures can help cast this spell. Each creature you tap while casting this spell pays for {1} or one
// mana of that creature's color.)
// As Improvise in Aether Revolt (and Delve in Khans of Tarkir): besides the normal spell, the card gets one spell for each
// number of creatures that can be tapped, with that much less generic mana and the cost "tap N untapped creatures you
// control". The creatures pay only generic mana (the colored mana is paid with mana).
// addSpell(strCost, nTapped) creates the spell with that cost, calls SetConvoke(spell, nTapped) and adds it. A creature
// already has its main spell (nTapped = 0), so it starts with nFirst = 1.
template <class T>
static void AddConvokeSpells(T* pCard, int nGeneric, LPCTSTR strColored, void (T::*addSpell)(LPCTSTR, int), int nFirst = 0)
{
	for (int nTapped = nFirst; nTapped <= nGeneric; ++nTapped)
		(pCard->*addSpell)(MakeCost(nGeneric - nTapped, strColored), nTapped);
}

static void SetConvoke(CSpell* pSpell, int nTapped)
{
	if (nTapped <= 0)
		return;

	pSpell->GetCost().AddTapCardCost(nTapped, CCardFilter::GetFilter(_T("creatures")));
	pSpell->SetMainSpell(FALSE);
}

// Jump-start (You may cast this card from your graveyard by discarding a card in addition to paying its other costs. Then
// exile this card.)
// As Flashback (Deep Analysis in Torment): a second spell with the same mana cost and the discard cost, cast only from the
// graveyard; its name "Flashback" makes the stack exile the card when it leaves the stack.
static void SetJumpStart(CSpell* pSpell)
{
	pSpell->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	pSpell->SetAbilityName(_T("Flashback"));
	pSpell->SetAbilityText(_T("Jump-start. Casts"));
	pSpell->SetGraveyardOnly();
	pSpell->SetMainSpell(FALSE);
}

// Undergrowth: the number of creature cards in pPlayer's graveyard
static int CountCreatureCardsInGraveyard(CPlayer* pPlayer)
{
	return CCardFilter::GetFilter(_T("creatures"))->CountIncluded(pPlayer->GetZoneById(ZoneId::Graveyard)->GetCardContainer());
}

// "Whenever you surveil, ..." (as AddWheneverYouExertTrigger in Hour of Devastation): CSurveilModifier fires
// SURVEIL_TRIGGER_ID on its source card, and this trigger listens for it on the cards you control.
template <class T>
static void AddWheneverYouSurveilTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), bool bOptional = false)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->GetTrigger().SetTriggerIndex(SURVEIL_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer());
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(pCard));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(bOptional ? TriggeredAbility::OptionalType::Optional : TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// Hybrid mana (as Alara Reborn): every cost for nHybrid symbols {C1/C2} after the generic part, one per combination
static void GetHybridCosts(LPCTSTR strGeneric, int nHybrid, LPCTSTR strColor1, LPCTSTR strColor2, std::vector<CString>& costs)
{
	for (int nFirst = nHybrid; nFirst >= 0; --nFirst)
	{
		CString strCost = strGeneric;
		for (int i = 0; i < nFirst; ++i)
			strCost += strColor1;
		for (int i = nFirst; i < nHybrid; ++i)
			strCost += strColor2;
		costs.push_back(strCost);
	}
}

// Each opponent of pPlayer
static void GetOpponents(CGame* pGame, CPlayer* pPlayer, std::vector<CPlayer*>& opponents)
{
	for (int i = 0; i < pGame->GetPlayerCount(); ++i)
		if (pGame->GetPlayer(i) != pPlayer)
			opponents.push_back(pGame->GetPlayer(i));
}

// All creatures get +N/+N until end of turn
static void PumpAllCreatures(CGame* pGame, int nPower, int nToughness)
{
	for (int i = 0; i < pGame->GetPlayerCount(); ++i)
		PumpCreatures(pGame, pGame->GetPlayer(i), nPower, nToughness);
}

// An instant without targets (the callback does the effect)
template <class T>
static CGenericSpell* AddInstant(T* pCard, LPCTSTR strCost, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CGenericSpell> cpSpell(
		::CreateObject<CGenericSpell>(pCard, AbilityType::Instant, strCost));

	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// An instant that moves target permanent (destroy, exile, bounce)
static CTargetMoveCardSpell* AddMoveInstant(CCard* pCard, LPCTSTR strCost, CardComparer* pComparer, ZoneId toZone, MoveType moveType)
{
	counted_ptr<CTargetMoveCardSpell> cpSpell(
		::CreateObject<CTargetMoveCardSpell>(pCard, AbilityType::Instant,
			strCost,
			pComparer,
			ZoneId::Battlefield, toZone, TRUE, moveType));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// A damage instant
static CTargetChgLifeSpell* AddDamageInstant(CCard* pCard, LPCTSTR strCost, int nDamage, CardComparer* pComparer, BOOL bPlayers)
{
	counted_ptr<CTargetChgLifeSpell> cpSpell(
		::CreateObject<CTargetChgLifeSpell>(pCard, AbilityType::Instant,
			strCost,
			pComparer, bPlayers,
			Life(-nDamage), PreventableType::Preventable));

	cpSpell->SetDamageType(DamageType::SpellDamage | DamageType::NonCombatDamage);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// A pump instant (+P/+T and a keyword until end of turn)
static CTargetChgPwrTghAttrSpell* AddPumpInstant(CCard* pCard, LPCTSTR strCost, int nPower, int nToughness,
	CreatureKeyword keyword = CreatureKeyword::Null)
{
	counted_ptr<CTargetChgPwrTghAttrSpell> cpSpell(
		::CreateObject<CTargetChgPwrTghAttrSpell>(pCard, AbilityType::Instant,
			strCost,
			Power(nPower), Life(nToughness),
			keyword, CreatureKeyword::Null,
			TRUE, PreventableType::NotPreventable));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(nPower < 0 || nToughness < 0 ? Characteristic::Negative : Characteristic::Positive);
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// The name and text of one half of a split card
static void SetSplitHalf(CSpell* pSpell, LPCTSTR strName)
{
	CString strText;
	strText.Format(_T("%s. Casts"), strName);
	pSpell->SetAbilityText(strText);
	pSpell->SetAbilityName(strName);
}

// Returns the creature to its owner's hand
static void BounceCreature(CCard* pCard)
{
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
}

// Convoke in a permanent that already has its main spell (nTapped = 0): one more spell for each number of creatures
// tapped, from 1 to nGeneric (partial: the creatures pay only generic mana). If a callback is given, it's the resolution
// callback of those spells (it can read the tapped creatures with pAction->GetCostConfigEntry().GetTapCards()).
template <class T>
static void AddPermanentConvoke(T* pCard, int nGeneric, LPCTSTR strColored, bool (T::*callback)(CAbilityAction*) = NULL)
{
	for (int nTapped = 1; nTapped <= nGeneric; ++nTapped)
	{
		counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(pCard, pCard->GetSpells().GetAt(0)->GetAbilityType(),
			MakeCost(nGeneric - nTapped, strColored), TRUE));
		SetConvoke(cpSpell.GetPointer(), nTapped);
		if (callback)
			cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
		pCard->AddSpell(cpSpell.GetPointer());
	}
}

// The number of attacking creatures pPlayer controls
static int CountAttackingCreatures(CGame* pGame, CPlayer* pPlayer)
{
	CCountedCardContainer creatures;
	GetCreatures(pGame, pPlayer, TRUE, creatures);
	AttackingCreatureComparer attacking;
	int nCount = 0;
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (attacking(creatures.GetAt(i)))
			++nCount;
	return nCount;
}

// "Whenever you cast an instant or sorcery spell, <effect>"
template <class T>
static void AddInstantSorceryCastTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// Hybrid mana in a permanent (as Alara Reborn): the main spell has the first combination (all strColor1); this adds one
// more spell for each other combination of the nHybrid symbols {C1/C2}
static void AddHybridPermanentSpells(CCard* pCard, LPCTSTR strGeneric, int nHybrid, LPCTSTR strColor1, LPCTSTR strColor2)
{
	std::vector<CString> costs;
	GetHybridCosts(strGeneric, nHybrid, strColor1, strColor2, costs);
	for (size_t i = 1; i < costs.size(); ++i)
	{
		counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(pCard, pCard->GetSpells().GetAt(0)->GetAbilityType(), costs[i], TRUE));
		cpSpell->SetMainSpell(FALSE);
		pCard->AddSpell(cpSpell.GetPointer());
	}
}

// The player controls a planeswalker of the type
static BOOL ControlsPlaneswalker(CPlayer* pPlayer, PlaneswalkerType type)
{
	PlaneswalkerTypeComparer comparer(type);
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (comparer(pBattlefield->GetAt(i)))
			return TRUE;
	return FALSE;
}

// "Look at the top nCount cards of your library. Put nMin to nMax <filter> cards among them into your hand and the
// rest on the bottom of your library in a random order."
static void LookTopToHandRestBottom(CGame* pGame, CPlayer* pPlayer, int nCount, int nMin, int nMax, const CCardFilter* pFilter)
{
	CZoneModifier pModifier = CZoneModifier(pGame, ZoneId::Library, nCount,
		CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Bottom, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(nMin), MaximumValue(nMax),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::AllPlayers, pFilter,
		ZoneId::Hand, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pPlayer);
}

// "Tap pCard. It doesn't untap during its controller's next untap step." (Watertrap Weaver)
static void TapAndSkipUntap(CCard* pCard)
{
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;

	CCardOrientationModifier(TRUE).ApplyTo(pCard);
	CScheduledCardModifier pSkip = CScheduledCardModifier(pCard->GetGame(),
		new CCardKeywordModifier(CardKeyword::NoUntapInUntapPhase, TRUE, FALSE),
		TurnNumberDelta(-1), NodeId::UpkeepStep, true, CScheduledCardModifier::Operation::ApplyToNowRemoveLater,
		CScheduledCardModifier::DeltaOption::CustomPlayerTurn, pCard->GetController());
	pSkip.ApplyTo(pCard);
}

// Addendum: "If you cast this spell during your main phase". A spell resolves in the same step it was cast, so it is
// checked at resolution (or when an Aura enters).
static BOOL IsYourMainPhase(CPlayer* pPlayer)
{
	CGame* pGame = pPlayer->GetGame();
	return pGame->GetActivePlayer() == pPlayer && pGame->GetCurrentNode() &&
		pGame->GetCurrentNode()->GetNodeId() == NodeId::MainPhaseStep;
}

// "An opponent lost life this turn" (Spectacle and other RNA cards)
static BOOL OpponentLostLifeThisTurn(CPlayer* pPlayer)
{
	CGame* pGame = pPlayer->GetGame();
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = pGame->GetPlayer(ip);
		if (pOpponent != pPlayer && pOpponent->GetLifeLossTakenThisTurn() > Life(0))
			return TRUE;
	}
	return FALSE;
}

// Spectacle: a second spell with the spectacle cost, castable only if an opponent lost life this turn
template <class T>
static void SetSpectacle(T* pCard, CSpell* pSpell, BOOL (T::*condition)(BOOL))
{
	pSpell->SetMainSpell(FALSE);
	pSpell->SetAbilityText(_T("Spectacle. Casts"));
	AddPlayableIf(pCard, pSpell, condition);
}

// The first card of each target group of a CDoubleTargetSpell (NULL if it isn't on the battlefield anymore)
static void GetDoubleTargets(CAbilityAction* pAction, CCard*& pCard1, CCard*& pCard2)
{
	pCard1 = pCard2 = NULL;
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return;

	CCountedCardContainer cards1, cards2;
	pDoubleAction->GetTargetGroup1().GetCardSubjects(cards1);
	pDoubleAction->GetTargetGroup2().GetCardSubjects(cards2);
	if (cards1.GetSize() > 0 && cards1.GetAt(0)->GetZoneId() == ZoneId::Battlefield)
		pCard1 = cards1.GetAt(0);
	if (cards2.GetSize() > 0 && cards2.GetAt(0)->GetZoneId() == ZoneId::Battlefield)
		pCard2 = cards2.GetAt(0);
}

// All the card targets of the action that are still in their zone
static void GetCardTargets(CAbilityAction* pAction, CCountedCardContainer& cards)
{
	CTargetSpellAction* pTargetAction = dynamic_cast<CTargetSpellAction*>(pAction);
	if (pTargetAction)
		pTargetAction->GetTargetGroup().GetCardSubjects(cards);
}

// Doubles the number of +1/+1 counters on the creature
static void DoublePlusCounters(CCard* pCard)
{
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;
	int nCount = pCard->GetCounterContainer()->GetCounter(_T("+1/+1"))->GetCount();
	if (nCount > 0)
		AddPlusCounter(pCard, nCount);
}

// "If you control a creature with power 4 or greater" (RNA, Gruul)
static BOOL ControlsPowerFourCreature(CPlayer* pPlayer)
{
	CCountedCardContainer creatures;
	GetCreatures(pPlayer->GetGame(), pPlayer, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && pCreature->GetPower() >= Power(4))
			return TRUE;
	}
	return FALSE;
}

// The permanents (or cards) on pPlayer's battlefield that pass the comparer
static void GetPermanents(CPlayer* pPlayer, const CardComparer& comparer, CCountedCardContainer& cards)
{
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (comparer(pBattlefield->GetAt(i)))
			cards.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
}

// "Look at the top nCount cards of your library. You may put nMin to nMax <filter> cards among them on top of your
// library and the rest on the bottom in a random order." (Silhana Wayfinder)
static void LookTopToTopRestBottom(CGame* pGame, CPlayer* pPlayer, int nCount, int nMin, int nMax, const CCardFilter* pFilter)
{
	CZoneModifier pModifier = CZoneModifier(pGame, ZoneId::Library, nCount,
		CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Bottom, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(nMin), MaximumValue(nMax),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::AllPlayers, pFilter,
		ZoneId::Library, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pPlayer);
}

//
// Spectacle in a creature (or other permanent): a second spell with the spectacle cost (as Daring Buccaneer's second
// spell in Rivals of Ixalan)
template <class T>
static CSpell* AddPermanentSpectacle(T* pCard, LPCTSTR strCost, BOOL (T::*condition)(BOOL),
	bool (T::*callback)(CAbilityAction*) = NULL)
{
	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(pCard, pCard->GetSpells().GetAt(0)->GetAbilityType(), strCost, TRUE));
	SetSpectacle(pCard, cpSpell.GetPointer(), condition);
	if (callback)
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// "Target opponent" for a damage ability (players only; it can't target planeswalkers)
static CTargetChgLifeSpell* AddOpponentDamageAbility(CCard* pCard, LPCTSTR strCost, int nDamage)
{
	counted_ptr<CActivatedAbility<CTargetChgLifeSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetChgLifeSpell>>(pCard,
			strCost,
			FALSE_CARD_COMPARER, TRUE,
			Life(-nDamage), PreventableType::Preventable));

	cpAbility->AddTapCost();
	cpAbility->SetDamageType(DamageType::AbilityDamage | DamageType::NonCombatDamage);
	cpAbility->GetTargeting()->SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	pCard->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

// "{cost}: This creature gets/gains ... until end of turn" (the callback does the effect)
template <class T>
static void AddSelfAbility(T* pCard, LPCTSTR strCost, LPCTSTR strText, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(pCard, strCost));

	cpAbility->SetAbilityText(strText);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// "As long as you control a <type> planeswalker, this creature gets +P/+T and has <keyword>"
static void AddPlaneswalkerTypeBonus(CCard* pCard, PlaneswalkerType type, int nPower, int nToughness, CreatureKeyword keyword)
{
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(pCard,
			new SpecificCardComparer(pCard),
			Power(nPower), Life(nToughness), keyword));

	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->SetConditionWork();
	cpAbility->GetConditionFilter().AddComparer(new PlaneswalkerTypeComparer(type));
	cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	cpAbility->SetConditionValue(1);
	pCard->AddAbility(cpAbility.GetPointer());
}

// Amass Zombies N (rule 701.47): if pPlayer controls no Army, create a 0/0 black Zombie Army token; put N +1/+1 counters
// on an Army they control and return it ("the Army you amassed"). In WAR the Army is always a Zombie (the token).
// Partial: with several Armies, the first one is used (the player doesn't choose).
static CCard* Amass(CCard* pSource, CPlayer* pPlayer, int nCount)
{
	CGame* pGame = pSource->GetGame();
	CreatureTypeComparer armyComparer(CREATURE_TYPE(Army), false);

	CCard* pArmy = NULL;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize() && !pArmy; ++i)
		if (pBattlefield->GetAt(i)->GetCardType().IsCreature() && armyComparer(pBattlefield->GetAt(i)))
			pArmy = pBattlefield->GetAt(i);

	if (!pArmy)
	{
		CCountedCardContainer tokens;
		CTokenCreationModifier(pGame, ZOMBIE_ARMY_A_TOKEN_NAME, ZOMBIE_ARMY_A_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pPlayer);
		if (tokens.GetSize() > 0)
			pArmy = tokens.GetAt(0);
	}

	if (pArmy && nCount > 0 && pArmy->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), nCount).ApplyTo(pArmy);
	return pArmy;
}

// "Until your next turn": a card modifier applied now and removed at the beginning of pController's next untap step
// (as Gideon of the Trials in Amonkhet)
static void ApplyUntilYourNextTurn(CCard* pCard, CCardModifier* pModifier, CPlayer* pController)
{
	CScheduledCardModifier pScheduled = CScheduledCardModifier(pCard->GetGame(), pModifier,
		TurnNumberDelta(-1), NodeId::UntapStep, true, CScheduledCardModifier::Operation::ApplyToNowRemoveLater,
		CScheduledCardModifier::DeltaOption::CustomPlayerTurn, pController);
	pScheduled.ApplyTo(pCard);
}

// The creature keywords until your next turn (as Gideon of the Trials)
static void CreatureKeywordUntilYourNextTurn(CCard* pCard, CreatureKeyword keyword, CPlayer* pController)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return;

	CCreatureKeywordModifier* pKeywordModifier = new CCreatureKeywordModifier();
	pKeywordModifier->GetModifier().SetOneTurnOnly(FALSE);
	pKeywordModifier->GetModifier().SetToAdd(keyword);

	CScheduledCreatureModifier pModifier = CScheduledCreatureModifier(pCard->GetGame(),
		pKeywordModifier,
		TurnNumberDelta(-1), NodeId::UntapStep, true, CScheduledCreatureModifier::Operation::ApplyToNowRemoveLater,
		CScheduledCreatureModifier::DeltaOption::CustomPlayerTurn, pController);
	pModifier.ApplyTo(pCreature);
}

// Destroys pCard (if it is still on the battlefield)
static void DestroyPermanent(CCard* pCard, CPlayer* pByPlayer)
{
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy, pByPlayer).ApplyTo(pCard);
}

// "Add two mana of different colors": one mana ability for each pair of colors (strCost: the extra cost, e.g. "2")
static void AddTwoColorsManaAbilities(CCard* pCard, LPCTSTR strCost, BOOL bSacrifice)
{
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
		for (int j = i + 1; j < 5; ++j)
		{
			CString strMana;
			strMana.Format(_T("%s%s"), colors[i], colors[j]);

			counted_ptr<CManaProductionAbility> cpAbility(
				::CreateObject<CManaProductionAbility>(pCard, strCost, AbilityType::Activated, (LPCTSTR)strMana));
			cpAbility->AddTapCost();
			if (bSacrifice)
				cpAbility->AddSacrificeCost();
			pCard->AddAbility(cpAbility.GetPointer());
		}
}

// Gains control of pCard until end of turn, untaps it and gives it haste (as Keldon Overseer in Dominaria)
static void GainControlUntilEndOfTurn(CCard* pSource, CCard* pCard)
{
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;

	CGame* pGame = pSource->GetGame();
	CGainControlModifier(pGame, pSource).ApplyTo(pCard);
	CScheduledCardModifier pReturn = CScheduledCardModifier(pGame, new CGainControlModifier(pGame, pSource, true),
		TurnNumberDelta(-1), NodeId::CleanupStep2, true, CScheduledCardModifier::Operation::ApplyToLater);
	pReturn.ApplyTo(pCard);

	CCardOrientationModifier(FALSE).ApplyTo(pCard);
	PumpCreature(pCard, 0, 0, CreatureKeyword::Haste);
}

// Damage to a creature or a planeswalker (the planeswalkers lose loyalty)
static void DealDamageToCreatureOrPlaneswalker(CCard* pSource, CCard* pCard, int nDamage)
{
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield || nDamage <= 0)
		return;
	if (pCard->GetCardType().IsCreature())
		DealDamageToCreature(pSource, pCard, nDamage);
	else if (pCard->GetCardType().IsPlaneswalker())
		CCardCounterModifier(LOYALTY_COUNTER, -nDamage).ApplyTo(pCard);
}

// Damage to any target: a player, a creature or a planeswalker (the planeswalkers lose loyalty)
static void DealDamageToAnyTarget(CCard* pSource, CAbilityAction* pAction, int nDamage)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		DealDamageToPlayer(pSource, pPlayer, nDamage);
	else
		DealDamageToCreatureOrPlaneswalker(pSource, pAction->GetAssociatedCard(), nDamage);
}

//
// "When this creature dies, <effect on target>" (the callback does the effect and returns false)
template <class T>
static CTargeting* AddDiesTargetTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), Characteristic characteristic)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return &cpAbility->GetTargeting();
}

// "Whenever this creature deals combat damage to a player or planeswalker, <effect>" (as Silent Submersible)
template <class T>
static void AddCombatDamagePlayerOrPlaneswalkerTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), bool bOptional = false)
{
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
							   CWhenSelfDamageDealt::PlayerEventCallback,
							   &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

		cpAbility->SetOptionalType(bOptional ? TriggeredAbility::OptionalType::Optional : TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetCombatDamageOnly();
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
		pCard->AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
							   CWhenSelfDamageDealt::PlaneswalkerEventCallback,
							   &CWhenSelfDamageDealt::SetPlaneswalkerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

		cpAbility->SetOptionalType(bOptional ? TriggeredAbility::OptionalType::Optional : TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetCombatDamageOnly();
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
		pCard->AddAbility(cpAbility.GetPointer());
	}
}

// Helpers of Magic/M20/CardM20.cpp
// A loyalty ability with targets (the callback does the effect and returns false). Returns the ability, to adjust the
// targeting (SetSubjectCount, SetIncludeControllerCardsOnly...)
template <class T>
static CActivatedAbility<CTargetSpell>* AddTargetLoyaltyAbility(T* pCard, int nLoyalty, CardComparer* pComparer, BOOL bPlayers,
	Characteristic characteristic, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(pCard,
			_T(""),
			pComparer, bPlayers));

	cpAbility->GetCost().AddCounterCost(pCard->GetLoyaltyCounter(), nLoyalty);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(characteristic);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

// "Any target": a player, a creature or a planeswalker (with DealDamageToAnyTarget in the callback)
static CardComparer* NewCreatureOrPlaneswalkerComparer()
{
	return new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Planeswalker, false));
}

// "Until your next turn, <creature modifier>" (as Eldritch Moon: removed at the beginning of the controller's next
// untap step)
static void ApplyCreatureUntilYourNextTurn(CCard* pCard, CCreatureModifier* pModifier, CPlayer* pController)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
	{
		delete pModifier;
		return;
	}

	CScheduledCreatureModifier pScheduled = CScheduledCreatureModifier(pCard->GetGame(), pModifier,
		TurnNumberDelta(-1), NodeId::UntapStep, true, CScheduledCreatureModifier::Operation::ApplyToNowRemoveLater,
		CScheduledCreatureModifier::DeltaOption::CustomPlayerTurn, pController);
	pScheduled.ApplyTo(pCreature);
}

// Reveals cards from the top of the player's library until a card that matches the comparer is revealed; that card is
// put into the player's hand and the rest on the bottom of the library in a random order (as RevealUntil in Aether
// Revolt, with the random order)
static void RevealUntilToHand(CPlayer* pPlayer, const CardComparer& comparer)
{
	CZone* pLibrary = pPlayer->GetZoneById(ZoneId::Library);

	CCountedCardContainer revealed;
	CCard* pFound = NULL;
	for (int i = pLibrary->GetSize() - 1; i >= 0; --i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		if (comparer(pCard))
		{
			pFound = pCard;
			break;
		}
		revealed.AddCard(pCard, CardPlacement::Top);
	}

	if (pFound)
		CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pPlayer).ApplyTo(pFound);

	std::vector<CCard*> rest;
	for (int i = 0; i < revealed.GetSize(); ++i)
		rest.push_back(revealed.GetAt(i));
	while (!rest.empty())
	{
		int n = pPlayer->GetRand() % (int)rest.size();
		CCard* pCard = rest[n];
		rest.erase(rest.begin() + n);
		if (pCard->GetZoneId() == ZoneId::Library)
			pCard->Move(pLibrary, pPlayer, MoveType::Others, CardPlacement::Bottom);
	}
}

// "When this Equipment enters, create <token>, then attach this Equipment to it." (as Flayer Husk in Mirrodin Besieged,
// with the token created by the trigger)
static void CreateTokenAndAttach(CCard* pEquipment, CPlayer* pController, LPCTSTR strToken, UINT uTokenID)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(pEquipment->GetGame(), strToken, uTokenID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
	if (tokens.GetSize() == 0 || pEquipment->GetZoneId() != ZoneId::Battlefield)
		return;

	CCreatureCard* pToken = dynamic_cast<CCreatureCard*>(tokens.GetAt(0));
	if (!pToken || pToken->GetZoneId() != ZoneId::Battlefield)
		return;

	for (int i = 0; i < pEquipment->GetAbilityCount(); ++i)
	{
		CEquipAbility* pEquipAbility = dynamic_cast<CEquipAbility*>(pEquipment->GetAbility(i));
		if (pEquipAbility)
		{
			pEquipAbility->Unequip();
			pEquipAbility->Equip(pToken);
		}
	}
}

//
// The number of creatures with flying that pPlayer controls
static int CountFlyers(CGame* pGame, CPlayer* pPlayer)
{
	CCountedCardContainer creatures;
	GetCreatures(pGame, pPlayer, TRUE, creatures);
	int nCount = 0;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && pCreature->GetCreatureKeyword()->Flying())
			++nCount;
	}
	return nCount;
}

// Exiles every card named strName in the zone of pPlayer
static void ExileNamedCards(CPlayer* pPlayer, ZoneId zoneId, const CString& strName, CPlayer* pByPlayer)
{
	CZone* pZone = pPlayer->GetZoneById(zoneId);
	CCountedCardContainer cards;
	for (int i = 0; i < pZone->GetSize(); ++i)
		if (pZone->GetAt(i)->GetCardName(FALSE) == strName)
			cards.AddCard(pZone->GetAt(i), CardPlacement::Top);

	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == zoneId)
			CMoveCardModifier(zoneId, ZoneId::Exile, TRUE, MoveType::Others, pByPlayer).ApplyTo(cards.GetAt(i));
}

// "This creature gets +N/+N (and has <keyword>) as long as you have N or more life" (as Serra Ascendant in M11)
static void AddLifeBonus(CCard* pCard, int nLife, int nPower, int nToughness, CreatureKeyword keyword)
{
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(pCard,
			new SpecificCardComparer(pCard),
			Power(nPower), Life(nToughness)));

	cpAbility->SetConditionWork();
	cpAbility->SetConditionCheckLife();
	cpAbility->SetConditionValue(nLife);
	if (keyword != CreatureKeyword::Null)
	{
		cpAbility->GetCreatureKeywordMod().GetModifier().SetToAdd(keyword);
		cpAbility->GetCreatureKeywordMod().GetModifier().SetOneTurnOnly(FALSE);
	}
	pCard->AddAbility(cpAbility.GetPointer());
}

//
// "pPlayer loses nLife life"
static void LoseLife(CCard* pSource, CPlayer* pPlayer, int nLife)
{
	if (pPlayer && nLife > 0)
		CLifeModifier(Life(-nLife), pSource, PreventableType::NotPreventable, DamageType::NotDealingDamage).ApplyTo(pPlayer);
}

//
// An attack trigger on any target: a player, a creature or a planeswalker (with DealDamageToAnyTarget in the callback)
template <class T>
static CTargeting* AddSelfAttackAnyTargetTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(pCard, callback, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	pTargeting->SetIncludePlayers(TRUE);
	return pTargeting;
}

// Adamant (Throne of Eldraine): "if at least three <color> mana was spent to cast this spell". The engine keeps the mana
// spent by color (as Sunburst in Fifth Dawn): for a resolving instant or sorcery, the mana of its cost; for a permanent,
// the mana of its last cast (check it with MoveType::Cast, as the kicker of Gatekeeper of Malakir).
// Note: the engine chooses the mana that pays the generic part of the cost.
static BOOL IsAdamantSpell(CAbilityAction* pAction, CManaPool::Color color)
{
	return pAction->GetCostConfigEntry().GetManaPool().GetMana(color) >= 3;
}

static BOOL IsAdamantPermanent(const CCard* pCard, CManaPool::Color color)
{
	return pCard->GetLastCastingManaCost().GetMana(color) >= 3;
}

// "<creature> has base power and toughness P/T" (as Tezzeret the Schemer's emblem: base and replacement modifiers);
// bOneTurnOnly: until end of turn
static void SetBasePowerToughness(CCard* pCard, int nPower, int nToughness, BOOL bOneTurnOnly)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (!pCreature || !pCreature->GetCardType().IsCreature() || pCreature->GetZoneId() != ZoneId::Battlefield)
		return;

	CPowerModifier powerModifier;
	powerModifier.SetPowerDelta(Power(nPower));
	powerModifier.SetToBase(TRUE);
	powerModifier.SetReplacement(TRUE);
	powerModifier.SetOneTurnOnly(bOneTurnOnly);
	powerModifier.ApplyTo(pCreature);

	CLifeModifier lifeModifier;
	lifeModifier.SetLifeDelta(Life(nToughness));
	lifeModifier.SetToBase(TRUE);
	lifeModifier.SetReplacement(TRUE);
	lifeModifier.SetOneTurnOnly(bOneTurnOnly);
	lifeModifier.ApplyTo(pCreature);
}

// The controller of the card has seven or more cards in their graveyard (So Tiny)
struct SevenInGraveyardComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		return value->GetController()->GetZoneById(ZoneId::Graveyard)->GetSize() >= 7;
	}

	virtual SevenInGraveyardComparer* Clone() const
	{
		return new SevenInGraveyardComparer();
	}
};

// Adds the variants of a spell whose cost is reduced by nPerCount generic mana for each <count> (see CCountReduction):
// the main spell is castable only with a count of 0
static void AddCountReductionSpells(CCard* pCard, std::list<CCountReduction>& reductions, int nGeneric, LPCTSTR strColored,
	int nPerCount, CCountReduction::CountFunction count)
{
	int nMax = (nGeneric + nPerCount - 1) / nPerCount;	// the count that leaves no generic mana

	reductions.push_back(CCountReduction(pCard, count, 0, FALSE));
	{
		CSpell* pMain = pCard->GetSpells().GetAt(0);
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(pMain, CPlayableIfTrait::PlayableCallback(&reductions.back(), &CCountReduction::IsPlayable)));
		pMain->Add(cpTrait.GetPointer());
	}

	for (int k = 1; k <= nMax; ++k)
	{
		int nLeft = nGeneric - k * nPerCount;
		CString strCost = MakeCost(nLeft > 0 ? nLeft : 0, strColored);

		counted_ptr<CSpell> cpSpell(
			::CreateObject<CSpell>(pCard, pCard->GetSpells().GetAt(0)->GetAbilityType(), (LPCTSTR)strCost, TRUE));
		cpSpell->SetMainSpell(FALSE);

		reductions.push_back(CCountReduction(pCard, count, k, k == nMax));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(cpSpell.GetPointer(), CPlayableIfTrait::PlayableCallback(&reductions.back(), &CCountReduction::IsPlayable)));
		cpSpell->Add(cpTrait.GetPointer());
		pCard->AddSpell(cpSpell.GetPointer());
	}
}

// The counts of the cost reductions
static int CountYourAttackingCreatures(CCard* pCard)
{
	return CountAttackingCreatures(pCard->GetGame(), pCard->GetController());
}

static int CountYourKnights(CCard* pCard)
{
	CCountedCardContainer knights;
	GetCreaturesOfType(pCard->GetGame(), pCard->GetController(), CREATURE_TYPE(Knight), knights);
	return knights.GetSize();
}

static int GetGreatestPower(CCard* pCard)
{
	CCountedCardContainer creatures;
	GetCreatures(pCard->GetGame(), pCard->GetController(), TRUE, creatures);
	int nMax = 0;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && GET_INTEGER(pCreature->GetPower()) > nMax)
			nMax = GET_INTEGER(pCreature->GetPower());
	}
	return nMax;
}

static int CountInstantsSorceriesInGraveyard(CCard* pCard)
{
	return CCardFilter::GetFilter(_T("instant cards or sorcery cards"))->CountIncluded(
		pCard->GetController()->GetZoneById(ZoneId::Graveyard)->GetCardContainer());
}

static int CountYourCreatureCardsInGraveyard(CCard* pCard)
{
	return CountCreatureCardsInGraveyard(pCard->GetController());
}

// Attaches the Equipment to the creature ("attach it to target creature you control", as CreateTokenAndAttach)
static void AttachEquipment(CCard* pEquipment, CCard* pCard)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield || pEquipment->GetZoneId() != ZoneId::Battlefield)
		return;

	CEquipAbility* pFirst = NULL;
	for (int i = 0; i < pEquipment->GetAbilityCount(); ++i)
	{
		CEquipAbility* pEquipAbility = dynamic_cast<CEquipAbility*>(pEquipment->GetAbility(i));
		if (!pEquipAbility)
			continue;
		pEquipAbility->Unequip();
		if (!pFirst)
			pFirst = pEquipAbility;
	}
	if (pFirst)
		pFirst->Equip(pCreature);
}

// "Equipped creature gets +P/+T (and has <keywords>)" on an equip ability
static void AddEquipBonus(CEquipAbility* pAbility, CCard* pEquipment, int nPower, int nToughness, CreatureKeyword keywords)
{
	if (nPower != 0)
		pAbility->AddCreatureModifier(new CPowerModifier(Power(nPower), FALSE));
	if (nToughness != 0)
		pAbility->AddCreatureModifier(new CLifeModifier(Life(nToughness), pEquipment, PreventableType::NotPreventable, DamageType::NotDealingDamage, FALSE));
	if (keywords != CreatureKeyword::Null)
	{
		CCreatureKeywordModifier* pModifier = new CCreatureKeywordModifier;
		pModifier->GetModifier().SetToAdd(keywords);
		pModifier->GetModifier().SetOneTurnOnly(FALSE);
		pAbility->AddCreatureModifier(pModifier);
	}
	pAbility->AddAbilityTag(AbilityTag::CreatureChange);
}


// The card has at least N charge counters (Mace of the Valiant)
struct ChargeAtLeastComparer : public CardComparer
{
	ChargeAtLeastComparer(const CCard* pCard, int nCount) : m_pCard(pCard), m_nCount(nCount) {}

	virtual bool operator()(const CCard* value) const
	{
		return CountCounters(m_pCard, CHARGE_COUNTER) >= m_nCount;
	}

	virtual ChargeAtLeastComparer* Clone() const
	{
		return new ChargeAtLeastComparer(m_pCard, m_nCount);
	}

	const CCard* m_pCard;
	int m_nCount;
};

// Deals the damage to a creature or a player (not to a planeswalker)
static void DealSpellDamage(CCard* pSource, CCard* pCard, CPlayer* pPlayer, int nDamage)
{
	CLifeModifier pModifier = CLifeModifier(Life(-nDamage), pSource, PreventableType::Preventable,
		DamageType::SpellDamage | DamageType::NonCombatDamage);
	if (pPlayer)
		pModifier.ApplyTo(pPlayer);
	else if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
		if (pCreature && pCard->GetCardType().IsCreature())
			pModifier.ApplyTo(pCreature);
	}
}

// Mana value less than or equal to the number of cards in its controller's graveyard (Drown in the Loch)
struct GraveyardManaValueComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		CPlayer* pController = value->GetController();
		return pController &&
			value->GetConvertedManaCost() <= pController->GetZoneById(ZoneId::Graveyard)->GetSize();
	}

	virtual GraveyardManaValueComparer* Clone() const
	{
		return new GraveyardManaValueComparer;
	}
};

static void CreateFood(CCard* pSource, CPlayer* pPlayer, int nCount = 1)
{
	CTokenCreationModifier(pSource->GetGame(), FOOD_TOKEN_NAME, FOOD_TOKEN_ID, nCount).ApplyTo(pPlayer);
}

//
// The player controls a Knight other than pCard
static BOOL ControlsAnotherKnight(CPlayer* pPlayer, const CCard* pCard)
{
	CCountedCardContainer knights;
	GetCreaturesOfType(pPlayer->GetGame(), pPlayer, CREATURE_TYPE(Knight), knights);
	for (int i = 0; i < knights.GetSize(); ++i)
		if (knights.GetAt(i) != pCard)
			return TRUE;
	return FALSE;
}

// "Whenever you cast a creature spell that has an Adventure" (it doesn't need to have gone on the adventure first): the
// spell is a creature card with an Adventure, cast as the creature (not as its Adventure, the spell on top of the stack)
static BOOL IsAdventureCreatureSpell(CGame* pGame, const CCard* pCard)
{
	if (!pCard || !pCard->GetCardType().IsCreature() || !CAdventureSupport::Find(pCard))
		return FALSE;
	const CStackAbilityAction* pTop = pGame->GetStack().GetTopAction();
	if (pTop && CAdventureSupport::IsAdventureSpell(pTop->GetAbility()))
		return FALSE;
	return TRUE;
}

// The player controls a non-Human creature other than pCard
static BOOL ControlsAnotherNonHuman(CPlayer* pPlayer, const CCard* pCard)
{
	CCountedCardContainer creatures;
	GetCreatures(pPlayer->GetGame(), pPlayer, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i) != pCard && !CreatureTypeComparer(CREATURE_TYPE(Human), false)(creatures.GetAt(i)))
			return TRUE;
	return FALSE;
}

// The controller of the creature doesn't control a 1/1 creature (Lovestruck Beast)
struct NoOneOneCreatureComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		CPlayer* pController = value->GetController();
		if (!pController)
			return false;
		CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard->GetCardType().IsCreature() &&
				CreaturePowerComparer<std::equal_to<int>>(1)(pCard) && CreatureToughnessComparer<std::equal_to<int>>(1)(pCard))
				return false;
		}
		return true;
	}

	virtual NoOneOneCreatureComparer* Clone() const
	{
		return new NoOneOneCreatureComparer;
	}
};

// "Whenever you draw your second card each turn": counts the draws of the turn (in the context function of a CWhenCardDrew
// trigger, as Mantle of Tides)
static bool IsSecondDrawThisTurn(CGame* pGame, int& nTurn, int& nDraws)
{
	if (pGame->GetGameTurnNumber() != nTurn)
	{
		nTurn = pGame->GetGameTurnNumber();
		nDraws = 0;
	}
	++nDraws;
	return nDraws == 2;
}

// "Another target attacking Knight (you control)": the targeting of an attack trigger
static void SetAnotherAttackingKnightTarget(CTargeting* pTargeting, CCard* pCard, BOOL bYours)
{
	pTargeting->GetSubjectCardFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Knight), false));
	pTargeting->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(pCard)));
	if (bYours)
		pTargeting->SetIncludeControllerCardsOnly();
}


//
// "Target noncreature artifact becomes a 0/0 artifact creature. Put four +1/+1 counters on it." (permanently, with the
// IsAlsoA of Karn, the Great Creator; the counters on the creature)
static void AnimateArtifactWithCounters(CCard* pCard, CPlayer* pController, int nCounters)
{
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield || pCard->GetIsAlsoA() || pCard->GetCardType().IsCreature())
		return;

	CCardIsAlsoAModifier(ANIMATED_ARTIFACT_B_TOKEN_NAME, ANIMATED_ARTIFACT_B_TOKEN_ID, pController).ApplyTo(pCard);

	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard->GetIsAlsoA());
	if (pCreature)
	{
		pCreature->SetPrintedPower(Power(0));
		pCreature->SetPrintedToughness(Life(0));
		AddPlusCounter(pCreature, nCounters);
	}
}

// The noncreature artifacts
static CardComparer* NewNoncreatureArtifactComparer()
{
	return new AndCardComparer(new CardTypeComparer(CardType::Artifact, false),
		new NegateCardComparer(new CardTypeComparer(CardType::Creature, false)));
}

static int CountYourArtifacts(CCard* pCard)
{
	return CCardFilter::GetFilter(_T("artifacts"))->CountIncluded(
		pCard->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
}

// The opponent of the creature's controller has fewer than seven cards in their graveyard (Vantress Gargoyle)
struct OpponentGraveyardUnderSevenComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		CPlayer* pController = value->GetController();
		CPlayer* pOpponent = pController ? pController->GetGame()->GetNextPlayer(pController) : NULL;
		return pOpponent && pOpponent->GetZoneById(ZoneId::Graveyard)->GetSize() < 7;
	}

	virtual OpponentGraveyardUnderSevenComparer* Clone() const
	{
		return new OpponentGraveyardUnderSevenComparer;
	}
};

// The creature's controller has fewer than four cards in hand (Vantress Gargoyle)
struct HandUnderFourComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		CPlayer* pController = value->GetController();
		return pController && pController->GetZoneById(ZoneId::Hand)->GetSize() < 4;
	}

	virtual HandUnderFourComparer* Clone() const
	{
		return new HandUnderFourComparer;
	}
};

//
// The colors among the permanents the player controls, as a mask (1 white, 2 blue, 4 black, 8 red, 16 green)
static int GetColorsAmongPermanents(CPlayer* pPlayer)
{
	static const CManaPool::Color colors[] = { CManaPool::Color::White, CManaPool::Color::Blue, CManaPool::Color::Black,
		CManaPool::Color::Red, CManaPool::Color::Green };

	int nMask = 0;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		for (int c = 0; c < 5; ++c)
			if (pBattlefield->GetAt(i)->IsColor(colors[c]))
				nMask |= 1 << c;
	return nMask;
}

// Adamant with any color: "if at least three mana of the same color was spent to cast it"
static BOOL IsAdamantPermanentAnyColor(const CCard* pCard)
{
	static const CManaPool::Color colors[] = { CManaPool::Color::White, CManaPool::Color::Blue, CManaPool::Color::Black,
		CManaPool::Color::Red, CManaPool::Color::Green };
	for (int c = 0; c < 5; ++c)
		if (IsAdamantPermanent(pCard, colors[c]))
			return TRUE;
	return FALSE;
}

// The creature is equipped by an Equipment its controller controls
static BOOL IsEquippedCreature(const CCard* pCreature)
{
	CPlayer* pController = pCreature->GetController();
	if (!pController)
		return FALSE;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (CardTypeComparer(CardType::Equipment, false)(pCard) && EquippedByComparer(pCard)(pCreature))
			return TRUE;
	}
	return FALSE;
}

// "You may discard a card. If you do, draw a card."
static void Rummage(CGame* pGame, CPlayer* pPlayer)
{
	CZone* pHand = pPlayer->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	ChooseAndMove(pGame, pPlayer, ZoneId::Hand, 0, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	if (pHand->GetSize() < nBefore)
		DrawCards(pGame, pPlayer, 1);
}


CRiotSupport::CRiotSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_Selection(pCard->GetGame(), CSelectionSupport::SelectionCallback(this, &CRiotSupport::OnRiotSelected))
	, m_cpListener(VAR_NAME(m_cpListener), CardMovementEventSource::Listener::EventCallback(this, &CRiotSupport::OnZoneChanged))
{
}

void CRiotSupport::AddRiotAbility()
{
	m_pCard->GetMovedEventSource()->AddListener(m_cpListener.GetPointer());
}

void CRiotSupport::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != m_pCard || !pFromZone || !pToZone)
		return;

	if (pFromZone->GetZoneId() != ZoneId::Battlefield && pToZone->GetZoneId() == ZoneId::Battlefield)
		ApplyRiot(m_pCard);
}

void CRiotSupport::ApplyRiot(CCard* pCreature)
{
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield || !pCreature->GetCardType().IsCreature())
		return;

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText.Format(_T("Riot: put a +1/+1 counter on %s"), pCreature->GetCardName(TRUE));
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText.Format(_T("Riot: %s gains haste"), pCreature->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pCreature->GetController(), (DWORD)pCreature);
}

void CRiotSupport::OnRiotSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>((CCard*)dwContext1);
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return;

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			if ((int)it->dwContext == 1)
				CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCreature);
			else
				pCreature->GetCreatureKeyword()->AddHaste(FALSE);
		}
}


CAfterlifeSupport::CAfterlifeSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_nCount(0)
{
}

void CAfterlifeSupport::AddAfterlifeAbility(int nCount)
{
	m_nCount = nCount;

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard));

	cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetAbilityName(_T("Afterlife"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAfterlifeSupport::BeforeTokens));
	m_pCard->AddAbility(cpAbility.GetPointer());
}

bool CAfterlifeSupport::BeforeTokens(CAbilityAction* pAction)
{
	CTokenCreationModifier(m_pCard->GetGame(), SPIRIT_C_TOKEN_NAME, SPIRIT_C_TOKEN_ID, m_nCount).ApplyTo(pAction->GetController());
	return true;
}


CAdaptSupport::CAdaptSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_nCount(0)
{
}

CAbility* CAdaptSupport::AddAdaptAbility(LPCTSTR strCost, int nCount)
{
	m_nCount = nCount;

	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(m_pCard, strCost));

	CString strText;
	strText.Format(_T("Adapt %d. Activates"), nCount);
	cpAbility->SetAbilityText(strText);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAdaptSupport::BeforeAdapt));
	m_pCard->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

bool CAdaptSupport::BeforeAdapt(CAbilityAction* pAction)
{
	if (m_pCard->GetZoneId() == ZoneId::Battlefield &&
		m_pCard->GetCounterContainer()->GetCounter(_T("+1/+1"))->GetCount() == 0)
		CCardCounterModifier(_T("+1/+1"), m_nCount).ApplyTo(m_pCard);
	return true;
}


CMentorSupport::CMentorSupport(CCreatureCard* pCreature)
	: m_pCreature(pCreature)
{
}

CAbility* CMentorSupport::AddMentorAbility()
{
	// "Whenever this creature attacks, put a +1/+1 counter on target attacking creature with lesser power."
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
								 CWhenSelfAttackedBlocked::AttackEventCallback,
								 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCreature));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new LesserPowerComparer(m_pCreature));
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMentorSupport::OnMentorResolving));
	cpAbility->SetAbilityText(_T("Mentor"));

	m_pCreature->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

bool CMentorSupport::OnMentorResolving(CAbilityAction* pAction)
{
	CCreatureCard* pTarget = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield && pTarget->IsAttacking())
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pTarget);
	return false;
}


CProliferateSupport::CProliferateSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_PoisonSelection(pCard->GetGame(), CSelectionSupport::SelectionCallback(this, &CProliferateSupport::OnPoisonSelected))
{
}

void CProliferateSupport::AddProliferateTrigger()
{
	typedef
		TTriggeredSubjectAbility< CTriggeredProliferateAbility, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetTriggerIndex(PROLIFERATE_TRIGGER_INDEX);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(m_pCard));

	cpAbility->GetGatherer().SetSubjectZoneId(ZoneId::Battlefield);
	cpAbility->GetGatherer().GetSubjectCardFilter().AddComparer(new CardAnyCountersComparer);
	cpAbility->GetGatherer().SetSubjectCount(0, SpecialNumber::Any);

	cpAbility->SetSkipStack(TRUE);
	m_pCard->AddAbility(cpAbility.GetPointer());
}

void CProliferateSupport::Proliferate(CPlayer* pController)
{
	// The permanents (the special trigger)
	CSpecialEffectModifier pModifier = CSpecialEffectModifier(m_pCard, PROLIFERATE_TRIGGER_INDEX);
	pModifier.ApplyTo(m_pCard);

	// The players with poison counters (as Contagion Clasp)
	CPlayer* pOpponent = m_pCard->GetGame()->GetNextPlayer(pController);
	BOOL bOpponent = pOpponent && pOpponent != pController && pOpponent->GetPoisonCounters() > 0;
	BOOL bSelf = pController->GetPoisonCounters() > 0 && !pController->IsComputer();
	if (!bOpponent && !bSelf)
		return;

	std::vector<SelectionEntry> entries;
	if (bOpponent)
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Give the opponent another poison counter");
		entries.push_back(entry);
	}
	if (bSelf)
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("Give yourself another poison counter");
		entries.push_back(entry);
	}
	if (bOpponent && bSelf)
	{
		SelectionEntry entry;
		entry.dwContext = 3;
		entry.strText = _T("Give yourself and the opponent another poison counter");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Don't choose players");
		entries.push_back(entry);
	}
	m_PoisonSelection.AddSelectionRequest(entries, 1, 1, NULL, pController);
}

void CProliferateSupport::OnPoisonSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CGame* pGame = m_pCard->GetGame();
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			int nChoice = (int)it->dwContext;
			if (nChoice == 1 || nChoice == 3)
				CPoisonModifier(pGame, 1).ApplyTo(pGame->GetNextPlayer(pSelectionPlayer));
			if (nChoice == 2 || nChoice == 3)
				CPoisonModifier(pGame, 1).ApplyTo(pSelectionPlayer);
		}
}


CDuringYourTurnSupport::CDuringYourTurnSupport(CCard* pCard)
	: m_pCard(pCard)
{
}

void CDuringYourTurnSupport::Add(CEnchantment* pEnchantment)
{
	m_Enchantments.push_back(pEnchantment);
}

void CDuringYourTurnSupport::AddTurnTriggers()
{
	{
		// At the beginning of each upkeep (without the stack): start or end the static abilities
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard, NodeId::UpkeepStep));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDuringYourTurnSupport::SetNodeContext));
		m_pCard->AddAbility(cpAbility.GetPointer());
	}
	{
		// When it enters during another player's turn, the static abilities end
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDuringYourTurnSupport::SetEnterContext));
		m_pCard->AddAbility(cpAbility.GetPointer());
	}
}

bool CDuringYourTurnSupport::SetNodeContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	Update();
	return false;
}

bool CDuringYourTurnSupport::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	Update();
	return false;
}

void CDuringYourTurnSupport::Update() const
{
	if (m_pCard->GetZoneId() != ZoneId::Battlefield)
		return;

	BOOL bYourTurn = m_pCard->GetGame()->GetActivePlayer() == m_pCard->GetController();
	for (size_t i = 0; i < m_Enchantments.size(); ++i)
	{
		if (bYourTurn)
			m_Enchantments[i]->StartEnchantment();
		else
			m_Enchantments[i]->EndEnchantment();
	}
}



BOOL CColorMaskCondition::IsPlayable(BOOL bIncludeTricks)
{
	return GetColorsAmongPermanents(m_pCard->GetController()) == m_nMask;
}

//____________________________________________________________________________
//
counted_ptr<CCard> CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID)
{
	counted_ptr<CCard> cpCard;
	do
	{
		DEFINE_CARD(CLabyrinthOfSkophosCard);
		DEFINE_CARD(CAshiokNightmareMuseCard);
		DEFINE_CARD(CAshiokSculptorOfFearsCard);
		DEFINE_CARD(CCalixDestinysHandCard);
		DEFINE_CARD(CElspethSunsNemesisCard);
		DEFINE_CARD(CElspethUndauntedHeroCard);
		DEFINE_CARD(CAspectOfLampreyCard);
		DEFINE_CARD(CAspectOfManticoreCard);
		DEFINE_CARD(CCommandingPresenceCard);
		DEFINE_CARD(CDreadfulApathyCard);
		DEFINE_CARD(CElspethConquersDeathCard);
		DEFINE_CARD(CElspethsNightmareCard);
		DEFINE_CARD(CEnigmaticIncarnationCard);
		DEFINE_CARD(CEscapeVelocityCard);
		DEFINE_CARD(CHeliodsPunishmentCard);
		DEFINE_CARD(CHydrasGrowthCard);
		DEFINE_CARD(CIchthyomorphosisCard);
		DEFINE_CARD(CImpendingDoomCard);
		DEFINE_CARD(CInevitableEndCard);
		DEFINE_CARD(CIroassBlessingCard);
		DEFINE_CARD(CKioraBestsTheSeaGodCard);
		DEFINE_CARD(CMantleOfTheWolfCard);
		DEFINE_CARD(CMedomaisProphecyCard);
		DEFINE_CARD(CMinionsReturnCard);
		DEFINE_CARD(CMiresGraspCard);
		DEFINE_CARD(CMogissFavorCard);
		DEFINE_CARD(COmenOfTheDeadCard);
		DEFINE_CARD(COmenOfTheForgeCard);
		DEFINE_CARD(COmenOfTheHuntCard);
		DEFINE_CARD(COmenOfTheSeaCard);
		DEFINE_CARD(COmenOfTheSunCard);
		DEFINE_CARD(CSentinelsEyesCard);
		DEFINE_CARD(CSetessanTrainingCard);
		DEFINE_CARD(CStaggeringInsightCard);
		DEFINE_CARD(CStarlitMantleCard);
		DEFINE_CARD(CTheAkroanWarCard);
		DEFINE_CARD(CTheBindingOfTheTitansCard);
		DEFINE_CARD(CTheBirthOfMeletisCard);
		DEFINE_CARD(CTheFirstIroanGamesCard);
		DEFINE_CARD(CTheTriumphOfAnaxCard);
		DEFINE_CARD(CTreacherousBlessingCard);
		DEFINE_CARD(CTymaretCallsTheDeadCard);
		DEFINE_CARD(CWarbriarBlessingCard);
		DEFINE_CARD(CWolfwillowHavenCard);
		DEFINE_CARD(CAltarOfThePantheonCard);
		DEFINE_CARD(CBronzeSwordCard);
		DEFINE_CARD(CEntrancingLyreCard);
		DEFINE_CARD(CMirrorShieldCard);
		DEFINE_CARD(CNyxLotusCard);
		DEFINE_CARD(CShadowspearCard);
		DEFINE_CARD(CSoulGuideLanternCard);
		DEFINE_CARD(CThunderingChariotCard);
		DEFINE_CARD(CWingsOfHubrisCard);
		DEFINE_CARD(CAgonizingRemorseCard);
		DEFINE_CARD(CAllureOfTheUnknownCard);
		DEFINE_CARD(CDeathbellowWarCryCard);
		DEFINE_CARD(CFruitOfTizerusCard);
		DEFINE_CARD(CFuneralRitesCard);
		DEFINE_CARD(CKlothyssDesignCard);
		DEFINE_CARD(CNyleasInterventionCard);
		DEFINE_CARD(CPurphorossInterventionCard);
		DEFINE_CARD(CRelentlessPursuitCard);
		DEFINE_CARD(CRiseToGloryCard);
		DEFINE_CARD(CSatyrsCunningCard);
		DEFINE_CARD(CSeaGodsScornCard);
		DEFINE_CARD(CShatterTheSkyCard);
		DEFINE_CARD(CSleepOfTheDeadCard);
		DEFINE_CARD(CStormsWrathCard);
		DEFINE_CARD(CSweetOblivionCard);
		DEFINE_CARD(CUnderworldFiresCard);
		DEFINE_CARD(CChainToMemoryCard);
		DEFINE_CARD(CClingToDustCard);
		DEFINE_CARD(CDenyTheDivineCard);
		DEFINE_CARD(CDragToTheUnderworldCard);
		DEFINE_CARD(CEatToExtinctionCard);
		DEFINE_CARD(CErebossInterventionCard);
		DEFINE_CARD(CFatefulEndCard);
		DEFINE_CARD(CFinalDeathCard);
		DEFINE_CARD(CFinalFlareCard);
		DEFINE_CARD(CFlickerOfFateCard);
		DEFINE_CARD(CGlimpseOfFreedomCard);
		DEFINE_CARD(CHeliodsInterventionCard);
		DEFINE_CARD(CInspireAweCard);
		DEFINE_CARD(CKarametrasBlessingCard);
		DEFINE_CARD(CMemoryDrainCard);
		DEFINE_CARD(CMysticRepealCard);
		DEFINE_CARD(CPhalanxTacticsCard);
		DEFINE_CARD(CPharikasLibationCard);
		DEFINE_CARD(CSternDismissalCard);
		DEFINE_CARD(CThassasInterventionCard);
		DEFINE_CARD(CThirstForMeaningCard);
		DEFINE_CARD(CTriumphantSurgeCard);
		DEFINE_CARD(CAlseidOfLifesBountyCard);
		DEFINE_CARD(CArchonOfFallingStarsCard);
		DEFINE_CARD(CArchonOfSunsGraceCard);
		DEFINE_CARD(CCaptivatingUnicornCard);
		DEFINE_CARD(CDaxosBlessedByTheSunCard);
		DEFINE_CARD(CDaybreakChimeraCard);
		DEFINE_CARD(CEidolonOfInspirationCard);
		DEFINE_CARD(CEidolonOfObstructionCard);
		DEFINE_CARD(CElspethsDevoteeCard);
		DEFINE_CARD(CFavoredOfIroasCard);
		DEFINE_CARD(CGloryBearersCard);
		DEFINE_CARD(CGraspingGiantCard);
		DEFINE_CARD(CHeliodsPilgrimCard);
		DEFINE_CARD(CHeliodSunCrownedCard);
		DEFINE_CARD(CHeroOfThePrideCard);
		DEFINE_CARD(CHeroOfTheWindsCard);
		DEFINE_CARD(CLagonnaBandStorytellerCard);
		DEFINE_CARD(CLeoninOfTheLostPrideCard);
		DEFINE_CARD(CNyxbornCourserCard);
		DEFINE_CARD(CPiousWayfarerCard);
		DEFINE_CARD(CReverentHopliteCard);
		DEFINE_CARD(CRumblingSentryCard);
		DEFINE_CARD(CSunlitHopliteCard);
		DEFINE_CARD(CSunmanePegasusCard);
		DEFINE_CARD(CTaranikaAkroanVeteranCard);
		DEFINE_CARD(CTranscendentEnvoyCard);
		DEFINE_CARD(CVictorysEnvoyCard);
		DEFINE_CARD(CArastaOfTheEndlessWebCard);
		DEFINE_CARD(CChainwebAracnirCard);
		DEFINE_CARD(CDestinySpinnerCard);
		DEFINE_CARD(CDryadOfTheIlysianGroveCard);
		DEFINE_CARD(CHyraxTowerScoutCard);
		DEFINE_CARD(CIlysianCaryatidCard);
		DEFINE_CARD(CLoathsomeChimeraCard);
		DEFINE_CARD(CMossViperCard);
		DEFINE_CARD(CNessianBoarCard);
		DEFINE_CARD(CNessianHornbeetleCard);
		DEFINE_CARD(CNessianWandererCard);
		DEFINE_CARD(CNexusWardensCard);
		DEFINE_CARD(CNyleaKeenEyedCard);
		DEFINE_CARD(CNyleasForerunnerCard);
		DEFINE_CARD(CNyleasHuntmasterCard);
		DEFINE_CARD(CNyxbloomAncientCard);
		DEFINE_CARD(CNyxbornColossusCard);
		DEFINE_CARD(CNyxHeraldCard);
		DEFINE_CARD(CPheresBandBrawlerCard);
		DEFINE_CARD(CRenataCalledToTheHuntCard);
		DEFINE_CARD(CSetessanChampionCard);
		DEFINE_CARD(CSetessanPetitionerCard);
		DEFINE_CARD(CSetessanSkirmisherCard);
		DEFINE_CARD(CSkolaGrovedancerCard);
		DEFINE_CARD(CTreeshakerChimeraCard);
		DEFINE_CARD(CVoraciousTyphonCard);
		DEFINE_CARD(CAnaxHardenedInTheForgeCard);
		DEFINE_CARD(CArenaTricksterCard);
		DEFINE_CARD(CBloodAspirantCard);
		DEFINE_CARD(CCarelessCelebrantCard);
		DEFINE_CARD(CDreamshaperShamanCard);
		DEFINE_CARD(CDreamstalkerManticoreCard);
		DEFINE_CARD(CFlummoxedCyclopsCard);
		DEFINE_CARD(CHeroesOfTheRevelCard);
		DEFINE_CARD(CHeroOfTheGamesCard);
		DEFINE_CARD(CIncendiaryOracleCard);
		DEFINE_CARD(CIrreverentRevelersCard);
		DEFINE_CARD(CNyxbornBruteCard);
		DEFINE_CARD(COreadOfMountainsBlazeCard);
		DEFINE_CARD(COxOfAgonasCard);
		DEFINE_CARD(CPhoenixOfAshCard);
		DEFINE_CARD(CPurphorosBronzeBloodedCard);
		DEFINE_CARD(CSkophosMazeWardenCard);
		DEFINE_CARD(CSkophosWarleaderCard);
		DEFINE_CARD(CStampedeRiderCard);
		DEFINE_CARD(CTectonicGiantCard);
		DEFINE_CARD(CTerrorOfMountVelusCard);
		DEFINE_CARD(CUnderworldRageHoundCard);
		DEFINE_CARD(CAphemiaTheCacophonyCard);
		DEFINE_CARD(CBlightBreathCatoblepasCard);
		DEFINE_CARD(CDemonOfLoathingCard);
		DEFINE_CARD(CDiscordantPiperCard);
		DEFINE_CARD(CEnemyOfEnlightenmentCard);
		DEFINE_CARD(CErebosBleakHeartedCard);
		DEFINE_CARD(CGravebreakerLamiaCard);
		DEFINE_CARD(CGrimPhysicianCard);
		DEFINE_CARD(CLampadOfDeathsVigilCard);
		DEFINE_CARD(CMindwrackHarpyCard);
		DEFINE_CARD(CMireTritonCard);
		DEFINE_CARD(CNightmareShepherdCard);
		DEFINE_CARD(CNyxbornMarauderCard);
		DEFINE_CARD(CPharikasSpawnCard);
		DEFINE_CARD(CRageScarredBerserkerCard);
		DEFINE_CARD(CScavengingHarpyCard);
		DEFINE_CARD(CSoulreaperOfMogisCard);
		DEFINE_CARD(CTempleThiefCard);
		DEFINE_CARD(CTymaretChosenFromDeathCard);
		DEFINE_CARD(CUnderworldChargerCard);
		DEFINE_CARD(CUnderworldSentinelCard);
		DEFINE_CARD(CVenomousHierophantCard);
		DEFINE_CARD(CWoeStriderCard);
		DEFINE_CARD(CAliriosEnrapturedCard);
		DEFINE_CARD(CBrineGiantCard);
		DEFINE_CARD(CCallapheBelovedOfTheSeaCard);
		DEFINE_CARD(CEidolonOfPhilosophyCard);
		DEFINE_CARD(CEliteInstructorCard);
		DEFINE_CARD(CNadirKrakenCard);
		DEFINE_CARD(CNaiadOfHiddenCovesCard);
		DEFINE_CARD(CNyxbornSeaguardCard);
		DEFINE_CARD(CRiptideTurtleCard);
		DEFINE_CARD(CSageOfMysteriesCard);
		DEFINE_CARD(CSerpentOfYawningDepthsCard);
		DEFINE_CARD(CShimmerwingChimeraCard);
		DEFINE_CARD(CShoalKrakenCard);
		DEFINE_CARD(CSphinxMindbreakerCard);
		DEFINE_CARD(CStingingLionfishCard);
		DEFINE_CARD(CSwimmerInNightmaresCard);
		DEFINE_CARD(CThassaDeepDwellingCard);
		DEFINE_CARD(CThassasOracleCard);
		DEFINE_CARD(CThrenodySingerCard);
		DEFINE_CARD(CThryxTheSuddenStormCard);
		DEFINE_CARD(CToweringWaveMysticCard);
		DEFINE_CARD(CTritonWaveriderCard);
		DEFINE_CARD(CVexingGullCard);
		DEFINE_CARD(CWavebreakHippocampCard);
		DEFINE_CARD(CWitnessOfTomorrowsCard);
		DEFINE_CARD(CAcolyteOfAfflictionCard);
		DEFINE_CARD(CAshioksForerunnerCard);
		DEFINE_CARD(CAthreosShroudVeiledCard);
		DEFINE_CARD(CBronzehideLionCard);
		DEFINE_CARD(CDalakosCrafterOfWondersCard);
		DEFINE_CARD(CDevourerOfMemoryCard);
		DEFINE_CARD(CDreamTrawlerCard);
		DEFINE_CARD(CEutropiaTheTwiceFavoredCard);
		DEFINE_CARD(CGalliaOfTheEndlessDanceCard);
		DEFINE_CARD(CHeroOfTheNyxbornCard);
		DEFINE_CARD(CKlothysGodOfDestinyCard);
		DEFINE_CARD(CKroxaTitanOfDeathsHungerCard);
		DEFINE_CARD(CKunorosHoundOfAthreosCard);
		DEFINE_CARD(CMischievousChimeraCard);
		DEFINE_CARD(CPolukranosUnchainedCard);
		DEFINE_CARD(CSionaCaptainOfThePyleasCard);
		DEFINE_CARD(CSlaughterPriestOfMogisCard);
		DEFINE_CARD(CThaumaturgesFamiliarCard);
		DEFINE_CARD(CUroTitanOfNaturesWrathCard);
		DEFINE_CARD(CWardenOfTheChainedCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
CLabyrinthOfSkophosCard::CLabyrinthOfSkophosCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Labyrinth of Skophos"), nID)
{
	// {T}: Add {C}.
	AddColorlessManaAbility(this);

	// {4}, {T}: Remove target attacking or blocking creature from combat.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this,
			_T("4"),
			new AttackingBlockingCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLabyrinthOfSkophosCard::BeforeRemove));
	AddAbility(cpAbility.GetPointer());
}

bool CLabyrinthOfSkophosCard::BeforeRemove(CAbilityAction* pAction)
{
	// (as Spires of Orazca, the back face of Thaumatic Compass in Ixalan)
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		pCreature->RemoveFromCombat(TRUE);
	return false;
}

//____________________________________________________________________________
//
#define NIGHTMARE_A_TOKEN_NAME			_T("Nightmare (A)")
#define NIGHTMARE_A_TOKEN_ID			55157
#define HUMAN_SOLDIER_A_TOKEN_NAME		_T("Human Soldier (A)")
#define HUMAN_SOLDIER_A_TOKEN_ID		55075

//____________________________________________________________________________
//
CAshiokNightmareMuseCard::CAshiokNightmareMuseCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Ashiok, Nightmare Muse"), nID,
		_T("3") BLUE_MANA_TEXT BLACK_MANA_TEXT, PlaneswalkerType::Ashiok, 5)
{
	// +1: Create a 2/3 blue and black Nightmare creature token with "Whenever this token attacks or blocks, each opponent
	// exiles the top two cards of their library."
	AddLoyaltyAbility(this, +1, _T("Create a 2/3 blue and black Nightmare creature token. Activates"),
		&CAshiokNightmareMuseCard::BeforeNightmare);

	// -3: Return target nonland permanent to its owner's hand, then that player exiles a card from their hand.
	AddTargetLoyaltyAbility(this, -3, new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE,
		Characteristic::Negative, &CAshiokNightmareMuseCard::BeforeBounce);

	// -7: You may cast up to three spells from among face-up cards your opponents own from exile without paying their
	// mana costs.
	// Not implemented: the engine can't cast cards from exile without paying their costs.
}

bool CAshiokNightmareMuseCard::BeforeNightmare(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), NIGHTMARE_A_TOKEN_NAME, NIGHTMARE_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CAshiokNightmareMuseCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;

	CPlayer* pOwner = pTarget->GetOwner();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	ChooseAndMove(GetGame(), pOwner, ZoneId::Hand, 1, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Exile, MoveType::Others);
	return false;
}

//____________________________________________________________________________
//
CAshiokSculptorOfFearsCard::CAshiokSculptorOfFearsCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Ashiok, Sculptor of Fears"), nID,
		_T("4") BLUE_MANA_TEXT BLACK_MANA_TEXT, PlaneswalkerType::Ashiok, 4)
{
	// +2: Draw a card. Each player mills two cards.
	AddLoyaltyAbility(this, +2, _T("Draw a card. Each player mills two cards. Activates"), &CAshiokSculptorOfFearsCard::BeforeDraw);

	{
		// -5: Put target creature card from a graveyard onto the battlefield under your control.
		counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(this,
				_T(""),
				new AnyCreatureComparer,
				ZoneId::Graveyard, ZoneId::Battlefield, FALSE, MoveType::Others));
		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), -5);
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		AddAbility(cpAbility.GetPointer());
	}
	{
		// -11: Gain control of all creatures target opponent controls.
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this,
				_T(""),
				FALSE_CARD_COMPARER, TRUE));
		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), -11);
		cpAbility->GetTargeting()->SetIncludeOpponentPlayersOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAshiokSculptorOfFearsCard::BeforeSteal));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CAshiokSculptorOfFearsCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		Mill(GetGame()->GetPlayer(ip), 2);
	return true;
}

bool CAshiokSculptorOfFearsCard::BeforeSteal(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (!pOpponent)
		return false;

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pOpponent, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i)->GetController() == pOpponent)
			CGainControlModifier(GetGame(), this).ApplyTo(creatures.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CCalixDestinysHandCard::CCalixDestinysHandCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Calix, Destiny's Hand"), nID,
		_T("2") GREEN_MANA_TEXT WHITE_MANA_TEXT, PlaneswalkerType::Calix, 4)
	, m_EnchantmentFilter(_T("an enchantment card"), _T("enchantment cards"), new CardTypeComparer(CardType::_Enchantment, false))
	, m_cpEnchantmentListener(VAR_NAME(m_cpEnchantmentListener),
		CardMovementEventSource::Listener::EventCallback(this, &CCalixDestinysHandCard::OnEnchantmentMoved))
{
	// +1: Look at the top four cards of your library. You may reveal an enchantment card from among them and put that
	// card into your hand. Put the rest on the bottom of your library in a random order.
	AddLoyaltyAbility(this, +1, _T("Look at the top four cards of your library and put an enchantment card into your hand. Activates"),
		&CCalixDestinysHandCard::BeforeLook);

	{
		// -3: Exile target creature or enchantment you don't control until target enchantment you control leaves the
		// battlefield. (a listener of the enchantment's moves, that works while Calix isn't on the battlefield)
		counted_ptr<CActivatedAbility<CDoubleTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CDoubleTargetSpell>>(this,
				_T(""),
				new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::_Enchantment, false)), false,
				new CardTypeComparer(CardType::_Enchantment, false), false, _T(""), TRUE));

		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), -3);
		cpAbility->GetTargeting1()->SetIncludeNonControllerCardsOnly();
		cpAbility->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->GetTargeting2()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCalixDestinysHandCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}

	// -7: Return all enchantment cards from your graveyard to the battlefield.
	AddLoyaltyAbility(this, -7, _T("Return all enchantment cards from your graveyard to the battlefield. Activates"),
		&CCalixDestinysHandCard::BeforeReturnAll);
}

bool CCalixDestinysHandCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 4, 0, 1, &m_EnchantmentFilter);
	return true;
}

bool CCalixDestinysHandCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pTarget = NULL;
	CCard* pEnchantment = NULL;
	GetDoubleTargets(pAction, pTarget, pEnchantment);
	if (!pTarget || !pEnchantment)
		return false;

	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	if (pTarget->GetZoneId() == ZoneId::Exile)
	{
		m_Exiled.push_back(std::make_pair(pEnchantment, pTarget));
		pEnchantment->GetMovedEventSource()->AddListener(m_cpEnchantmentListener.GetPointer());
	}
	return false;
}

void CCalixDestinysHandCard::OnEnchantmentMoved(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pFromZone->GetZoneId() != ZoneId::Battlefield || pToZone->GetZoneId() == ZoneId::Battlefield)
		return;

	// The enchantment left the battlefield: return the cards exiled until then
	for (size_t i = 0; i < m_Exiled.size(); )
	{
		if (m_Exiled[i].first != pCard)
		{
			++i;
			continue;
		}
		CCard* pExiled = m_Exiled[i].second;
		m_Exiled.erase(m_Exiled.begin() + i);
		if (pExiled->GetZoneId() == ZoneId::Exile)
			CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others).ApplyTo(pExiled);
	}
}

bool CCalixDestinysHandCard::BeforeReturnAll(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	CCountedCardContainer cards;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		if (m_EnchantmentFilter.IsCardIncluded(pGraveyard->GetAt(i)))
			cards.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(cards.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CElspethSunsNemesisCard::CElspethSunsNemesisCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Elspeth, Sun's Nemesis"), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, PlaneswalkerType::Elspeth, 5)
	, m_Escape(this)
{
	// -1: Up to two target creatures you control each get +2/+1 until end of turn.
	CActivatedAbility<CTargetSpell>* pPump = AddTargetLoyaltyAbility(this, -1, new AnyCreatureComparer, FALSE,
		Characteristic::Positive, &CElspethSunsNemesisCard::BeforePump);
	pPump->GetTargeting()->SetSubjectCount(0, 2);
	pPump->GetTargeting()->SetIncludeControllerCardsOnly();

	// -2: Create two 1/1 white Human Soldier creature tokens.
	AddLoyaltyAbility(this, -2, _T("Create two 1/1 white Human Soldier creature tokens. Activates"),
		&CElspethSunsNemesisCard::BeforeSoldiers);

	// -3: You gain 5 life.
	AddLoyaltyAbility(this, -3, _T("You gain 5 life. Activates"), &CElspethSunsNemesisCard::BeforeLife);

	// Escape - {4}{W}{W}, Exile four other cards from your graveyard.
	m_Escape.AddEscapeSpell(_T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT, 4);
}

bool CElspethSunsNemesisCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		PumpCreature(cards.GetAt(i), +2, +1);
	return false;
}

bool CElspethSunsNemesisCard::BeforeSoldiers(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), HUMAN_SOLDIER_A_TOKEN_NAME, HUMAN_SOLDIER_A_TOKEN_ID, 2).ApplyTo(pAction->GetController());
	return true;
}

bool CElspethSunsNemesisCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 5);
	return true;
}

//____________________________________________________________________________
//
CElspethUndauntedHeroCard::CElspethUndauntedHeroCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Elspeth, Undaunted Hero"), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, PlaneswalkerType::Elspeth, 5)
	, m_HopliteFilter(_T("a card named Sunlit Hoplite"), _T("cards named Sunlit Hoplite"), new CardNameComparer(_T("Sunlit Hoplite")))
{
	// +2: Put a +1/+1 counter on each of up to two target creatures.
	AddCountersLoyaltyAbility(this, +2, 1, 2);

	// -2: Search your library and/or graveyard for a card named Sunlit Hoplite and put it onto the battlefield. If you
	// search your library this way, shuffle.
	AddLoyaltyAbility(this, -2, _T("Search your library and/or graveyard for a card named Sunlit Hoplite and put it onto the battlefield. Activates"),
		&CElspethUndauntedHeroCard::BeforeSearch);

	// -8: Until end of turn, creatures you control gain flying and get +X/+X, where X is your devotion to white.
	AddLoyaltyAbility(this, -8, _T("Until end of turn, creatures you control gain flying and get +X/+X (X: your devotion to white). Activates"),
		&CElspethUndauntedHeroCard::BeforeUltimate);
}

bool CElspethUndauntedHeroCard::BeforeSearch(CAbilityAction* pAction)
{
	// First the graveyard (as SearchNamedCardToHand), then the library
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = pBattlefield->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, &m_HopliteFilter, ZoneId::Battlefield, MoveType::Others);
	if (pBattlefield->GetSize() > nBefore)
		return true;

	SearchToBattlefield(GetGame(), pController, 1, &m_HopliteFilter, FALSE);
	pController->GetZoneById(ZoneId::Library)->Shuffle();
	return true;
}

bool CElspethUndauntedHeroCard::BeforeUltimate(CAbilityAction* pAction)
{
	int nX = pAction->GetController()->GetDevotion(CManaCost::Color::White);
	PumpCreatures(GetGame(), pAction->GetController(), nX, nX, CreatureKeyword::Flying);
	return true;
}

//____________________________________________________________________________
//
#define KRAKEN_B_TOKEN_NAME				_T("Kraken (B)")
#define KRAKEN_B_TOKEN_ID				55158
#define WALL_D_TOKEN_NAME				_T("Wall (D)")
#define WALL_D_TOKEN_ID					55159
#define WOLF_A_TOKEN_NAME				_T("Wolf (A)")
#define WOLF_A_TOKEN_ID					2725

// Noncreature spells cost more while the tax of Elspeth Conquers Death (chapter II) is active
struct ElspethConquersDeathTaxComparer : public CardComparer
{
	ElspethConquersDeathTaxComparer(const CElspethConquersDeathCard* pSaga) : m_pSaga(pSaga) {}

	virtual bool operator()(const CCard* value) const
	{
		return m_pSaga->IsTaxActive() && !value->GetCardType().IsCreature();
	}

	virtual ElspethConquersDeathTaxComparer* Clone() const
	{
		return new ElspethConquersDeathTaxComparer(m_pSaga);
	}

	const CElspethConquersDeathCard* m_pSaga;
};

// "Escape - [cost], Exile N other cards from your graveyard" for an Aura that gives +P/+T and a keyword: a second enchant
// spell with the escape cost (it attaches the same way)
static void AddAuraEscapeSpell(CCard* pCard, CEscapeSupport& escape, LPCTSTR strCost, int nExile, int nPower, int nToughness,
	CreatureKeyword keyword)
{
	counted_ptr<CChgPwrTghAttrEnchant> cpSpell(
		::CreateObject<CChgPwrTghAttrEnchant>(pCard, strCost, Power(nPower), Life(nToughness), keyword));
	escape.SetEscapeSpell(cpSpell.GetPointer(), nExile);
	pCard->AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CAspectOfLampreyCard::CAspectOfLampreyCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Aspect of Lamprey"), nID,
		_T("3") BLACK_MANA_TEXT,
		Power(+0), Life(+0), CreatureKeyword::Null)
{
	// Enchant creature you control. Enchanted creature has lifelink.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetIncludeControllerCardsOnly();
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Lifelink);
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);

	// When this Aura enters, target opponent discards two cards. (the opponent, as in a two-player game)
	AddEnterTrigger(this, &CAspectOfLampreyCard::BeforeDiscard);
}

bool CAspectOfLampreyCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pOpponent = GetGame()->GetNextPlayer(pAction->GetController());
	if (pOpponent && pOpponent != pAction->GetController())
		DiscardCards(GetGame(), pOpponent, 2);
	return true;
}

//____________________________________________________________________________
//
CAspectOfManticoreCard::CAspectOfManticoreCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Aspect of Manticore"), nID,
		_T("2") RED_MANA_TEXT,
		Power(+2), Life(+0), CreatureKeyword::Null)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this Aura enters, enchanted creature gains first strike until end of turn.
	AddEnterTrigger(this, &CAspectOfManticoreCard::BeforeFirstStrike);
}

bool CAspectOfManticoreCard::BeforeFirstStrike(CAbilityAction* pAction)
{
	PumpCreature(GetEnchantedOn(), 0, 0, CreatureKeyword::FirstStrike);
	return true;
}

//____________________________________________________________________________
//
CCommandingPresenceCard::CCommandingPresenceCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Commanding Presence"), nID,
		_T("3") WHITE_MANA_TEXT,
		Power(+2), Life(+2), CreatureKeyword::FirstStrike)
{
	// Enchanted creature has "Whenever this creature deals combat damage to a player, create a 1/1 white Human Soldier
	// creature token." (the trigger belongs to this Aura, as Curious Obsession in Rivals of Ixalan)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new EnchantedByComparer(this));
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCommandingPresenceCard::BeforeSoldier));
	AddAbility(cpAbility.GetPointer());
}

bool CCommandingPresenceCard::BeforeSoldier(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), HUMAN_SOLDIER_A_TOKEN_NAME, HUMAN_SOLDIER_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CDreadfulApathyCard::CDreadfulApathyCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Dreadful Apathy"), nID,
		_T("2") WHITE_MANA_TEXT,
		Power(+0), Life(+0), CreatureKeyword::CantAttack | CreatureKeyword::CantBlock)
{
	// Enchanted creature can't attack or block.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

	// {2}{W}: Exile enchanted creature.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") WHITE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Exile enchanted creature. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDreadfulApathyCard::BeforeExile));
	AddAbility(cpAbility.GetPointer());
}

bool CDreadfulApathyCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCreature);
	return true;
}

//____________________________________________________________________________
//
CElspethConquersDeathCard::CElspethConquersDeathCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Elspeth Conquers Death"), CardType::GlobalEnchantment, nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_ReturnFilter(_T("a creature or planeswalker card"), _T("creature or planeswalker cards"),
		new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false))
	, m_nTaxTurn(-100)
{
	// I - Exile target permanent an opponent controls with mana value 3 or greater.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(1,
		CAbility::ResolutionStartedCallback(this, &CElspethConquersDeathCard::BeforeChapter1), Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new ConvertedManaCostComparer<std::greater_equal<int>>(3));
	pTargeting->SetIncludeNonControllerCardsOnly();

	// II - Noncreature spells your opponents cast cost {2} more to cast until your next turn. (as Thalia, with the turns
	// of a two-player game)
	SAGA_CHAPTER(2, CElspethConquersDeathCard, BeforeChapter2);
	counted_ptr<CConsExtraManaEnchantment> cpTax(
		::CreateObject<CConsExtraManaEnchantment>(this,
			new ElspethConquersDeathTaxComparer(this),
			_T("2")));
	cpTax->SetAffectOpponentCardsOnly();
	AddAbility(cpTax.GetPointer());

	// III - Return target creature or planeswalker card from your graveyard to the battlefield. Put a +1/+1 counter or a
	// loyalty counter on it.
	// Partial: the card is chosen on resolution (it isn't a target).
	SAGA_CHAPTER(3, CElspethConquersDeathCard, BeforeChapter3);
}

BOOL CElspethConquersDeathCard::IsTaxActive() const
{
	int nDelta = GetGame()->GetGameTurnNumber() - m_nTaxTurn;
	return nDelta >= 0 && nDelta <= 1;
}

bool CElspethConquersDeathCard::BeforeChapter1(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	return false;
}

bool CElspethConquersDeathCard::BeforeChapter2(CAbilityAction* pAction)
{
	m_nTaxTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CElspethConquersDeathCard::BeforeChapter3(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	CCountedCardContainer before;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		before.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);

	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 1, 1, &m_ReturnFilter, ZoneId::Battlefield, MoveType::Others);

	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (before.HasCard(pCard))
			continue;
		if (pCard->GetCardType().IsCreature())
			AddPlusCounter(pCard, 1);
		else if (pCard->GetCardType().IsPlaneswalker())
			CCardCounterModifier(LOYALTY_COUNTER, +1).ApplyTo(pCard);
		break;
	}
	return true;
}

//____________________________________________________________________________
//
CElspethsNightmareCard::CElspethsNightmareCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Elspeth's Nightmare"), CardType::GlobalEnchantment, nID,
		_T("2") BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CElspethsNightmareCard::OnCardSelected))
{
	// I - Destroy target creature an opponent controls with power 2 or less.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(1,
		CAbility::ResolutionStartedCallback(this, &CElspethsNightmareCard::BeforeChapter1), Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new CreaturePowerComparer<std::less_equal<int>>(2));
	pTargeting->SetIncludeNonControllerCardsOnly();

	// II - Target opponent reveals their hand. You choose a noncreature, nonland card from it. That player discards that
	// card. (the opponent, as in a two-player game)
	SAGA_CHAPTER(2, CElspethsNightmareCard, BeforeChapter2);

	// III - Exile target opponent's graveyard.
	SAGA_CHAPTER(3, CElspethsNightmareCard, BeforeChapter3);
}

bool CElspethsNightmareCard::BeforeChapter1(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pTarget, pAction->GetController());
	return false;
}

bool CElspethsNightmareCard::BeforeChapter2(CAbilityAction* pAction)
{
	CPlayer* pOpponent = GetGame()->GetNextPlayer(pAction->GetController());
	if (!pOpponent || pOpponent == pAction->GetController())
		return true;

	CZone* pHand = pOpponent->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		if (pCard->GetCardType().IsLand() || pCard->GetCardType().IsCreature())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Discard %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController(), (DWORD)pOpponent);
	return true;
}

void CElspethsNightmareCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CPlayer* pOpponent = (CPlayer*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard->GetZoneId() == ZoneId::Hand)
			CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pOpponent).ApplyTo(pCard);
	}
}

bool CElspethsNightmareCard::BeforeChapter3(CAbilityAction* pAction)
{
	CPlayer* pOpponent = GetGame()->GetNextPlayer(pAction->GetController());
	if (!pOpponent || pOpponent == pAction->GetController())
		return true;

	CZone* pGraveyard = pOpponent->GetZoneById(ZoneId::Graveyard);
	CCountedCardContainer cards;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		cards.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CEnigmaticIncarnationCard::CEnigmaticIncarnationCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Enigmatic Incarnation"), CardType::GlobalEnchantment, nID,
		_T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CEnigmaticIncarnationCard::OnEnchantmentSelected))
	, m_SearchFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// At the beginning of your end step, you may sacrifice another enchantment. If you do, search your library for a
	// creature card with mana value equal to 1 plus the sacrificed enchantment's mana value, put that card onto the
	// battlefield, then shuffle.
	AddStepTrigger<CEnigmaticIncarnationCard>(this, NodeId::EndStep, false, NULL, &CEnigmaticIncarnationCard::BeforeSacrifice);
}

bool CEnigmaticIncarnationCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard == this || !CardTypeComparer(CardType::_Enchantment, false)(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Sacrifice %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, NULL, pAction->GetController());
	return true;
}

void CEnigmaticIncarnationCard::OnEnchantmentSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (!it->bSelected || pCard->GetZoneId() != ZoneId::Battlefield)
			continue;

		int nManaValue = pCard->GetConvertedManaCost();
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pSelectionPlayer).ApplyTo(pCard);

		m_SearchFilter.RemoveAllComparers();
		m_SearchFilter.AddComparer(new CardTypeComparer(CardType::Creature, false));
		m_SearchFilter.AddComparer(new ConvertedManaCostComparer<std::equal_to<int>>(nManaValue + 1));
		SearchToBattlefield(GetGame(), pSelectionPlayer, 1, &m_SearchFilter, FALSE);
	}
}

//____________________________________________________________________________
//
CEscapeVelocityCard::CEscapeVelocityCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Escape Velocity"), nID,
		RED_MANA_TEXT,
		Power(+1), Life(+0), CreatureKeyword::Haste)
	, m_Escape(this)
{
	// Enchanted creature gets +1/+0 and has haste.
	// Escape - {1}{R}, Exile two other cards from your graveyard.
	AddAuraEscapeSpell(this, m_Escape, _T("1") RED_MANA_TEXT, 2, +1, 0, CreatureKeyword::Haste);
}

//____________________________________________________________________________
//
CHeliodsPunishmentCard::CHeliodsPunishmentCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Heliod's Punishment"), nID,
		_T("1") WHITE_MANA_TEXT,
		Power(+0), Life(+0), CreatureKeyword::CantAttack | CreatureKeyword::CantBlock)
{
	// This Aura enters with four task counters on it.
	GetCounterContainer()->ScheduleCounter(_T("task counter"), 4, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// Enchanted creature can't attack or block. It loses all abilities and has "{T}: Remove a task counter from Heliod's
	// Punishment. Then if it has no task counters on it, destroy Heliod's Punishment."
	// Partial: the creature keeps its abilities. (the ability granted as Hard Cover in M20)
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().LinkCardModifier(
		new CCardAbilityModifier(CCardAbilityModifier::CreateAbilityCallback(this, &CHeliodsPunishmentCard::CreateTaskAbility)));
}

counted_ptr<CAbility> CHeliodsPunishmentCard::CreateTaskAbility(CCard* pCard)
{
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(pCard, _T("")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Remove a task counter from Heliod's Punishment. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHeliodsPunishmentCard::BeforeTask));
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

bool CHeliodsPunishmentCard::BeforeTask(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	if (CountCounters(this, _T("task counter")) > 0)
		CCardCounterModifier(_T("task counter"), -1).ApplyTo(this);
	if (CountCounters(this, _T("task counter")) <= 0)
		DestroyPermanent(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CHydrasGrowthCard::CHydrasGrowthCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Hydra's Growth"), nID,
		_T("2") GREEN_MANA_TEXT,
		Power(+0), Life(+0), CreatureKeyword::Null)
{
	// When this Aura enters, put a +1/+1 counter on enchanted creature.
	AddEnterTrigger(this, &CHydrasGrowthCard::BeforeCounter);

	// At the beginning of your upkeep, double the number of +1/+1 counters on enchanted creature.
	AddStepTrigger<CHydrasGrowthCard>(this, NodeId::UpkeepStep, false, NULL, &CHydrasGrowthCard::BeforeDouble);
}

bool CHydrasGrowthCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCreature, 1);
	return true;
}

bool CHydrasGrowthCard::BeforeDouble(CAbilityAction* pAction)
{
	DoublePlusCounters(GetEnchantedOn());
	return true;
}

//____________________________________________________________________________
//
CIchthyomorphosisCard::CIchthyomorphosisCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Ichthyomorphosis"), nID, _T("2") BLUE_MANA_TEXT, Power(+0), Life(+0))
	, m_cpEventListener(VAR_NAME(m_cpListener), ResolutionCompletedEventSource::Listener::EventCallback(this,
		&CIchthyomorphosisCard::OnResolutionCompleted))
{
	// Enchanted creature loses all abilities and is a blue Fish with base power and toughness 0/1.
	// Partial: it gets the base power and toughness while it's enchanted, but it keeps its abilities, colors and types
	// (as Frogify in Throne of Eldraine).
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	m_pChgPwrTghAttrEnchant->GetResolutionCompletedEventSource()->AddListener(m_cpEventListener.GetPointer());

	m_PowerModifier.SetPowerDelta(Power(0));
	m_PowerModifier.SetToBase(TRUE);
	m_PowerModifier.SetReplacement(TRUE);
	m_PowerModifier.SetOneTurnOnly(FALSE);
	m_LifeModifier.SetLifeDelta(Life(1));
	m_LifeModifier.SetToBase(TRUE);
	m_LifeModifier.SetReplacement(TRUE);
	m_LifeModifier.SetOneTurnOnly(FALSE);

	AddLeaveTrigger(this, &CIchthyomorphosisCard::BeforeLeave);
}

void CIchthyomorphosisCard::OnResolutionCompleted(const CAbilityAction* pAbilityAction, BOOL bResult)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAbilityAction->GetAssociatedCard());
	if (!bResult || !pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return;

	m_PowerModifier.ApplyTo(pCreature);
	m_LifeModifier.ApplyTo(pCreature);
	m_Enchanted.AddCard(pCreature, CardPlacement::Top);
}

bool CIchthyomorphosisCard::BeforeLeave(CAbilityAction* pAction)
{
	while (m_Enchanted.GetSize() > 0)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(m_Enchanted.GetAt(0));
		m_Enchanted.RemoveCard(m_Enchanted.GetAt(0));
		if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		{
			m_PowerModifier.RemoveFrom(pCreature);
			m_LifeModifier.RemoveFrom(pCreature);
		}
	}
	return true;
}

//____________________________________________________________________________
//
CImpendingDoomCard::CImpendingDoomCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Impending Doom"), nID,
		_T("2") RED_MANA_TEXT,
		Power(+3), Life(+3), CreatureKeyword::MustAttackEachCombat)
{
	// Enchanted creature gets +3/+3 and attacks each combat if able.
	// When enchanted creature dies, this Aura deals 3 damage to that creature's controller. (as Infernal Scarring in M19;
	// the controller in nValue1)
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CImpendingDoomCard::SetDiesContext));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CImpendingDoomCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CImpendingDoomCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard != GetEnchantedOn())
		return false;
	triggerContext.nValue1 = (DWORD)pCard->GetController();
	return true;
}

bool CImpendingDoomCard::BeforeDamage(TriggeredAbility::TriggeredActionType* pAction)
{
	DealDamageToPlayer(this, (CPlayer*)pAction->GetTriggerContext().nValue1, 3);
	return true;
}

//____________________________________________________________________________
//
CInevitableEndCard::CInevitableEndCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Inevitable End"), nID,
		_T("2") BLACK_MANA_TEXT,
		Power(+0), Life(+0), CreatureKeyword::Null)
{
	// Enchanted creature has "At the beginning of your upkeep, sacrifice a creature." (the trigger belongs to this Aura;
	// the creature's controller in nValue1)
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UpkeepStep));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CInevitableEndCard::SetUpkeepContext));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CInevitableEndCard::BeforeSacrifice));
	AddAbility(cpAbility.GetPointer());
}

bool CInevitableEndCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CCard* pCreature = GetEnchantedOn();
	if (!pCreature || GetGame()->GetActivePlayer() != pCreature->GetController())
		return false;
	triggerContext.nValue1 = (DWORD)pCreature->GetController();
	return true;
}

bool CInevitableEndCard::BeforeSacrifice(TriggeredAbility::TriggeredActionType* pAction)
{
	CPlayer* pPlayer = (CPlayer*)pAction->GetTriggerContext().nValue1;
	if (pPlayer)
		ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, 1, 1, CCardFilter::GetFilter(_T("creatures")),
			ZoneId::Graveyard, MoveType::Sacrifice);
	return true;
}

//____________________________________________________________________________
//
CIroassBlessingCard::CIroassBlessingCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Iroas's Blessing"), nID,
		_T("3") RED_MANA_TEXT,
		Power(+1), Life(+1), CreatureKeyword::Null)
{
	// Enchant creature you control. Enchanted creature gets +1/+1.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetIncludeControllerCardsOnly();

	// When this Aura enters, it deals 4 damage to target creature or planeswalker an opponent controls.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CIroassBlessingCard::BeforeDamage, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CIroassBlessingCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), 4);
	return false;
}

//____________________________________________________________________________
//
CKioraBestsTheSeaGodCard::CKioraBestsTheSeaGodCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Kiora Bests the Sea God"), CardType::GlobalEnchantment, nID,
		_T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I - Create an 8/8 blue Kraken creature token with hexproof.
	SAGA_CHAPTER(1, CKioraBestsTheSeaGodCard, BeforeChapter1);

	// II - Tap all nonland permanents target opponent controls. They don't untap during their controller's next untap
	// step. (the opponent, as in a two-player game)
	SAGA_CHAPTER(2, CKioraBestsTheSeaGodCard, BeforeChapter2);

	// III - Gain control of target permanent an opponent controls. Untap it.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(3,
		CAbility::ResolutionStartedCallback(this, &CKioraBestsTheSeaGodCard::BeforeChapter3), Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CKioraBestsTheSeaGodCard::BeforeChapter1(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), KRAKEN_B_TOKEN_NAME, KRAKEN_B_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CKioraBestsTheSeaGodCard::BeforeChapter2(CAbilityAction* pAction)
{
	CPlayer* pOpponent = GetGame()->GetNextPlayer(pAction->GetController());
	if (!pOpponent || pOpponent == pAction->GetController())
		return true;

	CZone* pBattlefield = pOpponent->GetZoneById(ZoneId::Battlefield);
	CCountedCardContainer cards;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (!pBattlefield->GetAt(i)->GetCardType().IsLand())
			cards.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < cards.GetSize(); ++i)
		TapAndSkipUntap(cards.GetAt(i));
	return true;
}

bool CKioraBestsTheSeaGodCard::BeforeChapter3(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	CGainControlModifier(GetGame(), this).ApplyTo(pTarget);
	CCardOrientationModifier(FALSE).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CMantleOfTheWolfCard::CMantleOfTheWolfCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Mantle of the Wolf"), nID,
		_T("3") GREEN_MANA_TEXT,
		Power(+4), Life(+4), CreatureKeyword::Null)
{
	// When this Aura is put into a graveyard from the battlefield, create two 2/2 green Wolf creature tokens.
	AddDiesTrigger(this, &CMantleOfTheWolfCard::BeforeWolves);
}

bool CMantleOfTheWolfCard::BeforeWolves(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), WOLF_A_TOKEN_NAME, WOLF_A_TOKEN_ID, 2).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMedomaisProphecyCard::CMedomaisProphecyCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Medomai's Prophecy"), CardType::GlobalEnchantment, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 4)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CMedomaisProphecyCard::OnNameSelected))
	, m_nChapter3Turn(-100)
	, m_bUsed(FALSE)
{
	// I - Scry 2.
	SAGA_CHAPTER(1, CMedomaisProphecyCard, BeforeChapter1);

	// II - Choose a card name. (among the names of the cards in your hand and library, as Diviner's Lockbox in M20)
	SAGA_CHAPTER(2, CMedomaisProphecyCard, BeforeChapter2);

	// III - When you cast a spell with the chosen name for the first time this turn, draw two cards.
	SAGA_CHAPTER(3, CMedomaisProphecyCard, BeforeChapter3);

	// IV - Look at the top card of each player's library.
	// Partial: nothing is shown.
	SAGA_CHAPTER(4, CMedomaisProphecyCard, BeforeChapter4);

	// (the delayed trigger of chapter III)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMedomaisProphecyCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMedomaisProphecyCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CMedomaisProphecyCard::BeforeChapter1(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

bool CMedomaisProphecyCard::BeforeChapter2(CAbilityAction* pAction)
{
	m_Names.clear();
	ZoneId zones[] = { ZoneId::Hand, ZoneId::Library };
	for (int z = 0; z < 2; ++z)
	{
		CZone* pZone = pAction->GetController()->GetZoneById(zones[z]);
		for (int i = 0; i < pZone->GetSize(); ++i)
		{
			CCard* pCard = pZone->GetAt(i);
			if (pCard->GetCardType().IsLand())
				continue;
			CString strName = pCard->GetCardName();
			if (std::find(m_Names.begin(), m_Names.end(), strName) == m_Names.end())
				m_Names.push_back(strName);
		}
	}

	std::vector<SelectionEntry> entries;
	for (size_t i = 0; i < m_Names.size(); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.strText.Format(_T("Choose %s"), (LPCTSTR)m_Names[i]);
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CMedomaisProphecyCard::OnNameSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && it->dwContext < m_Names.size())
			m_strChosenName = m_Names[it->dwContext];
}

bool CMedomaisProphecyCard::BeforeChapter3(CAbilityAction* pAction)
{
	m_nChapter3Turn = GetGame()->GetGameTurnNumber();
	m_bUsed = FALSE;
	return true;
}

bool CMedomaisProphecyCard::BeforeChapter4(CAbilityAction* pAction)
{
	return true;
}

bool CMedomaisProphecyCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (m_bUsed || m_strChosenName.IsEmpty() || m_nChapter3Turn != GetGame()->GetGameTurnNumber() || !pCard ||
		pCard->GetCardName() != m_strChosenName)
		return false;
	m_bUsed = TRUE;
	return true;
}

bool CMedomaisProphecyCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CMinionsReturnCard::CMinionsReturnCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Minion's Return"), nID,
		_T("2") BLACK_MANA_TEXT,
		Power(+0), Life(+0), CreatureKeyword::Null)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When enchanted creature dies, return that card to the battlefield under your control. (the card in nValue1)
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMinionsReturnCard::SetDiesContext));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CMinionsReturnCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CMinionsReturnCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard != GetEnchantedOn())
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CMinionsReturnCard::BeforeReturn(TriggeredAbility::TriggeredActionType* pAction)
{
	CCard* pCard = (CCard*)pAction->GetTriggerContext().nValue1;
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, FALSE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
CMiresGraspCard::CMiresGraspCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Mire's Grasp"), nID,
		_T("1") BLACK_MANA_TEXT,
		Power(-3), Life(-3), CreatureKeyword::Null)
{
	// Enchanted creature gets -3/-3.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
}

//____________________________________________________________________________
//
CMogissFavorCard::CMogissFavorCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Mogis's Favor"), nID,
		BLACK_MANA_TEXT,
		Power(+2), Life(-1), CreatureKeyword::Null)
	, m_Escape(this)
{
	// Enchanted creature gets +2/-1.
	// Escape - {2}{B}, Exile two other cards from your graveyard.
	AddAuraEscapeSpell(this, m_Escape, _T("2") BLACK_MANA_TEXT, 2, +2, -1, CreatureKeyword::Null);
}

//____________________________________________________________________________
//
COmenOfTheDeadCard::COmenOfTheDeadCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Omen of the Dead"), CardType::GlobalEnchantment, nID,
		BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this enchantment enters, return target creature card from your graveyard to your hand.
	// Partial: the card is chosen on resolution (it isn't a target).
	AddEnterTrigger(this, &COmenOfTheDeadCard::BeforeReturn);

	// {2}{B}, Sacrifice this enchantment: Scry 2.
	AddPumpAbility(this, _T("2") BLACK_MANA_TEXT, _T("Scry 2. Activates"), &COmenOfTheDeadCard::BeforeScry);
	GetAbility(GetAbilityCount() - 1)->AddSacrificeCost();
}

bool COmenOfTheDeadCard::BeforeReturn(CAbilityAction* pAction)
{
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Graveyard, 1, 1, CCardFilter::GetFilter(_T("creatures")),
		ZoneId::Hand, MoveType::Others);
	return true;
}

bool COmenOfTheDeadCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
COmenOfTheForgeCard::COmenOfTheForgeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Omen of the Forge"), CardType::GlobalEnchantment, nID,
		_T("1") RED_MANA_TEXT, AbilityType::Enchantment)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this enchantment enters, it deals 2 damage to any target.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &COmenOfTheForgeCard::BeforeDamage, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	pTargeting->SetIncludePlayers(TRUE);

	// {2}{R}, Sacrifice this enchantment: Scry 2.
	AddPumpAbility(this, _T("2") RED_MANA_TEXT, _T("Scry 2. Activates"), &COmenOfTheForgeCard::BeforeScry);
	GetAbility(GetAbilityCount() - 1)->AddSacrificeCost();
}

bool COmenOfTheForgeCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 2);
	return false;
}

bool COmenOfTheForgeCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
COmenOfTheHuntCard::COmenOfTheHuntCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Omen of the Hunt"), CardType::GlobalEnchantment, nID,
		_T("2") GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this enchantment enters, you may search your library for a basic land card, put it onto the battlefield
	// tapped, then shuffle.
	AddEnterTrigger(this, &COmenOfTheHuntCard::BeforeSearch, true);

	// {2}{G}, Sacrifice this enchantment: Scry 2.
	AddPumpAbility(this, _T("2") GREEN_MANA_TEXT, _T("Scry 2. Activates"), &COmenOfTheHuntCard::BeforeScry);
	GetAbility(GetAbilityCount() - 1)->AddSacrificeCost();
}

bool COmenOfTheHuntCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	return true;
}

bool COmenOfTheHuntCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
COmenOfTheSeaCard::COmenOfTheSeaCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Omen of the Sea"), CardType::GlobalEnchantment, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Enchantment)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this enchantment enters, scry 2, then draw a card.
	AddEnterTrigger(this, &COmenOfTheSeaCard::BeforeDraw);

	// {2}{U}, Sacrifice this enchantment: Scry 2.
	AddPumpAbility(this, _T("2") BLUE_MANA_TEXT, _T("Scry 2. Activates"), &COmenOfTheSeaCard::BeforeScry);
	GetAbility(GetAbilityCount() - 1)->AddSacrificeCost();
}

bool COmenOfTheSeaCard::BeforeDraw(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool COmenOfTheSeaCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
COmenOfTheSunCard::COmenOfTheSunCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Omen of the Sun"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this enchantment enters, create two 1/1 white Human Soldier creature tokens and you gain 2 life.
	AddEnterTrigger(this, &COmenOfTheSunCard::BeforeSoldiers);

	// {2}{W}, Sacrifice this enchantment: Scry 2.
	AddPumpAbility(this, _T("2") WHITE_MANA_TEXT, _T("Scry 2. Activates"), &COmenOfTheSunCard::BeforeScry);
	GetAbility(GetAbilityCount() - 1)->AddSacrificeCost();
}

bool COmenOfTheSunCard::BeforeSoldiers(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), HUMAN_SOLDIER_A_TOKEN_NAME, HUMAN_SOLDIER_A_TOKEN_ID, 2).ApplyTo(pAction->GetController());
	GainLife(this, pAction->GetController(), 2);
	return true;
}

bool COmenOfTheSunCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSentinelsEyesCard::CSentinelsEyesCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Sentinel's Eyes"), nID,
		WHITE_MANA_TEXT,
		Power(+1), Life(+1), CreatureKeyword::Vigilance)
	, m_Escape(this)
{
	// Enchanted creature gets +1/+1 and has vigilance.
	// Escape - {W}, Exile two other cards from your graveyard.
	AddAuraEscapeSpell(this, m_Escape, WHITE_MANA_TEXT, 2, +1, +1, CreatureKeyword::Vigilance);
}

//____________________________________________________________________________
//
CSetessanTrainingCard::CSetessanTrainingCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Setessan Training"), nID,
		_T("1") GREEN_MANA_TEXT,
		Power(+1), Life(+0), CreatureKeyword::Trample)
{
	// Enchant creature you control. Enchanted creature gets +1/+0 and has trample.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetIncludeControllerCardsOnly();

	// When this Aura enters, draw a card.
	AddEnterTrigger(this, &CSetessanTrainingCard::BeforeDraw);
}

bool CSetessanTrainingCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CStaggeringInsightCard::CStaggeringInsightCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Staggering Insight"), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT,
		Power(+1), Life(+1), CreatureKeyword::Null)
{
	// Enchanted creature gets +1/+1 and has lifelink ...
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Lifelink);
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);

	// ... and "Whenever this creature deals combat damage to a player, draw a card." (as Curious Obsession)
	typedef
		TTriggeredAbility< CTriggeredDrawCardAbility, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new EnchantedByComparer(this));
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->SetDrawCount(1);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CStarlitMantleCard::CStarlitMantleCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Starlit Mantle"), nID,
		_T("1") BLUE_MANA_TEXT,
		Power(+1), Life(+1), CreatureKeyword::Null)
{
	// Flash. Enchant creature you control.
	GetCardKeyword()->AddFlash(FALSE);
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetIncludeControllerCardsOnly();

	// When this Aura enters, enchanted creature gains hexproof until end of turn.
	AddEnterTrigger(this, &CStarlitMantleCard::BeforeHexproof);
}

bool CStarlitMantleCard::BeforeHexproof(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		pCreature->GetCardKeyword()->AddHexproof(TRUE);
	return true;
}

//____________________________________________________________________________
//
CTheAkroanWarCard::CTheAkroanWarCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Akroan War"), CardType::GlobalEnchantment, nID,
		_T("3") RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_pStolen(NULL)
{
	// I - Gain control of target creature for as long as this Saga remains on the battlefield.
	m_Saga.AddChapterTarget(1, CAbility::ResolutionStartedCallback(this, &CTheAkroanWarCard::BeforeChapter1), Characteristic::Negative);
	AddLeaveTrigger(this, &CTheAkroanWarCard::BeforeReturn);

	// II - Until your next turn, creatures your opponents control attack each combat if able.
	SAGA_CHAPTER(2, CTheAkroanWarCard, BeforeChapter2);

	// III - Each tapped creature deals damage to itself equal to its power.
	SAGA_CHAPTER(3, CTheAkroanWarCard, BeforeChapter3);
}

bool CTheAkroanWarCard::BeforeChapter1(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield || GetZoneId() != ZoneId::Battlefield)
		return false;
	m_pStolen = pTarget;
	CGainControlModifier(GetGame(), this).ApplyTo(pTarget);
	return false;
}

bool CTheAkroanWarCard::BeforeReturn(CAbilityAction* pAction)
{
	// (the control goes back to its owner, as Opportunistic Dragon in Throne of Eldraine)
	CCard* pCard = m_pStolen;
	m_pStolen = NULL;
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && pCard->GetController() != pCard->GetOwner())
		CTransferControlModifier(GetGame(), pCard, pCard).ApplyTo(pCard->GetOwner());
	return true;
}

bool CTheAkroanWarCard::BeforeChapter2(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pController)
			continue;
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), pPlayer, TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
			CreatureKeywordUntilYourNextTurn(creatures.GetAt(i), CreatureKeyword::MustAttackEachCombat, pController);
	}
	return true;
}

bool CTheAkroanWarCard::BeforeChapter3(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield || !pCreature->GetOrientation()->IsTapped())
			continue;
		int nPower = GET_INTEGER(pCreature->GetPower());
		if (nPower > 0)
			CLifeModifier(Life(-nPower), pCreature, PreventableType::Preventable,
				DamageType::AbilityDamage | DamageType::NonCombatDamage).ApplyTo(pCreature);
	}
	return true;
}

//____________________________________________________________________________
//
CTheBindingOfTheTitansCard::CTheBindingOfTheTitansCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Binding of the Titans"), CardType::GlobalEnchantment, nID,
		_T("1") GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTheBindingOfTheTitansCard::OnCardsSelected))
	, m_ReturnFilter(_T("a creature or land card"), _T("creature or land cards"),
		new CardTypeComparer(CardType::Creature | CardType::_Land, false))
{
	// I - Each player mills three cards.
	SAGA_CHAPTER(1, CTheBindingOfTheTitansCard, BeforeChapter1);

	// II - Exile up to two target cards from graveyards. For each creature card exiled this way, you gain 1 life.
	// Partial: the cards are chosen on resolution (they aren't targets).
	SAGA_CHAPTER(2, CTheBindingOfTheTitansCard, BeforeChapter2);

	// III - Return target creature or land card from your graveyard to your hand.
	// Partial: the card is chosen on resolution (it isn't a target).
	SAGA_CHAPTER(3, CTheBindingOfTheTitansCard, BeforeChapter3);
}

bool CTheBindingOfTheTitansCard::BeforeChapter1(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		Mill(GetGame()->GetPlayer(ip), 3);
	return true;
}

bool CTheBindingOfTheTitansCard::BeforeChapter2(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pGraveyard = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
		{
			CCard* pCard = pGraveyard->GetAt(i);
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Exile %s"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 2, NULL, pAction->GetController());
	return true;
}

void CTheBindingOfTheTitansCard::OnCardsSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int nCreatures = 0;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (!it->bSelected || pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		BOOL bCreature = pCard->GetCardType().IsCreature();
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		if (bCreature && pCard->GetZoneId() == ZoneId::Exile)
			++nCreatures;
	}
	if (nCreatures > 0)
		GainLife(this, pSelectionPlayer, nCreatures);
}

bool CTheBindingOfTheTitansCard::BeforeChapter3(CAbilityAction* pAction)
{
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Graveyard, 1, 1, &m_ReturnFilter, ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CTheBirthOfMeletisCard::CTheBirthOfMeletisCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Birth of Meletis"), CardType::GlobalEnchantment, nID,
		_T("1") WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_PlainsFilter(_T("a basic Plains card"), _T("basic Plains cards"), new CardTypeComparer(CardType::BasicLand, false))
{
	m_PlainsFilter.AddComparer(new CardTypeComparer(CardType::Plains, false));

	// I - Search your library for a basic Plains card, reveal it, put it into your hand, then shuffle.
	SAGA_CHAPTER(1, CTheBirthOfMeletisCard, BeforeChapter1);

	// II - Create a 0/4 colorless Wall artifact creature token with defender.
	SAGA_CHAPTER(2, CTheBirthOfMeletisCard, BeforeChapter2);

	// III - You gain 2 life.
	SAGA_CHAPTER(3, CTheBirthOfMeletisCard, BeforeChapter3);
}

bool CTheBirthOfMeletisCard::BeforeChapter1(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_PlainsFilter);
	return true;
}

bool CTheBirthOfMeletisCard::BeforeChapter2(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), WALL_D_TOKEN_NAME, WALL_D_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CTheBirthOfMeletisCard::BeforeChapter3(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CTheFirstIroanGamesCard::CTheFirstIroanGamesCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The First Iroan Games"), CardType::GlobalEnchantment, nID,
		_T("2") GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 4)
{
	// I - Create a 1/1 white Human Soldier creature token.
	SAGA_CHAPTER(1, CTheFirstIroanGamesCard, BeforeChapter1);

	// II - Put three +1/+1 counters on target creature you control.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(2,
		CAbility::ResolutionStartedCallback(this, &CTheFirstIroanGamesCard::BeforeChapter2), Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	// III - If you control a creature with power 4 or greater, draw two cards.
	SAGA_CHAPTER(3, CTheFirstIroanGamesCard, BeforeChapter3);

	// IV - Create a Gold token.
	SAGA_CHAPTER(4, CTheFirstIroanGamesCard, BeforeChapter4);
}

bool CTheFirstIroanGamesCard::BeforeChapter1(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), HUMAN_SOLDIER_A_TOKEN_NAME, HUMAN_SOLDIER_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CTheFirstIroanGamesCard::BeforeChapter2(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pTarget, 3);
	return false;
}

bool CTheFirstIroanGamesCard::BeforeChapter3(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (CreaturePowerComparer<std::greater_equal<int>>(4)(creatures.GetAt(i)))
		{
			DrawCards(GetGame(), pAction->GetController(), 2);
			break;
		}
	return true;
}

bool CTheFirstIroanGamesCard::BeforeChapter4(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), GOLD_TOKEN_NAME, GOLD_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTheTriumphOfAnaxCard::CTheTriumphOfAnaxCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Triumph of Anax"), CardType::GlobalEnchantment, nID,
		_T("2") RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 4)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTheTriumphOfAnaxCard::OnCreatureSelected))
{
	// I, II, III - Until end of turn, target creature gains trample and gets +X/+0, where X is the number of lore counters
	// on this Saga.
	for (int n = 1; n <= 3; ++n)
		m_Saga.AddChapterTarget(n, CAbility::ResolutionStartedCallback(this, &CTheTriumphOfAnaxCard::BeforePump), Characteristic::Positive);

	// IV - Target creature you control fights up to one target creature you don't control.
	// Partial: the creature you don't control is chosen on resolution (it isn't a target).
	CTargeting* pTargeting = m_Saga.AddChapterTarget(4,
		CAbility::ResolutionStartedCallback(this, &CTheTriumphOfAnaxCard::BeforeChapter4), Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CTheTriumphOfAnaxCard::BeforePump(CAbilityAction* pAction)
{
	int nX = CountCounters(this, LORE_COUNTER);
	PumpCreature(pAction->GetAssociatedCard(), nX, 0, CreatureKeyword::Trample);
	return false;
}

bool CTheTriumphOfAnaxCard::BeforeChapter4(CAbilityAction* pAction)
{
	CCard* pYours = pAction->GetAssociatedCard();
	if (!pYours || pYours->GetZoneId() != ZoneId::Battlefield)
		return false;

	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pAction->GetController())
			continue;
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), pPlayer, TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
		{
			SelectionEntry entry;
			entry.dwContext = (DWORD)creatures.GetAt(i);
			entry.cpAssociatedCard = creatures.GetAt(i);
			entry.strText.Format(_T("%s fights %s"), pYours->GetCardName(TRUE), creatures.GetAt(i)->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, NULL, pAction->GetController(), (DWORD)pYours);
	return false;
}

void CTheTriumphOfAnaxCard::OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pYours = (CCard*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard->GetZoneId() == ZoneId::Battlefield && pYours->GetZoneId() == ZoneId::Battlefield)
			Fight(pYours, pCard);
	}
}

//____________________________________________________________________________
//
CTreacherousBlessingCard::CTreacherousBlessingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Treacherous Blessing"), CardType::GlobalEnchantment, nID,
		_T("2") BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, draw three cards.
	AddEnterTrigger(this, &CTreacherousBlessingCard::BeforeDraw);

	{
		// Whenever you cast a spell, you lose 1 life.
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTreacherousBlessingCard::BeforeLoseLife));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// When this enchantment becomes the target of a spell or ability, sacrifice it. (as Departed Deckhand in M19)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
							   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, TRUE, TRUE));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTreacherousBlessingCard::BeforeSacrifice));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CTreacherousBlessingCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 3);
	return true;
}

bool CTreacherousBlessingCard::BeforeLoseLife(CAbilityAction* pAction)
{
	LoseLife(this, pAction->GetController(), 1);
	return true;
}

bool CTreacherousBlessingCard::BeforeSacrifice(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CTymaretCallsTheDeadCard::CTymaretCallsTheDeadCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Tymaret Calls the Dead"), CardType::GlobalEnchantment, nID,
		_T("2") BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_ExileFilter(_T("a creature or enchantment card"), _T("creature or enchantment cards"),
		new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false))
{
	// I, II - Mill three cards. Then you may exile a creature or enchantment card from your graveyard. If you do, create a
	// 2/2 black Zombie creature token.
	SAGA_CHAPTER(1, CTymaretCallsTheDeadCard, BeforeMill);
	SAGA_CHAPTER(2, CTymaretCallsTheDeadCard, BeforeMill);

	// III - You gain X life and scry X, where X is the number of Zombies you control.
	SAGA_CHAPTER(3, CTymaretCallsTheDeadCard, BeforeChapter3);
}

bool CTymaretCallsTheDeadCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	Mill(pController, 3);

	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	int nBefore = pGraveyard->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, &m_ExileFilter, ZoneId::Exile, MoveType::Others);
	if (pGraveyard->GetSize() < nBefore)
		CTokenCreationModifier(GetGame(), ZOMBIE_P_TOKEN_NAME, ZOMBIE_P_TOKEN_ID, 1).ApplyTo(pController);
	return true;
}

bool CTymaretCallsTheDeadCard::BeforeChapter3(CAbilityAction* pAction)
{
	CCountedCardContainer zombies;
	GetCreaturesOfType(GetGame(), pAction->GetController(), CREATURE_TYPE(Zombie), zombies);
	int nX = zombies.GetSize();
	if (nX > 0)
	{
		GainLife(this, pAction->GetController(), nX);
		CScryModifier(GetGame(), nX, this).ApplyTo(pAction->GetController());
	}
	return true;
}

//____________________________________________________________________________
//
CWarbriarBlessingCard::CWarbriarBlessingCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Warbriar Blessing"), nID,
		_T("1") GREEN_MANA_TEXT,
		Power(+0), Life(+2), CreatureKeyword::Null)
{
	// Enchant creature you control. Enchanted creature gets +0/+2.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetIncludeControllerCardsOnly();

	// When this Aura enters, enchanted creature fights up to one target creature you don't control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CWarbriarBlessingCard::BeforeFight, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CWarbriarBlessingCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	CCard* pCreature = GetEnchantedOn();
	if (pTarget && pCreature && pTarget->GetZoneId() == ZoneId::Battlefield && pCreature->GetZoneId() == ZoneId::Battlefield)
		Fight(pCreature, pTarget);
	return false;
}

//____________________________________________________________________________
//
CWolfwillowHavenCard::CWolfwillowHavenCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Wolfwillow Haven"), CardType::EnchantLand, nID)
{
	// Enchant land. Whenever enchanted land is tapped for mana, its controller adds an additional {G}. (as Wild Growth in
	// Unlimited)
	counted_ptr<CAbilityEnchant> cpSpell(
		::CreateObject<CAbilityEnchant>(this,
			_T("1") GREEN_MANA_TEXT,
			new CardTypeComparer(CardType::_Land, false),
			CAbilityEnchant::CreateAbilityCallback(this, &CWolfwillowHavenCard::CreateEnchantAbility),
			CAbilityEnchant::AdditionType::ToEnchantCard));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	AddSpell(cpSpell.GetPointer());

	// {4}{G}, Sacrifice this Aura: Create a 2/2 green Wolf creature token. Activate only during your turn.
	counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this,
			_T("4") GREEN_MANA_TEXT,
			WOLF_A_TOKEN_NAME, WOLF_A_TOKEN_ID, 1));
	cpAbility->AddSacrificeCost();
	AddPlayableIf(this, cpAbility.GetPointer(), &CWolfwillowHavenCard::IsYourTurn);
	AddAbility(cpAbility.GetPointer());
}

counted_ptr<CAbility> CWolfwillowHavenCard::CreateEnchantAbility(CCard* pEnchantedCard, CCard* pEnchantCard, ContextValue_& contextValue)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfTappedForMana > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pEnchantCard, pEnchantedCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetTriggerToPlayerOption(TriggerToPlayerOption::TriggerToParameter1);
	cpAbility->SetSkipStack(TRUE);
	cpAbility->GetTriggeredPlayerModifiers().Add(
		new CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(GREEN_MANA_TEXT)));
	cpAbility->AddAbilityTag(AbilityTag::Mana);
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

BOOL CWolfwillowHavenCard::IsYourTurn(BOOL bIncludeTricks)
{
	return GetGame()->GetActivePlayer() == GetController();
}

//____________________________________________________________________________
//
#define THUNDERING_CHARIOT_VEHICLE_NAME	_T("Thundering Chariot (Vehicle)")
#define THUNDERING_CHARIOT_VEHICLE_ID	64158

// "Equipped creature has <card keywords>" on an equip ability (lifelink, hexproof...)
static void AddEquipCardKeyword(CEquipAbility* pAbility, CardKeyword keyword)
{
	CCardKeywordModifier* pModifier = new CCardKeywordModifier;
	pModifier->GetModifier().SetToAdd(keyword);
	pModifier->GetModifier().SetOneTurnOnly(FALSE);
	pAbility->AddCardModifier(pModifier);
}

//____________________________________________________________________________
//
CAltarOfThePantheonCard::CAltarOfThePantheonCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Altar of the Pantheon"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
{
	// Your devotion to each color and each combination of colors is increased by one.
	// (in the core: CPlayer::GetDevotion counts each Altar of the Pantheon, and CDevotionGodSupport counts it once for two
	// colors)

	// {T}: Add one mana of any color. If you control a God, a Demigod, or a legendary enchantment, you gain 1 life.
	// (the life in the resolution of the mana abilities, as Bottomless Vault in Fifth Edition)
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAltarOfThePantheonCard::BeforeLife));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CAltarOfThePantheonCard::BeforeLife(CAbilityAction* pAction)
{
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (CreatureTypeComparer(CREATURE_TYPE(God), false)(pCard) || CreatureTypeComparer(CREATURE_TYPE(Demigod), false)(pCard) ||
			(CardTypeComparer(CardType::_Enchantment, false)(pCard) && CardTypeComparer(CardType::Legendary, false)(pCard)))
		{
			GainLife(this, pAction->GetController(), 1);
			break;
		}
	}
	return true;
}

//____________________________________________________________________________
//
CBronzeSwordCard::CBronzeSwordCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Bronze Sword"), CardType::Artifact | CardType::Equipment, nID,
		_T("1"), AbilityType::Artifact)
{
	// Equipped creature gets +2/+0. Equip {3}
	counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("3")));
	AddEquipBonus(cpAbility.GetPointer(), this, +2, 0, CreatureKeyword::Null);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CEntrancingLyreCard::CEntrancingLyreCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Entrancing Lyre"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
{
	// You may choose not to untap this artifact during your untap step. (as Bottomless Vault in Fifth Edition)
	GetCardKeyword()->AddCanChooseNotUntap(FALSE);

	// {X}, {T}: Tap target creature with power X or less. It doesn't untap during its controller's untap step for as long
	// as this artifact remains tapped. (one ability for each X from 0 to 10, as Stolen by the Fae)
	for (int nX = 0; nX <= 10; ++nX)
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this,
				(LPCTSTR)MakeCost(nX, _T("")),
				new AndCardComparer(new AnyCreatureComparer, new CreaturePowerComparer<std::less_equal<int>>(nX)), FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEntrancingLyreCard::BeforeTap));
		AddAbility(cpAbility.GetPointer());
	}

	m_NoUntapModifier.GetModifier().SetToAdd(CardKeyword::NoUntapInUntapPhase);
	m_NoUntapModifier.GetModifier().SetOneTurnOnly(FALSE);

	{
		// (when this artifact untaps, the creatures untap normally again; a trigger without the stack)
		counted_ptr<UntapTriggeredAbility> cpAbility(::CreateObject<UntapTriggeredAbility>(this));
		cpAbility->SetOptionalType(UntapTriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(UntapTriggeredAbility::ContextFunction(this, &CEntrancingLyreCard::SetUntapContext));
		AddAbility(cpAbility.GetPointer());
	}

	// (and when it leaves the battlefield)
	AddLeaveTrigger(this, &CEntrancingLyreCard::BeforeLeave);
}

bool CEntrancingLyreCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;

	CCardOrientationModifier(TRUE).ApplyTo(pTarget);
	if (GetZoneId() == ZoneId::Battlefield && GetOrientation()->IsTapped())
	{
		m_NoUntapModifier.ApplyTo(pTarget);
		m_Locked.AddCard(pTarget, CardPlacement::Top);
	}
	return false;
}

void CEntrancingLyreCard::Release() const
{
	while (m_Locked.GetSize() > 0)
	{
		CCard* pCard = m_Locked.GetAt(0);
		m_Locked.RemoveCard(pCard);
		if (pCard->GetZoneId() == ZoneId::Battlefield)
			m_NoUntapModifier.RemoveFrom(pCard);
	}
}

bool CEntrancingLyreCard::SetUntapContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	Release();
	return false;
}

bool CEntrancingLyreCard::BeforeLeave(CAbilityAction* pAction)
{
	Release();
	return true;
}

//____________________________________________________________________________
//
CMirrorShieldCard::CMirrorShieldCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Mirror Shield"), CardType::Artifact | CardType::Equipment, nID,
		_T("2"), AbilityType::Artifact)
{
	// Equipped creature gets +0/+2 and has hexproof and "Whenever a creature with deathtouch blocks or becomes blocked by
	// this creature, destroy that creature." Equip {2}
	// Partial: without the trigger against deathtouch.
	counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("2")));
	AddEquipBonus(cpAbility.GetPointer(), this, 0, +2, CreatureKeyword::Null);
	AddEquipCardKeyword(cpAbility.GetPointer(), CardKeyword::Hexproof);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CNyxLotusCard::CNyxLotusCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Nyx Lotus"), CardType::Artifact | CardType::Legendary, nID,
		_T("4"), AbilityType::Artifact)
{
	// Nyx Lotus enters tapped.
	SetIntoPlayTapped();

	// {T}: Choose a color. Add an amount of mana of that color equal to your devotion to that color. (one mana ability for
	// each color; the mana is added in its resolution, as Bottomless Vault in Fifth Edition)
	typedef bool (CNyxLotusCard::*Callback)(CAbilityAction*);
	Callback callbacks[] = { &CNyxLotusCard::BeforeWhite, &CNyxLotusCard::BeforeBlue, &CNyxLotusCard::BeforeBlack,
		&CNyxLotusCard::BeforeRed, &CNyxLotusCard::BeforeGreen };
	LPCTSTR texts[] = { _T("Add {W} for each white mana symbol you control"), _T("Add {U} for each blue mana symbol you control"),
		_T("Add {B} for each black mana symbol you control"), _T("Add {R} for each red mana symbol you control"),
		_T("Add {G} for each green mana symbol you control") };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, _T("")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(texts[i]);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, callbacks[i]));
		AddAbility(cpAbility.GetPointer());
	}
}

void CNyxLotusCard::AddDevotionMana(CPlayer* pPlayer, CManaCost::Color color, LPCTSTR strMana)
{
	int nDevotion = pPlayer->GetDevotion(color);
	CManaPoolModifier pModifier = CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(strMana));
	for (int i = 0; i < nDevotion; ++i)
		pModifier.ApplyTo(pPlayer);
}

bool CNyxLotusCard::BeforeWhite(CAbilityAction* pAction)
{
	AddDevotionMana(pAction->GetController(), CManaCost::Color::White, WHITE_MANA_TEXT);
	return true;
}

bool CNyxLotusCard::BeforeBlue(CAbilityAction* pAction)
{
	AddDevotionMana(pAction->GetController(), CManaCost::Color::Blue, BLUE_MANA_TEXT);
	return true;
}

bool CNyxLotusCard::BeforeBlack(CAbilityAction* pAction)
{
	AddDevotionMana(pAction->GetController(), CManaCost::Color::Black, BLACK_MANA_TEXT);
	return true;
}

bool CNyxLotusCard::BeforeRed(CAbilityAction* pAction)
{
	AddDevotionMana(pAction->GetController(), CManaCost::Color::Red, RED_MANA_TEXT);
	return true;
}

bool CNyxLotusCard::BeforeGreen(CAbilityAction* pAction)
{
	AddDevotionMana(pAction->GetController(), CManaCost::Color::Green, GREEN_MANA_TEXT);
	return true;
}

//____________________________________________________________________________
//
CShadowspearCard::CShadowspearCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Shadowspear"), CardType::Artifact | CardType::Legendary | CardType::Equipment, nID,
		_T("1"), AbilityType::Artifact)
{
	{
		// Equipped creature gets +1/+1 and has trample and lifelink. Equip {2}
		counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("2")));
		AddEquipBonus(cpAbility.GetPointer(), this, +1, +1, CreatureKeyword::Trample);
		AddEquipCardKeyword(cpAbility.GetPointer(), CardKeyword::Lifelink);
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {1}: Permanents your opponents control lose hexproof and indestructible until end of turn.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
		cpAbility->SetAbilityText(_T("Permanents your opponents control lose hexproof and indestructible until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CShadowspearCard::BeforeLose));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CShadowspearCard::BeforeLose(CAbilityAction* pAction)
{
	CCardKeywordModifier pModifier;
	pModifier.GetModifier().SetToRemove(CardKeyword::Hexproof | CardKeyword::Indestructible);
	pModifier.GetModifier().SetOneTurnOnly(TRUE);

	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pAction->GetController())
			continue;
		CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			pModifier.ApplyTo(pBattlefield->GetAt(i));
	}
	return true;
}

//____________________________________________________________________________
//
CSoulGuideLanternCard::CSoulGuideLanternCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Soul-Guide Lantern"), CardType::Artifact, nID,
		_T("1"), AbilityType::Artifact)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSoulGuideLanternCard::OnCardSelected))
{
	// When this artifact enters, exile target card from a graveyard.
	// Partial: the card is chosen on resolution (it isn't a target).
	AddEnterTrigger(this, &CSoulGuideLanternCard::BeforeChoose);

	{
		// {T}, Sacrifice this artifact: Exile each opponent's graveyard.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		cpAbility->SetAbilityText(_T("Exile each opponent's graveyard. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSoulGuideLanternCard::BeforeExileGraveyards));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {1}, {T}, Sacrifice this artifact: Draw a card.
		counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("1"), 1));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSoulGuideLanternCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pGraveyard = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
		{
			CCard* pCard = pGraveyard->GetAt(i);
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Exile %s"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CSoulGuideLanternCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

bool CSoulGuideLanternCard::BeforeExileGraveyards(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pAction->GetController())
			continue;
		CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
		CCountedCardContainer cards;
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
			cards.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
		for (int i = 0; i < cards.GetSize(); ++i)
			if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
				CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards.GetAt(i));
	}
	return true;
}

//____________________________________________________________________________
//
CThunderingChariotCard::CThunderingChariotCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Thundering Chariot"), CardType::Artifact, nID,
		_T("4"), AbilityType::Artifact)
	, m_Crew(this)
{
	// First strike, trample, haste (in the creature it becomes). Crew 1
	m_Crew.AddCrewAbility(1, THUNDERING_CHARIOT_VEHICLE_NAME, THUNDERING_CHARIOT_VEHICLE_ID);
}

//____________________________________________________________________________
//
CWingsOfHubrisCard::CWingsOfHubrisCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Wings of Hubris"), CardType::Artifact | CardType::Equipment, nID,
		_T("2"), AbilityType::Artifact)
{
	{
		// Equipped creature has flying. Equip {1}
		counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("1")));
		AddEquipBonus(cpAbility.GetPointer(), this, 0, 0, CreatureKeyword::Flying);
		AddAbility(cpAbility.GetPointer());
	}
	{
		// Sacrifice this Equipment: Equipped creature can't be blocked this turn. Sacrifice it at the beginning of the next
		// end step.
		// Partial: the Equipment is sacrificed when the ability resolves (to know the equipped creature).
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->SetAbilityText(_T("Sacrifice this Equipment: equipped creature can't be blocked this turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWingsOfHubrisCard::BeforeSacrifice));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CWingsOfHubrisCard::BeforeSacrifice(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	// The equipped creature
	CCreatureCard* pCreature = NULL;
	CCountedCardContainer creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize() && !pCreature; ++i)
		if (EquippedByComparer(this)(creatures.GetAt(i)))
			pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));

	CPlayer* pController = pAction->GetController();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pController).ApplyTo(this);

	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
	{
		pCreature->GetCreatureKeyword()->AddUnblockable(TRUE);

		// Sacrifice it at the beginning of the next end step (as Nezahal, Primal Tide)
		CMoveCardModifier* pSacrifice = new CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pController);
		CScheduledCardModifier pModifier = CScheduledCardModifier(GetGame(), pSacrifice,
			TurnNumberDelta(-1), NodeId::EndStep, false, CScheduledCardModifier::Operation::ApplyToLater);
		pModifier.ApplyTo(pCreature);
	}
	return true;
}

//____________________________________________________________________________
//
#define SATYR_A_TOKEN_NAME				_T("Satyr (A)")
#define SATYR_A_TOKEN_ID				55160
#define ELEMENTAL_ZD_TOKEN_NAME			_T("Elemental (ZD)")
#define ELEMENTAL_ZD_TOKEN_ID			55161

// The creatures and planeswalkers of every player (copied, so that the damage can move them)
static void GetCreaturesAndPlaneswalkers(CGame* pGame, CCountedCardContainer& cards)
{
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = pGame->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard->GetCardType().IsCreature() || pCard->GetCardType().IsPlaneswalker())
				cards.AddCard(pCard, CardPlacement::Top);
		}
	}
}

//____________________________________________________________________________
//
CAgonizingRemorseCard::CAgonizingRemorseCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Agonizing Remorse"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CAgonizingRemorseCard::OnCardSelected))
{
	// Target opponent reveals their hand. You choose a nonland card from it or a card from their graveyard. Exile that
	// card. You lose 1 life.
	CTargetSpell* pSpell = AddPlayerSorcery(this, _T("1") BLACK_MANA_TEXT, &CAgonizingRemorseCard::BeforeResolution);
	pSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
}

bool CAgonizingRemorseCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (pOpponent)
	{
		std::vector<SelectionEntry> entries;
		ZoneId zones[] = { ZoneId::Hand, ZoneId::Graveyard };
		for (int z = 0; z < 2; ++z)
		{
			CZone* pZone = pOpponent->GetZoneById(zones[z]);
			for (int i = 0; i < pZone->GetSize(); ++i)
			{
				CCard* pCard = pZone->GetAt(i);
				if (zones[z] == ZoneId::Hand && pCard->GetCardType().IsLand())
					continue;
				SelectionEntry entry;
				entry.dwContext = (DWORD)pCard;
				entry.cpAssociatedCard = pCard;
				entry.strText.Format(_T("Exile %s (%s)"), pCard->GetCardName(TRUE), zones[z] == ZoneId::Hand ? _T("hand") : _T("graveyard"));
				entries.push_back(entry);
			}
		}
		if (!entries.empty())
			m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	}

	LoseLife(this, pAction->GetController(), 1);
	return false;
}

void CAgonizingRemorseCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (!it->bSelected)
			continue;
		ZoneId zone = pCard->GetZoneId();
		if (zone == ZoneId::Hand || zone == ZoneId::Graveyard)
			CMoveCardModifier(zone, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CAllureOfTheUnknownCard::CAllureOfTheUnknownCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Allure of the Unknown"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CAllureOfTheUnknownCard::OnCardSelected))
{
	// Reveal the top six cards of your library. An opponent exiles a nonland card from among them, then you put the rest
	// into your hand. That opponent may cast the exiled card without paying its mana cost.
	// Partial: the opponent can't cast the exiled card.
	AddSorcery(this, _T("3") BLACK_MANA_TEXT RED_MANA_TEXT, &CAllureOfTheUnknownCard::BeforeResolution);
}

bool CAllureOfTheUnknownCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	m_Revealed.RemoveAll();
	for (int i = 0; i < 6 && i < pLibrary->GetSize(); ++i)
		m_Revealed.AddCard(pLibrary->GetAt(pLibrary->GetSize() - 1 - i), CardPlacement::Top);

	CPlayer* pOpponent = GetGame()->GetNextPlayer(pController);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < m_Revealed.GetSize(); ++i)
	{
		CCard* pCard = m_Revealed.GetAt(i);
		if (pCard->GetCardType().IsLand())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Exile %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}

	if (entries.empty() || !pOpponent || pOpponent == pController)
		PutRevealedIntoHand(pController);
	else
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pOpponent, (DWORD)pController);
	return true;
}

void CAllureOfTheUnknownCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CPlayer* pController = (CPlayer*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard->GetZoneId() == ZoneId::Library)
			CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
	PutRevealedIntoHand(pController);
}

void CAllureOfTheUnknownCard::PutRevealedIntoHand(CPlayer* pController)
{
	for (int i = 0; i < m_Revealed.GetSize(); ++i)
		if (m_Revealed.GetAt(i)->GetZoneId() == ZoneId::Library)
			CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(m_Revealed.GetAt(i));
	m_Revealed.RemoveAll();
}

//____________________________________________________________________________
//
CDeathbellowWarCryCard::CDeathbellowWarCryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Deathbellow War Cry"), CardType::Sorcery, nID)
	, m_MinotaurFilter(_T("a Minotaur creature card"), _T("Minotaur creature cards"), new CreatureTypeComparer(CREATURE_TYPE(Minotaur), false))
{
	// Search your library for up to four Minotaur creature cards with different names, put them onto the battlefield, then
	// shuffle.
	// Partial: the names aren't required to be different.
	AddSorcery(this, _T("5") RED_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT, &CDeathbellowWarCryCard::BeforeResolution);
}

bool CDeathbellowWarCryCard::BeforeResolution(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 4, &m_MinotaurFilter, FALSE);
	return true;
}

//____________________________________________________________________________
//
CFruitOfTizerusCard::CFruitOfTizerusCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fruit of Tizerus"), CardType::Sorcery, nID)
	, m_Escape(this)
{
	// Target player loses 2 life.
	AddPlayerSorcery(this, BLACK_MANA_TEXT, &CFruitOfTizerusCard::BeforeResolution);

	// Escape - {3}{B}, Exile three other cards from your graveyard.
	m_Escape.SetEscapeSpell(AddPlayerSorcery(this, _T("3") BLACK_MANA_TEXT, &CFruitOfTizerusCard::BeforeResolution), 3);
}

bool CFruitOfTizerusCard::BeforeResolution(CAbilityAction* pAction)
{
	LoseLife(this, pAction->GetAssociatedPlayer(), 2);
	return false;
}

//____________________________________________________________________________
//
CFuneralRitesCard::CFuneralRitesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Funeral Rites"), CardType::Sorcery, nID)
{
	// You draw two cards, lose 2 life, then mill two cards.
	AddSorcery(this, _T("2") BLACK_MANA_TEXT, &CFuneralRitesCard::BeforeResolution);
}

bool CFuneralRitesCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 2);
	LoseLife(this, pController, 2);
	Mill(pController, 2);
	return true;
}

//____________________________________________________________________________
//
CKlothyssDesignCard::CKlothyssDesignCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Klothys's Design"), CardType::Sorcery, nID)
{
	// Creatures you control get +X/+X until end of turn, where X is your devotion to green.
	AddSorcery(this, _T("5") GREEN_MANA_TEXT, &CKlothyssDesignCard::BeforeResolution);
}

bool CKlothyssDesignCard::BeforeResolution(CAbilityAction* pAction)
{
	int nX = pAction->GetController()->GetDevotion(CManaCost::Color::Green);
	if (nX > 0)
		PumpCreatures(GetGame(), pAction->GetController(), nX, nX);
	return true;
}

//____________________________________________________________________________
//
CNyleasInterventionCard::CNyleasInterventionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Nylea's Intervention"), CardType::Sorcery, nID)
{
	// Choose one -
	// * Search your library for up to X land cards, reveal them, put them into your hand, then shuffle.
	CGenericSpell* pSearch = AddSorcery(this, GREEN_MANA_TEXT GREEN_MANA_TEXT, &CNyleasInterventionCard::BeforeSearch);
	pSearch->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	pSearch->SetAbilityText(_T("Search your library for up to X land cards and put them into your hand"));

	// * Nylea's Intervention deals twice X damage to each creature with flying.
	CGenericSpell* pDamage = AddSorcery(this, GREEN_MANA_TEXT GREEN_MANA_TEXT, &CNyleasInterventionCard::BeforeDamage);
	pDamage->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	pDamage->SetAbilityText(_T("Deal twice X damage to each creature with flying"));
}

bool CNyleasInterventionCard::BeforeSearch(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (nX > 0)
		SearchToHand(GetGame(), pAction->GetController(), nX, CCardFilter::GetFilter(_T("lands")));
	return true;
}

bool CNyleasInterventionCard::BeforeDamage(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (nX <= 0)
		return true;

	CCountedCardContainer creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (CreatureKeywordComparer(CreatureKeyword::Flying, false)(creatures.GetAt(i)))
			DealDamageToCreature(this, creatures.GetAt(i), 2 * nX);
	return true;
}

//____________________________________________________________________________
//
CPurphorossInterventionCard::CPurphorossInterventionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Purphoros's Intervention"), CardType::Sorcery, nID)
{
	// Choose one -
	// * Create an X/1 red Elemental creature token with trample and haste. Sacrifice it at the beginning of the next end
	//   step.
	CGenericSpell* pToken = AddSorcery(this, RED_MANA_TEXT, &CPurphorossInterventionCard::BeforeToken);
	pToken->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	pToken->SetAbilityText(_T("Create an X/1 red Elemental creature token with trample and haste"));

	// * Purphoros's Intervention deals twice X damage to target creature or planeswalker.
	counted_ptr<CTargetSpell> cpDamage(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
			RED_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), FALSE));
	cpDamage->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpDamage->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpDamage->SetAbilityText(_T("Deal twice X damage to target creature or planeswalker"));
	cpDamage->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPurphorossInterventionCard::BeforeDamage));
	AddSpell(cpDamage.GetPointer());
}

bool CPurphorossInterventionCard::BeforeToken(CAbilityAction* pAction)
{
	// (an X/1: the 0/1 token gets +X/+0; the sacrifice as Chandra, Acolyte of Flame in M20)
	int nX = GetX(pAction);
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), ELEMENTAL_ZD_TOKEN_NAME, ELEMENTAL_ZD_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);

	CCountedCardContainer subjects;
	for (int i = 0; i < tokens.GetSize(); ++i)
	{
		CCreatureCard* pToken = dynamic_cast<CCreatureCard*>(tokens.GetAt(i));
		if (!pToken)
			continue;
		if (nX > 0)
			CPowerModifier(Power(nX), FALSE).ApplyTo(pToken);
		subjects.AddCard(pToken, CardPlacement::Top);
	}
	if (subjects.GetSize() > 0)
		CContainerEffectModifier(GetGame(), _T("End Step Sacrifice Effect"), 61058, &subjects).ApplyTo(pController);
	return true;
}

bool CPurphorossInterventionCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), 2 * GetX(pAction));
	return false;
}

//____________________________________________________________________________
//
CRelentlessPursuitCard::CRelentlessPursuitCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Relentless Pursuit"), CardType::Sorcery, nID)
	, m_CreatureLandFilter(_T("a creature or land card"), _T("creature or land cards"),
		new CardTypeComparer(CardType::Creature | CardType::_Land, false))
{
	// Reveal the top four cards of your library. You may put a creature card and/or a land card from among them into
	// your hand. Put the rest into your graveyard.
	// Partial: up to two creature and/or land cards (two of the same type are allowed).
	AddSorcery(this, _T("2") GREEN_MANA_TEXT, &CRelentlessPursuitCard::BeforeResolution);
}

bool CRelentlessPursuitCard::BeforeResolution(CAbilityAction* pAction)
{
	// (the rest into the graveyard, as Ral, Izzet Viceroy)
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 4,
		CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(2),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::AllPlayers, &m_CreatureLandFilter,
		ZoneId::Hand, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.SetReorderInformation(true, ZoneId::Graveyard, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
	pModifier.ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CRiseToGloryCard::CRiseToGloryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rise to Glory"), CardType::Sorcery, nID)
{
	// Choose one or both - Return target creature card from your graveyard to the battlefield; Return target Aura card
	// from your graveyard to the battlefield.
	// Partial: only the first mode (an Aura can't enter without something to enchant).
	counted_ptr<CTargetMoveCardSpell> cpSpell(
		::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
			_T("3") WHITE_MANA_TEXT BLACK_MANA_TEXT,
			new AnyCreatureComparer,
			ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others));
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CSatyrsCunningCard::CSatyrsCunningCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Satyr's Cunning"), CardType::Sorcery, nID)
	, m_Escape(this)
{
	// Create a 1/1 red Satyr creature token with "This token can't block."
	{
		counted_ptr<CTokenProductionSpell> cpSpell(
			::CreateObject<CTokenProductionSpell>(this, AbilityType::Sorcery, RED_MANA_TEXT, SATYR_A_TOKEN_NAME, SATYR_A_TOKEN_ID, 1));
		AddSpell(cpSpell.GetPointer());
	}

	// Escape - {2}{R}, Exile two other cards from your graveyard.
	{
		counted_ptr<CTokenProductionSpell> cpSpell(
			::CreateObject<CTokenProductionSpell>(this, AbilityType::Sorcery, _T("2") RED_MANA_TEXT, SATYR_A_TOKEN_NAME, SATYR_A_TOKEN_ID, 1));
		m_Escape.SetEscapeSpell(cpSpell.GetPointer(), 2);
		AddSpell(cpSpell.GetPointer());
	}
}

//____________________________________________________________________________
//
CSeaGodsScornCard::CSeaGodsScornCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sea God's Scorn"), CardType::Sorcery, nID)
{
	// Return up to three target creatures and/or enchantments to their owners' hands.
	CTargetSpell* pSpell = AddCreatureSorcery(this, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Characteristic::Negative,
		&CSeaGodsScornCard::BeforeResolution);
	pSpell->GetTargeting()->GetSubjectCardFilter().RemoveAllComparers();
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::_Enchantment, false)));
	pSpell->GetTargeting()->SetSubjectCount(0, 3);
}

bool CSeaGodsScornCard::BeforeResolution(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CShatterTheSkyCard::CShatterTheSkyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Shatter the Sky"), CardType::Sorcery, nID)
{
	// Each player who controls a creature with power 4 or greater draws a card. Then destroy all creatures.
	AddSorcery(this, _T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, &CShatterTheSkyCard::BeforeResolution);
}

bool CShatterTheSkyCard::BeforeResolution(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), pPlayer, TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
			if (CreaturePowerComparer<std::greater_equal<int>>(4)(creatures.GetAt(i)))
			{
				DrawCards(GetGame(), pPlayer, 1);
				break;
			}
	}
	DestroyAll(GetGame(), AnyCreatureComparer());
	return true;
}

//____________________________________________________________________________
//
CSleepOfTheDeadCard::CSleepOfTheDeadCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sleep of the Dead"), CardType::Sorcery, nID)
	, m_Escape(this)
{
	// Tap target creature. It doesn't untap during its controller's next untap step.
	AddCreatureSorcery(this, BLUE_MANA_TEXT, Characteristic::Negative, &CSleepOfTheDeadCard::BeforeResolution);

	// Escape - {2}{U}, Exile three other cards from your graveyard.
	m_Escape.SetEscapeSpell(
		AddCreatureSorcery(this, _T("2") BLUE_MANA_TEXT, Characteristic::Negative, &CSleepOfTheDeadCard::BeforeResolution), 3);
}

bool CSleepOfTheDeadCard::BeforeResolution(CAbilityAction* pAction)
{
	TapAndSkipUntap(pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
//
CStormsWrathCard::CStormsWrathCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Storm's Wrath"), CardType::Sorcery, nID)
{
	// Storm's Wrath deals 4 damage to each creature and each planeswalker.
	AddSorcery(this, _T("2") RED_MANA_TEXT RED_MANA_TEXT, &CStormsWrathCard::BeforeResolution);
}

bool CStormsWrathCard::BeforeResolution(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCreaturesAndPlaneswalkers(GetGame(), cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		DealDamageToCreatureOrPlaneswalker(this, cards.GetAt(i), 4);
	return true;
}

//____________________________________________________________________________
//
CSweetOblivionCard::CSweetOblivionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sweet Oblivion"), CardType::Sorcery, nID)
	, m_Escape(this)
{
	// Target player mills four cards.
	AddPlayerSorcery(this, _T("1") BLUE_MANA_TEXT, &CSweetOblivionCard::BeforeResolution);

	// Escape - {3}{U}, Exile four other cards from your graveyard.
	m_Escape.SetEscapeSpell(AddPlayerSorcery(this, _T("3") BLUE_MANA_TEXT, &CSweetOblivionCard::BeforeResolution), 4);
}

bool CSweetOblivionCard::BeforeResolution(CAbilityAction* pAction)
{
	if (pAction->GetAssociatedPlayer())
		Mill(pAction->GetAssociatedPlayer(), 4);
	return false;
}

//____________________________________________________________________________
//
CUnderworldFiresCard::CUnderworldFiresCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Underworld Fires"), CardType::Sorcery, nID)
{
	// Underworld Fires deals 1 damage to each creature and each planeswalker. If a permanent dealt damage this way would die
	// this turn, exile it instead. (as Lava Coil in Guilds of Ravnica)
	AddSorcery(this, _T("1") RED_MANA_TEXT, &CUnderworldFiresCard::BeforeResolution);
}

bool CUnderworldFiresCard::BeforeResolution(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCreaturesAndPlaneswalkers(GetGame(), cards);

	CReplacementKeywordModifier pExile;
	pExile.GetModifier().SetOneTurnOnly(TRUE);
	pExile.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		if (cards.GetAt(i)->GetZoneId() != ZoneId::Battlefield)
			continue;
		pExile.ApplyTo(cards.GetAt(i));
		DealDamageToCreatureOrPlaneswalker(this, cards.GetAt(i), 1);
	}
	return true;
}

//____________________________________________________________________________
//
static int GetBlackDevotion(CCard* pCard)
{
	return pCard->GetController() ? pCard->GetController()->GetDevotion(CManaCost::Color::Black) : 0;
}

//____________________________________________________________________________
//
CChainToMemoryCard::CChainToMemoryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Chain to Memory"), CardType::Instant, nID)
{
	// Target creature gets -4/-0 until end of turn. Scry 2.
	AddCreatureInstant(this, BLUE_MANA_TEXT, Characteristic::Negative, &CChainToMemoryCard::BeforeResolution);
}

bool CChainToMemoryCard::BeforeResolution(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), -4, 0);
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CClingToDustCard::CClingToDustCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cling to Dust"), CardType::Instant, nID)
	, m_Escape(this)
{
	// Exile target card from a graveyard. If it was a creature card, you gain 3 life. Otherwise, you draw a card.
	// Escape - {3}{B}, Exile five other cards from your graveyard.
	LPCTSTR costs[] = { BLACK_MANA_TEXT, _T("3") BLACK_MANA_TEXT };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CTargetMoveCardSpell> cpSpell(
			::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Instant,
				costs[i],
				new TrueCardComparer,
				ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CClingToDustCard::BeforeResolution));
		if (i == 1)
			m_Escape.SetEscapeSpell(cpSpell.GetPointer(), 5);
		AddSpell(cpSpell.GetPointer());
	}
}

bool CClingToDustCard::BeforeResolution(CAbilityAction* pAction)
{
	// (before the exile, which the spell does next)
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Graveyard)
		return true;
	if (pTarget->GetCardType().IsCreature())
		GainLife(this, pAction->GetController(), 3);
	else
		DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CDenyTheDivineCard::CDenyTheDivineCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Deny the Divine"), CardType::Instant, nID)
{
	// Counter target creature or enchantment spell. If that spell is countered this way, exile it instead of putting it
	// into its owner's graveyard. (as Dissipate in M15)
	counted_ptr<CCounterSpell> cpSpell(
		::CreateObject<CCounterSpell>(this, AbilityType::Instant,
			_T("2") BLUE_MANA_TEXT,
			new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false)));
	cpSpell->SetToZone(ZoneId::Exile, TRUE);
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CDragToTheUnderworldCard::CDragToTheUnderworldCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Drag to the Underworld"), CardType::Instant, nID)
{
	// This spell costs {X} less to cast, where X is your devotion to black. Destroy target creature.
	// (one spell for each reduction of the generic mana, as Ghalta: {2}{B}{B}, {1}{B}{B} and {B}{B})
	LPCTSTR costs[] = { _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, BLACK_MANA_TEXT BLACK_MANA_TEXT };
	for (int n = 0; n < 3; ++n)
	{
		CTargetMoveCardSpell* pSpell = AddMoveInstant(this, costs[n], new AnyCreatureComparer, ZoneId::Graveyard, MoveType::Destroy);
		if (n > 0)
			pSpell->SetMainSpell(FALSE);

		m_Reductions.push_back(CCountReduction(this, &GetBlackDevotion, n, n == 2));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(pSpell, CPlayableIfTrait::PlayableCallback(&m_Reductions.back(), &CCountReduction::IsPlayable)));
		pSpell->Add(cpTrait.GetPointer());
	}
}

//____________________________________________________________________________
//
CEatToExtinctionCard::CEatToExtinctionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Eat to Extinction"), CardType::Instant, nID)
{
	// Exile target creature or planeswalker. Surveil 1.
	CTargetMoveCardSpell* pSpell = AddMoveInstant(this, _T("3") BLACK_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(),
		ZoneId::Exile, MoveType::Others);
	pSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEatToExtinctionCard::BeforeResolution));
}

bool CEatToExtinctionCard::BeforeResolution(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CErebossInterventionCard::CErebossInterventionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Erebos's Intervention"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CErebossInterventionCard::OnCardsSelected))
{
	// Choose one -
	// * Target creature gets -X/-X until end of turn. You gain X life.
	CTargetSpell* pShrink = AddCreatureInstant(this, BLACK_MANA_TEXT, Characteristic::Negative, &CErebossInterventionCard::BeforeShrink);
	pShrink->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	pShrink->SetAbilityText(_T("Target creature gets -X/-X until end of turn. You gain X life"));

	// * Exile up to twice X target cards from graveyards.
	// Partial: the cards are chosen on resolution (they aren't targets).
	CGenericSpell* pExile = AddInstant(this, BLACK_MANA_TEXT, &CErebossInterventionCard::BeforeExile);
	pExile->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	pExile->SetAbilityText(_T("Exile up to twice X cards from graveyards"));
}

bool CErebossInterventionCard::BeforeShrink(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	PumpCreature(pAction->GetAssociatedCard(), -nX, -nX);
	if (nX > 0)
		GainLife(this, pAction->GetController(), nX);
	return false;
}

bool CErebossInterventionCard::BeforeExile(CAbilityAction* pAction)
{
	int nMax = 2 * GetX(pAction);
	if (nMax <= 0)
		return true;

	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pGraveyard = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
		{
			CCard* pCard = pGraveyard->GetAt(i);
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Exile %s"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, nMax, NULL, pAction->GetController());
	return true;
}

void CErebossInterventionCard::OnCardsSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CFatefulEndCard::CFatefulEndCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fateful End"), CardType::Instant, nID)
{
	// Fateful End deals 3 damage to any target. Scry 1.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			_T("2") RED_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), TRUE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFatefulEndCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CFatefulEndCard::BeforeResolution(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 3);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CFinalDeathCard::CFinalDeathCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Final Death"), CardType::Instant, nID)
{
	// Exile target creature.
	AddMoveInstant(this, _T("4") BLACK_MANA_TEXT, new AnyCreatureComparer, ZoneId::Exile, MoveType::Others);
}

//____________________________________________________________________________
//
CFinalFlareCard::CFinalFlareCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Final Flare"), CardType::Instant, nID)
	, m_SacrificeFilter(_T("a creature or enchantment"), _T("creatures or enchantments"),
		new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false))
{
	// As an additional cost to cast this spell, sacrifice a creature or enchantment. Final Flare deals 5 damage to target
	// creature.
	CTargetChgLifeSpell* pSpell = AddDamageInstant(this, _T("2") RED_MANA_TEXT, 5, new AnyCreatureComparer, FALSE);
	pSpell->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
}

//____________________________________________________________________________
//
CFlickerOfFateCard::CFlickerOfFateCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Flicker of Fate"), CardType::Instant, nID)
{
	// Exile target creature or enchantment, then return it to the battlefield under its owner's control.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("1") WHITE_MANA_TEXT, Characteristic::Positive, &CFlickerOfFateCard::BeforeResolution);
	pSpell->GetTargeting()->GetSubjectCardFilter().RemoveAllComparers();
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false));
}

bool CFlickerOfFateCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;

	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	if (pTarget->GetZoneId() == ZoneId::Exile)
		CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pTarget->GetOwner()).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CGlimpseOfFreedomCard::CGlimpseOfFreedomCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Glimpse of Freedom"), CardType::Instant, nID)
	, m_Escape(this)
{
	// Draw a card.
	{
		counted_ptr<CDrawCardSpell> cpSpell(
			::CreateObject<CDrawCardSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT, 1));
		AddSpell(cpSpell.GetPointer());
	}

	// Escape - {2}{U}, Exile five other cards from your graveyard.
	{
		counted_ptr<CDrawCardSpell> cpSpell(
			::CreateObject<CDrawCardSpell>(this, AbilityType::Instant, _T("2") BLUE_MANA_TEXT, 1));
		m_Escape.SetEscapeSpell(cpSpell.GetPointer(), 5);
		AddSpell(cpSpell.GetPointer());
	}
}

//____________________________________________________________________________
//
CHeliodsInterventionCard::CHeliodsInterventionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Heliod's Intervention"), CardType::Instant, nID)
{
	// Choose one -
	// * Destroy X target artifacts and/or enchantments.
	// Partial: up to ten targets; only the first X are destroyed.
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant,
				WHITE_MANA_TEXT WHITE_MANA_TEXT,
				new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false), FALSE));
		cpSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
		cpSpell->GetTargeting()->SetSubjectCount(1, 10);
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetAbilityText(_T("Destroy X target artifacts and/or enchantments"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHeliodsInterventionCard::BeforeDestroy));
		AddSpell(cpSpell.GetPointer());
	}
	// * Target player gains twice X life.
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant,
				WHITE_MANA_TEXT WHITE_MANA_TEXT,
				FALSE_CARD_COMPARER, TRUE));
		cpSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->SetAbilityText(_T("Target player gains twice X life"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHeliodsInterventionCard::BeforeLife));
		AddSpell(cpSpell.GetPointer());
	}
}

bool CHeliodsInterventionCard::BeforeDestroy(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize() && i < nX; ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			DestroyPermanent(cards.GetAt(i), pAction->GetController());
	return false;
}

bool CHeliodsInterventionCard::BeforeLife(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (pAction->GetAssociatedPlayer() && nX > 0)
		GainLife(this, pAction->GetAssociatedPlayer(), 2 * nX);
	return false;
}

//____________________________________________________________________________
//
CInspireAweCard::CInspireAweCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Inspire Awe"), CardType::Instant, nID)
{
	// Prevent all combat damage that would be dealt this turn except combat damage that would be dealt by enchanted
	// creatures and enchantment creatures. Scry 2.
	// (the creatures on the battlefield that aren't enchanted or enchantment creatures deal no combat damage this turn)
	AddInstant(this, _T("3") GREEN_MANA_TEXT, &CInspireAweCard::BeforeResolution);
}

bool CInspireAweCard::BeforeResolution(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCreature = creatures.GetAt(i);
		if (pCreature->GetEnchantCount() > 0 || CardTypeComparer(CardType::_Enchantment, false)(pCreature))
			continue;
		PumpCreature(pCreature, 0, 0, CreatureKeyword::DealNoCombatDamage);
	}
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CKarametrasBlessingCard::CKarametrasBlessingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Karametra's Blessing"), CardType::Instant, nID)
{
	// Target creature gets +2/+2 until end of turn. If it's an enchanted creature or enchantment creature, it also gains
	// hexproof and indestructible until end of turn.
	AddCreatureInstant(this, WHITE_MANA_TEXT, Characteristic::Positive, &CKarametrasBlessingCard::BeforeResolution);
}

bool CKarametrasBlessingCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;

	PumpCreature(pTarget, +2, +2);
	if (pTarget->GetEnchantCount() > 0 || CardTypeComparer(CardType::_Enchantment, false)(pTarget))
	{
		pTarget->GetCardKeyword()->AddHexproof(TRUE);
		pTarget->GetCardKeyword()->AddIndestructible(TRUE);
	}
	return false;
}

//____________________________________________________________________________
//
CMemoryDrainCard::CMemoryDrainCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Memory Drain"), CardType::Instant, nID)
{
	// Counter target spell. Scry 2. (as Ionize in Guilds of Ravnica)
	counted_ptr<CCounterSpell> cpSpell(
		::CreateObject<CCounterSpell>(this, AbilityType::Instant,
			_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT,
			new TrueCardComparer));
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMemoryDrainCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());
}

bool CMemoryDrainCard::BeforeResolution(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMysticRepealCard::CMysticRepealCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mystic Repeal"), CardType::Instant, nID)
{
	// Put target enchantment on the bottom of its owner's library.
	CTargetSpell* pSpell = AddCreatureInstant(this, GREEN_MANA_TEXT, Characteristic::Negative, &CMysticRepealCard::BeforeResolution);
	pSpell->GetTargeting()->GetSubjectCardFilter().RemoveAllComparers();
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
}

bool CMysticRepealCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others, pAction->GetController());
		pModifier.SetToTop(FALSE);
		pModifier.ApplyTo(pTarget);
	}
	return false;
}

//____________________________________________________________________________
//
CPhalanxTacticsCard::CPhalanxTacticsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Phalanx Tactics"), CardType::Instant, nID)
{
	// Target creature you control gets +2/+1 until end of turn. Each other creature you control gets +1/+1 until end of
	// turn.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("1") WHITE_MANA_TEXT, Characteristic::Positive, &CPhalanxTacticsCard::BeforeResolution);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
}

bool CPhalanxTacticsCard::BeforeResolution(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	PumpCreature(pTarget, +2, +1);

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i) != pTarget)
			PumpCreature(creatures.GetAt(i), +1, +1);
	return false;
}

//____________________________________________________________________________
//
CPharikasLibationCard::CPharikasLibationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Pharika's Libation"), CardType::Instant, nID)
	, m_EnchantmentFilter(_T("an enchantment"), _T("enchantments"), new CardTypeComparer(CardType::_Enchantment, false))
{
	// Choose one - Target opponent sacrifices a creature of their choice; Target opponent sacrifices an enchantment of
	// their choice.
	typedef bool (CPharikasLibationCard::*Callback)(CAbilityAction*);
	Callback callbacks[] = { &CPharikasLibationCard::BeforeCreature, &CPharikasLibationCard::BeforeEnchantment };
	LPCTSTR texts[] = { _T("Target opponent sacrifices a creature"), _T("Target opponent sacrifices an enchantment") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant,
				_T("2") BLACK_MANA_TEXT,
				FALSE_CARD_COMPARER, TRUE));
		cpSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetAbilityText(texts[i]);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, callbacks[i]));
		AddSpell(cpSpell.GetPointer());
	}
}

bool CPharikasLibationCard::BeforeCreature(CAbilityAction* pAction)
{
	if (pAction->GetAssociatedPlayer())
		ChooseAndMove(GetGame(), pAction->GetAssociatedPlayer(), ZoneId::Battlefield, 1, 1, CCardFilter::GetFilter(_T("creatures")),
			ZoneId::Graveyard, MoveType::Sacrifice);
	return false;
}

bool CPharikasLibationCard::BeforeEnchantment(CAbilityAction* pAction)
{
	if (pAction->GetAssociatedPlayer())
		ChooseAndMove(GetGame(), pAction->GetAssociatedPlayer(), ZoneId::Battlefield, 1, 1, &m_EnchantmentFilter,
			ZoneId::Graveyard, MoveType::Sacrifice);
	return false;
}

//____________________________________________________________________________
//
CSternDismissalCard::CSternDismissalCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Stern Dismissal"), CardType::Instant, nID)
{
	// Return target creature or enchantment an opponent controls to its owner's hand.
	CTargetMoveCardSpell* pSpell = AddMoveInstant(this, BLUE_MANA_TEXT,
		new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false), ZoneId::Hand, MoveType::Others);
	pSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();
}

//____________________________________________________________________________
//
CThassasInterventionCard::CThassasInterventionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Thassa's Intervention"), CardType::Instant, nID)
{
	// Choose one -
	// * Look at the top X cards of your library. Put up to two of them into your hand and the rest on the bottom of your
	//   library in a random order.
	CGenericSpell* pLook = AddInstant(this, BLUE_MANA_TEXT BLUE_MANA_TEXT, &CThassasInterventionCard::BeforeLook);
	pLook->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	pLook->SetAbilityText(_T("Look at the top X cards of your library and put up to two of them into your hand"));

	// * Counter target spell unless its controller pays twice {X}. (one spell for each X from 1 to 8, as Mana Leak)
	for (int nX = 1; nX <= 8; ++nX)
	{
		counted_ptr<CCounterSpell> cpSpell(
			::CreateObject<CCounterSpell>(this, AbilityType::Instant,
				(LPCTSTR)MakeCost(nX, BLUE_MANA_TEXT BLUE_MANA_TEXT),
				new TrueCardComparer));
		cpSpell->SetCanBeDenied();
		cpSpell->GetDenialCost().SetManaCost(MakeCost(2 * nX, _T("")));
		cpSpell->SetMainSpell(FALSE);
		AddSpell(cpSpell.GetPointer());
	}
}

bool CThassasInterventionCard::BeforeLook(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (nX > 0)
		LookTopToHandRestBottom(GetGame(), pAction->GetController(), nX, 0, 2, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CThirstForMeaningCard::CThirstForMeaningCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Thirst for Meaning"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CThirstForMeaningCard::OnSelected))
	, m_EnchantmentFilter(_T("an enchantment card"), _T("enchantment cards"), new CardTypeComparer(CardType::_Enchantment, false))
{
	// Draw three cards. Then discard two cards unless you discard an enchantment card.
	AddInstant(this, _T("2") BLUE_MANA_TEXT, &CThirstForMeaningCard::BeforeResolution);
}

bool CThirstForMeaningCard::BeforeResolution(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 3);

	if (m_EnchantmentFilter.CountIncluded(pController->GetZoneById(ZoneId::Hand)->GetCardContainer()) == 0)
	{
		DiscardCards(GetGame(), pController, 2);
		return true;
	}

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Discard an enchantment card");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Discard two cards");
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController);
	return true;
}

void CThirstForMeaningCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Hand, 1, 1, &m_EnchantmentFilter, ZoneId::Graveyard, MoveType::Discard);
		else
			DiscardCards(GetGame(), pSelectionPlayer, 2);
	}
}

//____________________________________________________________________________
//
CTriumphantSurgeCard::CTriumphantSurgeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Triumphant Surge"), CardType::Instant, nID)
{
	// Destroy target creature with power 4 or greater. You gain 3 life.
	CTargetMoveCardSpell* pSpell = AddMoveInstant(this, _T("3") WHITE_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new CreaturePowerComparer<std::greater_equal<int>>(4)),
		ZoneId::Graveyard, MoveType::Destroy);
	pSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTriumphantSurgeCard::BeforeResolution));
}

bool CTriumphantSurgeCard::BeforeResolution(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
#define PEGASUS_D_TOKEN_NAME			_T("Pegasus (D)")
#define PEGASUS_D_TOKEN_ID				55162

// Constellation - "Whenever an enchantment you control enters, <effect>": the enchantment that enters under your
// control, this card included (as Journey into Nyx, where a trigger for this card and another for the other enchantments
// do the same)
template <class T>
static void AddConstellationTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::_AllZones, ZoneId::Battlefield));

	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// Constellation with a target creature (the callback does the effect and returns false); returns the targeting
template <class T>
static CTargeting* AddConstellationTargetTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), Characteristic characteristic)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::_AllZones, ZoneId::Battlefield));

	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return &cpAbility->GetTargeting();
}

static int GetWhiteDevotion(CCard* pCard)
{
	return pCard->GetController() ? pCard->GetController()->GetDevotion(CManaCost::Color::White) : 0;
}

// "Whenever you cast a spell that targets this creature" (as Season of Growth in M20: the spell on top of the stack)
static BOOL IsYourSpellOnTop(CGame* pGame, CPlayer* pTargetingPlayer, CPlayer* pController)
{
	const CStackAbilityAction* pTop = pGame->GetStack().GetTopAction();
	return pTop && pTop->IsSpell() && pTargetingPlayer == pController;
}

//____________________________________________________________________________
//
CDevotionStatSupport::CDevotionStatSupport(CCreatureCard* pCard, CManaCost::Color color, BOOL bPower, BOOL bToughness)
	: m_pCard(pCard)
	, m_Color(color)
	, m_bPower(bPower)
	, m_bToughness(bToughness)
	, m_bApplied(FALSE)
{
	m_PowerModifier.SetToBase(TRUE);
	m_PowerModifier.SetReplacement(TRUE);
	m_PowerModifier.SetOneTurnOnly(FALSE);
	m_LifeModifier.SetToBase(TRUE);
	m_LifeModifier.SetReplacement(TRUE);
	m_LifeModifier.SetOneTurnOnly(FALSE);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	ZoneId from[] = { ZoneId::_AllZones, ZoneId::Battlefield };
	ZoneId to[] = { ZoneId::Battlefield, ZoneId::_AllZones };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, from[i], to[i]));
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDevotionStatSupport::SetMovedContext));
		pCard->AddAbility(cpAbility.GetPointer());
	}
}

void CDevotionStatSupport::Update() const
{
	if (m_pCard->GetZoneId() != ZoneId::Battlefield)
	{
		m_bApplied = FALSE;
		return;
	}

	if (m_bApplied)
	{
		if (m_bPower)
			m_PowerModifier.RemoveFrom(m_pCard);
		if (m_bToughness)
			m_LifeModifier.RemoveFrom(m_pCard);
	}

	int nDevotion = m_pCard->GetController()->GetDevotion(m_Color);
	if (m_bPower)
	{
		m_PowerModifier.SetPowerDelta(Power(nDevotion));
		m_PowerModifier.ApplyTo(m_pCard);
	}
	if (m_bToughness)
	{
		m_LifeModifier.SetLifeDelta(Life(nDevotion));
		m_LifeModifier.ApplyTo(m_pCard);
	}
	m_bApplied = TRUE;
}

bool CDevotionStatSupport::SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	Update();
	return false;
}

//____________________________________________________________________________
//
CAlseidOfLifesBountyCard::CAlseidOfLifesBountyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Alseid of Life's Bounty"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Nymph), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CAlseidOfLifesBountyCard::OnColorSelected))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// {1}, Sacrifice this creature: Target creature or enchantment you control gains protection from the color of your
	// choice until end of turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this,
			_T("1"),
			new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false), FALSE));
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAlseidOfLifesBountyCard::BeforeProtection));
	AddAbility(cpAbility.GetPointer());
}

bool CAlseidOfLifesBountyCard::BeforeProtection(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;

	static LPCTSTR names[] = { _T("white"), _T("blue"), _T("black"), _T("red"), _T("green") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 5; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.strText.Format(_T("%s gains protection from %s"), pTarget->GetCardName(TRUE), names[i]);
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController(), (DWORD)pTarget);
	return false;
}

void CAlseidOfLifesBountyCard::OnColorSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	static const CardKeyword protections[] = { CardKeyword::ProtectionFromWhite, CardKeyword::ProtectionFromBlue,
		CardKeyword::ProtectionFromBlack, CardKeyword::ProtectionFromRed, CardKeyword::ProtectionFromGreen };

	CCard* pTarget = (CCard*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && it->dwContext < 5 && pTarget->GetZoneId() == ZoneId::Battlefield)
			pTarget->GetCardKeyword()->AddProtection(protections[it->dwContext], TRUE);
}

//____________________________________________________________________________
//
CArchonOfFallingStarsCard::CArchonOfFallingStarsCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Archon of Falling Stars"), CardType::Creature, CREATURE_TYPE(Archon), nID,
		_T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
	, m_EnchantmentFilter(_T("an enchantment card"), _T("enchantment cards"), new CardTypeComparer(CardType::_Enchantment, false))
{
	// When this creature dies, you may return target enchantment card from your graveyard to the battlefield.
	// Partial: the card is chosen on resolution (it isn't a target).
	AddDiesTrigger(this, &CArchonOfFallingStarsCard::BeforeReturn);
}

bool CArchonOfFallingStarsCard::BeforeReturn(CAbilityAction* pAction)
{
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Graveyard, 0, 1, &m_EnchantmentFilter, ZoneId::Battlefield, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CArchonOfSunsGraceCard::CArchonOfSunsGraceCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Archon of Sun's Grace"), CardType::Creature, CREATURE_TYPE(Archon), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(4))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	{
		// Pegasus creatures you control have lifelink.
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CreatureTypeComparer(CREATURE_TYPE(Pegasus), false),
				Power(+0), Life(+0)));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Lifelink);
		AddAbility(cpAbility.GetPointer());
	}

	// Constellation - Whenever an enchantment you control enters, create a 2/2 white Pegasus creature token with flying.
	AddConstellationTrigger(this, &CArchonOfSunsGraceCard::BeforePegasus);
}

bool CArchonOfSunsGraceCard::BeforePegasus(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), PEGASUS_D_TOKEN_NAME, PEGASUS_D_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CCaptivatingUnicornCard::CCaptivatingUnicornCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Captivating Unicorn"), CardType::Creature, CREATURE_TYPE(Unicorn), nID,
		_T("4") WHITE_MANA_TEXT, Power(4), Life(4))
{
	// Constellation - Whenever an enchantment you control enters, tap target creature an opponent controls.
	CTargeting* pTargeting = AddConstellationTargetTrigger(this, &CCaptivatingUnicornCard::BeforeTap, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CCaptivatingUnicornCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CDaxosBlessedByTheSunCard::CDaxosBlessedByTheSunCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Daxos, Blessed by the Sun"), CardType::Creature | CardType::GlobalEnchantment | CardType::Legendary,
		CREATURE_TYPE(Demigod), nID,
		WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(0))
	, m_Devotion(this, CManaCost::Color::White, FALSE, TRUE)
{
	// Daxos's toughness is equal to your devotion to white. (CDevotionStatSupport)

	// Whenever another creature you control enters or dies, you gain 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	ZoneId from[] = { ZoneId::_AllZones, ZoneId::Battlefield };
	ZoneId to[] = { ZoneId::Battlefield, ZoneId::Graveyard };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, from[i], to[i]));
		if (i == 0)
			cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		else
			cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDaxosBlessedByTheSunCard::SetOtherContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDaxosBlessedByTheSunCard::BeforeLife));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CDaxosBlessedByTheSunCard::SetOtherContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard != this && pCard->GetCardType().IsCreature();
}

bool CDaxosBlessedByTheSunCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CDaybreakChimeraCard::CDaybreakChimeraCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Daybreak Chimera"), CardType::Creature, CREATURE_TYPE(Chimera), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	// This spell costs {X} less to cast, where X is your devotion to white. (as The Great Henge)
	AddCountReductionSpells(this, m_Reductions, 3, WHITE_MANA_TEXT WHITE_MANA_TEXT, 1, &GetWhiteDevotion);
}

//____________________________________________________________________________
//
CEidolonOfInspirationCard::CEidolonOfInspirationCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Eidolon of Inspiration"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Spirit), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
{
	// At the beginning of combat on your turn, target creature you control gets +2/+0 until end of turn.
	CTargeting* pTargeting = AddStepTargetTrigger<CEidolonOfInspirationCard>(this, NodeId::BeginningOfCombatStep, NULL,
		&CEidolonOfInspirationCard::BeforePump, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CEidolonOfInspirationCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), +2, 0);
	return false;
}

//____________________________________________________________________________
//
CEidolonOfObstructionCard::CEidolonOfObstructionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Eidolon of Obstruction"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Spirit), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(1))
{
	// First strike
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// Loyalty abilities of planeswalkers your opponents control cost {1} more to activate.
	// Not implemented: the engine has no cost increase for abilities.
}

//____________________________________________________________________________
//
CElspethsDevoteeCard::CElspethsDevoteeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Elspeth's Devotee"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, you may search your library and/or graveyard for a card named Elspeth, Undaunted Hero,
	// reveal it, and put it into your hand. If you search your library this way, shuffle.
	AddEnterTrigger(this, &CElspethsDevoteeCard::BeforeSearch, true);
}

bool CElspethsDevoteeCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchNamedCardToHand(pAction->GetController(), _T("Elspeth, Undaunted Hero"));
	return true;
}

//____________________________________________________________________________
//
CFavoredOfIroasCard::CFavoredOfIroasCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Favored of Iroas"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Constellation - Whenever an enchantment you control enters, this creature gains double strike until end of turn.
	AddConstellationTrigger(this, &CFavoredOfIroasCard::BeforeDoubleStrike);
}

bool CFavoredOfIroasCard::BeforeDoubleStrike(CAbilityAction* pAction)
{
	PumpCreature(this, 0, 0, CreatureKeyword::DoubleStrike);
	return true;
}

//____________________________________________________________________________
//
CGloryBearersCard::CGloryBearersCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Glory Bearers"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Human, Cleric), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(4))
{
	// Whenever another creature you control attacks, it gets +0/+1 until end of turn. (the creature in nValue1)
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGloryBearersCard::SetAttackContext));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CGloryBearersCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CGloryBearersCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pCreature, AttackSubject attackSubject) const
{
	if (!pCreature || pCreature == this || pCreature->GetController() != GetController())
		return false;
	triggerContext.nValue1 = (DWORD)pCreature;
	return true;
}

bool CGloryBearersCard::BeforePump(TriggeredAbility::TriggeredActionType* pAction)
{
	PumpCreature((CCard*)pAction->GetTriggerContext().nValue1, 0, +1);
	return true;
}

//____________________________________________________________________________
//
CGraspingGiantCard::CGraspingGiantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Grasping Giant"), CardType::Creature, CREATURE_TYPE(Giant), nID,
		_T("5") WHITE_MANA_TEXT, Power(5), Life(7))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever this creature becomes blocked by a creature, exile that creature until this creature leaves the
	// battlefield. (the blocker in nValue1)
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGraspingGiantCard::SetBlockedContext));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CGraspingGiantCard::BeforeExile));
	AddAbility(cpAbility.GetPointer());

	AddLeaveTrigger(this, &CGraspingGiantCard::BeforeReturn);
}

bool CGraspingGiantCard::SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pCreature1, CCreatureCard* pCreature2, int n1, int n2) const
{
	CCreatureCard* pBlocker = (pCreature1 == this) ? pCreature2 : pCreature1;
	if (!pBlocker || pBlocker == this)
		return false;
	triggerContext.nValue1 = (DWORD)pBlocker;
	return true;
}

bool CGraspingGiantCard::BeforeExile(TriggeredAbility::TriggeredActionType* pAction)
{
	CCard* pBlocker = (CCard*)pAction->GetTriggerContext().nValue1;
	if (pBlocker && pBlocker->GetZoneId() == ZoneId::Battlefield && GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pBlocker, pAction->GetController());
	return true;
}

bool CGraspingGiantCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CHeliodsPilgrimCard::CHeliodsPilgrimCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Heliod's Pilgrim"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(1), Life(2))
	, m_AuraFilter(_T("an Aura card"), _T("Aura cards"), new CardTypeComparer(CardType::_Aura, false))
{
	// When this creature enters, you may search your library for an Aura card, reveal it, put it into your hand, then
	// shuffle.
	AddEnterTrigger(this, &CHeliodsPilgrimCard::BeforeSearch, true);
}

bool CHeliodsPilgrimCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_AuraFilter);
	return true;
}

//____________________________________________________________________________
//
CHeliodSunCrownedCard::CHeliodSunCrownedCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Heliod, Sun-Crowned"), CardType::GlobalEnchantment | CardType::Legendary, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_God(this, 5, _T("Heliod SC (God)"), 64159, CManaCost::Color::White)
{
	// Indestructible. As long as your devotion to white is less than five, Heliod isn't a creature. (CDevotionGodSupport)
	GetCardKeyword()->AddIndestructible(FALSE);

	{
		// Whenever you gain life, put a +1/+1 counter on target creature or enchantment you control.
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false));
		cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHeliodSunCrownedCard::SetLifeContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHeliodSunCrownedCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {1}{W}: Another target creature gains lifelink until end of turn.
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this,
				_T("1") WHITE_MANA_TEXT,
				new AnyCreatureComparer, FALSE));
		cpAbility->GetTargeting()->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHeliodSunCrownedCard::BeforeLifelink));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CHeliodSunCrownedCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	const CPlayer* pPlayer, Life nFromLife, Life nToLife) const
{
	return nToLife > nFromLife;
}

bool CHeliodSunCrownedCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pTarget, 1);
	return false;
}

bool CHeliodSunCrownedCard::BeforeLifelink(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		pTarget->GetCardKeyword()->AddLifelink(TRUE);
	return false;
}

//____________________________________________________________________________
//
CHeroOfThePrideCard::CHeroOfThePrideCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hero of the Pride"), CardType::Creature, CREATURE_TYPE2(Cat, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Whenever you cast a spell that targets this creature, creatures you control get +1/+0 until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
						   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, TRUE, FALSE));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHeroOfThePrideCard::SetTargetedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHeroOfThePrideCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CHeroOfThePrideCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const
{
	return IsYourSpellOnTop(GetGame(), pPlayer, GetController()) == TRUE;
}

bool CHeroOfThePrideCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), +1, 0);
	return true;
}

//____________________________________________________________________________
//
CHeroOfTheWindsCard::CHeroOfTheWindsCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Hero of the Winds"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("3") WHITE_MANA_TEXT, Power(1), Life(4))
{
	// Whenever you cast a spell that targets this creature, creatures you control get +1/+0 until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
						   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, TRUE, FALSE));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHeroOfTheWindsCard::SetTargetedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHeroOfTheWindsCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CHeroOfTheWindsCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const
{
	return IsYourSpellOnTop(GetGame(), pPlayer, GetController()) == TRUE;
}

bool CHeroOfTheWindsCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), +1, 0);
	return true;
}

//____________________________________________________________________________
//
CLagonnaBandStorytellerCard::CLagonnaBandStorytellerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lagonna-Band Storyteller"), CardType::Creature, CREATURE_TYPE2(Centaur, Advisor), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CLagonnaBandStorytellerCard::OnCardSelected))
{
	// When this creature enters, you may put target enchantment card from your graveyard on top of your library. If you
	// do, you gain life equal to its mana value.
	// Partial: the card is chosen on resolution (it isn't a target).
	AddEnterTrigger(this, &CLagonnaBandStorytellerCard::BeforeChoose);
}

bool CLagonnaBandStorytellerCard::BeforeChoose(CAbilityAction* pAction)
{
	CZone* pGraveyard = pAction->GetController()->GetZoneById(ZoneId::Graveyard);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCard* pCard = pGraveyard->GetAt(i);
		if (!CardTypeComparer(CardType::_Enchantment, false)(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s on top of your library"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, NULL, pAction->GetController());
	return true;
}

void CLagonnaBandStorytellerCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (!it->bSelected || pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		int nManaValue = pCard->GetConvertedManaCost();
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Library && nManaValue > 0)
			GainLife(this, pSelectionPlayer, nManaValue);
	}
}

//____________________________________________________________________________
//
CLeoninOfTheLostPrideCard::CLeoninOfTheLostPrideCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Leonin of the Lost Pride"), CardType::Creature, CREATURE_TYPE2(Cat, Warrior), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(1))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CLeoninOfTheLostPrideCard::OnCardSelected))
{
	// When this creature dies, exile target card from an opponent's graveyard.
	// Partial: the card is chosen on resolution (it isn't a target).
	AddDiesTrigger(this, &CLeoninOfTheLostPrideCard::BeforeChoose);
}

bool CLeoninOfTheLostPrideCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pAction->GetController())
			continue;
		CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
		{
			CCard* pCard = pGraveyard->GetAt(i);
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Exile %s"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CLeoninOfTheLostPrideCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CNyxbornCourserCard::CNyxbornCourserCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nyxborn Courser"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Centaur, Scout), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(4))
{
}

//____________________________________________________________________________
//
CPiousWayfarerCard::CPiousWayfarerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pious Wayfarer"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		WHITE_MANA_TEXT, Power(1), Life(2))
{
	// Constellation - Whenever an enchantment you control enters, target creature gets +1/+1 until end of turn.
	AddConstellationTargetTrigger(this, &CPiousWayfarerCard::BeforePump, Characteristic::Positive);
}

bool CPiousWayfarerCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), +1, +1);
	return false;
}

//____________________________________________________________________________
//
CReverentHopliteCard::CReverentHopliteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Reverent Hoplite"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("4") WHITE_MANA_TEXT, Power(1), Life(2))
{
	// When this creature enters, create a number of 1/1 white Human Soldier creature tokens equal to your devotion to
	// white.
	AddEnterTrigger(this, &CReverentHopliteCard::BeforeSoldiers);
}

bool CReverentHopliteCard::BeforeSoldiers(CAbilityAction* pAction)
{
	int nX = pAction->GetController()->GetDevotion(CManaCost::Color::White);
	if (nX > 0)
		CTokenCreationModifier(GetGame(), HUMAN_SOLDIER_A_TOKEN_NAME, HUMAN_SOLDIER_A_TOKEN_ID, nX).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CRumblingSentryCard::CRumblingSentryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rumbling Sentry"), CardType::Creature, CREATURE_TYPE(Giant), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(6))
{
	// When this creature enters, scry 1.
	AddEnterTrigger(this, &CRumblingSentryCard::BeforeScry);
}

bool CRumblingSentryCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSunlitHopliteCard::CSunlitHopliteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sunlit Hoplite"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(1))
	, m_DuringYourTurn(this)
{
	{
		// During your turn, this creature has first strike.
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new SpecificCardComparer(this),
				Power(+0), Life(+0), CreatureKeyword::FirstStrike));
		AddAbility(cpAbility.GetPointer());
		m_DuringYourTurn.Add(cpAbility.GetPointer());
		m_DuringYourTurn.AddTurnTriggers();
	}
	{
		// This creature gets +1/+0 as long as you control an Elspeth planeswalker.
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new SpecificCardComparer(this),
				Power(+1), Life(+0)));
		cpAbility->SetConditionWork();
		cpAbility->GetConditionFilter().AddComparer(new PlaneswalkerTypeComparer(PlaneswalkerType::Elspeth));
		cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
		cpAbility->SetConditionValue(1);
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CSunmanePegasusCard::CSunmanePegasusCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Sunmane Pegasus"), CardType::Creature, CREATURE_TYPE(Pegasus), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// {1}{W}: This creature gains vigilance and lifelink until end of turn.
	AddPumpAbility(this, _T("1") WHITE_MANA_TEXT, _T("This creature gains vigilance and lifelink until end of turn. Activates"),
		&CSunmanePegasusCard::BeforePump);
}

bool CSunmanePegasusCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	PumpCreature(this, 0, 0, CreatureKeyword::Vigilance);
	GetCardKeyword()->AddLifelink(TRUE);
	return true;
}

//____________________________________________________________________________
//
CTaranikaAkroanVeteranCard::CTaranikaAkroanVeteranCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Taranika, Akroan Veteran"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever Taranika attacks, untap another target creature you control. Until end of turn, that creature has base power
	// and toughness 4/4 and gains indestructible.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CTaranikaAkroanVeteranCard::BeforeUntap, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CTaranikaAkroanVeteranCard::BeforeUntap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	CCardOrientationModifier(FALSE).ApplyTo(pTarget);
	SetBasePowerToughness(pTarget, 4, 4, TRUE);
	pTarget->GetCardKeyword()->AddIndestructible(TRUE);
	return false;
}

//____________________________________________________________________________
//
CTranscendentEnvoyCard::CTranscendentEnvoyCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Transcendent Envoy"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Griffin), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(2))
{
	// Aura spells you cast cost {1} less to cast.
	counted_ptr<CConsLessManaEnchantment> cpAbility(
		::CreateObject<CConsLessManaEnchantment>(this, new CardTypeComparer(CardType::_Aura, false), _T("1")));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CVictorysEnvoyCard::CVictorysEnvoyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Victory's Envoy"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	// At the beginning of your upkeep, put a +1/+1 counter on each other creature you control.
	AddStepTrigger<CVictorysEnvoyCard>(this, NodeId::UpkeepStep, false, NULL, &CVictorysEnvoyCard::BeforeCounters);
}

bool CVictorysEnvoyCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i) != this)
			AddPlusCounter(creatures.GetAt(i), 1);
	return true;
}

//____________________________________________________________________________
//
#define SPIDER_E_TOKEN_NAME				_T("Spider (E)")
#define SPIDER_E_TOKEN_ID				55088
#define ELEMENTAL_BA_TOKEN_NAME			_T("Elemental (BA)")
#define ELEMENTAL_BA_TOKEN_ID			64161

// "Add an additional <mana of the type produced>" when a permanent is tapped for mana (as Heartbeat of Spring): sets which
// mana the triggered ability produces from the mana of the triggering ability
template <class TAbility>
static bool SetProduceAsTapped(TAbility* pAbility, const CManaProductionAbilityAction* pManaAction)
{
	BOOL bColorless = pAbility->GetTrigger().GetManaPool(pManaAction).GetMana(CManaPool::Color::Colorless) ? TRUE : FALSE;
	BOOL bWhite = pAbility->GetTrigger().GetManaPool(pManaAction).GetMana(CManaPool::Color::White) ? TRUE : FALSE;
	BOOL bBlue = pAbility->GetTrigger().GetManaPool(pManaAction).GetMana(CManaPool::Color::Blue) ? TRUE : FALSE;
	BOOL bBlack = pAbility->GetTrigger().GetManaPool(pManaAction).GetMana(CManaPool::Color::Black) ? TRUE : FALSE;
	BOOL bRed = pAbility->GetTrigger().GetManaPool(pManaAction).GetMana(CManaPool::Color::Red) ? TRUE : FALSE;
	BOOL bGreen = pAbility->GetTrigger().GetManaPool(pManaAction).GetMana(CManaPool::Color::Green) ? TRUE : FALSE;

	pAbility->SetProduceColorless(bColorless);
	pAbility->SetProduceWhite(bWhite);
	pAbility->SetProduceBlue(bBlue);
	pAbility->SetProduceBlack(bBlack);
	pAbility->SetProduceRed(bRed);
	pAbility->SetProduceGreen(bGreen);

	return bColorless || bWhite || bBlue || bBlack || bRed || bGreen;
}

static int CountEnchantmentsYouControl(CPlayer* pPlayer)
{
	CCardFilter enchantments(_T("an enchantment"), _T("enchantments"), new CardTypeComparer(CardType::_Enchantment, false));
	return enchantments.CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
}

static counted_ptr<CAbility> CreateBasicLandManaAbility(CCard* pCard, LPCTSTR strMana)
{
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(pCard, _T("Tap"), AbilityType::Activated, strMana));
	cpAbility->AddTapCost();
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CArastaOfTheEndlessWebCard::CArastaOfTheEndlessWebCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Arasta of the Endless Web"), CardType::Creature | CardType::GlobalEnchantment | CardType::Legendary,
		CREATURE_TYPE(Spider), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(5))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Whenever an opponent casts an instant or sorcery spell, create a 1/2 green Spider creature token with reach.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorOpponentsOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CArastaOfTheEndlessWebCard::BeforeSpider));
	AddAbility(cpAbility.GetPointer());
}

bool CArastaOfTheEndlessWebCard::BeforeSpider(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), SPIDER_E_TOKEN_NAME, SPIDER_E_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CChainwebAracnirCard::CChainwebAracnirCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Chainweb Aracnir"), CardType::Creature, CREATURE_TYPE(Spider), nID,
		GREEN_MANA_TEXT, Power(1), Life(2))
	, m_Escape(this)
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this creature enters, it deals damage equal to its power to target creature with flying an opponent controls.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CChainwebAracnirCard::BeforeDamage, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new CreatureKeywordComparer(CreatureKeyword::Flying, false));
	pTargeting->SetIncludeNonControllerCardsOnly();

	// Escape - {3}{G}{G}, Exile four other cards from your graveyard.
	// This creature escapes with three +1/+1 counters on it.
	m_Escape.AddEscapeSpell(_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, 4);
	m_Escape.SetEscapeCounters(3);
}

bool CChainwebAracnirCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	int nPower = (int)GetLastKnownPower();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield && nPower > 0)
		DealDamageToCreature(this, pTarget, nPower);
	return false;
}

//____________________________________________________________________________
//
CDestinySpinnerCard::CDestinySpinnerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Destiny Spinner"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Human), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(3))
	, m_SpellFilter(_T("a creature or enchantment spell"), _T("creature and enchantment spells"),
		new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false))
{
	{
		// Creature and enchantment spells you control can't be countered. (as Prowling Serpopard)
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this,
				PlayerEffectType::SpellsCantBeCountered,
				reinterpret_cast<int>(&m_SpellFilter)));
		cpAbility->SetAffectControllerOnly();
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {3}{G}: Target land you control becomes an X/X Elemental creature with trample and haste until end of turn, where
		// X is the number of enchantments you control. It's still a land. (as Sydri and Karn, the Great Creator)
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this,
				_T("3") GREEN_MANA_TEXT,
				new CardTypeComparer(CardType::_Land, false), FALSE));
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDestinySpinnerCard::BeforeAnimate));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CDestinySpinnerCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pLand = pAction->GetAssociatedCard();
	if (!pLand || pLand->GetZoneId() != ZoneId::Battlefield || pLand->GetIsAlsoA())
		return false;

	int nX = CountEnchantmentsYouControl(pAction->GetController());
	CCardIsAlsoAModifier* pAnimate = new CCardIsAlsoAModifier(ELEMENTAL_BA_TOKEN_NAME, ELEMENTAL_BA_TOKEN_ID, pAction->GetController());
	CScheduledCardModifier pRemove = CScheduledCardModifier(GetGame(), pAnimate,
		TurnNumberDelta(-1), NodeId::CleanupStep2, true, CScheduledCardModifier::Operation::RemoveFromLater);
	pAnimate->ApplyTo(pLand);
	pRemove.ApplyTo(pLand);

	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pLand->GetIsAlsoA());
	if (pCreature)
	{
		pCreature->SetPrintedPower(Power(nX));
		pCreature->SetPrintedToughness(Life(nX));
	}
	return false;
}

//____________________________________________________________________________
//
CDryadOfTheIlysianGroveCard::CDryadOfTheIlysianGroveCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dryad of the Ilysian Grove"), CardType::Creature | CardType::GlobalEnchantment,
		CREATURE_TYPE2(Nymph, Dryad), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(4))
{
	{
		// You may play an additional land on each of your turns.
		counted_ptr<CPlayExtraLandEnchantment> cpAbility(
			::CreateObject<CPlayExtraLandEnchantment>(this, +1));
		cpAbility->SetAffectControllerOnly();
		AddAbility(cpAbility.GetPointer());
	}
	{
		// Lands you control are every basic land type in addition to their other types. (as Prismatic Omen)
		counted_ptr<CCardTypeEnchantment> cpAbility(
			::CreateObject<CCardTypeEnchantment>(this,
				new CardTypeComparer(CardType::_Land, false),
				CardType::Plains | CardType::Island | CardType::Swamp | CardType::Mountain | CardType::Forest, CardType::Null));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CardTypeComparer(CardType::_Land, false),
				Power(+0), Life(+0), CreatureKeyword::Null));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CDryadOfTheIlysianGroveCard::CreateAbility1)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CDryadOfTheIlysianGroveCard::CreateAbility2)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CDryadOfTheIlysianGroveCard::CreateAbility3)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CDryadOfTheIlysianGroveCard::CreateAbility4)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CDryadOfTheIlysianGroveCard::CreateAbility5)));
		AddAbility(cpAbility.GetPointer());
	}
}

counted_ptr<CAbility> CDryadOfTheIlysianGroveCard::CreateAbility1(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, WHITE_MANA_TEXT);
}

counted_ptr<CAbility> CDryadOfTheIlysianGroveCard::CreateAbility2(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, BLUE_MANA_TEXT);
}

counted_ptr<CAbility> CDryadOfTheIlysianGroveCard::CreateAbility3(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, BLACK_MANA_TEXT);
}

counted_ptr<CAbility> CDryadOfTheIlysianGroveCard::CreateAbility4(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, RED_MANA_TEXT);
}

counted_ptr<CAbility> CDryadOfTheIlysianGroveCard::CreateAbility5(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, GREEN_MANA_TEXT);
}

//____________________________________________________________________________
//
CHyraxTowerScoutCard::CHyraxTowerScoutCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hyrax Tower Scout"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, untap target creature.
	AddEnterTargetTrigger(this, &CHyraxTowerScoutCard::BeforeUntap, false, Characteristic::Positive);
}

bool CHyraxTowerScoutCard::BeforeUntap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(FALSE).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CIlysianCaryatidCard::CIlysianCaryatidCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ilysian Caryatid"), CardType::Creature, CREATURE_TYPE(Plant), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// {T}: Add one mana of any color. If you control a creature with power 4 or greater, add two mana of any one color
	// instead. (one ability for each color and amount, the two-mana ones with a condition, as Mox Amber)
	static LPCTSTR mana1[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	static LPCTSTR mana2[] = { WHITE_MANA_TEXT WHITE_MANA_TEXT, BLUE_MANA_TEXT BLUE_MANA_TEXT, BLACK_MANA_TEXT BLACK_MANA_TEXT,
		RED_MANA_TEXT RED_MANA_TEXT, GREEN_MANA_TEXT GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana1[i]));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana2[i]));
		cpAbility->AddTapCost();
		AddPlayableIf(this, cpAbility.GetPointer(), &CIlysianCaryatidCard::HasPowerFour);
		AddAbility(cpAbility.GetPointer());
	}
}

BOOL CIlysianCaryatidCard::HasPowerFour(BOOL bIncludeTricks)
{
	return ControlsPowerFourCreature(GetController());
}

//____________________________________________________________________________
//
CLoathsomeChimeraCard::CLoathsomeChimeraCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Loathsome Chimera"), CardType::Creature, CREATURE_TYPE(Chimera), nID,
		_T("2") GREEN_MANA_TEXT, Power(4), Life(1))
	, m_Escape(this)
{
	// Escape - {4}{G}, Exile three other cards from your graveyard.
	// This creature escapes with a +1/+1 counter on it.
	m_Escape.AddEscapeSpell(_T("4") GREEN_MANA_TEXT, 3);
	m_Escape.SetEscapeCounters(1);
}

//____________________________________________________________________________
//
CMossViperCard::CMossViperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Moss Viper"), CardType::Creature, CREATURE_TYPE(Snake), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);
}

//____________________________________________________________________________
//
CNessianBoarCard::CNessianBoarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nessian Boar"), CardType::Creature, CREATURE_TYPE(Boar), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(10), Life(6))
{
	// All creatures able to block this creature do so.
	GetCreatureKeyword()->AddLure(FALSE);

	// Whenever this creature becomes blocked by a creature, that creature's controller draws a card. (the blocker's
	// controller in nValue1, as Grasping Giant)
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CNessianBoarCard::SetBlockedContext));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CNessianBoarCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CNessianBoarCard::SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pCreature1, CCreatureCard* pCreature2, int n1, int n2) const
{
	CCreatureCard* pBlocker = (pCreature1 == this) ? pCreature2 : pCreature1;
	if (!pBlocker || pBlocker == this)
		return false;
	triggerContext.nValue1 = (DWORD)pBlocker->GetController();
	return true;
}

bool CNessianBoarCard::BeforeDraw(TriggeredAbility::TriggeredActionType* pAction)
{
	CPlayer* pPlayer = (CPlayer*)pAction->GetTriggerContext().nValue1;
	if (pPlayer)
		DrawCards(GetGame(), pPlayer, 1);
	return true;
}

//____________________________________________________________________________
//
CNessianHornbeetleCard::CNessianHornbeetleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nessian Hornbeetle"), CardType::Creature, CREATURE_TYPE(Insect), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// At the beginning of combat on your turn, if you control another creature with power 4 or greater, put a +1/+1
	// counter on this creature.
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CNessianHornbeetleCard::SetCombatContext,
		&CNessianHornbeetleCard::BeforeCounter);
}

bool CNessianHornbeetleCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && pCreature != this && (int)pCreature->GetPower() >= 4)
			return true;
	}
	return false;
}

bool CNessianHornbeetleCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CNessianWandererCard::CNessianWandererCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nessian Wanderer"), CardType::Creature, CREATURE_TYPE2(Satyr, Scout), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(3))
{
	// Constellation - Whenever an enchantment you control enters, look at the top three cards of your library. You may
	// reveal a land card from among them and put that card into your hand. Put the rest on the bottom of your library in
	// a random order.
	AddConstellationTrigger(this, &CNessianWandererCard::BeforeLook);
}

bool CNessianWandererCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 3, 0, 1, CCardFilter::GetFilter(_T("lands")));
	return true;
}

//____________________________________________________________________________
//
CNexusWardensCard::CNexusWardensCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nexus Wardens"), CardType::Creature, CREATURE_TYPE2(Satyr, Archer), nID,
		_T("2") GREEN_MANA_TEXT, Power(1), Life(4))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Constellation - Whenever an enchantment you control enters, you gain 2 life.
	AddConstellationTrigger(this, &CNexusWardensCard::BeforeLife);
}

bool CNexusWardensCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CNyleaKeenEyedCard::CNyleaKeenEyedCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Nylea, Keen-Eyed"), CardType::GlobalEnchantment | CardType::Legendary, nID,
		_T("3") GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_God(this, 5, _T("Nylea KE (God)"), 64160, CManaCost::Color::Green)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CNyleaKeenEyedCard::OnCardSelected))
{
	// Indestructible. As long as your devotion to green is less than five, Nylea isn't a creature. (CDevotionGodSupport)
	GetCardKeyword()->AddIndestructible(FALSE);

	{
		// Creature spells you cast cost {1} less to cast.
		counted_ptr<CConsLessManaEnchantment> cpAbility(
			::CreateObject<CConsLessManaEnchantment>(this, new CardTypeComparer(CardType::Creature, false), _T("1")));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {2}{G}: Reveal the top card of your library. If it's a creature card, put it into your hand. Otherwise, you may
		// put it into your graveyard.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("2") GREEN_MANA_TEXT));
		cpAbility->SetAbilityText(_T("Reveal the top card of your library. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNyleaKeenEyedCard::BeforeReveal));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CNyleaKeenEyedCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;

	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);
	if (pTop->GetCardType().IsCreature())
	{
		CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pTop);
		return true;
	}

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)pTop;
		entry.cpAssociatedCard = pTop;
		entry.strText.Format(_T("Put %s into your graveyard"), pTop->GetCardName(TRUE));
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.cpAssociatedCard = pTop;
		entry.strText.Format(_T("Leave %s on top of your library"), pTop->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController);
	return true;
}

void CNyleaKeenEyedCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard && pCard->GetZoneId() == ZoneId::Library)
			CMoveCardModifier(ZoneId::Library, ZoneId::Graveyard, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CNyleasForerunnerCard::CNyleasForerunnerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nylea's Forerunner"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Beast), nID,
		_T("4") GREEN_MANA_TEXT, Power(5), Life(3))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Other creatures you control have trample.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AnyCreatureComparer,
			Power(+0), Life(+0), CreatureKeyword::Trample));
	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CNyleasHuntmasterCard::CNyleasHuntmasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nylea's Huntmaster"), CardType::Creature, CREATURE_TYPE2(Centaur, Shaman), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(3))
{
	// When this creature enters, target creature you control gets +X/+0 until end of turn, where X is your devotion to
	// green.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CNyleasHuntmasterCard::BeforePump, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CNyleasHuntmasterCard::BeforePump(CAbilityAction* pAction)
{
	int nX = pAction->GetController()->GetDevotion(CManaCost::Color::Green);
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield && nX > 0)
		PumpCreature(pTarget, nX, 0);
	return false;
}

//____________________________________________________________________________
//
CNyxbloomAncientCard::CNyxbloomAncientCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nyxbloom Ancient"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Elemental), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(5))
	, m_pManaAbility1(NULL)
	, m_pManaAbility2(NULL)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// If you tap a permanent for mana, it produces three times as much of that mana instead.
	// Partial: two triggers as Heartbeat of Spring, each adding one more mana of each type produced (exact for one mana).
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<ManaTriggeredAbility> cpAbility(::CreateObject<ManaTriggeredAbility>(this));

		cpAbility->SetOptionalType(ManaTriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
		cpAbility->SetTriggerToPlayerOption(TriggerToPlayerOption::TriggerToParameter1);
		cpAbility->SetSkipStack(TRUE);
		if (i == 0)
		{
			cpAbility->SetContextFunction(ManaTriggeredAbility::ContextFunction(this, &CNyxbloomAncientCard::SetManaContext1));
			m_pManaAbility1 = cpAbility.GetPointer();
		}
		else
		{
			cpAbility->SetContextFunction(ManaTriggeredAbility::ContextFunction(this, &CNyxbloomAncientCard::SetManaContext2));
			m_pManaAbility2 = cpAbility.GetPointer();
		}
		AddAbility(cpAbility.GetPointer());
	}
}

bool CNyxbloomAncientCard::SetManaContext1(CTriggeredSpecialProdManaAbility::TriggerContextType& triggerContext,
	const CManaProductionAbilityAction* pManaAction) const
{
	return SetProduceAsTapped(m_pManaAbility1, pManaAction);
}

bool CNyxbloomAncientCard::SetManaContext2(CTriggeredSpecialProdManaAbility::TriggerContextType& triggerContext,
	const CManaProductionAbilityAction* pManaAction) const
{
	return SetProduceAsTapped(m_pManaAbility2, pManaAction);
}

//____________________________________________________________________________
//
CNyxbornColossusCard::CNyxbornColossusCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nyxborn Colossus"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Giant), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(7))
{
}

//____________________________________________________________________________
//
CNyxHeraldCard::CNyxHeraldCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nyx Herald"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Centaur, Shaman), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
{
	// At the beginning of combat on your turn, target enchanted creature or enchantment creature you control gets +1/+1
	// and gains trample until end of turn.
	CTargeting* pTargeting = AddStepTargetTrigger<CNyxHeraldCard>(this, NodeId::BeginningOfCombatStep, NULL,
		&CNyxHeraldCard::BeforePump, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new EnchantedOrEnchantmentCreatureComparer);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CNyxHeraldCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pTarget, +1, +1, CreatureKeyword::Trample);
	return false;
}

//____________________________________________________________________________
//
CPheresBandBrawlerCard::CPheresBandBrawlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pheres-Band Brawler"), CardType::Creature, CREATURE_TYPE2(Centaur, Warrior), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
{
	// When this creature enters, it fights up to one target creature you don't control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CPheresBandBrawlerCard::BeforeFight, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CPheresBandBrawlerCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield && GetZoneId() == ZoneId::Battlefield)
		Fight(this, pTarget);
	return false;
}

//____________________________________________________________________________
//
CRenataCalledToTheHuntCard::CRenataCalledToTheHuntCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Renata, Called to the Hunt"), CardType::Creature | CardType::GlobalEnchantment | CardType::Legendary,
		CREATURE_TYPE(Demigod), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(0), Life(3))
	, m_Devotion(this, CManaCost::Color::Green, TRUE, FALSE)
{
	// Renata's power is equal to your devotion to green. (CDevotionStatSupport)

	// Each other creature you control enters with an additional +1/+1 counter on it. (as Grumgully, the Generous)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRenataCalledToTheHuntCard::SetEnterContext));
	AddAbility(cpAbility.GetPointer());
}

bool CRenataCalledToTheHuntCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard && pCard != this && pCard->GetCardType().IsCreature())
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
CSetessanChampionCard::CSetessanChampionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Setessan Champion"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") GREEN_MANA_TEXT, Power(1), Life(3))
{
	// Constellation - Whenever an enchantment you control enters, put a +1/+1 counter on this creature and draw a card.
	AddConstellationTrigger(this, &CSetessanChampionCard::BeforeCounter);
}

bool CSetessanChampionCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSetessanPetitionerCard::CSetessanPetitionerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Setessan Petitioner"), CardType::Creature, CREATURE_TYPE2(Human, Druid), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, you gain life equal to your devotion to green.
	AddEnterTrigger(this, &CSetessanPetitionerCard::BeforeLife);
}

bool CSetessanPetitionerCard::BeforeLife(CAbilityAction* pAction)
{
	int nX = pAction->GetController()->GetDevotion(CManaCost::Color::Green);
	if (nX > 0)
		GainLife(this, pAction->GetController(), nX);
	return true;
}

//____________________________________________________________________________
//
CSetessanSkirmisherCard::CSetessanSkirmisherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Setessan Skirmisher"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(1))
{
	// Constellation - Whenever an enchantment you control enters, this creature gets +1/+1 until end of turn.
	AddConstellationTrigger(this, &CSetessanSkirmisherCard::BeforePump);
}

bool CSetessanSkirmisherCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +1, +1);
	return true;
}

//____________________________________________________________________________
//
CSkolaGrovedancerCard::CSkolaGrovedancerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skola Grovedancer"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Satyr, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	{
		// Whenever a land card is put into your graveyard from anywhere, you gain 1 life.
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Graveyard));

		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("lands")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSkolaGrovedancerCard::BeforeLife));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {2}{G}: Mill a card.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("2") GREEN_MANA_TEXT));
		cpAbility->SetAbilityText(_T("Mill a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSkolaGrovedancerCard::BeforeMill));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSkolaGrovedancerCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

bool CSkolaGrovedancerCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTreeshakerChimeraCard::CTreeshakerChimeraCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Treeshaker Chimera"), CardType::Creature, CREATURE_TYPE(Chimera), nID,
		_T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(8), Life(5))
{
	// All creatures able to block this creature do so.
	GetCreatureKeyword()->AddLure(FALSE);

	// When this creature dies, draw three cards.
	AddDiesTrigger(this, &CTreeshakerChimeraCard::BeforeDraw);
}

bool CTreeshakerChimeraCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CVoraciousTyphonCard::CVoraciousTyphonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Voracious Typhon"), CardType::Creature, CREATURE_TYPE2(Snake, Beast), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
	, m_Escape(this)
{
	// Escape - {5}{G}{G}, Exile four other cards from your graveyard.
	// This creature escapes with three +1/+1 counters on it.
	m_Escape.AddEscapeSpell(_T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT, 4);
	m_Escape.SetEscapeCounters(3);
}

//____________________________________________________________________________
//
#define SATYR_A_TOKEN_NAME				_T("Satyr (A)")
#define SATYR_A_TOKEN_ID				55160

// "Whenever you cast your first spell during each opponent's turn" (Arena Trickster, Dreamstalker Manticore): the turn of
// the last spell that triggered is kept in nTurn
static bool IsFirstSpellInOpponentsTurn(CGame* pGame, CPlayer* pController, int& nTurn)
{
	if (pGame->GetActivePlayer() == pController)
		return false;
	if (nTurn == pGame->GetGameTurnNumber())
		return false;
	nTurn = pGame->GetGameTurnNumber();
	return true;
}

// "Whenever you cast a spell that targets this creature, creatures you control get +1/+0 until end of turn"
// (Hero of the Pride, Heroes of the Revel, Hero of the Games)
template <class T>
static void AddHeroicPumpTrigger(T* pCard,
	bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, CCard*, CPlayer*) const, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
						   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, TRUE, FALSE));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(pCard));
	cpAbility->SetContextFunction(typename TriggeredAbility::ContextFunction(pCard, context));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CAnaxHardenedInTheForgeCard::CAnaxHardenedInTheForgeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Anax, Hardened in the Forge"), CardType::Creature | CardType::GlobalEnchantment | CardType::Legendary,
		CREATURE_TYPE(Demigod), nID,
		_T("1") RED_MANA_TEXT RED_MANA_TEXT, Power(0), Life(3))
	, m_Devotion(this, CManaCost::Color::Red, TRUE, FALSE)
{
	// Anax's power is equal to your devotion to red. (CDevotionStatSupport)

	// Whenever Anax or another nontoken creature you control dies, create a 1/1 red Satyr creature token with "This token
	// can't block." If the creature had power 4 or greater, create two of those tokens instead. (the number in nValue1)
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAnaxHardenedInTheForgeCard::SetDiesContext));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CAnaxHardenedInTheForgeCard::BeforeSatyrs));
	AddAbility(cpAbility.GetPointer());
}

bool CAnaxHardenedInTheForgeCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || !pCard->GetCardType().IsCreature())
		return false;
	if (pCard != this && CardTypeComparer(CardType::Token, false)(pCard))
		return false;
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	triggerContext.nValue1 = (pCreature && (int)pCreature->GetLastKnownPower() >= 4) ? 2 : 1;
	return true;
}

bool CAnaxHardenedInTheForgeCard::BeforeSatyrs(TriggeredAbility::TriggeredActionType* pAction)
{
	int nCount = (int)pAction->GetTriggerContext().nValue1;
	CTokenCreationModifier(GetGame(), SATYR_A_TOKEN_NAME, SATYR_A_TOKEN_ID, nCount).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CArenaTricksterCard::CArenaTricksterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Arena Trickster"), CardType::Creature, CREATURE_TYPE2(Human, Shaman), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(3))
	, m_nTurn(-1)
{
	// Whenever you cast your first spell during each opponent's turn, put a +1/+1 counter on this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CArenaTricksterCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CArenaTricksterCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CArenaTricksterCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return IsFirstSpellInOpponentsTurn(GetGame(), GetController(), m_nTurn);
}

bool CArenaTricksterCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CBloodAspirantCard::CBloodAspirantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blood Aspirant"), CardType::Creature, CREATURE_TYPE2(Satyr, Berserker), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(1))
	, m_SacrificeFilter(_T("a creature or enchantment"), _T("creatures or enchantments"),
		new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false))
{
	{
		// Whenever you sacrifice a permanent, put a +1/+1 counter on this creature.
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBloodAspirantCard::SetSacrificeContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBloodAspirantCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {1}{R}, {T}, Sacrifice a creature or enchantment: This creature deals 1 damage to target creature. That creature
		// can't block this turn.
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this,
				_T("1") RED_MANA_TEXT,
				new AnyCreatureComparer, FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBloodAspirantCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CBloodAspirantCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this && moveType == MoveType::Sacrifice;
}

bool CBloodAspirantCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

bool CBloodAspirantCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	DealDamageToCreature(this, pTarget, 1);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pTarget);
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		pCreature->GetCreatureKeyword()->AddCantBlock(TRUE);
	return false;
}

//____________________________________________________________________________
//
CCarelessCelebrantCard::CCarelessCelebrantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Careless Celebrant"), CardType::Creature, CREATURE_TYPE2(Satyr, Shaman), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1))
{
	// When this creature dies, it deals 2 damage to target creature or planeswalker an opponent controls.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CCarelessCelebrantCard::BeforeDamage, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CCarelessCelebrantCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreatureOrPlaneswalker(this, pTarget, 2);
	return false;
}

//____________________________________________________________________________
//
CDreamshaperShamanCard::CDreamshaperShamanCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dreamshaper Shaman"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Minotaur, Shaman), nID,
		_T("5") RED_MANA_TEXT, Power(5), Life(4))
	, m_NonlandFilter(_T("a nonland permanent"), _T("nonland permanents"),
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)))
{
	// At the beginning of your end step, you may pay {2}{R} and sacrifice a nonland permanent. If you do, reveal cards from
	// the top of your library until you reveal a nonland permanent card. Put that card onto the battlefield and the rest
	// on the bottom of your library in a random order.
	// Partial: the rest go to the bottom in the order they were revealed.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("2") RED_MANA_TEXT);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDreamshaperShamanCard::BeforeSacrifice));
	AddAbility(cpAbility.GetPointer());
}

bool CDreamshaperShamanCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = m_NonlandFilter.CountIncluded(pBattlefield->GetCardContainer());
	if (nBefore == 0)
		return true;
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, &m_NonlandFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	if (m_NonlandFilter.CountIncluded(pBattlefield->GetCardContainer()) >= nBefore)
		return true;

	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	CCountedCardContainer revealed;
	CCard* pFound = NULL;
	for (int i = pLibrary->GetSize() - 1; i >= 0; --i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		if (!CardTypeComparer(CardType::_Land, false)(pCard) &&
			!CardTypeComparer(CardType::Instant | CardType::Sorcery, false)(pCard))
		{
			pFound = pCard;
			break;
		}
		revealed.AddCard(pCard, CardPlacement::Top);
	}
	if (pFound)
		CMoveCardModifier(ZoneId::Library, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pFound);
	if (revealed.GetSize() > 0)
		pLibrary->ReorderCards(revealed, CardPlacement::Bottom);
	return true;
}

//____________________________________________________________________________
//
CDreamstalkerManticoreCard::CDreamstalkerManticoreCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dreamstalker Manticore"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Manticore), nID,
		_T("2") RED_MANA_TEXT, Power(4), Life(2))
	, m_nTurn(-1)
{
	// Whenever you cast your first spell during each opponent's turn, this creature deals 1 damage to any target.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDreamstalkerManticoreCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDreamstalkerManticoreCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CDreamstalkerManticoreCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return IsFirstSpellInOpponentsTurn(GetGame(), GetController(), m_nTurn);
}

bool CDreamstalkerManticoreCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 1);
	return false;
}

//____________________________________________________________________________
//
CFlummoxedCyclopsCard::CFlummoxedCyclopsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Flummoxed Cyclops"), CardType::Creature, CREATURE_TYPE(Cyclops), nID,
		_T("3") RED_MANA_TEXT, Power(4), Life(4))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Whenever two or more creatures your opponents control attack, this creature can't block this combat.
	// (a trigger without the stack for each attacking creature, whose context does the effect)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetSkipStack(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFlummoxedCyclopsCard::SetAttackContext));
	AddAbility(cpAbility.GetPointer());
}

bool CFlummoxedCyclopsCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pCreature, AttackSubject attackSubject) const
{
	if (!pCreature || pCreature->GetController() == GetController() || GetZoneId() != ZoneId::Battlefield)
		return false;
	if (CountAttackingCreatures(GetGame(), pCreature->GetController()) >= 2)
		const_cast<CFlummoxedCyclopsCard*>(this)->GetCreatureKeyword()->AddCantBlock(TRUE);
	return false;
}

//____________________________________________________________________________
//
CHeroesOfTheRevelCard::CHeroesOfTheRevelCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Heroes of the Revel"), CardType::Creature, CREATURE_TYPE2(Satyr, Soldier), nID,
		_T("4") RED_MANA_TEXT, Power(4), Life(4))
{
	// When this creature enters, create a 1/1 red Satyr creature token with "This token can't block."
	AddEnterTrigger(this, &CHeroesOfTheRevelCard::BeforeSatyr);

	// Whenever you cast a spell that targets this creature, creatures you control get +1/+0 until end of turn.
	AddHeroicPumpTrigger(this, &CHeroesOfTheRevelCard::SetTargetedContext, &CHeroesOfTheRevelCard::BeforePump);
}

bool CHeroesOfTheRevelCard::BeforeSatyr(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), SATYR_A_TOKEN_NAME, SATYR_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CHeroesOfTheRevelCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const
{
	return IsYourSpellOnTop(GetGame(), pPlayer, GetController()) == TRUE;
}

bool CHeroesOfTheRevelCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), +1, 0);
	return true;
}

//____________________________________________________________________________
//
CHeroOfTheGamesCard::CHeroOfTheGamesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hero of the Games"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(2))
{
	// Whenever you cast a spell that targets this creature, creatures you control get +1/+0 until end of turn.
	AddHeroicPumpTrigger(this, &CHeroOfTheGamesCard::SetTargetedContext, &CHeroOfTheGamesCard::BeforePump);
}

bool CHeroOfTheGamesCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const
{
	return IsYourSpellOnTop(GetGame(), pPlayer, GetController()) == TRUE;
}

bool CHeroOfTheGamesCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), +1, 0);
	return true;
}

//____________________________________________________________________________
//
CIncendiaryOracleCard::CIncendiaryOracleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Incendiary Oracle"), CardType::Creature, CREATURE_TYPE2(Human, Shaman), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// {1}{R}: This creature gets +1/+0 until end of turn.
	AddPumpAbility(this, _T("1") RED_MANA_TEXT, _T("This creature gets +1/+0 until end of turn. Activates"),
		&CIncendiaryOracleCard::BeforePump);

	// If a creature dealt damage by this creature this turn would die, exile it instead.
	// (a trigger without the stack whose context gives the damaged creature GraveyardToExile until end of turn, as
	// Necrotic Wound)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::CreatureEventCallback, &CWhenSelfDamageDealt::SetCreatureEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetSkipStack(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CIncendiaryOracleCard::SetDamageContext));
	AddAbility(cpAbility.GetPointer());
}

bool CIncendiaryOracleCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +1, 0);
	return true;
}

bool CIncendiaryOracleCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pCreature, Damage damage) const
{
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
	{
		CReplacementKeywordModifier pModifier;
		pModifier.GetModifier().SetOneTurnOnly(TRUE);
		pModifier.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
		pModifier.ApplyTo(pCreature);
	}
	return false;
}

//____________________________________________________________________________
//
CIrreverentRevelersCard::CIrreverentRevelersCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Irreverent Revelers"), CardType::Creature, CREATURE_TYPE(Satyr), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, choose one -
	// * Destroy target artifact.
	// * This creature gains haste until end of turn.
	// Partial: with a target artifact the first mode, without a target the second (as Voracious Hydra).
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CIrreverentRevelersCard::BeforeMode, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	pTargeting->SetSubjectCount(0, 1);
}

bool CIrreverentRevelersCard::BeforeMode(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget)
	{
		if (pTarget->GetZoneId() == ZoneId::Battlefield)
			DestroyPermanent(pTarget, pAction->GetController());
	}
	else if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 0, 0, CreatureKeyword::Haste);
	return false;
}

//____________________________________________________________________________
//
CNyxbornBruteCard::CNyxbornBruteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nyxborn Brute"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Cyclops), nID,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT, Power(7), Life(3))
{
}

//____________________________________________________________________________
//
COreadOfMountainsBlazeCard::COreadOfMountainsBlazeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Oread of Mountain's Blaze"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Nymph), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(3))
{
	// {2}{R}, Discard a card: Draw a card.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("2") RED_MANA_TEXT, 1));
	cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
COxOfAgonasCard::COxOfAgonasCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ox of Agonas"), CardType::Creature, CREATURE_TYPE(Ox), nID,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(2))
	, m_Escape(this)
{
	// When this creature enters, discard your hand, then draw three cards.
	AddEnterTrigger(this, &COxOfAgonasCard::BeforeDiscard);

	// Escape - {R}{R}, Exile eight other cards from your graveyard.
	// This creature escapes with a +1/+1 counter on it.
	m_Escape.AddEscapeSpell(RED_MANA_TEXT RED_MANA_TEXT, 8);
	m_Escape.SetEscapeCounters(1);
}

bool COxOfAgonasCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	CCountedCardContainer cards;
	for (int i = 0; i < pHand->GetSize(); ++i)
		cards.AddCard(pHand->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Hand)
			CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pController).ApplyTo(cards.GetAt(i));
	DrawCards(GetGame(), pController, 3);
	return true;
}

//____________________________________________________________________________
//
CPhoenixOfAshCard::CPhoenixOfAshCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Phoenix of Ash"), CardType::Creature, CREATURE_TYPE(Phoenix), nID,
		_T("1") RED_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
	, m_Escape(this)
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// {2}{R}: This creature gets +2/+0 until end of turn.
	AddPumpAbility(this, _T("2") RED_MANA_TEXT, _T("This creature gets +2/+0 until end of turn. Activates"),
		&CPhoenixOfAshCard::BeforePump);

	// Escape - {2}{R}{R}, Exile three other cards from your graveyard.
	// This creature escapes with a +1/+1 counter on it.
	m_Escape.AddEscapeSpell(_T("2") RED_MANA_TEXT RED_MANA_TEXT, 3);
	m_Escape.SetEscapeCounters(1);
}

bool CPhoenixOfAshCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +2, 0);
	return true;
}

//____________________________________________________________________________
//
CPurphorosBronzeBloodedCard::CPurphorosBronzeBloodedCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Purphoros, Bronze-Blooded"), CardType::GlobalEnchantment | CardType::Legendary, nID,
		_T("4") RED_MANA_TEXT, AbilityType::Enchantment)
	, m_God(this, 5, _T("Purphoros BB (God)"), 64162, CManaCost::Color::Red)
	, m_PutFilter(_T("a red creature card or an artifact creature card"), _T("red creature cards or artifact creature cards"),
		new OrCardComparer(
			new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new CardTypeComparer(CardType::Red, false)),
			new CardTypeComparer(CardType::_ArtifactCreature, true)))
{
	// Indestructible. As long as your devotion to red is less than five, Purphoros isn't a creature. (CDevotionGodSupport)
	GetCardKeyword()->AddIndestructible(FALSE);

	{
		// Other creatures you control have haste.
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AnyCreatureComparer,
				Power(+0), Life(+0), CreatureKeyword::Haste));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {2}{R}: You may put a red creature card or an artifact creature card from your hand onto the battlefield.
		// Sacrifice it at the beginning of the next end step.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("2") RED_MANA_TEXT));
		cpAbility->SetAbilityText(_T("Put a red creature card or an artifact creature card from your hand onto the battlefield. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPurphorosBronzeBloodedCard::BeforePut));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CPurphorosBronzeBloodedCard::BeforePut(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);

	// The candidates in hand, to know which one was put onto the battlefield (as Vivien's Invocation)
	CCountedCardContainer candidates;
	for (int i = 0; i < pHand->GetSize(); ++i)
		if (m_PutFilter.IsCardIncluded(pHand->GetAt(i)))
			candidates.AddCard(pHand->GetAt(i), CardPlacement::Top);
	if (candidates.GetSize() == 0)
		return true;

	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 1, &m_PutFilter, ZoneId::Battlefield, MoveType::Others);

	CCountedCardContainer subjects;
	for (int i = 0; i < candidates.GetSize(); ++i)
		if (candidates.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			subjects.AddCard(candidates.GetAt(i), CardPlacement::Top);
	if (subjects.GetSize() > 0)
		CContainerEffectModifier(GetGame(), _T("End Step Sacrifice Effect"), 61058, &subjects).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CSkophosMazeWardenCard::CSkophosMazeWardenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skophos Maze-Warden"), CardType::Creature, CREATURE_TYPE2(Minotaur, Warrior), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(4))
{
	// {1}: This creature gets +1/-1 until end of turn.
	AddPumpAbility(this, _T("1"), _T("This creature gets +1/-1 until end of turn. Activates"), &CSkophosMazeWardenCard::BeforePump);

	// Whenever another creature becomes the target of an ability of a land you control named Labyrinth of Skophos, you may
	// have this creature fight that creature.
	// Not implemented: the engine doesn't know the source of a targeting ability.
}

bool CSkophosMazeWardenCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +1, -1);
	return true;
}

//____________________________________________________________________________
//
CSkophosWarleaderCard::CSkophosWarleaderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skophos Warleader"), CardType::Creature, CREATURE_TYPE2(Minotaur, Warrior), nID,
		_T("4") RED_MANA_TEXT, Power(4), Life(5))
	, m_SacrificeFilter(_T("another creature or an enchantment"), _T("other creatures or enchantments"),
		new OrCardComparer(
			new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new NegateCardComparer(new SpecificCardComparer(this))),
			new CardTypeComparer(CardType::_Enchantment, false)))
{
	// {R}, Sacrifice another creature or an enchantment: This creature gets +1/+0 and gains menace until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			RED_MANA_TEXT));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpAbility->SetAbilityText(_T("This creature gets +1/+0 and gains menace until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSkophosWarleaderCard::BeforePump));
	cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
	AddAbility(cpAbility.GetPointer());
}

bool CSkophosWarleaderCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +1, 0, CreatureKeyword::CantBeBlockedBy1);
	return true;
}

//____________________________________________________________________________
//
CStampedeRiderCard::CStampedeRiderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stampede Rider"), CardType::Creature, CREATURE_TYPE(Satyr), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// At the beginning of each combat, if you control a creature with power 4 or greater, this creature gets +1/+1 until
	// end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::BeginningOfCombatStep));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CStampedeRiderCard::SetCombatContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStampedeRiderCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CStampedeRiderCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return ControlsPowerFourCreature(GetController()) == TRUE;
}

bool CStampedeRiderCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +1, +1);
	return true;
}

//____________________________________________________________________________
//
CTectonicGiantCard::CTectonicGiantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tectonic Giant"), CardType::Creature, CREATURE_TYPE2(Elemental, Giant), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(3), Life(4))
{
	// Whenever this creature attacks or becomes the target of a spell an opponent controls, choose one -
	// * This creature deals 3 damage to each opponent.
	// * Exile the top two cards of your library. Choose one of them. Until the end of your next turn, you may play that card.
	// Partial: only the first mode (the engine can't play exiled cards).
	AddSelfAttackTrigger(this, &CTectonicGiantCard::BeforeDamage);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
						   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, TRUE, FALSE));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTectonicGiantCard::SetTargetedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTectonicGiantCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CTectonicGiantCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const
{
	const CStackAbilityAction* pTop = GetGame()->GetStack().GetTopAction();
	return pTop && pTop->IsSpell() && pPlayer && pPlayer != GetController();
}

bool CTectonicGiantCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CTerrorOfMountVelusCard::CTerrorOfMountVelusCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Terror of Mount Velus"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("5") RED_MANA_TEXT RED_MANA_TEXT, Power(5), Life(5))
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// When this creature enters, creatures you control gain double strike until end of turn.
	AddEnterTrigger(this, &CTerrorOfMountVelusCard::BeforeDoubleStrike);
}

bool CTerrorOfMountVelusCard::BeforeDoubleStrike(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 0, 0, CreatureKeyword::DoubleStrike);
	return true;
}

//____________________________________________________________________________
//
CUnderworldRageHoundCard::CUnderworldRageHoundCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Underworld Rage-Hound"), CardType::Creature, CREATURE_TYPE2(Elemental, Dog), nID,
		_T("1") RED_MANA_TEXT, Power(3), Life(1))
	, m_Escape(this)
{
	// This creature attacks each combat if able.
	GetCreatureKeyword()->AddMustAttackEachCombat(FALSE);

	// Escape - {3}{R}, Exile three other cards from your graveyard.
	// This creature escapes with a +1/+1 counter on it.
	m_Escape.AddEscapeSpell(_T("3") RED_MANA_TEXT, 3);
	m_Escape.SetEscapeCounters(1);
}

//____________________________________________________________________________
//
#define GOAT_A_TOKEN_NAME				_T("Goat (A)")
#define GOAT_A_TOKEN_ID					55163
#define ZOMBIE_P_TOKEN_NAME_THB			_T("Zombie (P)")
#define ZOMBIE_P_TOKEN_ID_THB			55009

// Searches the library for up to N cards and puts them into the graveyard, then shuffles (as SearchToHand)
static void SearchToGraveyard(CGame* pGame, CPlayer* pPlayer, int nMax, const CCardFilter* pFilter)
{
	CCountedCardContainer cards;
	CZoneModifier pModifier = CZoneModifier(pGame, ZoneId::Library, SpecialNumber::All,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer, &cards);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(nMax),
		CZoneModifier::RoleType::PrimaryPlayer,
		CZoneModifier::RoleType::AllPlayers,
		pFilter,
		ZoneId::Graveyard,
		CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top,
		MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pPlayer);
	pPlayer->GetZoneById(ZoneId::Library)->Shuffle();
}

// Each opponent of pPlayer sacrifices a permanent of their choice that passes the filter
static void EachOpponentSacrifices(CGame* pGame, CPlayer* pPlayer, const CCardFilter* pFilter)
{
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = pGame->GetPlayer(ip);
		if (pOpponent == pPlayer)
			continue;
		if (pFilter->CountIncluded(pOpponent->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0)
			ChooseAndMove(pGame, pOpponent, ZoneId::Battlefield, 1, 1, pFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	}
}

//____________________________________________________________________________
//
CAphemiaTheCacophonyCard::CAphemiaTheCacophonyCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Aphemia, the Cacophony"), CardType::Creature | CardType::GlobalEnchantment | CardType::Legendary,
		CREATURE_TYPE(Harpy), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1))
	, m_EnchantmentFilter(_T("an enchantment card"), _T("enchantment cards"), new CardTypeComparer(CardType::_Enchantment, false))
{
	// At the beginning of your end step, you may exile an enchantment card from your graveyard. If you do, create a 2/2
	// black Zombie creature token.
	AddStepTrigger<CAphemiaTheCacophonyCard>(this, NodeId::EndStep, false, NULL, &CAphemiaTheCacophonyCard::BeforeExile);
}

bool CAphemiaTheCacophonyCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	int nBefore = m_EnchantmentFilter.CountIncluded(pGraveyard->GetCardContainer());
	if (nBefore == 0)
		return true;
	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, &m_EnchantmentFilter, ZoneId::Exile, MoveType::Others);
	if (m_EnchantmentFilter.CountIncluded(pGraveyard->GetCardContainer()) < nBefore)
		CTokenCreationModifier(GetGame(), ZOMBIE_P_TOKEN_NAME_THB, ZOMBIE_P_TOKEN_ID_THB, 1).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CBlightBreathCatoblepasCard::CBlightBreathCatoblepasCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blight-Breath Catoblepas"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, target creature an opponent controls gets -X/-X until end of turn, where X is your
	// devotion to black.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CBlightBreathCatoblepasCard::BeforeShrink, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CBlightBreathCatoblepasCard::BeforeShrink(CAbilityAction* pAction)
{
	int nX = pAction->GetController()->GetDevotion(CManaCost::Color::Black);
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield && nX > 0)
		PumpCreature(pTarget, -nX, -nX);
	return false;
}

//____________________________________________________________________________
//
CDemonOfLoathingCard::CDemonOfLoathingCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Demon of Loathing"), CardType::Creature, CREATURE_TYPE(Demon), nID,
		_T("5") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(7), Life(7))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever this creature deals combat damage to a player, that player sacrifices a creature of their choice.
	// (the player in nValue1)
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDemonOfLoathingCard::SetDamageContext));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CDemonOfLoathingCard::BeforeSacrifice));
	AddAbility(cpAbility.GetPointer());
}

bool CDemonOfLoathingCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	triggerContext.nValue1 = (DWORD)pPlayer;
	return pPlayer != NULL;
}

bool CDemonOfLoathingCard::BeforeSacrifice(TriggeredAbility::TriggeredActionType* pAction)
{
	CPlayer* pPlayer = (CPlayer*)pAction->GetTriggerContext().nValue1;
	if (pPlayer && CCardFilter::GetFilter(_T("creatures"))->CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, 1, 1, CCardFilter::GetFilter(_T("creatures")), ZoneId::Graveyard, MoveType::Sacrifice);
	return true;
}

//____________________________________________________________________________
//
CDiscordantPiperCard::CDiscordantPiperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Discordant Piper"), CardType::Creature, CREATURE_TYPE2(Zombie, Satyr), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1))
{
	// When this creature dies, create a 0/1 white Goat creature token.
	AddDiesTrigger(this, &CDiscordantPiperCard::BeforeGoat);
}

bool CDiscordantPiperCard::BeforeGoat(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), GOAT_A_TOKEN_NAME, GOAT_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CEnemyOfEnlightenmentCard::CEnemyOfEnlightenmentCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Enemy of Enlightenment"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Demon), nID,
		_T("5") BLACK_MANA_TEXT, Power(5), Life(5))
{
	{
		// This creature gets -1/-1 for each card in your opponents' hands. (as Nyxathid)
		counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
			::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this,
				ZoneId::Hand,
				new TrueCardComparer));
		cpAbility->GetSurveyCardFilter().AddComparer(new NegateCardComparer(new CardOwnerComparer(this)));
		cpAbility->SetListenToAllPlayersZones();
		cpAbility->SetPowerMultiplier(Power(-1));
		cpAbility->SetToughnessMultiplier(Life(-1));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your upkeep, each player discards a card.
	AddStepTrigger<CEnemyOfEnlightenmentCard>(this, NodeId::UpkeepStep, false, NULL, &CEnemyOfEnlightenmentCard::BeforeDiscard);
}

bool CEnemyOfEnlightenmentCard::BeforeDiscard(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		DiscardCards(GetGame(), GetGame()->GetPlayer(ip), 1);
	return true;
}

//____________________________________________________________________________
//
CErebosBleakHeartedCard::CErebosBleakHeartedCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Erebos, Bleak-Hearted"), CardType::GlobalEnchantment | CardType::Legendary, nID,
		_T("3") BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_God(this, 5, _T("Erebos BH (God)"), 64163, CManaCost::Color::Black)
	, m_SacrificeFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Indestructible. As long as your devotion to black is less than five, Erebos isn't a creature. (CDevotionGodSupport)
	GetCardKeyword()->AddIndestructible(FALSE);

	{
		// Whenever another creature you control dies, you may pay 2 life. If you do, draw a card.
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CErebosBleakHeartedCard::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CErebosBleakHeartedCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {1}{B}, Sacrifice another creature: Target creature gets -2/-1 until end of turn.
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this,
				_T("1") BLACK_MANA_TEXT,
				new AnyCreatureComparer, FALSE));
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CErebosBleakHeartedCard::BeforeShrink));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CErebosBleakHeartedCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard != this && pCard->GetCardType().IsCreature();
}

bool CErebosBleakHeartedCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (pController->GetLife() < Life(2))
		return true;
	LoseLife(this, pController, 2);
	DrawCards(GetGame(), pController, 1);
	return true;
}

bool CErebosBleakHeartedCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pTarget, -2, -1);
	return false;
}

//____________________________________________________________________________
//
CGravebreakerLamiaCard::CGravebreakerLamiaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gravebreaker Lamia"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Snake, Lamia), nID,
		_T("4") BLACK_MANA_TEXT, Power(4), Life(4))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// When this creature enters, search your library for a card, put it into your graveyard, then shuffle.
	AddEnterTrigger(this, &CGravebreakerLamiaCard::BeforeSearch);

	// Spells you cast from your graveyard cost {1} less to cast.
	counted_ptr<CConsLessManaEnchantment> cpAbility(
		::CreateObject<CConsLessManaEnchantment>(this, new InGraveyardComparer, _T("1")));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

bool CGravebreakerLamiaCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToGraveyard(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CGrimPhysicianCard::CGrimPhysicianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Grim Physician"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// When this creature dies, target creature an opponent controls gets -1/-1 until end of turn.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CGrimPhysicianCard::BeforeShrink, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CGrimPhysicianCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pTarget, -1, -1);
	return false;
}

//____________________________________________________________________________
//
CLampadOfDeathsVigilCard::CLampadOfDeathsVigilCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lampad of Death's Vigil"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Nymph), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(3))
{
	// {1}, Sacrifice a creature: Each opponent loses 1 life and you gain 1 life.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("1")));
	cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetAbilityText(_T("Each opponent loses 1 life and you gain 1 life. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLampadOfDeathsVigilCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CLampadOfDeathsVigilCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 1, TRUE);
	return true;
}

//____________________________________________________________________________
//
CMindwrackHarpyCard::CMindwrackHarpyCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Mindwrack Harpy"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Harpy), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(2))
{
	// At the beginning of combat on your turn, each player mills three cards.
	AddStepTrigger<CMindwrackHarpyCard>(this, NodeId::BeginningOfCombatStep, false, NULL, &CMindwrackHarpyCard::BeforeMill);
}

bool CMindwrackHarpyCard::BeforeMill(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		Mill(GetGame()->GetPlayer(ip), 3);
	return true;
}

//____________________________________________________________________________
//
CMireTritonCard::CMireTritonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mire Triton"), CardType::Creature, CREATURE_TYPE2(Zombie, Merfolk), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// When this creature enters, mill two cards and you gain 2 life.
	AddEnterTrigger(this, &CMireTritonCard::BeforeMill);
}

bool CMireTritonCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 2);
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CNightmareShepherdCard::CNightmareShepherdCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Nightmare Shepherd"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Demon), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
{
	// Whenever another nontoken creature you control dies, you may exile it. If you do, create a token that's a copy of
	// that creature, except it's 1/1 and it's a Nightmare in addition to its other types. (the creature in nValue1)
	// Partial: the token isn't a Nightmare, and its base 1/1 isn't a copiable value.
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CNightmareShepherdCard::SetDiesContext));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CNightmareShepherdCard::BeforeCopy));
	AddAbility(cpAbility.GetPointer());
}

bool CNightmareShepherdCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard == this || !pCard->GetCardType().IsCreature() || CardTypeComparer(CardType::Token, false)(pCard))
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CNightmareShepherdCard::BeforeCopy(TriggeredAbility::TriggeredActionType* pAction)
{
	CCard* pCard = (CCard*)pAction->GetTriggerContext().nValue1;
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return true;

	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Exile)
		return true;

	CCountedCardContainer tokens;
	CCardCopyModifier(GetGame(), this, NULL, NULL, &tokens).ApplyTo(pCard);
	for (int i = 0; i < tokens.GetSize(); ++i)
		SetBasePowerToughness(tokens.GetAt(i), 1, 1, FALSE);
	return true;
}

//____________________________________________________________________________
//
CNyxbornMarauderCard::CNyxbornMarauderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nyxborn Marauder"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Minotaur), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(3))
{
}

//____________________________________________________________________________
//
CPharikasSpawnCard::CPharikasSpawnCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pharika's Spawn"), CardType::Creature, CREATURE_TYPE(Gorgon), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(4))
	, m_Escape(this)
	, m_NonGorgonFilter(_T("a non-Gorgon creature"), _T("non-Gorgon creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Gorgon), false))))
{
	// Escape - {5}{B}, Exile three other cards from your graveyard.
	// This creature escapes with two +1/+1 counters on it. When it enters this way, each opponent sacrifices a non-Gorgon
	// creature of their choice.
	m_Escape.AddEscapeSpell(_T("5") BLACK_MANA_TEXT, 3);
	m_Escape.SetEscapeCounters(2);
	AddEnterIfTrigger(this, &CPharikasSpawnCard::SetEscapedContext, &CPharikasSpawnCard::BeforeSacrifice);
}

bool CPharikasSpawnCard::SetEscapedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return m_Escape.IsEscaped() == TRUE;
}

bool CPharikasSpawnCard::BeforeSacrifice(CAbilityAction* pAction)
{
	EachOpponentSacrifices(GetGame(), pAction->GetController(), &m_NonGorgonFilter);
	return true;
}

//____________________________________________________________________________
//
CRageScarredBerserkerCard::CRageScarredBerserkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rage-Scarred Berserker"), CardType::Creature, CREATURE_TYPE2(Minotaur, Berserker), nID,
		_T("4") BLACK_MANA_TEXT, Power(5), Life(4))
{
	// When this creature enters, target creature you control gets +1/+0 and gains indestructible until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CRageScarredBerserkerCard::BeforePump, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CRageScarredBerserkerCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
	{
		PumpCreature(pTarget, +1, 0);
		pTarget->GetCardKeyword()->AddIndestructible(TRUE);
	}
	return false;
}

//____________________________________________________________________________
//
CScavengingHarpyCard::CScavengingHarpyCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Scavenging Harpy"), CardType::Creature, CREATURE_TYPE(Harpy), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(1))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CScavengingHarpyCard::OnCardSelected))
{
	// When this creature enters, exile target card from an opponent's graveyard.
	// Partial: the card is chosen on resolution (it isn't a target), as Leonin of the Lost Pride.
	AddEnterTrigger(this, &CScavengingHarpyCard::BeforeChoose);
}

bool CScavengingHarpyCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pAction->GetController())
			continue;
		CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
		{
			CCard* pCard = pGraveyard->GetAt(i);
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Exile %s"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CScavengingHarpyCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CSoulreaperOfMogisCard::CSoulreaperOfMogisCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Soulreaper of Mogis"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Minotaur, Shaman), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
{
	// {2}{B}, Sacrifice a creature: Draw a card.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("2") BLACK_MANA_TEXT, 1));
	cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CTempleThiefCard::CTempleThiefCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Temple Thief"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
	, m_BlockerFilter(_T("a creature that isn't enchanted or an enchantment"), _T("creatures that aren't enchanted or enchantments"),
		new NegateCardComparer(new EnchantedOrEnchantmentCreatureComparer))
{
	// This creature can't be blocked by enchanted creatures or enchantment creatures. (the filter has the creatures that
	// can block it)
	GetCreatureKeyword()->AddUnblockable(FALSE, &m_BlockerFilter);
}

//____________________________________________________________________________
//
CTymaretChosenFromDeathCard::CTymaretChosenFromDeathCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tymaret, Chosen from Death"), CardType::Creature | CardType::GlobalEnchantment | CardType::Legendary,
		CREATURE_TYPE(Demigod), nID,
		BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(0))
	, m_Devotion(this, CManaCost::Color::Black, FALSE, TRUE)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTymaretChosenFromDeathCard::OnCardSelected))
{
	// Tymaret's toughness is equal to your devotion to black. (CDevotionStatSupport)

	// {1}{B}: Exile up to two target cards from graveyards. You gain 1 life for each creature card exiled this way.
	// Partial: the cards are chosen on resolution (they aren't targets).
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("1") BLACK_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Exile up to two cards from graveyards. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTymaretChosenFromDeathCard::BeforeChoose));
	AddAbility(cpAbility.GetPointer());
}

bool CTymaretChosenFromDeathCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pGraveyard = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
		{
			CCard* pCard = pGraveyard->GetAt(i);
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Exile %s"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 2, NULL, pAction->GetController());
	return true;
}

void CTymaretChosenFromDeathCard::OnCardSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int nCreatures = 0;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (!it->bSelected || pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		BOOL bCreature = pCard->GetCardType().IsCreature();
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile && bCreature)
			++nCreatures;
	}
	if (nCreatures > 0)
		GainLife(this, pSelectionPlayer, nCreatures);
}

//____________________________________________________________________________
//
CUnderworldChargerCard::CUnderworldChargerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Underworld Charger"), CardType::Creature, CREATURE_TYPE2(Nightmare, Horse), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(3))
	, m_Escape(this)
{
	// This creature can't block.
	GetCreatureKeyword()->AddCantBlock(FALSE);

	// Escape - {4}{B}, Exile three other cards from your graveyard.
	// This creature escapes with two +1/+1 counters on it.
	m_Escape.AddEscapeSpell(_T("4") BLACK_MANA_TEXT, 3);
	m_Escape.SetEscapeCounters(2);
}

//____________________________________________________________________________
//
CUnderworldSentinelCard::CUnderworldSentinelCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Underworld Sentinel"), CardType::Creature, CREATURE_TYPE2(Skeleton, Soldier), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(5))
{
	// Whenever this creature attacks, exile target creature card from your graveyard.
	// Partial: the card is chosen on resolution (it isn't a target).
	AddSelfAttackTrigger(this, &CUnderworldSentinelCard::BeforeExile);

	// When this creature dies, put all cards exiled with it onto the battlefield.
	AddDiesTrigger(this, &CUnderworldSentinelCard::BeforeReturn);
}

bool CUnderworldSentinelCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	const CCardFilter* pFilter = CCardFilter::GetFilter(_T("creatures"));

	CCountedCardContainer candidates;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		if (pFilter->IsCardIncluded(pGraveyard->GetAt(i)))
			candidates.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
	if (candidates.GetSize() == 0)
		return true;

	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 1, 1, pFilter, ZoneId::Exile, MoveType::Others);
	for (int i = 0; i < candidates.GetSize(); ++i)
		if (candidates.GetAt(i)->GetZoneId() == ZoneId::Exile)
			m_Exiled.AddCard(candidates.GetAt(i), CardPlacement::Top);
	return true;
}

bool CUnderworldSentinelCard::BeforeReturn(CAbilityAction* pAction)
{
	while (m_Exiled.GetSize() > 0)
	{
		CCard* pCard = m_Exiled.GetAt(0);
		m_Exiled.RemoveCard(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile)
			CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	}
	return true;
}

//____________________________________________________________________________
//
CVenomousHierophantCard::CVenomousHierophantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Venomous Hierophant"), CardType::Creature, CREATURE_TYPE2(Gorgon, Cleric), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(3))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// When this creature enters, mill three cards.
	AddEnterTrigger(this, &CVenomousHierophantCard::BeforeMill);
}

bool CVenomousHierophantCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CWoeStriderCard::CWoeStriderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Woe Strider"), CardType::Creature, CREATURE_TYPE(Horror), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
	, m_Escape(this)
	, m_SacrificeFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new NegateCardComparer(new SpecificCardComparer(this))))
{
	// When this creature enters, create a 0/1 white Goat creature token.
	AddEnterTrigger(this, &CWoeStriderCard::BeforeGoat);

	{
		// Sacrifice another creature: Scry 1.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("")));
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
		cpAbility->SetAbilityText(_T("Scry 1. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWoeStriderCard::BeforeScry));
		AddAbility(cpAbility.GetPointer());
	}

	// Escape - {3}{B}{B}, Exile four other cards from your graveyard.
	// This creature escapes with two +1/+1 counters on it.
	m_Escape.AddEscapeSpell(_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, 4);
	m_Escape.SetEscapeCounters(2);
}

bool CWoeStriderCard::BeforeGoat(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), GOAT_A_TOKEN_NAME, GOAT_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CWoeStriderCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
#define REFLECTION_C_TOKEN_NAME			_T("Reflection (C)")
#define REFLECTION_C_TOKEN_ID			55164
#define TENTACLE_A_TOKEN_NAME			_T("Tentacle (A)")
#define TENTACLE_A_TOKEN_ID				55165

static int CountYourEnchantments(CCard* pCard)
{
	return pCard->GetController() ? CountEnchantmentsYouControl(pCard->GetController()) : 0;
}

// Constellation with a target player (the callback does the effect with GetAssociatedPlayer and returns false)
template <class T>
static void AddConstellationTargetPlayerTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::_AllZones, ZoneId::Battlefield));

	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// Constellation with "you may" (Shoal Kraken)
template <class T>
static void AddOptionalConstellationTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::_AllZones, ZoneId::Battlefield));

	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CAliriosEnrapturedCard::CAliriosEnrapturedCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Alirios, Enraptured"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Human), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(3))
{
	// Alirios enters tapped.
	SetIntoPlayTapped();

	{
		// Alirios doesn't untap during your untap step if you control a Reflection.
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new SpecificCardComparer(this),
				Power(+0), Life(+0)));
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::NoUntapInUntapPhase);
		cpAbility->SetConditionWork();
		cpAbility->GetConditionFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Reflection), false));
		cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
		cpAbility->SetConditionValue(1);
		AddAbility(cpAbility.GetPointer());
	}

	// When Alirios enters, create a 3/2 blue Reflection creature token.
	AddEnterTrigger(this, &CAliriosEnrapturedCard::BeforeReflection);
}

bool CAliriosEnrapturedCard::BeforeReflection(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), REFLECTION_C_TOKEN_NAME, REFLECTION_C_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CBrineGiantCard::CBrineGiantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Brine Giant"), CardType::Creature, CREATURE_TYPE(Giant), nID,
		_T("6") BLUE_MANA_TEXT, Power(5), Life(6))
{
	// Affinity for enchantments (as the affinity of Emry in Throne of Eldraine)
	AddCountReductionSpells(this, m_Reductions, 6, BLUE_MANA_TEXT, 1, &CountYourEnchantments);
}

//____________________________________________________________________________
//
CCallapheBelovedOfTheSeaCard::CCallapheBelovedOfTheSeaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Callaphe, Beloved of the Sea"), CardType::Creature | CardType::GlobalEnchantment | CardType::Legendary,
		CREATURE_TYPE(Demigod), nID,
		_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(0), Life(3))
	, m_Devotion(this, CManaCost::Color::Blue, TRUE, FALSE)
{
	// Callaphe's power is equal to your devotion to blue. (CDevotionStatSupport)

	// Creatures and enchantments you control have "Spells your opponents cast that target this permanent cost {1} more to
	// cast."
	// Not implemented: the engine has no cost increase depending on the targets.
}

//____________________________________________________________________________
//
CEidolonOfPhilosophyCard::CEidolonOfPhilosophyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Eidolon of Philosophy"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Spirit), nID,
		BLUE_MANA_TEXT, Power(1), Life(2))
{
	// {6}{U}, Sacrifice this creature: Draw three cards.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("6") BLUE_MANA_TEXT, 3));
	cpAbility->AddSacrificeCost();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CEliteInstructorCard::CEliteInstructorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Elite Instructor"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, draw a card, then discard a card.
	AddEnterTrigger(this, &CEliteInstructorCard::BeforeLoot);
}

bool CEliteInstructorCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CNadirKrakenCard::CNadirKrakenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nadir Kraken"), CardType::Creature, CREATURE_TYPE(Kraken), nID,
		_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(3))
{
	// Whenever you draw a card, you may pay {1}. If you do, put a +1/+1 counter on this creature and create a 1/1 blue
	// Tentacle creature token.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNadirKrakenCard::BeforeTentacle));
	AddAbility(cpAbility.GetPointer());
}

bool CNadirKrakenCard::BeforeTentacle(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	CTokenCreationModifier(GetGame(), TENTACLE_A_TOKEN_NAME, TENTACLE_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CNaiadOfHiddenCovesCard::CNaiadOfHiddenCovesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Naiad of Hidden Coves"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Nymph), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(3))
{
	// During turns other than yours, spells you cast cost {1} less to cast.
	counted_ptr<CConsLessManaEnchantment> cpAbility(
		::CreateObject<CConsLessManaEnchantment>(this, new NotActivePlayerComparer, _T("1")));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CNyxbornSeaguardCard::CNyxbornSeaguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nyxborn Seaguard"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Merfolk, Soldier), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(5))
{
}

//____________________________________________________________________________
//
CRiptideTurtleCard::CRiptideTurtleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Riptide Turtle"), CardType::Creature, CREATURE_TYPE(Turtle), nID,
		_T("1") BLUE_MANA_TEXT, Power(0), Life(5))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);
}

//____________________________________________________________________________
//
CSageOfMysteriesCard::CSageOfMysteriesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sage of Mysteries"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		BLUE_MANA_TEXT, Power(0), Life(2))
{
	// Constellation - Whenever an enchantment you control enters, target player mills two cards.
	AddConstellationTargetPlayerTrigger(this, &CSageOfMysteriesCard::BeforeMill);
}

bool CSageOfMysteriesCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		Mill(pPlayer, 2);
	return false;
}

//____________________________________________________________________________
//
CSerpentOfYawningDepthsCard::CSerpentOfYawningDepthsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Serpent of Yawning Depths"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Serpent), nID,
		_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(6), Life(6))
	, m_BlockerFilter(_T("a Kraken, Leviathan, Octopus, or Serpent"), _T("Krakens, Leviathans, Octopuses, and Serpents"),
		new OrCardComparer(
			new OrCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Kraken), false), new CreatureTypeComparer(CREATURE_TYPE(Leviathan), false)),
			new OrCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Octopus), false), new CreatureTypeComparer(CREATURE_TYPE(Serpent), false))))
{
	// Krakens, Leviathans, Octopuses, and Serpents you control can't be blocked except by Krakens, Leviathans, Octopuses,
	// and Serpents.
	// Partial: only this creature (the engine can't give this evasion to other creatures).
	GetCreatureKeyword()->AddUnblockable(FALSE, &m_BlockerFilter);
}

//____________________________________________________________________________
//
CShimmerwingChimeraCard::CShimmerwingChimeraCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Shimmerwing Chimera"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Chimera), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(2))
{
	// At the beginning of your upkeep, return up to one other target enchantment you control to its owner's hand.
	CTargeting* pTargeting = AddStepTargetTrigger<CShimmerwingChimeraCard>(this, NodeId::UpkeepStep, NULL,
		&CShimmerwingChimeraCard::BeforeReturn, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CShimmerwingChimeraCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CShoalKrakenCard::CShoalKrakenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shoal Kraken"), CardType::Creature, CREATURE_TYPE(Kraken), nID,
		_T("4") BLUE_MANA_TEXT, Power(3), Life(5))
{
	// Constellation - Whenever an enchantment you control enters, you may draw a card. If you do, discard a card.
	AddOptionalConstellationTrigger(this, &CShoalKrakenCard::BeforeLoot);
}

bool CShoalKrakenCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSphinxMindbreakerCard::CSphinxMindbreakerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Sphinx Mindbreaker"), CardType::Creature, CREATURE_TYPE(Sphinx), nID,
		_T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(6), Life(6))
{
	// When this creature enters, each opponent mills ten cards.
	AddEnterTrigger(this, &CSphinxMindbreakerCard::BeforeMill);
}

bool CSphinxMindbreakerCard::BeforeMill(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pAction->GetController())
			Mill(GetGame()->GetPlayer(ip), 10);
	return true;
}

//____________________________________________________________________________
//
CStingingLionfishCard::CStingingLionfishCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stinging Lionfish"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Fish), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
	, m_nTurn(-1)
{
	// Whenever you cast your first spell during each opponent's turn, you may tap or untap target nonland permanent.
	// (it's tapped if it's untapped, and untapped if it's tapped)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CStingingLionfishCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStingingLionfishCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

bool CStingingLionfishCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return IsFirstSpellInOpponentsTurn(GetGame(), GetController(), m_nTurn);
}

bool CStingingLionfishCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(pTarget->GetOrientation()->IsTapped() ? FALSE : TRUE).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CSwimmerInNightmaresCard::CSwimmerInNightmaresCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Swimmer in Nightmares"), CardType::Creature, CREATURE_TYPE2(Nightmare, Merfolk), nID,
		_T("2") BLUE_MANA_TEXT, Power(1), Life(4))
{
	{
		// This creature gets +3/+0 as long as there are ten or more cards in a single graveyard.
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new TenInAnyGraveyardComparer),
				Power(+3), Life(+0)));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// This creature can't be blocked as long as you control an Ashiok planeswalker.
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new SpecificCardComparer(this),
				Power(+0), Life(+0), CreatureKeyword::Unblockable));
		cpAbility->SetConditionWork();
		cpAbility->GetConditionFilter().AddComparer(new PlaneswalkerTypeComparer(PlaneswalkerType::Ashiok));
		cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
		cpAbility->SetConditionValue(1);
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CThassaDeepDwellingCard::CThassaDeepDwellingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Thassa, Deep-Dwelling"), CardType::GlobalEnchantment | CardType::Legendary, nID,
		_T("3") BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_God(this, 5, _T("Thassa DD (God)"), 64164, CManaCost::Color::Blue)
{
	// Indestructible. As long as your devotion to blue is less than five, Thassa isn't a creature. (CDevotionGodSupport)
	GetCardKeyword()->AddIndestructible(FALSE);

	{
		// At the beginning of your end step, exile up to one other target creature you control, then return that card to
		// the battlefield under your control.
		CTargeting* pTargeting = AddStepTargetTrigger<CThassaDeepDwellingCard>(this, NodeId::EndStep, NULL,
			&CThassaDeepDwellingCard::BeforeFlicker, Characteristic::Positive);
		pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		pTargeting->SetIncludeControllerCardsOnly();
		pTargeting->SetSubjectCount(0, 1);
	}
	{
		// {3}{U}: Tap another target creature.
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this,
				_T("3") BLUE_MANA_TEXT,
				new AnyCreatureComparer, FALSE));
		cpAbility->GetTargeting()->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThassaDeepDwellingCard::BeforeTap));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CThassaDeepDwellingCard::BeforeFlicker(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;

	CPlayer* pController = pAction->GetController();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pTarget);
	if (pTarget->GetZoneId() == ZoneId::Exile)
		CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pTarget);
	return false;
}

bool CThassaDeepDwellingCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CThassasOracleCard::CThassasOracleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Thassa's Oracle"), CardType::Creature, CREATURE_TYPE2(Merfolk, Wizard), nID,
		BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(1), Life(3))
{
	// When this creature enters, look at the top X cards of your library, where X is your devotion to blue. Put up to one
	// of them on top of your library and the rest on the bottom of your library in a random order. If X is greater than
	// or equal to the number of cards in your library, you win the game.
	// Partial: the rest go to the bottom in the order chosen by the engine.
	AddEnterTrigger(this, &CThassasOracleCard::BeforeLook);
}

bool CThassasOracleCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nX = pController->GetDevotion(CManaCost::Color::Blue);
	int nLibrary = pController->GetZoneById(ZoneId::Library)->GetSize();

	if (nX > 0 && nLibrary > 0)
	{
		CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, nX,
			CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Bottom, CZoneModifier::RoleType::PrimaryPlayer);
		pModifier.AddSelection(MinimumValue(0), MaximumValue(1),
			CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::AllPlayers, CCardFilter::GetFilter(_T("cards")),
			ZoneId::Library, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
			CZoneModifier::RoleType::PrimaryPlayer);
		pModifier.ApplyTo(pController);
	}

	// "You win the game": each opponent loses
	if (nX >= pController->GetZoneById(ZoneId::Library)->GetSize())
		for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
			if (GetGame()->GetPlayer(ip) != pController)
				GetGame()->GetPlayer(ip)->SetLostByOtherReasons();
	return true;
}

//____________________________________________________________________________
//
CThrenodySingerCard::CThrenodySingerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Threnody Singer"), CardType::Creature, CREATURE_TYPE(Siren), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, target creature an opponent controls gets -X/-0 until end of turn, where X is your
	// devotion to blue.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CThrenodySingerCard::BeforeShrink, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CThrenodySingerCard::BeforeShrink(CAbilityAction* pAction)
{
	int nX = pAction->GetController()->GetDevotion(CManaCost::Color::Blue);
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield && nX > 0)
		PumpCreature(pTarget, -nX, 0);
	return false;
}

//____________________________________________________________________________
//
CThryxTheSuddenStormCard::CThryxTheSuddenStormCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Thryx, the Sudden Storm"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elemental, Giant), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(5))
	, m_SpellFilter(_T("a spell with mana value 5 or greater"), _T("spells with mana value 5 or greater"),
		new ConvertedManaCostComparer<std::greater_equal<int>>(5))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	{
		// Spells you cast with mana value 5 or greater cost {1} less to cast ...
		counted_ptr<CConsLessManaEnchantment> cpAbility(
			::CreateObject<CConsLessManaEnchantment>(this, new ConvertedManaCostComparer<std::greater_equal<int>>(5), _T("1")));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}
	{
		// ... and can't be countered. (as Prowling Serpopard)
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this,
				PlayerEffectType::SpellsCantBeCountered,
				reinterpret_cast<int>(&m_SpellFilter)));
		cpAbility->SetAffectControllerOnly();
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CToweringWaveMysticCard::CToweringWaveMysticCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Towering-Wave Mystic"), CardType::Creature, CREATURE_TYPE2(Merfolk, Wizard), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
	, m_nDamage(0)
{
	// Whenever this creature deals damage, target player mills that many cards. (the damage kept in m_nDamage)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
								 CWhenSelfDamageDealt::DamageEventCallback, &CWhenSelfDamageDealt::SetDamageEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CToweringWaveMysticCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CToweringWaveMysticCard::BeforeMill));
	AddAbility(cpAbility.GetPointer());
}

bool CToweringWaveMysticCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, Damage damage) const
{
	m_nDamage = -(int)damage.m_nLifeDelta;
	return m_nDamage > 0;
}

bool CToweringWaveMysticCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer && m_nDamage > 0)
		Mill(pPlayer, m_nDamage);
	return false;
}

//____________________________________________________________________________
//
CTritonWaveriderCard::CTritonWaveriderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Triton Waverider"), CardType::Creature, CREATURE_TYPE2(Merfolk, Wizard), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
{
	// Constellation - Whenever an enchantment you control enters, this creature gains flying until end of turn.
	AddConstellationTrigger(this, &CTritonWaveriderCard::BeforeFlying);
}

bool CTritonWaveriderCard::BeforeFlying(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 0, 0, CreatureKeyword::Flying);
	return true;
}

//____________________________________________________________________________
//
CVexingGullCard::CVexingGullCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Vexing Gull"), CardType::Creature, CREATURE_TYPE(Bird), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);
}

//____________________________________________________________________________
//
CWavebreakHippocampCard::CWavebreakHippocampCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wavebreak Hippocamp"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Horse, Fish), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
	, m_nTurn(-1)
{
	// Whenever you cast your first spell during each opponent's turn, draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWavebreakHippocampCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWavebreakHippocampCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CWavebreakHippocampCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return IsFirstSpellInOpponentsTurn(GetGame(), GetController(), m_nTurn);
}

bool CWavebreakHippocampCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CWitnessOfTomorrowsCard::CWitnessOfTomorrowsCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Witness of Tomorrows"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Sphinx), nID,
		_T("4") BLUE_MANA_TEXT, Power(3), Life(4))
{
	// {3}{U}: Scry 1.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("3") BLUE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Scry 1. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWitnessOfTomorrowsCard::BeforeScry));
	AddAbility(cpAbility.GetPointer());
}

bool CWitnessOfTomorrowsCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
#define COIN_COUNTER_THB				_T("coin counter")

//____________________________________________________________________________
//
CAcolyteOfAfflictionCard::CAcolyteOfAfflictionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Acolyte of Affliction"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(3))
	, m_PermanentFilter(_T("a permanent card"), _T("permanent cards"),
		new NegateCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false)))
{
	// When this creature enters, mill two cards, then you may return a permanent card from your graveyard to your hand.
	AddEnterTrigger(this, &CAcolyteOfAfflictionCard::BeforeMill);
}

bool CAcolyteOfAfflictionCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	Mill(pController, 2);
	if (m_PermanentFilter.CountIncluded(pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, &m_PermanentFilter, ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CAshioksForerunnerCard::CAshioksForerunnerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ashiok's Forerunner"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("3") BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, you may search your library and/or graveyard for a card named Ashiok, Sculptor of Fears,
	// reveal it, and put it into your hand. If you search your library this way, shuffle.
	AddEnterTrigger(this, &CAshioksForerunnerCard::BeforeSearch, true);
}

bool CAshioksForerunnerCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchNamedCardToHand(pAction->GetController(), _T("Ashiok, Sculptor of Fears"));
	return true;
}

//____________________________________________________________________________
//
CAthreosShroudVeiledCard::CAthreosShroudVeiledCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Athreos, Shroud-Veiled"), CardType::GlobalEnchantment | CardType::Legendary, nID,
		_T("4") WHITE_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_God(this, 7, _T("Athreos SV (God)"), 64165, CManaCost::Color::White)
{
	// Indestructible. As long as your devotion to white and black is less than seven, Athreos isn't a creature.
	// (CDevotionGodSupport)
	m_God.SetSecondColor(CManaCost::Color::Black);
	GetCardKeyword()->AddIndestructible(FALSE);

	{
		// At the beginning of your end step, put a coin counter on another target creature.
		CTargeting* pTargeting = AddStepTargetTrigger<CAthreosShroudVeiledCard>(this, NodeId::EndStep, NULL,
			&CAthreosShroudVeiledCard::BeforeCoin, Characteristic::Negative);
		pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	}

	// Whenever a creature with a coin counter on it dies or is put into exile, return that card to the battlefield under
	// your control. (the creatures that got a coin counter from Athreos are remembered; the card in nValue1 and in nValue2
	// 1 if it was exiled)
	ZoneId to[] = { ZoneId::Graveyard, ZoneId::Exile };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, to[i]));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAthreosShroudVeiledCard::SetLeaveContext));
		cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CAthreosShroudVeiledCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CAthreosShroudVeiledCard::BeforeCoin(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
	{
		CCardCounterModifier(COIN_COUNTER_THB, +1).ApplyTo(pTarget);
		m_Coins.insert(pTarget);
	}
	return false;
}

bool CAthreosShroudVeiledCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || m_Coins.find(pCard) == m_Coins.end())
		return false;
	m_Coins.erase(pCard);
	if (!pCard->GetCardType().IsCreature() || pCard->GetCardType().IsToken())
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	triggerContext.nValue2 = (pToZone->GetZoneId() == ZoneId::Exile) ? 1 : 0;
	return true;
}

bool CAthreosShroudVeiledCard::BeforeReturn(TriggeredAbility::TriggeredActionType* pAction)
{
	CCard* pCard = (CCard*)pAction->GetTriggerContext().nValue1;
	ZoneId zone = (pAction->GetTriggerContext().nValue2 == 1) ? ZoneId::Exile : ZoneId::Graveyard;
	if (pCard && pCard->GetZoneId() == zone)
		CMoveCardModifier(zone, ZoneId::Battlefield, FALSE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
CBronzehideLionCard::CBronzehideLionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bronzehide Lion"), CardType::Creature, CREATURE_TYPE(Cat), nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	// {G}{W}: This creature gains indestructible until end of turn.
	AddPumpAbility(this, GREEN_MANA_TEXT WHITE_MANA_TEXT, _T("This creature gains indestructible until end of turn. Activates"),
		&CBronzehideLionCard::BeforeIndestructible);

	// When this creature dies, return it to the battlefield. It's an Aura enchantment with enchant creature you control and
	// "{G}{W}: Enchanted creature gains indestructible until end of turn," and it loses all other abilities.
	// Not implemented: a creature card can't return as an Aura.
}

bool CBronzehideLionCard::BeforeIndestructible(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCardKeyword()->AddIndestructible(TRUE);
	return true;
}

//____________________________________________________________________________
//
CDalakosCrafterOfWondersCard::CDalakosCrafterOfWondersCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dalakos, Crafter of Wonders"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Merfolk, Artificer), nID,
		_T("1") BLUE_MANA_TEXT RED_MANA_TEXT, Power(2), Life(4))
{
	// {T}: Add {C}{C}. Spend this mana only to cast artifact spells or activate abilities of artifacts.
	// Not implemented: the engine has no mana with spending restrictions.

	// Equipped creatures you control have flying and haste.
	CreatureKeyword keywords[] = { CreatureKeyword::Flying, CreatureKeyword::Haste };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new EquippedCreatureComparer,
				Power(+0), Life(+0), keywords[i]));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CDevourerOfMemoryCard::CDevourerOfMemoryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Devourer of Memory"), CardType::Creature, CREATURE_TYPE(Nightmare), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(1))
	, m_bPending(FALSE)
{
	{
		// Whenever one or more cards are put into your graveyard from your library, this creature gets +1/+1 until end of
		// turn and can't be blocked this turn. (one trigger for each group of cards: no new trigger until it resolves)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Library, ZoneId::Graveyard));

		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDevourerOfMemoryCard::SetMillContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDevourerOfMemoryCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {1}{U}{B}: Mill a card.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("1") BLUE_MANA_TEXT BLACK_MANA_TEXT));
		cpAbility->SetAbilityText(_T("Mill a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDevourerOfMemoryCard::BeforeMill));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CDevourerOfMemoryCard::SetMillContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (m_bPending)
		return false;
	m_bPending = TRUE;
	return true;
}

bool CDevourerOfMemoryCard::BeforePump(CAbilityAction* pAction)
{
	m_bPending = FALSE;
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +1, +1, CreatureKeyword::Unblockable);
	return true;
}

bool CDevourerOfMemoryCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CDreamTrawlerCard::CDreamTrawlerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Dream Trawler"), CardType::Creature, CREATURE_TYPE(Sphinx), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(5))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	{
		// Whenever you draw a card, this creature gets +1/+0 until end of turn.
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDreamTrawlerCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever this creature attacks, draw a card.
	AddSelfAttackTrigger(this, &CDreamTrawlerCard::BeforeDraw);

	{
		// Discard a card: This creature gains hexproof until end of turn. Tap it.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("")));
		cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
		cpAbility->SetAbilityText(_T("This creature gains hexproof until end of turn. Tap it. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDreamTrawlerCard::BeforeHexproof));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CDreamTrawlerCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +1, 0);
	return true;
}

bool CDreamTrawlerCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CDreamTrawlerCard::BeforeHexproof(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	GetCardKeyword()->AddHexproof(TRUE);
	CCardOrientationModifier(TRUE).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CEutropiaTheTwiceFavoredCard::CEutropiaTheTwiceFavoredCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Eutropia the Twice-Favored"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Constellation - Whenever an enchantment you control enters, put a +1/+1 counter on target creature. That creature
	// gains flying until end of turn.
	AddConstellationTargetTrigger(this, &CEutropiaTheTwiceFavoredCard::BeforeCounter, Characteristic::Positive);
}

bool CEutropiaTheTwiceFavoredCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
	{
		AddPlusCounter(pTarget, 1);
		PumpCreature(pTarget, 0, 0, CreatureKeyword::Flying);
	}
	return false;
}

//____________________________________________________________________________
//
CGalliaOfTheEndlessDanceCard::CGalliaOfTheEndlessDanceCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gallia of the Endless Dance"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Satyr), nID,
		RED_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(2))
	, m_nTurn(-1)
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	{
		// Other Satyrs you control get +1/+1 and have haste.
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CreatureTypeComparer(CREATURE_TYPE(Satyr), false),
				Power(+1), Life(+1), CreatureKeyword::Haste));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// Whenever you attack with three or more creatures, you may discard a card at random. If you do, draw two cards.
		// (only the first attacking creature that sees three or more attackers triggers it each turn)
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGalliaOfTheEndlessDanceCard::SetAttackContext));
		cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CGalliaOfTheEndlessDanceCard::BeforeDiscard));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CGalliaOfTheEndlessDanceCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pCreature, AttackSubject attackSubject) const
{
	if (!pCreature || pCreature->GetController() != GetController() || m_nTurn == GetGame()->GetGameTurnNumber())
		return false;
	if (CountAttackingCreatures(GetGame(), GetController()) < 3)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CGalliaOfTheEndlessDanceCard::BeforeDiscard(TriggeredAbility::TriggeredActionType* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	if (pHand->GetSize() == 0)
		return true;

	CCard* pCard = pHand->GetAt(pController->GetRand() % pHand->GetSize());
	CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pController).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Hand)
		DrawCards(GetGame(), pController, 2);
	return true;
}

//____________________________________________________________________________
//
CHeroOfTheNyxbornCard::CHeroOfTheNyxbornCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hero of the Nyxborn"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") RED_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, create a 1/1 white Human Soldier creature token.
	AddEnterTrigger(this, &CHeroOfTheNyxbornCard::BeforeSoldier);

	// Whenever you cast a spell that targets this creature, creatures you control get +1/+0 until end of turn.
	AddHeroicPumpTrigger(this, &CHeroOfTheNyxbornCard::SetTargetedContext, &CHeroOfTheNyxbornCard::BeforePump);
}

bool CHeroOfTheNyxbornCard::BeforeSoldier(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), HUMAN_SOLDIER_A_TOKEN_NAME, HUMAN_SOLDIER_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CHeroOfTheNyxbornCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const
{
	return IsYourSpellOnTop(GetGame(), pPlayer, GetController()) == TRUE;
}

bool CHeroOfTheNyxbornCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), +1, 0);
	return true;
}

//____________________________________________________________________________
//
CKlothysGodOfDestinyCard::CKlothysGodOfDestinyCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Klothys, God of Destiny"), CardType::GlobalEnchantment | CardType::Legendary, nID,
		_T("1") RED_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_God(this, 7, _T("Klothys GoD (God)"), 64166, CManaCost::Color::Red)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CKlothysGodOfDestinyCard::OnSelected))
	, m_nTurn(-1)
{
	// Indestructible. As long as your devotion to red and green is less than seven, Klothys isn't a creature.
	// (CDevotionGodSupport)
	m_God.SetSecondColor(CManaCost::Color::Green);
	GetCardKeyword()->AddIndestructible(FALSE);

	// At the beginning of your first main phase, exile target card from a graveyard. If it was a land card, add {R} or
	// {G}. Otherwise, you gain 2 life and Klothys deals 2 damage to each opponent.
	// Partial: the card is chosen on resolution (it isn't a target).
	AddStepTrigger(this, NodeId::MainPhaseStep, false, &CKlothysGodOfDestinyCard::SetMainContext, &CKlothysGodOfDestinyCard::BeforeChoose);
}

bool CKlothysGodOfDestinyCard::SetMainContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	// Only the first main phase of each turn
	if (m_nTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CKlothysGodOfDestinyCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pGraveyard = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
		{
			CCard* pCard = pGraveyard->GetAt(i);
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Exile %s"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController(), 0);
	return true;
}

void CKlothysGodOfDestinyCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	if (dwContext1 == 1)
	{
		// The mana choice
		for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
			if (it->bSelected)
				CManaPoolModifier(CManaPoolModifier::Operation::Add,
					CManaPool::CManaPool(it->dwContext == 0 ? RED_MANA_TEXT : GREEN_MANA_TEXT)).ApplyTo(pSelectionPlayer);
		return;
	}

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (!it->bSelected || pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		BOOL bLand = CardTypeComparer(CardType::_Land, false)(pCard);
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		if (pCard->GetZoneId() != ZoneId::Exile)
			continue;
		if (bLand)
		{
			std::vector<SelectionEntry> entries;
			SelectionEntry entry;
			entry.dwContext = 0;
			entry.strText = _T("Add {R}");
			entries.push_back(entry);
			entry.dwContext = 1;
			entry.strText = _T("Add {G}");
			entries.push_back(entry);
			m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pSelectionPlayer, 1);
		}
		else
		{
			GainLife(this, pSelectionPlayer, 2);
			DamageEachOpponent(this, pSelectionPlayer, 2);
		}
	}
}

//____________________________________________________________________________
//
CKroxaTitanOfDeathsHungerCard::CKroxaTitanOfDeathsHungerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kroxa, Titan of Death's Hunger"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elder, Giant), nID,
		BLACK_MANA_TEXT RED_MANA_TEXT, Power(6), Life(6))
	, m_Escape(this)
{
	// When Kroxa enters, sacrifice it unless it escaped.
	AddEnterIfTrigger(this, &CKroxaTitanOfDeathsHungerCard::SetNotEscapedContext, &CKroxaTitanOfDeathsHungerCard::BeforeSacrifice);

	// Whenever Kroxa enters or attacks, each opponent discards a card, then each opponent who didn't discard a nonland card
	// this way loses 3 life.
	AddEnterTrigger(this, &CKroxaTitanOfDeathsHungerCard::BeforeDiscard);
	AddSelfAttackTrigger(this, &CKroxaTitanOfDeathsHungerCard::BeforeDiscard);

	// Escape - {B}{B}{R}{R}, Exile five other cards from your graveyard.
	m_Escape.AddEscapeSpell(BLACK_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT, 5);
}

bool CKroxaTitanOfDeathsHungerCard::SetNotEscapedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return m_Escape.IsEscaped() == FALSE;
}

bool CKroxaTitanOfDeathsHungerCard::BeforeSacrifice(CAbilityAction* pAction)
{
	SacrificeSelf(this, pAction->GetController());
	return true;
}

bool CKroxaTitanOfDeathsHungerCard::BeforeDiscard(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent == pAction->GetController())
			continue;

		// The cards in hand before discarding, to know which one was discarded
		CZone* pHand = pOpponent->GetZoneById(ZoneId::Hand);
		CCountedCardContainer before;
		for (int i = 0; i < pHand->GetSize(); ++i)
			before.AddCard(pHand->GetAt(i), CardPlacement::Top);

		DiscardCards(GetGame(), pOpponent, 1);

		BOOL bNonland = FALSE;
		for (int i = 0; i < before.GetSize(); ++i)
			if (before.GetAt(i)->GetZoneId() != ZoneId::Hand && !CardTypeComparer(CardType::_Land, false)(before.GetAt(i)))
				bNonland = TRUE;
		if (!bNonland)
			LoseLife(this, pOpponent, 3);
	}
	return true;
}

//____________________________________________________________________________
//
CKunorosHoundOfAthreosCard::CKunorosHoundOfAthreosCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kunoros, Hound of Athreos"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Dog), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
	, m_GraveyardFilter(_T("a card in a graveyard"), _T("cards in graveyards"), new InGraveyardComparer)
{
	// Vigilance, menace, lifelink
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);

	// Creature cards in graveyards can't enter the battlefield.
	// Not implemented: there is no replacement for cards entering the battlefield.

	// Players can't cast spells from graveyards. (as Gaddock Teeg, with the cards in graveyards)
	counted_ptr<CPlayerEffectEnchantment> cpAbility(
		::CreateObject<CPlayerEffectEnchantment>(this,
			PlayerEffectType::CantPlaySpells,
			reinterpret_cast<int>(&m_GraveyardFilter)));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CMischievousChimeraCard::CMischievousChimeraCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Mischievous Chimera"), CardType::Creature | CardType::GlobalEnchantment, CREATURE_TYPE(Chimera), nID,
		BLUE_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
	, m_nTurn(-1)
{
	// Whenever you cast your first spell during each opponent's turn, this creature deals 1 damage to each opponent.
	// Scry 1.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMischievousChimeraCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMischievousChimeraCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CMischievousChimeraCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return IsFirstSpellInOpponentsTurn(GetGame(), GetController(), m_nTurn);
}

bool CMischievousChimeraCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 1);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CPolukranosUnchainedCard::CPolukranosUnchainedCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Polukranos, Unchained"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Zombie, Hydra), nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(0), Life(0))
	, m_Escape(this)
{
	// Polukranos enters with six +1/+1 counters on it. It escapes with twelve +1/+1 counters on it instead.
	// (six more when it escapes)
	GetCounterContainer()->ScheduleCounter(_T("+1/+1"), 6, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// If damage would be dealt to Polukranos while it has a +1/+1 counter on it, prevent that damage and remove that many
	// +1/+1 counters from it.
	// Not implemented: the engine has no damage replacement.

	{
		// {1}{B}{G}: Polukranos fights another target creature.
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this,
				_T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT,
				new AnyCreatureComparer, FALSE));
		cpAbility->GetTargeting()->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPolukranosUnchainedCard::BeforeFight));
		AddAbility(cpAbility.GetPointer());
	}

	// Escape - {4}{B}{G}, Exile six other cards from your graveyard.
	m_Escape.AddEscapeSpell(_T("4") BLACK_MANA_TEXT GREEN_MANA_TEXT, 6);
	m_Escape.SetEscapeCounters(6);
}

bool CPolukranosUnchainedCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield && GetZoneId() == ZoneId::Battlefield)
		Fight(this, pTarget);
	return false;
}

//____________________________________________________________________________
//
CSionaCaptainOfThePyleasCard::CSionaCaptainOfThePyleasCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Siona, Captain of the Pyleas"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
	, m_AuraFilter(_T("an Aura card"), _T("Aura cards"), new CardTypeComparer(CardType::_Aura, false))
{
	// When Siona enters, look at the top seven cards of your library. You may reveal an Aura card from among them and put
	// it into your hand. Put the rest on the bottom of your library in a random order.
	AddEnterTrigger(this, &CSionaCaptainOfThePyleasCard::BeforeLook);

	// Whenever an Aura you control becomes attached to a creature you control, create a 1/1 white Human Soldier creature
	// token.
	// Partial: only when the Aura enters attached to a creature you control.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Aura, false));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSionaCaptainOfThePyleasCard::SetAuraContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSionaCaptainOfThePyleasCard::BeforeSoldier));
	AddAbility(cpAbility.GetPointer());
}

bool CSionaCaptainOfThePyleasCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 7, 0, 1, &m_AuraFilter);
	return true;
}

bool CSionaCaptainOfThePyleasCard::SetAuraContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard)
		return false;
	CCard* pEnchanted = pCard->GetEnchantedOn();
	return pEnchanted && pEnchanted->GetCardType().IsCreature() && pEnchanted->GetController() == GetController();
}

bool CSionaCaptainOfThePyleasCard::BeforeSoldier(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), HUMAN_SOLDIER_A_TOKEN_NAME, HUMAN_SOLDIER_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSlaughterPriestOfMogisCard::CSlaughterPriestOfMogisCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Slaughter-Priest of Mogis"), CardType::Creature, CREATURE_TYPE2(Minotaur, Shaman), nID,
		BLACK_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
	, m_SacrificeFilter(_T("another creature or an enchantment"), _T("other creatures or enchantments"),
		new OrCardComparer(
			new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new NegateCardComparer(new SpecificCardComparer(this))),
			new CardTypeComparer(CardType::_Enchantment, false)))
{
	{
		// Whenever you sacrifice a permanent, this creature gets +2/+0 until end of turn. (as Blood Aspirant)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSlaughterPriestOfMogisCard::SetSacrificeContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSlaughterPriestOfMogisCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {2}, Sacrifice another creature or an enchantment: This creature gains first strike until end of turn.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("2")));
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
		cpAbility->SetAbilityText(_T("This creature gains first strike until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSlaughterPriestOfMogisCard::BeforeFirstStrike));
		cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSlaughterPriestOfMogisCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this && moveType == MoveType::Sacrifice;
}

bool CSlaughterPriestOfMogisCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +2, 0);
	return true;
}

bool CSlaughterPriestOfMogisCard::BeforeFirstStrike(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 0, 0, CreatureKeyword::FirstStrike);
	return true;
}

//____________________________________________________________________________
//
CThaumaturgesFamiliarCard::CThaumaturgesFamiliarCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Thaumaturge's Familiar"), CardType::_ArtifactCreature, CREATURE_TYPE(Bird), nID,
		_T("3"), Power(1), Life(3))
{
	// When this creature enters, scry 1.
	AddEnterTrigger(this, &CThaumaturgesFamiliarCard::BeforeScry);
}

bool CThaumaturgesFamiliarCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CUroTitanOfNaturesWrathCard::CUroTitanOfNaturesWrathCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Uro, Titan of Nature's Wrath"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elder, Giant), nID,
		_T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(6), Life(6))
	, m_Escape(this)
{
	// When Uro enters, sacrifice it unless it escaped.
	AddEnterIfTrigger(this, &CUroTitanOfNaturesWrathCard::SetNotEscapedContext, &CUroTitanOfNaturesWrathCard::BeforeSacrifice);

	// Whenever Uro enters or attacks, you gain 3 life and draw a card, then you may put a land card from your hand onto the
	// battlefield.
	AddEnterTrigger(this, &CUroTitanOfNaturesWrathCard::BeforeGrow);
	AddSelfAttackTrigger(this, &CUroTitanOfNaturesWrathCard::BeforeGrow);

	// Escape - {G}{G}{U}{U}, Exile five other cards from your graveyard.
	m_Escape.AddEscapeSpell(GREEN_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT, 5);
}

bool CUroTitanOfNaturesWrathCard::SetNotEscapedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return m_Escape.IsEscaped() == FALSE;
}

bool CUroTitanOfNaturesWrathCard::BeforeSacrifice(CAbilityAction* pAction)
{
	SacrificeSelf(this, pAction->GetController());
	return true;
}

bool CUroTitanOfNaturesWrathCard::BeforeGrow(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	GainLife(this, pController, 3);
	DrawCards(GetGame(), pController, 1);
	const CCardFilter* pLands = CCardFilter::GetFilter(_T("lands"));
	if (pLands->CountIncluded(pController->GetZoneById(ZoneId::Hand)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 1, pLands, ZoneId::Battlefield, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CWardenOfTheChainedCard::CWardenOfTheChainedCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Warden of the Chained"), CardType::Creature, CREATURE_TYPE2(Minotaur, Warrior), nID,
		_T("1") RED_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// This creature can't attack unless you control another creature with power 4 or greater. (as Lovestruck Beast)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new NoOtherPowerFourComparer),
			Power(+0), Life(+0), CreatureKeyword::CantAttack));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
