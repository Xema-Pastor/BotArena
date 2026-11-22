#include "stdafx.h"
#include "CardIkoria.h"

#define new DEBUG_NEW

#define DEFINE_CARD(C)	\
	if (!_tcslen(strCardName))	\
	{ cardClassNames.push_back(_T(#C)); }	\
	else	\
	if (!_tcsicmp(strCardName, _T(#C))) { cpCard = counted_ptr<CCard>(new C(pGame, uID)); break; }

//____________________________________________________________________________
//
// Helpers (from Ixalan, see no_vale/PATRONES_MOTOR.md)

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
#define NIGHTMARE_A_TOKEN_NAME			_T("Nightmare (A)")
#define NIGHTMARE_A_TOKEN_ID			55157
#define HUMAN_SOLDIER_A_TOKEN_NAME		_T("Human Soldier (A)")
#define HUMAN_SOLDIER_A_TOKEN_ID		55075
#define KRAKEN_B_TOKEN_NAME				_T("Kraken (B)")
#define KRAKEN_B_TOKEN_ID				55158
#define WALL_D_TOKEN_NAME				_T("Wall (D)")
#define WALL_D_TOKEN_ID					55159
#define WOLF_A_TOKEN_NAME				_T("Wolf (A)")
#define WOLF_A_TOKEN_ID					2725
#define THUNDERING_CHARIOT_VEHICLE_NAME	_T("Thundering Chariot (Vehicle)")
#define THUNDERING_CHARIOT_VEHICLE_ID	64158
#define SATYR_A_TOKEN_NAME				_T("Satyr (A)")
#define SATYR_A_TOKEN_ID				55160
#define ELEMENTAL_ZD_TOKEN_NAME			_T("Elemental (ZD)")
#define ELEMENTAL_ZD_TOKEN_ID			55161
#define PEGASUS_D_TOKEN_NAME			_T("Pegasus (D)")
#define PEGASUS_D_TOKEN_ID				55162
#define SPIDER_E_TOKEN_NAME				_T("Spider (E)")
#define SPIDER_E_TOKEN_ID				55088
#define ELEMENTAL_BA_TOKEN_NAME			_T("Elemental (BA)")
#define ELEMENTAL_BA_TOKEN_ID			64161
#define SATYR_A_TOKEN_NAME				_T("Satyr (A)")
#define SATYR_A_TOKEN_ID				55160
#define GOAT_A_TOKEN_NAME				_T("Goat (A)")
#define GOAT_A_TOKEN_ID					55163
#define ZOMBIE_P_TOKEN_NAME_THB			_T("Zombie (P)")
#define ZOMBIE_P_TOKEN_ID_THB			55009
#define REFLECTION_C_TOKEN_NAME			_T("Reflection (C)")
#define REFLECTION_C_TOKEN_ID			55164
#define TENTACLE_A_TOKEN_NAME			_T("Tentacle (A)")
#define TENTACLE_A_TOKEN_ID				55165
#define COIN_COUNTER_THB				_T("coin counter")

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

// "Equipped creature has <card keywords>" on an equip ability (lifelink, hexproof...)
static void AddEquipCardKeyword(CEquipAbility* pAbility, CardKeyword keyword)
{
	CCardKeywordModifier* pModifier = new CCardKeywordModifier;
	pModifier->GetModifier().SetToAdd(keyword);
	pModifier->GetModifier().SetOneTurnOnly(FALSE);
	pAbility->AddCardModifier(pModifier);
}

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

//
static int GetBlackDevotion(CCard* pCard)
{
	return pCard->GetController() ? pCard->GetController()->GetDevotion(CManaCost::Color::Black) : 0;
}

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
counted_ptr<CCard> CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID)
{
	counted_ptr<CCard> cpCard;
	do
	{
		DEFINE_CARD(CBondersEnclaveCard);
		DEFINE_CARD(CIndathaTriomeCard);
		DEFINE_CARD(CKetriaTriomeCard);
		DEFINE_CARD(CRaugrinTriomeCard);
		DEFINE_CARD(CSavaiTriomeCard);
		DEFINE_CARD(CZagothTriomeCard);
		DEFINE_CARD(CLukkaCoppercoatOutcastCard);
		DEFINE_CARD(CNarsetOfTheAncientWayCard);
		DEFINE_CARD(CVivienMonstersAdvocateCard);
		DEFINE_CARD(CBastionOfRemembranceCard);
		DEFINE_CARD(CColossificationCard);
		DEFINE_CARD(CDeathsOasisCard);
		DEFINE_CARD(CEscapeProtocolCard);
		DEFINE_CARD(CMysticSubdualCard);
		DEFINE_CARD(COffspringsRevengeCard);
		DEFINE_CARD(COminousSeasCard);
		DEFINE_CARD(CPrimalEmpathyCard);
		DEFINE_CARD(CReconnaissanceMissionCard);
		DEFINE_CARD(CReptilianReflectionCard);
		DEFINE_CARD(CSanctuaryLockdownCard);
		DEFINE_CARD(CSharkTyphoonCard);
		DEFINE_CARD(CSolidFootingCard);
		DEFINE_CARD(CSongOfCreationCard);
		DEFINE_CARD(CTitansNestCard);
		DEFINE_CARD(CWeaponizeTheMonstersCard);
		DEFINE_CARD(CWhirlwindOfThoughtCard);
		DEFINE_CARD(CIndathaCrystalCard);
		DEFINE_CARD(CKetriaCrystalCard);
		DEFINE_CARD(CRaugrinCrystalCard);
		DEFINE_CARD(CSavaiCrystalCard);
		DEFINE_CARD(CZagothCrystalCard);
		DEFINE_CARD(CSleeperDartCard);
		DEFINE_CARD(CSpringjawTrapCard);
		DEFINE_CARD(CTheOzolithCard);
		DEFINE_CARD(CBoonOfTheWishGiverCard);
		DEFINE_CARD(CCallOfTheDeathDwellerCard);
		DEFINE_CARD(CChargeOfTheForeverBeastCard);
		DEFINE_CARD(CEerieUltimatumCard);
		DEFINE_CARD(CExtinctionEventCard);
		DEFINE_CARD(CForbiddenFriendshipCard);
		DEFINE_CARD(CGenesisUltimatumCard);
		DEFINE_CARD(CGoForBloodCard);
		DEFINE_CARD(CGustOfWindCard);
		DEFINE_CARD(CInspiredUltimatumCard);
		DEFINE_CARD(CMemoryLeakCard);
		DEFINE_CARD(CMigrationPathCard);
		DEFINE_CARD(CMonstrousStepCard);
		DEFINE_CARD(CMutualDestructionCard);
		DEFINE_CARD(CMythosOfBrokkosCard);
		DEFINE_CARD(CMythosOfIllunaCard);
		DEFINE_CARD(CMythosOfVadrokCard);
		DEFINE_CARD(COfOneMindCard);
		DEFINE_CARD(CRuinousUltimatumCard);
		DEFINE_CARD(CRumblingRockslideCard);
		DEFINE_CARD(CSurvivorsBondCard);
		DEFINE_CARD(CSwallowWholeCard);
		DEFINE_CARD(CTentativeConnectionCard);
		DEFINE_CARD(CUnbreakableBondCard);
		DEFINE_CARD(CBackforMoreCard);
		DEFINE_CARD(CBarrierBreachCard);
		DEFINE_CARD(CBladeBanishCard);
		DEFINE_CARD(CBlitzoftheThunderRaptorCard);
		DEFINE_CARD(CBloodCurdleCard);
		DEFINE_CARD(CChanneledForceCard);
		DEFINE_CARD(CClashofTitansCard);
		DEFINE_CARD(CCoordinatedChargeCard);
		DEFINE_CARD(CDireTacticsCard);
		DEFINE_CARD(CEasyPreyCard);
		DEFINE_CARD(CFightasOneCard);
		DEFINE_CARD(CFireProphecyCard);
		DEFINE_CARD(CFlameSpillCard);
		DEFINE_CARD(CFrostveilAmbushCard);
		DEFINE_CARD(CFullyGrownCard);
		DEFINE_CARD(CHamperingSnareCard);
		DEFINE_CARD(CHeartlessActCard);
		DEFINE_CARD(CHeightenedReflexesCard);
		DEFINE_CARD(CKeepSafeCard);
		DEFINE_CARD(CLightofHopeCard);
		DEFINE_CARD(CMythosofNethroiCard);
		DEFINE_CARD(CNeutralizeCard);
		DEFINE_CARD(CRakingClawsCard);
		DEFINE_CARD(CRamThroughCard);
		DEFINE_CARD(CShreddedSailsCard);
		DEFINE_CARD(CSpontaneousFlightCard);
		DEFINE_CARD(CStartlingDevelopmentCard);
		DEFINE_CARD(CSuddenSpinneretsCard);
		DEFINE_CARD(CSuffocatingFumesCard);
		DEFINE_CARD(CThwarttheEnemyCard);
		DEFINE_CARD(CUnexpectedFangsCard);
		DEFINE_CARD(CWilloftheAllHunterCard);
		DEFINE_CARD(CWiltCard);
		DEFINE_CARD(CZenithFlareCard);
		DEFINE_CARD(CCheckpointOfficerCard);
		DEFINE_CARD(CCubwardenCard);
		DEFINE_CARD(CDaysquadMarshalCard);
		DEFINE_CARD(CDrannithHealerCard);
		DEFINE_CARD(CDrannithMagistrateCard);
		DEFINE_CARD(CFlourishingFoxCard);
		DEFINE_CARD(CGarrisonCatCard);
		DEFINE_CARD(CHelicaGliderCard);
		DEFINE_CARD(CHuntmasterLigerCard);
		DEFINE_CARD(CImposingVantasaurCard);
		DEFINE_CARD(CKeensightMentorCard);
		DEFINE_CARD(CLuminousBroodmothCard);
		DEFINE_CARD(CMajesticAuricornCard);
		DEFINE_CARD(CManedServalCard);
		DEFINE_CARD(CPatagiaTigerCard);
		DEFINE_CARD(CPerimeterSergeantCard);
		DEFINE_CARD(CSavaiSabertoothCard);
		DEFINE_CARD(CSnareTacticianCard);
		DEFINE_CARD(CSplendorMareCard);
		DEFINE_CARD(CStormwildCapridorCard);
		DEFINE_CARD(CValiantRescuerCard);
		DEFINE_CARD(CVulpikeetCard);
		DEFINE_CARD(CAlmightyBrushwaggCard);
		DEFINE_CARD(CAuspiciousStarrixCard);
		DEFINE_CARD(CBristlingBoarCard);
		DEFINE_CARD(CEssenceSymbioteCard);
		DEFINE_CARD(CExcavationMoleCard);
		DEFINE_CARD(CExuberantWolfbearCard);
		DEFINE_CARD(CFertilidCard);
		DEFINE_CARD(CFlycatcherGiraffidCard);
		DEFINE_CARD(CGemrazerCard);
		DEFINE_CARD(CGlowstoneRecluseCard);
		DEFINE_CARD(CGreaterSandwurmCard);
		DEFINE_CARD(CHoneyMammothCard);
		DEFINE_CARD(CHornbashMentorCard);
		DEFINE_CARD(CHumbleNaturalistCard);
		DEFINE_CARD(CIvyElementalCard);
		DEFINE_CARD(CKoglatheTitanApeCard);
		DEFINE_CARD(CMigratoryGreathornCard);
		DEFINE_CARD(CMosscoatGoriakCard);
		DEFINE_CARD(CTitanothRexCard);
		DEFINE_CARD(CBlisterspitGremlinCard);
		DEFINE_CARD(CCloudpiercerCard);
		DEFINE_CARD(CDrannithStingerCard);
		DEFINE_CARD(CEverquillPhoenixCard);
		DEFINE_CARD(CFerociousTigorillaCard);
		DEFINE_CARD(CFrenziedRaptorCard);
		DEFINE_CARD(CFrillscareMentorCard);
		DEFINE_CARD(CLavaSerpentCard);
		DEFINE_CARD(CMomentumRumblerCard);
		DEFINE_CARD(CPorcuparrotCard);
		DEFINE_CARD(CPricklyMarmosetCard);
		DEFINE_CARD(CPyroceratopsCard);
		DEFINE_CARD(CRootingMolochCard);
		DEFINE_CARD(CSanctuarySmasherCard);
		DEFINE_CARD(CSpelleaterWolverineCard);
		DEFINE_CARD(CYidaroWanderingMonsterCard);
		DEFINE_CARD(CBlitzLeechCard);
		DEFINE_CARD(CBootNipperCard);
		DEFINE_CARD(CBushmeatPoacherCard);
		DEFINE_CARD(CCavernWhispererCard);
		DEFINE_CARD(CChitteringHarvesterCard);
		DEFINE_CARD(CDirgeBatCard);
		DEFINE_CARD(CDurableCoilbugCard);
		DEFINE_CARD(CDuskfangMentorCard);
		DEFINE_CARD(CGloomPangolinCard);
		DEFINE_CARD(CGrimdancerCard);
		DEFINE_CARD(CHuntedNightmareCard);
		DEFINE_CARD(CInsatiableHemophageCard);
		DEFINE_CARD(CLurkingDeadeyeCard);
		DEFINE_CARD(CNightsquadCommandoCard);
		DEFINE_CARD(CSerratedScorpionCard);
		DEFINE_CARD(CVoidBeckonerCard);
		DEFINE_CARD(CWhisperSquadCard);
		DEFINE_CARD(CZagothMambaCard);
		DEFINE_CARD(CAegisTurtleCard);
		DEFINE_CARD(CArchipelagoreCard);
		DEFINE_CARD(CAvianOddityCard);
		DEFINE_CARD(CCrystaceanCard);
		DEFINE_CARD(CDreamtailHeronCard);
		DEFINE_CARD(CFacetReaderCard);
		DEFINE_CARD(CGlimmerbellCard);
		DEFINE_CARD(CPhaseDolphinCard);
		DEFINE_CARD(CPollywogSymbioteCard);
		DEFINE_CARD(CPouncingShoresharkCard);
		DEFINE_CARD(CSeaDasherOctopusCard);
		DEFINE_CARD(CThievingOtterCard);
		DEFINE_CARD(CVoraciousGreatsharkCard);
		DEFINE_CARD(CWingfoldPteronCard);
		DEFINE_CARD(CWingspanMentorCard);
		DEFINE_CARD(CAdaptiveShimmererCard);
		DEFINE_CARD(CAlertHeedbonderCard);
		DEFINE_CARD(CBoneyardLurkerCard);
		DEFINE_CARD(CBrokkosApexofForeverCard);
		DEFINE_CARD(CChevillBaneofMonstersCard);
		DEFINE_CARD(CCrystallineGiantCard);
		DEFINE_CARD(CCunningNightbonderCard);
		DEFINE_CARD(CFarfinderCard);
		DEFINE_CARD(CFiendArtisanCard);
		DEFINE_CARD(CFrondlandFelidarCard);
		DEFINE_CARD(CGeneralKudroofDrannithCard);
		DEFINE_CARD(CGeneralsEnforcerCard);
		DEFINE_CARD(CGyrudaDoomofDepthsCard);
		DEFINE_CARD(CIllunaApexofWishesCard);
		DEFINE_CARD(CJeganthatheWellspringCard);
		DEFINE_CARD(CJubilantSkybonderCard);
		DEFINE_CARD(CKaheeratheOrphanguardCard);
		DEFINE_CARD(CKerugatheMacrosageCard);
		DEFINE_CARD(CKinnanBonderProdigyCard);
		DEFINE_CARD(CLabyrinthRaptorCard);
		DEFINE_CARD(CLoreDrakkisCard);
		DEFINE_CARD(CLurrusoftheDreamDenCard);
		DEFINE_CARD(CLutritheSpellchaserCard);
		DEFINE_CARD(CMysteriousEggCard);
		DEFINE_CARD(CNecropantherCard);
		DEFINE_CARD(CNethroiApexofDeathCard);
		DEFINE_CARD(CParcelbeastCard);
		DEFINE_CARD(CProudWildbonderCard);
		DEFINE_CARD(CQuartzwoodCrasherCard);
		DEFINE_CARD(CRegalLeosaurCard);
		DEFINE_CARD(CRielletheEverwiseCard);
		DEFINE_CARD(CSavaiThundermaneCard);
		DEFINE_CARD(CSkullProphetCard);
		DEFINE_CARD(CSkycatSovereignCard);
		DEFINE_CARD(CSlitherwispCard);
		DEFINE_CARD(CSnapdaxApexoftheHuntCard);
		DEFINE_CARD(CSonorousHowlbonderCard);
		DEFINE_CARD(CSpriteDragonCard);
		DEFINE_CARD(CTrumpetingGnarrCard);
		DEFINE_CARD(CUmoritheCollectorCard);
		DEFINE_CARD(CVadrokApexofThunderCard);
		DEFINE_CARD(CYorionSkyNomadCard);
		DEFINE_CARD(CZirdatheDawnwakerCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
// "Cycling {cost} ({cost}, Discard this card: Draw a card.)" (as Onslaught and Amonkhet)
static CAbility* AddCycling(CCard* pCard, LPCTSTR strCost)
{
	counted_ptr<CActivatedAbility<CCyclingSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CCyclingSpell>>(pCard, strCost));

	cpAbility->SetHandOnly();
	cpAbility->AddDiscardCost();

	pCard->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

//____________________________________________________________________________
//
CTriomeBase::CTriomeBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landType,
	LPCTSTR strMana1, LPCTSTR strMana2, LPCTSTR strMana3)
	: CNonbasicLandCard(pGame, strCardName, nID, landType | CardType::NonbasicLand)
{
	// ({T}: Add one of the three colors.)
	LPCTSTR mana[] = { strMana1, strMana2, strMana3 };
	for (int i = 0; i < 3; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}

	// This land enters tapped.
	SetIntoPlayTapped();

	// Cycling {3}
	AddCycling(this, _T("3"));
}

//____________________________________________________________________________
//
CBondersEnclaveCard::CBondersEnclaveCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Bonders' Enclave"), nID)
{
	// {T}: Add {C}.
	AddColorlessManaAbility(this);

	// {3}, {T}: Draw a card. Activate only if you control a creature with power 4 or greater.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("3"), 1));
	cpAbility->AddTapCost();
	AddPlayableIf(this, cpAbility.GetPointer(), &CBondersEnclaveCard::HasPowerFour);
	AddAbility(cpAbility.GetPointer());
}

BOOL CBondersEnclaveCard::HasPowerFour(BOOL bIncludeTricks)
{
	return ControlsPowerFourCreature(GetController());
}

//____________________________________________________________________________
//
CIndathaTriomeCard::CIndathaTriomeCard(CGame* pGame, UINT nID)
	: CTriomeBase(pGame, _T("Indatha Triome"), nID, CardType::Plains | CardType::Swamp | CardType::Forest,
		WHITE_MANA_TEXT, BLACK_MANA_TEXT, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CKetriaTriomeCard::CKetriaTriomeCard(CGame* pGame, UINT nID)
	: CTriomeBase(pGame, _T("Ketria Triome"), nID, CardType::Forest | CardType::Island | CardType::Mountain,
		GREEN_MANA_TEXT, BLUE_MANA_TEXT, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CRaugrinTriomeCard::CRaugrinTriomeCard(CGame* pGame, UINT nID)
	: CTriomeBase(pGame, _T("Raugrin Triome"), nID, CardType::Island | CardType::Mountain | CardType::Plains,
		BLUE_MANA_TEXT, RED_MANA_TEXT, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CSavaiTriomeCard::CSavaiTriomeCard(CGame* pGame, UINT nID)
	: CTriomeBase(pGame, _T("Savai Triome"), nID, CardType::Mountain | CardType::Plains | CardType::Swamp,
		RED_MANA_TEXT, WHITE_MANA_TEXT, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CZagothTriomeCard::CZagothTriomeCard(CGame* pGame, UINT nID)
	: CTriomeBase(pGame, _T("Zagoth Triome"), nID, CardType::Swamp | CardType::Forest | CardType::Island,
		BLACK_MANA_TEXT, GREEN_MANA_TEXT, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
#define BEAST_O_TOKEN_NAME				_T("Beast (O)")
#define BEAST_O_TOKEN_ID				55037

//____________________________________________________________________________
//
CLukkaCoppercoatOutcastCard::CLukkaCoppercoatOutcastCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Lukka, Coppercoat Outcast"), nID,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT, PlaneswalkerType::Lukka, 5)
{
	// +1: Exile the top three cards of your library. Creature cards exiled this way gain "You may cast this card from exile
	// as long as you control a Lukka planeswalker."
	// Partial: the creature cards can't be cast from exile.
	AddLoyaltyAbility(this, +1, _T("Exile the top three cards of your library. Activates"), &CLukkaCoppercoatOutcastCard::BeforeExile);

	// -2: Exile target creature you control, then reveal cards from the top of your library until you reveal a creature card
	// with greater mana value. Put that card onto the battlefield and the rest on the bottom of your library in a random
	// order. (the rest in the order they were revealed)
	CActivatedAbility<CTargetSpell>* pReveal = AddTargetLoyaltyAbility(this, -2, new AnyCreatureComparer, FALSE,
		Characteristic::Positive, &CLukkaCoppercoatOutcastCard::BeforeReveal);
	pReveal->GetTargeting()->SetIncludeControllerCardsOnly();

	// -7: Each creature you control deals damage equal to its power to each opponent.
	AddLoyaltyAbility(this, -7, _T("Each creature you control deals damage equal to its power to each opponent. Activates"),
		&CLukkaCoppercoatOutcastCard::BeforeDamage);
}

bool CLukkaCoppercoatOutcastCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	for (int i = 0; i < 3 && pLibrary->GetSize() > 0; ++i)
		CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pLibrary->GetAt(pLibrary->GetSize() - 1));
	return true;
}

bool CLukkaCoppercoatOutcastCard::BeforeReveal(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	if (cards.GetSize() == 0)
		return false;

	CCard* pTarget = cards.GetAt(0);
	if (pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;

	CPlayer* pController = pAction->GetController();
	int nManaValue = (int)pTarget->GetConvertedManaCost();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pTarget);
	if (pTarget->GetZoneId() != ZoneId::Exile)
		return false;

	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	CCountedCardContainer revealed;
	CCard* pFound = NULL;
	for (int i = pLibrary->GetSize() - 1; i >= 0; --i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		if (pCard->GetCardType().IsCreature() && (int)pCard->GetConvertedManaCost() > nManaValue)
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
	return false;
}

bool CLukkaCoppercoatOutcastCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pController, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && (int)pCreature->GetPower() > 0)
			DamageEachOpponent(pCreature, pController, (int)pCreature->GetPower());
	}
	return true;
}

//____________________________________________________________________________
//
CNarsetOfTheAncientWayCard::CNarsetOfTheAncientWayCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Narset of the Ancient Way"), nID,
		_T("1") BLUE_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT, PlaneswalkerType::Narset, 4)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CNarsetOfTheAncientWayCard::OnSelected))
{
	// +1: You gain 2 life. Add {U}, {R}, or {W}. Spend this mana only to cast a noncreature spell.
	// Partial: the mana can be spent on anything (the engine has no mana with spending restrictions).
	AddLoyaltyAbility(this, +1, _T("You gain 2 life. Add {U}, {R}, or {W}. Activates"), &CNarsetOfTheAncientWayCard::BeforeMana);

	// -2: Draw a card, then you may discard a card. When you discard a nonland card this way, Narset deals damage equal to
	// that card's mana value to target creature or planeswalker.
	// Partial: the target (up to one) is chosen when the ability is activated.
	CActivatedAbility<CTargetSpell>* pDraw = AddTargetLoyaltyAbility(this, -2, NewCreatureOrPlaneswalkerComparer(), FALSE,
		Characteristic::Negative, &CNarsetOfTheAncientWayCard::BeforeDraw);
	pDraw->GetTargeting()->SetSubjectCount(0, 1);

	// -6: You get an emblem with "Whenever you cast a noncreature spell, this emblem deals 2 damage to any target."
	AddEmblemLoyaltyAbility(this, -6, _T("Narset of the Ancient Way Emblem"), 61164,
		_T("You get an emblem with \"Whenever you cast a noncreature spell, this emblem deals 2 damage to any target.\" Activates"));
}

bool CNarsetOfTheAncientWayCard::BeforeMana(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	GainLife(this, pController, 2);

	static LPCTSTR texts[] = { _T("Add {U}"), _T("Add {R}"), _T("Add {W}") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 3; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.strText = texts[i];
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController, 0);
	return true;
}

bool CNarsetOfTheAncientWayCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);

	// The target (if any) is kept in the context of the discard selection
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	CCard* pTarget = targets.GetSize() > 0 ? targets.GetAt(0) : NULL;

	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Discard %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, NULL, pController, 1, (DWORD)pTarget);
	return false;
}

void CNarsetOfTheAncientWayCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	static LPCTSTR mana[] = { BLUE_MANA_TEXT, RED_MANA_TEXT, WHITE_MANA_TEXT };

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (dwContext1 == 0)
		{
			// The mana of the +1
			if (it->dwContext < 3)
				CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(mana[it->dwContext])).ApplyTo(pSelectionPlayer);
			continue;
		}

		// The discard of the -2
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Hand)
			continue;
		BOOL bNonland = !pCard->GetCardType().IsLand();
		int nManaValue = (int)pCard->GetConvertedManaCost();
		CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pSelectionPlayer).ApplyTo(pCard);

		CCard* pTarget = (CCard*)dwContext2;
		if (bNonland && nManaValue > 0 && pCard->GetZoneId() != ZoneId::Hand && pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
			DealDamageToCreatureOrPlaneswalker(this, pTarget, nManaValue);
	}
}

//____________________________________________________________________________
//
CVivienMonstersAdvocateCard::CVivienMonstersAdvocateCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Vivien, Monsters' Advocate"), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, PlaneswalkerType::Vivien, 3)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CVivienMonstersAdvocateCard::OnCounterSelected))
	, m_nTurn(-1)
{
	// You may look at the top card of your library any time.
	// You may cast creature spells from the top of your library.
	// Not implemented: the engine can't cast cards from the library.

	// +1: Create a 3/3 green Beast creature token. Put your choice of a reach counter, a vigilance counter, or a trample
	// counter on it.
	AddLoyaltyAbility(this, +1, _T("Create a 3/3 green Beast creature token with a reach, vigilance or trample counter. Activates"),
		&CVivienMonstersAdvocateCard::BeforeBeast);

	// -2: When you next cast a creature spell this turn, search your library for a creature card with lesser mana value,
	// put it onto the battlefield, then shuffle.
	// (the delayed trigger is a trigger of Vivien: it's lost if Vivien leaves the battlefield)
	AddLoyaltyAbility(this, -2, _T("When you next cast a creature spell this turn, search your library for a creature card with lesser mana value. Activates"),
		&CVivienMonstersAdvocateCard::BeforeNextCreature);

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVivienMonstersAdvocateCard::SetCastContext));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CVivienMonstersAdvocateCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool CVivienMonstersAdvocateCard::BeforeBeast(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), BEAST_O_TOKEN_NAME, BEAST_O_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
	if (tokens.GetSize() == 0)
		return true;

	static LPCTSTR texts[] = { _T("Put a reach counter on it"), _T("Put a vigilance counter on it"), _T("Put a trample counter on it") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 3; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.strText = texts[i];
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController, (DWORD)tokens.GetAt(0));
	return true;
}

void CVivienMonstersAdvocateCard::OnCounterSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	static LPCTSTR counters[] = { REACH_COUNTER, VIGILANCE_COUNTER, TRAMPLE_COUNTER };

	CCard* pToken = (CCard*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && it->dwContext < 3 && pToken && pToken->GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(counters[it->dwContext], +1).ApplyTo(pToken);
}

bool CVivienMonstersAdvocateCard::BeforeNextCreature(CAbilityAction* pAction)
{
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CVivienMonstersAdvocateCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (m_nTurn != GetGame()->GetGameTurnNumber() || !pCard)
		return false;
	m_nTurn = -1;
	triggerContext.nValue1 = (DWORD)(int)pCard->GetConvertedManaCost();
	return true;
}

bool CVivienMonstersAdvocateCard::BeforeSearch(TriggeredAbility::TriggeredActionType* pAction)
{
	int nManaValue = (int)pAction->GetTriggerContext().nValue1;
	CCardFilter filter(_T("a creature card with lesser mana value"), _T("creature cards with lesser mana value"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new ConvertedManaCostComparer<std::less<int>>(nManaValue)));
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &filter, FALSE);
	return true;
}

//____________________________________________________________________________
//
#define SHARK_A_TOKEN_NAME				_T("Shark (A)")
#define SHARK_A_TOKEN_ID				55166
#define KRAKEN_C_TOKEN_NAME				_T("Kraken (C)")
#define KRAKEN_C_TOKEN_ID				55167
#define DINOSAUR_BA_TOKEN_NAME			_T("Dinosaur (BA)")
#define DINOSAUR_BA_TOKEN_ID			64167
#define FORESHADOW_COUNTER_IKO			_T("foreshadow counter")

// "Whenever you cycle a card, <effect>" (as Astral Slide in Onslaught, only your cards); returns the ability
template <class T>
static CAbility* AddWheneverYouCycleTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), bool bOptional)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardCycled > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->SetOptionalType(bOptional ? TriggeredAbility::OptionalType::Optional : TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

// "Whenever you cast a noncreature spell, <effect>"
template <class T>
static void AddNoncreatureCastTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("non-creatures")));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// Creates an X/X token with flying from a 0/0 token and X +1/+1 counters (Shark Typhoon)
static void CreateSharks(CGame* pGame, CPlayer* pPlayer, int nX)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(pGame, SHARK_A_TOKEN_NAME, SHARK_A_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pPlayer);
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (nX > 0)
			AddPlusCounter(tokens.GetAt(i), nX);
}

//____________________________________________________________________________
//
CBastionOfRemembranceCard::CBastionOfRemembranceCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Bastion of Remembrance"), CardType::GlobalEnchantment, nID,
		_T("2") BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, create a 1/1 white Human Soldier creature token.
	AddEnterTrigger(this, &CBastionOfRemembranceCard::BeforeSoldier);

	// Whenever a creature you control dies, each opponent loses 1 life and you gain 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBastionOfRemembranceCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CBastionOfRemembranceCard::BeforeSoldier(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), HUMAN_SOLDIER_A_TOKEN_NAME, HUMAN_SOLDIER_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CBastionOfRemembranceCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 1, TRUE);
	return true;
}

//____________________________________________________________________________
//
CColossificationCard::CColossificationCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Colossification"), nID,
		_T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT,
		Power(+20), Life(+20), CreatureKeyword::Null)
{
	// When this Aura enters, tap enchanted creature.
	AddEnterTrigger(this, &CColossificationCard::BeforeTap);
}

bool CColossificationCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pEnchanted = GetEnchantedOn();
	if (pEnchanted && pEnchanted->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pEnchanted);
	return true;
}

//____________________________________________________________________________
//
CDeathsOasisCard::CDeathsOasisCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Death's Oasis"), CardType::GlobalEnchantment, nID,
		WHITE_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	{
		// Whenever a nontoken creature you control dies, mill two cards. Then return a creature card with lesser mana value
		// than the creature that died from your graveyard to your hand. (the mana value in nValue1)
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDeathsOasisCard::SetDiesContext));
		cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CDeathsOasisCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {1}, Sacrifice this enchantment: You gain life equal to the greatest mana value among creatures you control.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("1")));
		cpAbility->AddSacrificeCost();
		cpAbility->SetAbilityText(_T("You gain life equal to the greatest mana value among creatures you control. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDeathsOasisCard::BeforeLife));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CDeathsOasisCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || !pCard->GetCardType().IsCreature() || CardTypeComparer(CardType::Token, false)(pCard))
		return false;
	triggerContext.nValue1 = (DWORD)(int)pCard->GetConvertedManaCost();
	return true;
}

bool CDeathsOasisCard::BeforeReturn(TriggeredAbility::TriggeredActionType* pAction)
{
	CPlayer* pController = pAction->GetController();
	Mill(pController, 2);

	int nManaValue = (int)pAction->GetTriggerContext().nValue1;
	CCardFilter filter(_T("a creature card with lesser mana value"), _T("creature cards with lesser mana value"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new ConvertedManaCostComparer<std::less<int>>(nManaValue)));
	if (filter.CountIncluded(pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 1, 1, &filter, ZoneId::Hand, MoveType::Others);
	return true;
}

bool CDeathsOasisCard::BeforeLife(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	int nMax = 0;
	for (int i = 0; i < creatures.GetSize(); ++i)
		if ((int)creatures.GetAt(i)->GetConvertedManaCost() > nMax)
			nMax = (int)creatures.GetAt(i)->GetConvertedManaCost();
	if (nMax > 0)
		GainLife(this, pAction->GetController(), nMax);
	return true;
}

//____________________________________________________________________________
//
CEscapeProtocolCard::CEscapeProtocolCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Escape Protocol"), CardType::GlobalEnchantment, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Enchantment)
{
	// Whenever you cycle a card, you may pay {1}. When you do, exile target artifact or creature you control, then return it
	// to the battlefield under its owner's control. (the target is chosen when it triggers)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardCycled > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1"));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false));
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEscapeProtocolCard::BeforeFlicker));
	AddAbility(cpAbility.GetPointer());
}

bool CEscapeProtocolCard::BeforeFlicker(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;

	CPlayer* pOwner = pTarget->GetOwner();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	if (pTarget->GetZoneId() == ZoneId::Exile)
		CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pOwner).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CMysticSubdualCard::CMysticSubdualCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Mystic Subdual"), nID,
		_T("1") BLUE_MANA_TEXT,
		Power(-2), Life(+0), CreatureKeyword::Null)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Enchanted creature gets -2/-0 and loses all abilities.
	// Partial: it doesn't lose its abilities (the engine can't remove all abilities).
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
}

//____________________________________________________________________________
//
COffspringsRevengeCard::COffspringsRevengeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Offspring's Revenge"), CardType::GlobalEnchantment, nID,
		_T("2") RED_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_CreatureFilter(_T("a red, white, or black creature card"), _T("red, white, or black creature cards"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false),
			new CardTypeComparer(CardType::Red | CardType::White | CardType::Black, false)))
{
	// At the beginning of combat on your turn, exile target red, white, or black creature card from your graveyard. Create a
	// token that's a copy of that card, except it's 1/1. It gains haste until your next turn.
	// Partial: the card is chosen on resolution (it isn't a target).
	AddStepTrigger<COffspringsRevengeCard>(this, NodeId::BeginningOfCombatStep, false, NULL, &COffspringsRevengeCard::BeforeCopy);
}

bool COffspringsRevengeCard::BeforeCopy(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);

	CCountedCardContainer candidates;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		if (m_CreatureFilter.IsCardIncluded(pGraveyard->GetAt(i)))
			candidates.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
	if (candidates.GetSize() == 0)
		return true;

	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 1, 1, &m_CreatureFilter, ZoneId::Exile, MoveType::Others);
	for (int i = 0; i < candidates.GetSize(); ++i)
	{
		CCard* pCard = candidates.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Exile)
			continue;
		CCountedCardContainer tokens;
		CCardCopyModifier(GetGame(), this, NULL, NULL, &tokens).ApplyTo(pCard);
		for (int j = 0; j < tokens.GetSize(); ++j)
		{
			SetBasePowerToughness(tokens.GetAt(j), 1, 1, FALSE);
			CreatureKeywordUntilYourNextTurn(tokens.GetAt(j), CreatureKeyword::Haste, pController);
		}
	}
	return true;
}

//____________________________________________________________________________
//
COminousSeasCard::COminousSeasCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Ominous Seas"), CardType::GlobalEnchantment, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Enchantment)
{
	{
		// Whenever you draw a card, put a foreshadow counter on this enchantment.
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COminousSeasCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// Remove eight foreshadow counters from this enchantment: Create an 8/8 blue Kraken creature token.
		counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this, _T(""),
				KRAKEN_C_TOKEN_NAME, KRAKEN_C_TOKEN_ID, 1));
		cpAbility->GetCost().AddCounterCost(GetCounterContainer()->GetCounter(FORESHADOW_COUNTER_IKO), -8);
		AddAbility(cpAbility.GetPointer());
	}

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool COminousSeasCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(FORESHADOW_COUNTER_IKO, +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CPrimalEmpathyCard::CPrimalEmpathyCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Primal Empathy"), CardType::GlobalEnchantment, nID,
		_T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CPrimalEmpathyCard::OnCreatureSelected))
{
	// At the beginning of your upkeep, draw a card if you control a creature with the greatest power among creatures on the
	// battlefield. Otherwise, put a +1/+1 counter on a creature you control.
	AddStepTrigger<CPrimalEmpathyCard>(this, NodeId::UpkeepStep, false, NULL, &CPrimalEmpathyCard::BeforeEmpathy);
}

bool CPrimalEmpathyCard::BeforeEmpathy(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();

	// The greatest power among all creatures, and the greatest power among yours
	int nGreatest = 0, nYours = 0;
	BOOL bAny = FALSE, bYours = FALSE;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), pPlayer, TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
		{
			CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
			if (!pCreature)
				continue;
			int nPower = (int)pCreature->GetPower();
			if (!bAny || nPower > nGreatest)
				nGreatest = nPower;
			bAny = TRUE;
			if (pPlayer == pController && (!bYours || nPower > nYours))
			{
				nYours = nPower;
				bYours = TRUE;
			}
		}
	}

	if (bYours && nYours >= nGreatest)
	{
		DrawCards(GetGame(), pController, 1);
		return true;
	}

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pController, TRUE, creatures);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)creatures.GetAt(i);
		entry.cpAssociatedCard = creatures.GetAt(i);
		entry.strText.Format(_T("Put a +1/+1 counter on %s"), creatures.GetAt(i)->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController);
	return true;
}

void CPrimalEmpathyCard::OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard && pCard->GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(pCard, 1);
	}
}

//____________________________________________________________________________
//
CReconnaissanceMissionCard::CReconnaissanceMissionCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Reconnaissance Mission"), CardType::GlobalEnchantment, nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Enchantment)
{
	{
		// Whenever a creature you control deals combat damage to a player, you may draw a card.
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CReconnaissanceMissionCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CReconnaissanceMissionCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CReptilianReflectionCard::CReptilianReflectionCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Reptilian Reflection"), CardType::GlobalEnchantment, nID,
		_T("2") RED_MANA_TEXT, AbilityType::Enchantment)
{
	// Whenever you cycle a card, you may have this enchantment become a 5/4 Dinosaur creature with trample and haste in
	// addition to its other types until end of turn. (the IsAlsoA creature Dinosaur (BA), as Sydri)
	AddWheneverYouCycleTrigger(this, &CReptilianReflectionCard::BeforeAnimate, true);
}

bool CReptilianReflectionCard::BeforeAnimate(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield || GetIsAlsoA())
		return true;

	CCardIsAlsoAModifier* pAnimate = new CCardIsAlsoAModifier(DINOSAUR_BA_TOKEN_NAME, DINOSAUR_BA_TOKEN_ID, pAction->GetController());
	CScheduledCardModifier pRemove = CScheduledCardModifier(GetGame(), pAnimate,
		TurnNumberDelta(-1), NodeId::CleanupStep2, true, CScheduledCardModifier::Operation::RemoveFromLater);
	pAnimate->ApplyTo(this);
	pRemove.ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CSanctuaryLockdownCard::CSanctuaryLockdownCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Sanctuary Lockdown"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_HumanFilter(_T("an untapped Human you control"), _T("untapped Humans you control"),
		new CreatureTypeComparer(CREATURE_TYPE(Human), false))
{
	{
		// Humans you control get +1/+1.
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CreatureTypeComparer(CREATURE_TYPE(Human), false),
				Power(+1), Life(+1)));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {2}, Tap two untapped Humans you control: Tap target creature an opponent controls.
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this,
				_T("2"),
				new AnyCreatureComparer, FALSE));
		cpAbility->GetCost().AddTapCardCost(2, &m_HumanFilter);
		cpAbility->GetTargeting()->SetIncludeNonControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSanctuaryLockdownCard::BeforeTap));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSanctuaryLockdownCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CSharkTyphoonCard::CSharkTyphoonCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Shark Typhoon"), CardType::GlobalEnchantment, nID,
		_T("5") BLUE_MANA_TEXT, AbilityType::Enchantment)
{
	{
		// Whenever you cast a noncreature spell, create an X/X blue Shark creature token with flying, where X is that spell's
		// mana value. (X in nValue1)
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("non-creatures")));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSharkTyphoonCard::SetCastContext));
		cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CSharkTyphoonCard::BeforeShark));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// Cycling {X}{1}{U}. When you cycle this card, create an X/X blue Shark creature token with flying.
		// (the token is created as the cycling ability resolves, before drawing)
		counted_ptr<CActivatedAbility<CCyclingSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CCyclingSpell>>(this, _T("1") BLUE_MANA_TEXT));
		cpAbility->SetHandOnly();
		cpAbility->AddDiscardCost();
		cpAbility->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSharkTyphoonCard::BeforeCycleShark));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSharkTyphoonCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	triggerContext.nValue1 = pCard ? (DWORD)(int)pCard->GetConvertedManaCost() : 0;
	return true;
}

bool CSharkTyphoonCard::BeforeShark(TriggeredAbility::TriggeredActionType* pAction)
{
	CreateSharks(GetGame(), pAction->GetController(), (int)pAction->GetTriggerContext().nValue1);
	return true;
}

bool CSharkTyphoonCard::BeforeCycleShark(CAbilityAction* pAction)
{
	CreateSharks(GetGame(), pAction->GetController(), GetX(pAction));
	return true;
}

//____________________________________________________________________________
//
CSolidFootingCard::CSolidFootingCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Solid Footing"), nID,
		WHITE_MANA_TEXT,
		Power(+1), Life(+1), CreatureKeyword::Null)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// As long as enchanted creature has vigilance, it assigns combat damage equal to its toughness rather than its power.
	// Not implemented: the engine only has this effect for all the creatures of a player.
}

//____________________________________________________________________________
//
CSongOfCreationCard::CSongOfCreationCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Song of Creation"), CardType::GlobalEnchantment, nID,
		_T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT, AbilityType::Enchantment)
{
	{
		// You may play an additional land on each of your turns.
		counted_ptr<CPlayExtraLandEnchantment> cpAbility(
			::CreateObject<CPlayExtraLandEnchantment>(this, +1));
		cpAbility->SetAffectControllerOnly();
		AddAbility(cpAbility.GetPointer());
	}
	{
		// Whenever you cast a spell, draw two cards.
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSongOfCreationCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, discard your hand.
	AddStepTrigger<CSongOfCreationCard>(this, NodeId::EndStep, false, NULL, &CSongOfCreationCard::BeforeDiscard);
}

bool CSongOfCreationCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

bool CSongOfCreationCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	CCountedCardContainer cards;
	for (int i = 0; i < pHand->GetSize(); ++i)
		cards.AddCard(pHand->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Hand)
			CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pController).ApplyTo(cards.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CTitansNestCard::CTitansNestCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Titans' Nest"), CardType::GlobalEnchantment, nID,
		_T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Enchantment)
{
	// At the beginning of your upkeep, surveil 1.
	AddStepTrigger<CTitansNestCard>(this, NodeId::UpkeepStep, false, NULL, &CTitansNestCard::BeforeSurveil);

	// Exile a card from your graveyard: Add {C}. Spend this mana only to cast a spell that's one or more colors without {X}
	// in its mana cost.
	// Partial: the mana can be spent on anything (the engine has no mana with spending restrictions).
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, _T("1")));
	cpAbility->GetCost().AddExileGraveyardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	AddAbility(cpAbility.GetPointer());
}

bool CTitansNestCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CWeaponizeTheMonstersCard::CWeaponizeTheMonstersCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Weaponize the Monsters"), CardType::GlobalEnchantment, nID,
		RED_MANA_TEXT, AbilityType::Enchantment)
{
	// {2}, Sacrifice a creature: This enchantment deals 2 damage to any target.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this,
			_T("2"),
			NewCreatureOrPlaneswalkerComparer(), TRUE));
	cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWeaponizeTheMonstersCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CWeaponizeTheMonstersCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 2);
	return false;
}

//____________________________________________________________________________
//
CWhirlwindOfThoughtCard::CWhirlwindOfThoughtCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Whirlwind of Thought"), CardType::GlobalEnchantment, nID,
		_T("1") BLUE_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// Whenever you cast a noncreature spell, draw a card.
	AddNoncreatureCastTrigger(this, &CWhirlwindOfThoughtCard::BeforeDraw);
}

bool CWhirlwindOfThoughtCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CCrystalBase::CCrystalBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2, LPCTSTR strMana3)
	: CInPlaySpellCard(pGame, strCardName, CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
{
	// {T}: Add one of the three colors.
	LPCTSTR mana[] = { strMana1, strMana2, strMana3 };
	for (int i = 0; i < 3; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}

	// Cycling {2}
	AddCycling(this, _T("2"));
}

//____________________________________________________________________________
//
CIndathaCrystalCard::CIndathaCrystalCard(CGame* pGame, UINT nID)
	: CCrystalBase(pGame, _T("Indatha Crystal"), nID, WHITE_MANA_TEXT, BLACK_MANA_TEXT, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CKetriaCrystalCard::CKetriaCrystalCard(CGame* pGame, UINT nID)
	: CCrystalBase(pGame, _T("Ketria Crystal"), nID, GREEN_MANA_TEXT, BLUE_MANA_TEXT, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CRaugrinCrystalCard::CRaugrinCrystalCard(CGame* pGame, UINT nID)
	: CCrystalBase(pGame, _T("Raugrin Crystal"), nID, BLUE_MANA_TEXT, RED_MANA_TEXT, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CSavaiCrystalCard::CSavaiCrystalCard(CGame* pGame, UINT nID)
	: CCrystalBase(pGame, _T("Savai Crystal"), nID, RED_MANA_TEXT, WHITE_MANA_TEXT, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CZagothCrystalCard::CZagothCrystalCard(CGame* pGame, UINT nID)
	: CCrystalBase(pGame, _T("Zagoth Crystal"), nID, BLACK_MANA_TEXT, GREEN_MANA_TEXT, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CSleeperDartCard::CSleeperDartCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Sleeper Dart"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
{
	// When this artifact enters, draw a card.
	AddEnterTrigger(this, &CSleeperDartCard::BeforeDraw);

	// {T}, Sacrifice this artifact: Target creature doesn't untap during its controller's next untap step.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this,
			_T(""),
			new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSleeperDartCard::BeforeSkip));
	AddAbility(cpAbility.GetPointer());
}

bool CSleeperDartCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CSleeperDartCard::BeforeSkip(CAbilityAction* pAction)
{
	// (as TapAndSkipUntap, without tapping it)
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;

	CScheduledCardModifier pSkip = CScheduledCardModifier(GetGame(),
		new CCardKeywordModifier(CardKeyword::NoUntapInUntapPhase, TRUE, FALSE),
		TurnNumberDelta(-1), NodeId::UpkeepStep, true, CScheduledCardModifier::Operation::ApplyToNowRemoveLater,
		CScheduledCardModifier::DeltaOption::CustomPlayerTurn, pTarget->GetController());
	pSkip.ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CSpringjawTrapCard::CSpringjawTrapCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Springjaw Trap"), CardType::Artifact, nID,
		_T("1"), AbilityType::Artifact)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// {4}, {T}, Sacrifice this artifact: It deals 3 damage to any target.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this,
			_T("4"),
			NewCreatureOrPlaneswalkerComparer(), TRUE));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSpringjawTrapCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CSpringjawTrapCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 3);
	return false;
}

//____________________________________________________________________________
//
CTheOzolithCard::CTheOzolithCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Ozolith"), CardType::_LegendaryArtifact, nID,
		_T("1"), AbilityType::Artifact)
{
	{
		// (keeps the counters of your creatures, as they change)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTheOzolithCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// Whenever a creature you control leaves the battlefield, if it had counters on it, put those counters on The
		// Ozolith.
		// Partial: the counters are put without using the stack (in the context function).
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::_AllZones));

		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTheOzolithCard::SetLeaveContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// At the beginning of combat on your turn, if The Ozolith has counters on it, you may move all counters from The
		// Ozolith onto target creature.
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::BeginningOfCombatStep));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTheOzolithCard::SetCombatContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheOzolithCard::BeforeMove));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CTheOzolithCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value)
{
	if (pFromCard && pFromCard != this && pFromCard->GetZoneId() == ZoneId::Battlefield && pFromCard->GetCardType().IsCreature())
		m_Counters[pFromCard][CString(name)] = n_value;
	return false;
}

bool CTheOzolithCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard == this)
		return false;

	std::map<CCard*, std::map<CString, int> >::iterator it = m_Counters.find(pCard);
	if (it == m_Counters.end())
		return false;

	if (GetZoneId() == ZoneId::Battlefield && pCard->GetCardType().IsCreature())
	{
		CTheOzolithCard* pThis = const_cast<CTheOzolithCard*>(this);
		for (std::map<CString, int>::const_iterator c = it->second.begin(); c != it->second.end(); ++c)
			if (c->second > 0)
				CCardCounterModifier(c->first, c->second).ApplyTo(pThis);
	}
	m_Counters.erase(it);
	return false;
}

bool CTheOzolithCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetCounterContainer()->HasAnyCounters();
}

bool CTheOzolithCard::BeforeMove(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;

	// The counters of The Ozolith (moved after collecting them)
	std::vector<std::pair<CString, int> > counters;
	GetCounterContainer()->ForEachCounter([&counters](Counter* pCounter)
	{
		if (pCounter->GetCount() > 0)
			counters.push_back(std::make_pair(pCounter->GetName(), pCounter->GetCount()));
	});

	for (size_t i = 0; i < counters.size(); ++i)
	{
		CCardCounterModifier(counters[i].first, -counters[i].second).ApplyTo(this);
		CCardCounterModifier(counters[i].first, counters[i].second).ApplyTo(pTarget);
	}
	return false;
}

//____________________________________________________________________________
//
#define DINOSAUR_B_TOKEN_NAME			_T("Dinosaur (B)")
#define DINOSAUR_B_TOKEN_ID				55168

// "If {C1}{C2} was spent to cast this spell" (the Mythos): at least one mana of each color in the cost paid.
// Note: the engine chooses the mana that pays the generic part of the cost.
static BOOL WasSpent(CAbilityAction* pAction, CManaPool::Color color1, CManaPool::Color color2)
{
	const CManaPool& pool = pAction->GetCostConfigEntry().GetManaPool();
	return pool.GetMana(color1) >= 1 && pool.GetMana(color2) >= 1;
}

// The player controls a creature with the creature keyword
static BOOL ControlsCreatureWith(CPlayer* pPlayer, CreatureKeyword keyword)
{
	CCardFilter filter(_T("a creature"), _T("creatures"),
		new AndCardComparer(new AnyCreatureComparer, new CreatureKeywordComparer(keyword, false)));
	return filter.CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > 0;
}

// A permanent card (not an instant or a sorcery)
static CardComparer* NewPermanentCardComparer()
{
	return new NegateCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false));
}

//____________________________________________________________________________
//
CBoonOfTheWishGiverCard::CBoonOfTheWishGiverCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Boon of the Wish-Giver"), CardType::Sorcery, nID)
{
	// Draw four cards.
	counted_ptr<CDrawCardSpell> cpSpell(
		::CreateObject<CDrawCardSpell>(this, AbilityType::Sorcery, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, 4));
	AddSpell(cpSpell.GetPointer());

	// Cycling {1}
	AddCycling(this, _T("1"));
}

//____________________________________________________________________________
//
CCallOfTheDeathDwellerCard::CCallOfTheDeathDwellerCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Call of the Death-Dweller"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CCallOfTheDeathDwellerCard::OnSelected))
{
	// Return up to two target creature cards with total mana value 3 or less from your graveyard to the battlefield. Put a
	// deathtouch counter on either of them. Then put a menace counter on either of them.
	// Partial: the cards are chosen on resolution (they aren't targets).
	AddSorcery(this, _T("2") BLACK_MANA_TEXT, &CCallOfTheDeathDwellerCard::BeforeReturn);
}

bool CCallOfTheDeathDwellerCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);

	// Up to two cards, one at a time, so that the total mana value is 3 or less
	CCountedCardContainer returned;
	int nLeft = 3;
	for (int n = 0; n < 2; ++n)
	{
		CCardFilter filter(_T("a creature card"), _T("creature cards"),
			new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new ConvertedManaCostComparer<std::less_equal<int>>(nLeft)));
		CCountedCardContainer candidates;
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
			if (filter.IsCardIncluded(pGraveyard->GetAt(i)))
				candidates.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
		if (candidates.GetSize() == 0)
			break;

		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, &filter, ZoneId::Battlefield, MoveType::Others);
		BOOL bMoved = FALSE;
		for (int i = 0; i < candidates.GetSize(); ++i)
			if (candidates.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			{
				returned.AddCard(candidates.GetAt(i), CardPlacement::Top);
				nLeft -= (int)candidates.GetAt(i)->GetConvertedManaCost();
				bMoved = TRUE;
			}
		if (!bMoved)
			break;
	}

	if (returned.GetSize() == 1)
	{
		CCardCounterModifier(DEATHTOUCH_COUNTER, +1).ApplyTo(returned.GetAt(0));
		CCardCounterModifier(MENACE_COUNTER, +1).ApplyTo(returned.GetAt(0));
	}
	else if (returned.GetSize() == 2)
	{
		// The deathtouch counter (context 0), then the menace counter (context 1)
		std::vector<SelectionEntry> entries;
		for (int i = 0; i < 2; ++i)
		{
			SelectionEntry entry;
			entry.dwContext = (DWORD)returned.GetAt(i);
			entry.cpAssociatedCard = returned.GetAt(i);
			entry.strText.Format(_T("Put a deathtouch counter on %s"), returned.GetAt(i)->GetCardName(TRUE));
			entries.push_back(entry);
		}
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController, 0, (DWORD)returned.GetAt(0), (DWORD)returned.GetAt(1));
	}
	return true;
}

void CCallOfTheDeathDwellerCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (!it->bSelected || !pCard || pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		CCardCounterModifier(dwContext1 == 0 ? DEATHTOUCH_COUNTER : MENACE_COUNTER, +1).ApplyTo(pCard);
	}

	if (dwContext1 == 0)
	{
		// Then the menace counter
		std::vector<SelectionEntry> entries;
		CCard* cards[] = { (CCard*)dwContext2, (CCard*)dwContext3 };
		for (int i = 0; i < 2; ++i)
		{
			SelectionEntry entry;
			entry.dwContext = (DWORD)cards[i];
			entry.cpAssociatedCard = cards[i];
			entry.strText.Format(_T("Put a menace counter on %s"), cards[i]->GetCardName(TRUE));
			entries.push_back(entry);
		}
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pSelectionPlayer, 1);
	}
}

//____________________________________________________________________________
//
CChargeOfTheForeverBeastCard::CChargeOfTheForeverBeastCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Charge of the Forever-Beast"), CardType::Sorcery, nID)
	, m_CreatureFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	// As an additional cost to cast this spell, reveal a creature card from your hand.
	// Charge of the Forever-Beast deals damage to target creature or planeswalker equal to the revealed card's power.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
			_T("2") GREEN_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), FALSE));
	cpSpell->GetCost().AddRevealCardCost(1, &m_CreatureFilter);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CChargeOfTheForeverBeastCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CChargeOfTheForeverBeastCard::BeforeDamage(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	if (targets.GetSize() == 0 || targets.GetAt(0)->GetZoneId() != ZoneId::Battlefield)
		return false;

	int nPower = 0;
	const CCountedCardContainer* pRevealed = pAction->GetCostConfigEntry().GetRevealCards();
	if (pRevealed && pRevealed->GetSize() > 0)
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pRevealed->GetAt(0));
		if (pCreature)
			nPower = (int)pCreature->GetPower();
	}
	if (nPower > 0)
		DealDamageToCreatureOrPlaneswalker(this, targets.GetAt(0), nPower);
	return false;
}

//____________________________________________________________________________
//
CEerieUltimatumCard::CEerieUltimatumCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Eerie Ultimatum"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CEerieUltimatumCard::OnSelected))
{
	// Return any number of permanent cards with different names from your graveyard to the battlefield.
	// (if two chosen cards have the same name, only the first one returns)
	AddSorcery(this, WHITE_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT,
		&CEerieUltimatumCard::BeforeReturn);
}

bool CEerieUltimatumCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	std::auto_ptr<CardComparer> apPermanent(NewPermanentCardComparer());

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCard* pCard = pGraveyard->GetAt(i);
		if (!(*apPermanent)(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Return %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, (int)entries.size(), NULL, pController);
	return true;
}

void CEerieUltimatumCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	std::set<CString> names;
	CCountedCardContainer cards;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (!it->bSelected || pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		CString strName = pCard->GetCardName();
		if (names.find(strName) != names.end())
			continue;
		names.insert(strName);
		cards.AddCard(pCard, CardPlacement::Top);
	}
	for (int i = 0; i < cards.GetSize(); ++i)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(cards.GetAt(i));
}

//____________________________________________________________________________
//
CExtinctionEventCard::CExtinctionEventCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Extinction Event"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CExtinctionEventCard::OnSelected))
{
	// Choose odd or even. Exile each creature with mana value of the chosen quality. (Zero is even.)
	AddSorcery(this, _T("3") BLACK_MANA_TEXT, &CExtinctionEventCard::BeforeChoose);
}

bool CExtinctionEventCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.strText = _T("Odd: exile each creature with odd mana value");
	entries.push_back(entry);
	entry.dwContext = 0;
	entry.strText = _T("Even: exile each creature with even mana value");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CExtinctionEventCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		int nOdd = (int)it->dwContext;
		CCountedCardContainer exiled;
		for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		{
			CCountedCardContainer creatures;
			GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
			for (int i = 0; i < creatures.GetSize(); ++i)
				if (((int)creatures.GetAt(i)->GetConvertedManaCost() % 2) == nOdd)
					exiled.AddCard(creatures.GetAt(i), CardPlacement::Top);
		}
		for (int i = 0; i < exiled.GetSize(); ++i)
			if (exiled.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
				CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(exiled.GetAt(i));
	}
}

//____________________________________________________________________________
//
CForbiddenFriendshipCard::CForbiddenFriendshipCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Forbidden Friendship"), CardType::Sorcery, nID)
{
	// Create a 1/1 red Dinosaur creature token with haste and a 1/1 white Human Soldier creature token.
	AddSorcery(this, _T("1") RED_MANA_TEXT, &CForbiddenFriendshipCard::BeforeTokens);
}

bool CForbiddenFriendshipCard::BeforeTokens(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), DINOSAUR_B_TOKEN_NAME, DINOSAUR_B_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	CTokenCreationModifier(GetGame(), HUMAN_SOLDIER_A_TOKEN_NAME, HUMAN_SOLDIER_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGenesisUltimatumCard::CGenesisUltimatumCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Genesis Ultimatum"), CardType::Sorcery, nID)
	, m_PermanentFilter(_T("a permanent card"), _T("permanent cards"), NewPermanentCardComparer())
{
	// Look at the top five cards of your library. Put any number of permanent cards from among them onto the battlefield and
	// the rest into your hand. Exile Genesis Ultimatum.
	CGenericSpell* pSpell = AddSorcery(this,
		GREEN_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT,
		&CGenesisUltimatumCard::BeforeLook);
	pSpell->SetToZoneIfSuccess(ZoneId::Exile, TRUE);
}

bool CGenesisUltimatumCard::BeforeLook(CAbilityAction* pAction)
{
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 5,
		CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(5),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::AllPlayers, &m_PermanentFilter,
		ZoneId::Battlefield, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.SetReorderInformation(true, ZoneId::Hand, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
	pModifier.ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGoForBloodCard::CGoForBloodCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Go for Blood"), CardType::Sorcery, nID)
{
	// Target creature you control fights target creature you don't control.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery,
			_T("1") RED_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGoForBloodCard::BeforeFight));
	AddSpell(cpSpell.GetPointer());

	// Cycling {1}
	AddCycling(this, _T("1"));
}

bool CGoForBloodCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	if (pCard1 && pCard2)
		Fight(pCard1, pCard2);
	return false;
}

//____________________________________________________________________________
//
CGustOfWindCard::CGustOfWindCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Gust of Wind"), CardType::Sorcery, nID)
{
	// This spell costs {2} less to cast if you control a creature with flying. (the cheaper spell only then, as Academy
	// Journeymage)
	// Return target nonland permanent you don't control to its owner's hand. Draw a card.
	LPCTSTR costs[] = { _T("3") BLUE_MANA_TEXT, _T("1") BLUE_MANA_TEXT };
	for (int i = 0; i < 2; ++i)
	{
		CTargetMoveCardSpell* pSpell = AddMoveSorcery(this, costs[i],
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), ZoneId::Hand, MoveType::Others);
		pSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();
		pSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGustOfWindCard::BeforeDraw));
		if (i == 0)
			AddPlayableIf(this, pSpell, &CGustOfWindCard::HasNoFlyer);
		else
		{
			pSpell->SetMainSpell(FALSE);
			AddPlayableIf(this, pSpell, &CGustOfWindCard::HasFlyer);
		}
	}
}

bool CGustOfWindCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

BOOL CGustOfWindCard::HasFlyer(BOOL bIncludeTricks)
{
	return ControlsCreatureWith(GetController(), CreatureKeyword::Flying);
}

BOOL CGustOfWindCard::HasNoFlyer(BOOL bIncludeTricks)
{
	return !ControlsCreatureWith(GetController(), CreatureKeyword::Flying);
}

//____________________________________________________________________________
//
CInspiredUltimatumCard::CInspiredUltimatumCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Inspired Ultimatum"), CardType::Sorcery, nID)
{
	// Target player gains 5 life, Inspired Ultimatum deals 5 damage to any target, then you draw five cards.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery,
			BLUE_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT,
			FALSE_CARD_COMPARER, TRUE,
			NewCreatureOrPlaneswalkerComparer(), TRUE, _T("")));
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CInspiredUltimatumCard::BeforeUltimatum));
	AddSpell(cpSpell.GetPointer());
}

bool CInspiredUltimatumCard::BeforeUltimatum(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return false;

	CPlayer* pPlayer = (CPlayer*)pDoubleAction->GetTargetGroup1().GetFirstPlayerSubject();
	if (pPlayer)
		GainLife(this, pPlayer, 5);

	CPlayer* pDamagedPlayer = (CPlayer*)pDoubleAction->GetTargetGroup2().GetFirstPlayerSubject();
	if (pDamagedPlayer)
		CLifeModifier(Life(-5), this, PreventableType::Preventable, DamageType::SpellDamage | DamageType::NonCombatDamage).ApplyTo(pDamagedPlayer);
	else
	{
		CCountedCardContainer cards;
		pDoubleAction->GetTargetGroup2().GetCardSubjects(cards);
		if (cards.GetSize() > 0 && cards.GetAt(0)->GetZoneId() == ZoneId::Battlefield)
			DealDamageToCreatureOrPlaneswalker(this, cards.GetAt(0), 5);
	}

	DrawCards(GetGame(), pAction->GetController(), 5);
	return false;
}

//____________________________________________________________________________
//
CMemoryLeakCard::CMemoryLeakCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Memory Leak"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CMemoryLeakCard::OnSelected))
{
	// Target opponent reveals their hand. You choose a nonland card from that player's graveyard or hand and exile it.
	CTargetSpell* pSpell = AddPlayerSorcery(this, _T("2") BLACK_MANA_TEXT, &CMemoryLeakCard::BeforeChoose);
	pSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();

	// Cycling {1}
	AddCycling(this, _T("1"));
}

bool CMemoryLeakCard::BeforeChoose(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (!pOpponent)
		return false;

	std::vector<SelectionEntry> entries;
	ZoneId zones[] = { ZoneId::Hand, ZoneId::Graveyard };
	for (int z = 0; z < 2; ++z)
	{
		CZone* pZone = pOpponent->GetZoneById(zones[z]);
		for (int i = 0; i < pZone->GetSize(); ++i)
		{
			CCard* pCard = pZone->GetAt(i);
			if (pCard->GetCardType().IsLand())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(z == 0 ? _T("Exile %s (hand)") : _T("Exile %s (graveyard)"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return false;
}

void CMemoryLeakCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (!it->bSelected)
			continue;
		if (pCard->GetZoneId() == ZoneId::Hand)
			CMoveCardModifier(ZoneId::Hand, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		else if (pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CMigrationPathCard::CMigrationPathCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Migration Path"), CardType::Sorcery, nID)
{
	// Search your library for up to two basic land cards, put them onto the battlefield tapped, then shuffle.
	AddSorcery(this, _T("3") GREEN_MANA_TEXT, &CMigrationPathCard::BeforeSearch);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CMigrationPathCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 2, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	return true;
}

//____________________________________________________________________________
//
CMonstrousStepCard::CMonstrousStepCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Monstrous Step"), CardType::Sorcery, nID)
{
	// Target creature gets +7/+7 until end of turn. Up to one other target creature blocks it this turn if able.
	// Partial: without the forced block (the engine has no "must block").
	AddCreatureSorcery(this, _T("4") GREEN_MANA_TEXT, Characteristic::Positive, &CMonstrousStepCard::BeforePump);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CMonstrousStepCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	if (targets.GetSize() > 0 && targets.GetAt(0)->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(targets.GetAt(0), +7, +7);
	return false;
}

//____________________________________________________________________________
//
CMutualDestructionCard::CMutualDestructionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mutual Destruction"), CardType::Sorcery, nID)
{
	// This spell has flash as long as you control a permanent with flash.
	// Not implemented: the engine has no conditional flash for a spell.

	// As an additional cost to cast this spell, sacrifice a creature. Destroy target creature.
	CTargetMoveCardSpell* pSpell = AddMoveSorcery(this, BLACK_MANA_TEXT, new AnyCreatureComparer, ZoneId::Graveyard, MoveType::Destroy);
	pSpell->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
}

//____________________________________________________________________________
//
CMythosOfBrokkosCard::CMythosOfBrokkosCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mythos of Brokkos"), CardType::Sorcery, nID)
	, m_PermanentFilter(_T("a permanent card"), _T("permanent cards"), NewPermanentCardComparer())
{
	// If {U}{B} was spent to cast this spell, search your library for a card, put that card into your graveyard, then
	// shuffle. Return up to two permanent cards from your graveyard to your hand.
	// Partial: the cards are chosen on resolution (they aren't targets).
	AddSorcery(this, _T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, &CMythosOfBrokkosCard::BeforeReturn);
}

bool CMythosOfBrokkosCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (WasSpent(pAction, CManaPool::Color::Blue, CManaPool::Color::Black))
		SearchToGraveyard(GetGame(), pController, 1, CCardFilter::GetFilter(_T("cards")));

	if (m_PermanentFilter.CountIncluded(pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer()) > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 2, &m_PermanentFilter, ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CMythosOfIllunaCard::CMythosOfIllunaCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mythos of Illuna"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CMythosOfIllunaCard::OnSelected))
{
	// Create a token that's a copy of target permanent. If {R}{G} was spent to cast this spell, instead create a token
	// that's a copy of that permanent, except the token has "When this token enters, if it's a creature, it fights up to
	// one target creature you don't control."
	// Partial: with {R}{G}, the token fights a creature chosen on resolution (it isn't a target).
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
			_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT,
			new TrueCardComparer, FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMythosOfIllunaCard::BeforeCopy));
	AddSpell(cpSpell.GetPointer());
}

bool CMythosOfIllunaCard::BeforeCopy(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	if (targets.GetSize() == 0 || targets.GetAt(0)->GetZoneId() != ZoneId::Battlefield)
		return false;

	CPlayer* pController = pAction->GetController();
	CCountedCardContainer tokens;
	CCardCopyModifier(GetGame(), this, NULL, NULL, &tokens).ApplyTo(targets.GetAt(0));

	if (!WasSpent(pAction, CManaPool::Color::Red, CManaPool::Color::Green))
		return false;

	for (int i = 0; i < tokens.GetSize(); ++i)
	{
		CCard* pToken = tokens.GetAt(i);
		if (!pToken->GetCardType().IsCreature() || pToken->GetZoneId() != ZoneId::Battlefield)
			continue;

		std::vector<SelectionEntry> entries;
		for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		{
			CPlayer* pPlayer = GetGame()->GetPlayer(ip);
			if (pPlayer == pController)
				continue;
			CCountedCardContainer creatures;
			GetCreatures(GetGame(), pPlayer, TRUE, creatures);
			for (int j = 0; j < creatures.GetSize(); ++j)
			{
				SelectionEntry entry;
				entry.dwContext = (DWORD)creatures.GetAt(j);
				entry.cpAssociatedCard = creatures.GetAt(j);
				entry.strText.Format(_T("Fight %s"), creatures.GetAt(j)->GetCardName(TRUE));
				entries.push_back(entry);
			}
		}
		if (!entries.empty())
			m_Selection.AddSelectionRequest(entries, 0, 1, NULL, pController, (DWORD)pToken);
	}
	return false;
}

void CMythosOfIllunaCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pToken = (CCard*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pToken && pToken->GetZoneId() == ZoneId::Battlefield && pCard->GetZoneId() == ZoneId::Battlefield)
			Fight(pToken, pCard);
	}
}

//____________________________________________________________________________
//
CMythosOfVadrokCard::CMythosOfVadrokCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mythos of Vadrok"), CardType::Sorcery, nID)
{
	// Mythos of Vadrok deals 5 damage divided as you choose among any number of target creatures and/or planeswalkers. If
	// {W}{U} was spent to cast this spell, until your next turn, those permanents can't attack or block and their activated
	// abilities can't be activated.
	// Partial: only creatures (damage spells can't target planeswalkers), and without stopping the activated abilities.
	CTargetChgLifeSpell* pSpell = AddDamageSorcery(this, _T("2") RED_MANA_TEXT RED_MANA_TEXT, 5, new AnyCreatureComparer, FALSE);
	pSpell->GetTargeting()->SetSubjectCount(1, 5);
	pSpell->GetTargeting()->SetDistributeValues();
	pSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMythosOfVadrokCard::BeforeDamage));
}

bool CMythosOfVadrokCard::BeforeDamage(CAbilityAction* pAction)
{
	if (!WasSpent(pAction, CManaPool::Color::White, CManaPool::Color::Blue))
		return true;

	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
		{
			CreatureKeywordUntilYourNextTurn(targets.GetAt(i), CreatureKeyword::CantAttack, pAction->GetController());
			CreatureKeywordUntilYourNextTurn(targets.GetAt(i), CreatureKeyword::CantBlock, pAction->GetController());
		}
	return true;
}

//____________________________________________________________________________
//
COfOneMindCard::COfOneMindCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Of One Mind"), CardType::Sorcery, nID)
{
	// This spell costs {2} less to cast if you control a Human creature and a non-Human creature. Draw two cards.
	CGenericSpell* pSpell = AddSorcery(this, _T("2") BLUE_MANA_TEXT, &COfOneMindCard::BeforeDraw);
	AddPlayableIf(this, pSpell, &COfOneMindCard::CantReduce);

	CGenericSpell* pCheaper = AddSorcery(this, BLUE_MANA_TEXT, &COfOneMindCard::BeforeDraw);
	pCheaper->SetMainSpell(FALSE);
	AddPlayableIf(this, pCheaper, &COfOneMindCard::CanReduce);
}

bool COfOneMindCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

BOOL COfOneMindCard::CanReduce(BOOL bIncludeTricks)
{
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	CCardFilter humans(_T("a Human"), _T("Humans"),
		new AndCardComparer(new AnyCreatureComparer, new CreatureTypeComparer(CREATURE_TYPE(Human), false)));
	CCardFilter others(_T("a non-Human creature"), _T("non-Human creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Human), false))));
	return humans.CountIncluded(pBattlefield->GetCardContainer()) > 0 && others.CountIncluded(pBattlefield->GetCardContainer()) > 0;
}

BOOL COfOneMindCard::CantReduce(BOOL bIncludeTricks)
{
	return !CanReduce(bIncludeTricks);
}

//____________________________________________________________________________
//
CRuinousUltimatumCard::CRuinousUltimatumCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ruinous Ultimatum"), CardType::Sorcery, nID)
{
	// Destroy all nonland permanents your opponents control.
	AddSorcery(this, RED_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT,
		&CRuinousUltimatumCard::BeforeDestroy);
}

bool CRuinousUltimatumCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pAction->GetController())
			continue;
		CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (!pBattlefield->GetAt(i)->GetCardType().IsLand())
				cards.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	}
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			DestroyPermanent(cards.GetAt(i), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CRumblingRockslideCard::CRumblingRockslideCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rumbling Rockslide"), CardType::Sorcery, nID)
{
	// Rumbling Rockslide deals damage to target creature equal to the number of lands you control.
	AddCreatureSorcery(this, _T("3") RED_MANA_TEXT, Characteristic::Negative, &CRumblingRockslideCard::BeforeDamage);
}

bool CRumblingRockslideCard::BeforeDamage(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	int nLands = CCardFilter::GetFilter(_T("lands"))->CountIncluded(
		pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	if (targets.GetSize() > 0 && targets.GetAt(0)->GetZoneId() == ZoneId::Battlefield && nLands > 0)
		DealDamageToCreature(this, targets.GetAt(0), nLands);
	return false;
}

//____________________________________________________________________________
//
CSurvivorsBondCard::CSurvivorsBondCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Survivors' Bond"), CardType::Sorcery, nID)
{
	// Choose one or both - Return target Human creature card from your graveyard to your hand; Return target non-Human
	// creature card from your graveyard to your hand.
	// Partial: one mode only (a spell for each mode).
	CardComparer* comparers[] = {
		new AndCardComparer(new AnyCreatureComparer, new CreatureTypeComparer(CREATURE_TYPE(Human), false)),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Human), false))) };
	LPCTSTR texts[] = { _T("Return target Human creature card from your graveyard to your hand. Casts"),
		_T("Return target non-Human creature card from your graveyard to your hand. Casts") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CTargetMoveCardSpell> cpSpell(
			::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
				_T("1") GREEN_MANA_TEXT,
				comparers[i],
				ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others));
		cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->SetAbilityText(texts[i]);
		AddSpell(cpSpell.GetPointer());
	}
}

//____________________________________________________________________________
//
CSwallowWholeCard::CSwallowWholeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Swallow Whole"), CardType::Sorcery, nID)
{
	// As an additional cost to cast this spell, tap an untapped creature you control.
	// Exile target tapped creature. Put a +1/+1 counter on the creature tapped to pay this spell's additional cost.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
			WHITE_MANA_TEXT,
			new AndCardComparer(new AnyCreatureComparer, new TappedComparer), FALSE));
	cpSpell->GetCost().AddTapCardCost(1, CCardFilter::GetFilter(_T("creatures")));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSwallowWholeCard::BeforeExile));
	AddSpell(cpSpell.GetPointer());
}

bool CSwallowWholeCard::BeforeExile(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	if (targets.GetSize() == 0 || targets.GetAt(0)->GetZoneId() != ZoneId::Battlefield)
		return false;

	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(targets.GetAt(0));

	const CCountedCardContainer* pTapped = pAction->GetCostConfigEntry().GetTapCards();
	if (pTapped)
		for (int i = 0; i < pTapped->GetSize(); ++i)
		{
			CCard* pCard = const_cast<CCard*>(pTapped->GetAt(i));
			if (pCard->GetZoneId() == ZoneId::Battlefield)
				AddPlusCounter(pCard, 1);
		}
	return false;
}

//____________________________________________________________________________
//
CTentativeConnectionCard::CTentativeConnectionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Tentative Connection"), CardType::Sorcery, nID)
{
	// This spell costs {3} less to cast if you control a creature with menace. (the cheaper spell only then)
	// Gain control of target creature until end of turn. Untap that creature. It gains haste until end of turn.
	// (as Limits of Solidarity in Amonkhet and Act of Treason in M10)
	LPCTSTR costs[] = { _T("3") RED_MANA_TEXT, RED_MANA_TEXT };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CTargetMoveCardSpell> cpSpell(
			::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
				costs[i],
				new AnyCreatureComparer,
				ZoneId::Battlefield, ZoneId::Battlefield, FALSE, MoveType::Others));

		cpSpell->GetTargetModifier().CCardModifiers::push_back(new CCardOrientationModifier(FALSE));

		CCreatureKeywordModifier* pModifier = new CCreatureKeywordModifier;
		pModifier->GetModifier().SetToAdd(CreatureKeyword::Haste);
		pModifier->GetModifier().SetOneTurnOnly(TRUE);
		cpSpell->GetTargetModifier().CCreatureModifiers::push_back(pModifier);

		cpSpell->SetReturnToPreviousControllerAtNext(NodeId::CleanupStep2);
		if (i == 0)
			AddPlayableIf(this, cpSpell.GetPointer(), &CTentativeConnectionCard::HasNoMenace);
		else
		{
			cpSpell->SetMainSpell(FALSE);
			AddPlayableIf(this, cpSpell.GetPointer(), &CTentativeConnectionCard::HasMenace);
		}
		AddSpell(cpSpell.GetPointer());
	}
}

BOOL CTentativeConnectionCard::HasMenace(BOOL bIncludeTricks)
{
	return ControlsCreatureWith(GetController(), CreatureKeyword::CantBeBlockedBy1);
}

BOOL CTentativeConnectionCard::HasNoMenace(BOOL bIncludeTricks)
{
	return !HasMenace(bIncludeTricks);
}

//____________________________________________________________________________
//
CUnbreakableBondCard::CUnbreakableBondCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Unbreakable Bond"), CardType::Sorcery, nID)
{
	// Return target creature card from your graveyard to the battlefield with a lifelink counter on it.
	counted_ptr<CTargetMoveCardSpell> cpSpell(
		::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
			_T("4") BLACK_MANA_TEXT,
			new AnyCreatureComparer,
			ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others));
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUnbreakableBondCard::BeforeReturn));
	AddSpell(cpSpell.GetPointer());
}

bool CUnbreakableBondCard::BeforeReturn(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	if (targets.GetSize() == 0 || targets.GetAt(0)->GetZoneId() != ZoneId::Graveyard)
		return false;

	CCard* pCard = targets.GetAt(0);
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(LIFELINK_COUNTER, +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
// The first card target of a spell on the battlefield (NULL if none)
static CCard* GetFirstCardTarget(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	if (targets.GetSize() == 0 || targets.GetAt(0)->GetZoneId() != ZoneId::Battlefield)
		return NULL;
	return targets.GetAt(0);
}

// Each creature the opponents of pPlayer control gets +P/+T until end of turn
static void PumpOpponentsCreatures(CGame* pGame, CPlayer* pPlayer, int nPower, int nToughness)
{
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = pGame->GetPlayer(ip);
		if (pOpponent == pPlayer)
			continue;
		CCountedCardContainer creatures;
		GetCreatures(pGame, pOpponent, TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
			PumpCreature(creatures.GetAt(i), nPower, nToughness);
	}
}

// "<Target creature gets +P/+T until end of turn.> Put a <keyword> counter on it." (the keyword counters of Ikoria)
static void PumpWithKeywordCounter(CAbilityAction* pAction, int nPower, int nToughness, LPCTSTR strCounter)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (!pTarget)
		return;
	if (nPower || nToughness)
		PumpCreature(pTarget, nPower, nToughness);
	CCardCounterModifier(strCounter, +1).ApplyTo(pTarget);
}

//____________________________________________________________________________
//
CBackforMoreCard::CBackforMoreCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Back for More"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CBackforMoreCard::OnSelected))
{
	// Return target creature card from your graveyard to the battlefield. When you do, it fights up to one target creature
	// you don't control.
	// Partial: the creature it fights is chosen on resolution (it isn't a target).
	counted_ptr<CTargetMoveCardSpell> cpSpell(
		::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Instant,
			_T("4") BLACK_MANA_TEXT GREEN_MANA_TEXT,
			new AnyCreatureComparer,
			ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others));
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBackforMoreCard::BeforeReturn));
	AddSpell(cpSpell.GetPointer());
}

bool CBackforMoreCard::BeforeReturn(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	if (targets.GetSize() == 0 || targets.GetAt(0)->GetZoneId() != ZoneId::Graveyard)
		return false;

	CPlayer* pController = pAction->GetController();
	CCard* pCard = targets.GetAt(0);
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pController)
			continue;
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), pPlayer, TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
		{
			SelectionEntry entry;
			entry.dwContext = (DWORD)creatures.GetAt(i);
			entry.cpAssociatedCard = creatures.GetAt(i);
			entry.strText.Format(_T("Fight %s"), creatures.GetAt(i)->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, NULL, pController, (DWORD)pCard);
	return false;
}

void CBackforMoreCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pCreature = (CCard*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCreature->GetZoneId() == ZoneId::Battlefield && pCard->GetZoneId() == ZoneId::Battlefield)
			Fight(pCreature, pCard);
	}
}

//____________________________________________________________________________
//
CBarrierBreachCard::CBarrierBreachCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Barrier Breach"), CardType::Instant, nID)
{
	// Exile up to three target enchantments.
	CTargetMoveCardSpell* pSpell = AddMoveInstant(this, _T("2") GREEN_MANA_TEXT,
		new CardTypeComparer(CardType::_Enchantment, false), ZoneId::Exile, MoveType::Others);
	pSpell->GetTargeting()->SetSubjectCount(0, 3);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

//____________________________________________________________________________
//
CBladeBanishCard::CBladeBanishCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Blade Banish"), CardType::Instant, nID)
{
	// Exile target creature with power 4 or greater.
	AddMoveInstant(this, _T("3") WHITE_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new CreaturePowerComparer<std::greater_equal<int>>(4)),
		ZoneId::Exile, MoveType::Others);
}

//____________________________________________________________________________
//
CBlitzoftheThunderRaptorCard::CBlitzoftheThunderRaptorCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Blitz of the Thunder-Raptor"), CardType::Instant, nID)
{
	// Blitz of the Thunder-Raptor deals damage to target creature or planeswalker equal to the number of instant and sorcery
	// cards in your graveyard. If that creature or planeswalker would die this turn, exile it instead.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			_T("1") RED_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBlitzoftheThunderRaptorCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CBlitzoftheThunderRaptorCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (!pTarget)
		return false;

	// If it would die this turn, exile it instead (as Lava Coil and Necrotic Wound)
	CReplacementKeywordModifier pModifier;
	pModifier.GetModifier().SetOneTurnOnly(TRUE);
	pModifier.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
	pModifier.ApplyTo(pTarget);

	int nX = CCardFilter::GetFilter(_T("instant cards or sorcery cards"))->CountIncluded(
		pAction->GetController()->GetZoneById(ZoneId::Graveyard)->GetCardContainer());
	if (nX > 0)
		DealDamageToCreatureOrPlaneswalker(this, pTarget, nX);
	return false;
}

//____________________________________________________________________________
//
CBloodCurdleCard::CBloodCurdleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Blood Curdle"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CBloodCurdleCard::OnSelected))
{
	// Destroy target creature. Put a menace counter on a creature you control.
	AddCreatureInstant(this, _T("3") BLACK_MANA_TEXT, Characteristic::Negative, &CBloodCurdleCard::BeforeDestroy);
}

bool CBloodCurdleCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		DestroyPermanent(pTarget, pAction->GetController());

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)creatures.GetAt(i);
		entry.cpAssociatedCard = creatures.GetAt(i);
		entry.strText.Format(_T("Put a menace counter on %s"), creatures.GetAt(i)->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return false;
}

void CBloodCurdleCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard->GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(MENACE_COUNTER, +1).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CChanneledForceCard::CChanneledForceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Channeled Force"), CardType::Instant, nID)
{
	// As an additional cost to cast this spell, discard X cards. Target player draws X cards. Channeled Force deals X
	// damage to up to one target creature or planeswalker.
	// (a spell for each X from 0 to 6, as the Convoke variants)
	for (int nX = 0; nX < 7; ++nX)
	{
		counted_ptr<CDoubleTargetSpell> cpSpell(
			::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant,
				_T("2") BLUE_MANA_TEXT RED_MANA_TEXT,
				FALSE_CARD_COMPARER, TRUE,
				NewCreatureOrPlaneswalkerComparer(), FALSE, _T("")));
		cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->GetTargeting2()->SetSubjectCount(0, 1);
		cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
		if (nX > 0)
		{
			cpSpell->GetCost().AddDiscardCardCost(nX, CCardFilter::GetFilter(_T("cards")));
			cpSpell->SetMainSpell(FALSE);
			CString strText;
			strText.Format(_T("Discard %d cards. Casts"), nX);
			cpSpell->SetAbilityText(strText);
		}
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CChanneledForceCard::BeforeForce));
		m_pSpells[nX] = cpSpell.GetPointer();
		AddSpell(cpSpell.GetPointer());
	}
}

bool CChanneledForceCard::BeforeForce(CAbilityAction* pAction)
{
	int nX = 0;
	for (int i = 0; i < 7; ++i)
		if (pAction->GetAbility() == m_pSpells[i])
			nX = i;
	if (nX == 0)
		return false;

	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return false;

	CPlayer* pPlayer = (CPlayer*)pDoubleAction->GetTargetGroup1().GetFirstPlayerSubject();
	if (pPlayer)
		DrawCards(GetGame(), pPlayer, nX);

	CCountedCardContainer cards;
	pDoubleAction->GetTargetGroup2().GetCardSubjects(cards);
	if (cards.GetSize() > 0 && cards.GetAt(0)->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreatureOrPlaneswalker(this, cards.GetAt(0), nX);
	return false;
}

//____________________________________________________________________________
//
CClashofTitansCard::CClashofTitansCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Clash of Titans"), CardType::Instant, nID)
{
	// Target creature fights another target creature.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant,
			_T("3") RED_MANA_TEXT RED_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CClashofTitansCard::BeforeFight));
	AddSpell(cpSpell.GetPointer());
}

bool CClashofTitansCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	if (pCard1 && pCard2 && pCard1 != pCard2)
		Fight(pCard1, pCard2);
	return false;
}

//____________________________________________________________________________
//
CCoordinatedChargeCard::CCoordinatedChargeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Coordinated Charge"), CardType::Instant, nID)
{
	// Creatures you control get +2/+1 until end of turn.
	AddInstant(this, _T("4") WHITE_MANA_TEXT, &CCoordinatedChargeCard::BeforePump);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CCoordinatedChargeCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), +2, +1);
	return true;
}

//____________________________________________________________________________
//
CDireTacticsCard::CDireTacticsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Dire Tactics"), CardType::Instant, nID)
{
	// Exile target creature. If you don't control a Human, you lose life equal to that creature's toughness.
	AddCreatureInstant(this, WHITE_MANA_TEXT BLACK_MANA_TEXT, Characteristic::Negative, &CDireTacticsCard::BeforeExile);
}

bool CDireTacticsCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (!pTarget)
		return false;

	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pTarget);
	int nToughness = pCreature ? (int)pCreature->GetToughness() : 0;
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);

	if (!ControlsType(pAction->GetController(), CREATURE_TYPE(Human)) && nToughness > 0)
		LoseLife(this, pAction->GetController(), nToughness);
	return false;
}

//____________________________________________________________________________
//
CEasyPreyCard::CEasyPreyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Easy Prey"), CardType::Instant, nID)
{
	// Destroy target creature with mana value 2 or less.
	AddMoveInstant(this, _T("1") BLACK_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new ConvertedManaCostComparer<std::less_equal<int>>(2)),
		ZoneId::Graveyard, MoveType::Destroy);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

//____________________________________________________________________________
//
CFightasOneCard::CFightasOneCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fight as One"), CardType::Instant, nID)
{
	// Choose one or both - Target Human creature you control gets +1/+1 and gains indestructible until end of turn; Target
	// non-Human creature you control gets +1/+1 and gains indestructible until end of turn.
	// (a spell for each mode and another for both)
	CardComparer* comparers[] = {
		new AndCardComparer(new AnyCreatureComparer, new CreatureTypeComparer(CREATURE_TYPE(Human), false)),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Human), false))) };
	LPCTSTR texts[] = { _T("Target Human creature you control gets +1/+1 and gains indestructible. Casts"),
		_T("Target non-Human creature you control gets +1/+1 and gains indestructible. Casts") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant, WHITE_MANA_TEXT, comparers[i]->Clone(), FALSE));
		cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->SetAbilityText(texts[i]);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFightasOneCard::BeforeOne));
		AddSpell(cpSpell.GetPointer());
	}

	counted_ptr<CDoubleTargetSpell> cpBoth(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant,
			WHITE_MANA_TEXT,
			comparers[0], FALSE,
			comparers[1], FALSE, _T("")));
	cpBoth->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpBoth->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpBoth->GetTargeting2()->SetIncludeControllerCardsOnly();
	cpBoth->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);
	cpBoth->SetAbilityText(_T("Both modes. Casts"));
	cpBoth->SetMainSpell(FALSE);
	cpBoth->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFightasOneCard::BeforeBoth));
	AddSpell(cpBoth.GetPointer());
}

bool CFightasOneCard::BeforeOne(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
	{
		PumpCreature(pTarget, +1, +1);
		pTarget->GetCardKeyword()->AddIndestructible(TRUE);
	}
	return false;
}

bool CFightasOneCard::BeforeBoth(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	CCard* cards[] = { pCard1, pCard2 };
	for (int i = 0; i < 2; ++i)
		if (cards[i])
		{
			PumpCreature(cards[i], +1, +1);
			cards[i]->GetCardKeyword()->AddIndestructible(TRUE);
		}
	return false;
}

//____________________________________________________________________________
//
CFireProphecyCard::CFireProphecyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fire Prophecy"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CFireProphecyCard::OnSelected))
{
	// Fire Prophecy deals 3 damage to target creature. You may put a card from your hand on the bottom of your library. If
	// you do, draw a card.
	AddCreatureInstant(this, _T("1") RED_MANA_TEXT, Characteristic::Negative, &CFireProphecyCard::BeforeDamage);
}

bool CFireProphecyCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		DealDamageToCreature(this, pTarget, 3);

	CZone* pHand = pAction->GetController()->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)pHand->GetAt(i);
		entry.cpAssociatedCard = pHand->GetAt(i);
		entry.strText.Format(_T("Put %s on the bottom of your library"), pHand->GetAt(i)->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, NULL, pAction->GetController());
	return false;
}

void CFireProphecyCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (!it->bSelected || pCard->GetZoneId() != ZoneId::Hand)
			continue;
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Hand, ZoneId::Library, TRUE, MoveType::Others, pSelectionPlayer);
		pModifier.SetToTop(FALSE);
		pModifier.ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Library)
			DrawCards(GetGame(), pSelectionPlayer, 1);
	}
}

//____________________________________________________________________________
//
CFlameSpillCard::CFlameSpillCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Flame Spill"), CardType::Instant, nID)
{
	// Flame Spill deals 4 damage to target creature. Excess damage is dealt to that creature's controller instead.
	// (the excess over the damage needed to destroy it: its remaining toughness)
	AddCreatureInstant(this, _T("2") RED_MANA_TEXT, Characteristic::Negative, &CFlameSpillCard::BeforeDamage);
}

bool CFlameSpillCard::BeforeDamage(CAbilityAction* pAction)
{
	CCreatureCard* pTarget = dynamic_cast<CCreatureCard*>(GetFirstCardTarget(pAction));
	if (!pTarget)
		return false;

	CPlayer* pPlayer = pTarget->GetController();
	int nLethal = (int)pTarget->GetLife();
	if (nLethal < 0)
		nLethal = 0;
	int nToCreature = nLethal < 4 ? nLethal : 4;
	if (nToCreature > 0)
		DealDamageToCreature(this, pTarget, nToCreature);
	if (4 - nToCreature > 0)
		CLifeModifier(Life(-(4 - nToCreature)), this, PreventableType::Preventable,
			DamageType::SpellDamage | DamageType::NonCombatDamage).ApplyTo(pPlayer);
	return false;
}

//____________________________________________________________________________
//
CFrostveilAmbushCard::CFrostveilAmbushCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Frostveil Ambush"), CardType::Instant, nID)
{
	// Tap up to two target creatures. Those creatures don't untap during their controller's next untap step.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Characteristic::Negative,
		&CFrostveilAmbushCard::BeforeTap);
	pSpell->GetTargeting()->SetSubjectCount(0, 2);

	// Cycling {1}
	AddCycling(this, _T("1"));
}

bool CFrostveilAmbushCard::BeforeTap(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		TapAndSkipUntap(targets.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CFullyGrownCard::CFullyGrownCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fully Grown"), CardType::Instant, nID)
{
	// Target creature gets +3/+3 until end of turn. Put a trample counter on it.
	AddCreatureInstant(this, _T("2") GREEN_MANA_TEXT, Characteristic::Positive, &CFullyGrownCard::BeforePump);
}

bool CFullyGrownCard::BeforePump(CAbilityAction* pAction)
{
	PumpWithKeywordCounter(pAction, +3, +3, TRAMPLE_COUNTER);
	return false;
}

//____________________________________________________________________________
//
CHamperingSnareCard::CHamperingSnareCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Hampering Snare"), CardType::Instant, nID)
{
	// Creatures your opponents control get -2/-0 until end of turn.
	AddInstant(this, _T("1") BLUE_MANA_TEXT, &CHamperingSnareCard::BeforeShrink);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CHamperingSnareCard::BeforeShrink(CAbilityAction* pAction)
{
	PumpOpponentsCreatures(GetGame(), pAction->GetController(), -2, 0);
	return true;
}

//____________________________________________________________________________
//
CHeartlessActCard::CHeartlessActCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Heartless Act"), CardType::Instant, nID)
{
	// Choose one -
	// * Destroy target creature with no counters on it.
	CTargetMoveCardSpell* pDestroy = AddMoveInstant(this, _T("1") BLACK_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new NoCountersComparer), ZoneId::Graveyard, MoveType::Destroy);
	pDestroy->SetAbilityText(_T("Destroy target creature with no counters on it. Casts"));

	// * Remove up to three counters from target creature.
	// Partial: the counters are removed in order (the player doesn't choose them).
	CTargetSpell* pRemove = AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Negative, &CHeartlessActCard::BeforeRemove);
	pRemove->SetAbilityText(_T("Remove up to three counters from target creature. Casts"));
}

bool CHeartlessActCard::BeforeRemove(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (!pTarget)
		return false;

	std::vector<std::pair<CString, int> > counters;
	pTarget->GetCounterContainer()->ForEachCounter([&counters](Counter* pCounter)
	{
		if (pCounter->GetCount() > 0)
			counters.push_back(std::make_pair(pCounter->GetName(), pCounter->GetCount()));
	});

	int nLeft = 3;
	for (size_t i = 0; i < counters.size() && nLeft > 0; ++i)
	{
		int n = counters[i].second < nLeft ? counters[i].second : nLeft;
		CCardCounterModifier(counters[i].first, -n).ApplyTo(pTarget);
		nLeft -= n;
	}
	return false;
}

//____________________________________________________________________________
//
CHeightenedReflexesCard::CHeightenedReflexesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Heightened Reflexes"), CardType::Instant, nID)
{
	// Target creature gets +1/+0 until end of turn. Put a first strike counter on it.
	AddCreatureInstant(this, RED_MANA_TEXT, Characteristic::Positive, &CHeightenedReflexesCard::BeforePump);
}

bool CHeightenedReflexesCard::BeforePump(CAbilityAction* pAction)
{
	PumpWithKeywordCounter(pAction, +1, 0, FIRST_STRIKE_COUNTER);
	return false;
}

//____________________________________________________________________________
//
CKeepSafeCard::CKeepSafeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Keep Safe"), CardType::Instant, nID)
	, m_YourPermanents(_T("a permanent you control"), _T("permanents you control"), new CardControllerComparer(this))
{
	// Counter target spell that targets a permanent you control. Draw a card. (as Cerulean Drake)
	counted_ptr<CCounterSpell> cpSpell(
		::CreateObject<CCounterSpell>(this, AbilityType::Instant,
			_T("1") BLUE_MANA_TEXT,
			new TrueCardComparer));
	cpSpell->GetCounterspellCardFilter().AddComparer(new StackTargetingComparer(&m_YourPermanents));
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKeepSafeCard::BeforeDraw));
	AddSpell(cpSpell.GetPointer());
}

bool CKeepSafeCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CLightofHopeCard::CLightofHopeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Light of Hope"), CardType::Instant, nID)
{
	// Choose one -
	// * You gain 4 life.
	CGenericSpell* pLife = AddInstant(this, WHITE_MANA_TEXT, &CLightofHopeCard::BeforeLife);
	pLife->SetAbilityText(_T("You gain 4 life. Casts"));

	// * Destroy target enchantment.
	CTargetMoveCardSpell* pDestroy = AddMoveInstant(this, WHITE_MANA_TEXT,
		new CardTypeComparer(CardType::_Enchantment, false), ZoneId::Graveyard, MoveType::Destroy);
	pDestroy->SetAbilityText(_T("Destroy target enchantment. Casts"));

	// * Put a +1/+1 counter on target creature.
	CTargetSpell* pCounter = AddCreatureInstant(this, WHITE_MANA_TEXT, Characteristic::Positive, &CLightofHopeCard::BeforeCounter);
	pCounter->SetAbilityText(_T("Put a +1/+1 counter on target creature. Casts"));
}

bool CLightofHopeCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 4);
	return true;
}

bool CLightofHopeCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		AddPlusCounter(pTarget, 1);
	return false;
}

//____________________________________________________________________________
//
CMythosofNethroiCard::CMythosofNethroiCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mythos of Nethroi"), CardType::Instant, nID)
{
	// Destroy target nonland permanent if it's a creature or if {G}{W} was spent to cast this spell.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			_T("2") BLACK_MANA_TEXT,
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMythosofNethroiCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());
}

bool CMythosofNethroiCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget && (pTarget->GetCardType().IsCreature() || WasSpent(pAction, CManaPool::Color::Green, CManaPool::Color::White)))
		DestroyPermanent(pTarget, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CNeutralizeCard::CNeutralizeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Neutralize"), CardType::Instant, nID)
{
	// Counter target spell.
	counted_ptr<CCounterSpell> cpSpell(
		::CreateObject<CCounterSpell>(this, AbilityType::Instant,
			_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT,
			new TrueCardComparer));
	AddSpell(cpSpell.GetPointer());

	// Cycling {2}
	AddCycling(this, _T("2"));
}

//____________________________________________________________________________
//
CRakingClawsCard::CRakingClawsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Raking Claws"), CardType::Instant, nID)
{
	// Target creature gains double strike until end of turn.
	AddPumpInstant(this, _T("1") RED_MANA_TEXT, 0, 0, CreatureKeyword::DoubleStrike);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

//____________________________________________________________________________
//
CRamThroughCard::CRamThroughCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ram Through"), CardType::Instant, nID)
{
	// Target creature you control deals damage equal to its power to target creature you don't control. If the creature you
	// control has trample, excess damage is dealt to that creature's controller instead.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant,
			_T("1") GREEN_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRamThroughCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CRamThroughCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	CCreatureCard* pSource = dynamic_cast<CCreatureCard*>(pCard1);
	CCreatureCard* pTarget = dynamic_cast<CCreatureCard*>(pCard2);
	if (!pSource || !pTarget)
		return false;

	int nPower = (int)pSource->GetPower();
	if (nPower <= 0)
		return false;

	int nToCreature = nPower;
	if (pSource->GetCreatureKeyword()->Trample())
	{
		int nLethal = (int)pTarget->GetLife();
		if (nLethal < 0)
			nLethal = 0;
		if (nLethal < nToCreature)
			nToCreature = nLethal;
	}
	CPlayer* pPlayer = pTarget->GetController();
	if (nToCreature > 0)
		DealDamageToCreature(pSource, pTarget, nToCreature);
	if (nPower - nToCreature > 0)
		CLifeModifier(Life(-(nPower - nToCreature)), pSource, PreventableType::Preventable,
			DamageType::AbilityDamage | DamageType::NonCombatDamage).ApplyTo(pPlayer);
	return false;
}

//____________________________________________________________________________
//
CShreddedSailsCard::CShreddedSailsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Shredded Sails"), CardType::Instant, nID)
{
	// Choose one -
	// * Destroy target artifact.
	CTargetMoveCardSpell* pDestroy = AddMoveInstant(this, _T("1") RED_MANA_TEXT,
		new CardTypeComparer(CardType::Artifact, false), ZoneId::Graveyard, MoveType::Destroy);
	pDestroy->SetAbilityText(_T("Destroy target artifact. Casts"));

	// * Shredded Sails deals 4 damage to target creature with flying.
	CTargetChgLifeSpell* pDamage = AddDamageInstant(this, _T("1") RED_MANA_TEXT, 4,
		new AndCardComparer(new AnyCreatureComparer, new CreatureKeywordComparer(CreatureKeyword::Flying, false)), FALSE);
	pDamage->SetAbilityText(_T("Deals 4 damage to target creature with flying. Casts"));

	// Cycling {2}
	AddCycling(this, _T("2"));
}

//____________________________________________________________________________
//
CSpontaneousFlightCard::CSpontaneousFlightCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Spontaneous Flight"), CardType::Instant, nID)
{
	// Target creature gets +2/+2 until end of turn. Put a flying counter on it.
	AddCreatureInstant(this, _T("2") WHITE_MANA_TEXT, Characteristic::Positive, &CSpontaneousFlightCard::BeforePump);
}

bool CSpontaneousFlightCard::BeforePump(CAbilityAction* pAction)
{
	PumpWithKeywordCounter(pAction, +2, +2, FLYING_COUNTER);
	return false;
}

//____________________________________________________________________________
//
CStartlingDevelopmentCard::CStartlingDevelopmentCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Startling Development"), CardType::Instant, nID)
{
	// Until end of turn, target creature becomes a blue Serpent with base power and toughness 4/4.
	// Partial: only the base power and toughness (it keeps its colors and types).
	AddCreatureInstant(this, _T("1") BLUE_MANA_TEXT, Characteristic::Positive, &CStartlingDevelopmentCard::BeforeSerpent);

	// Cycling {1}
	AddCycling(this, _T("1"));
}

bool CStartlingDevelopmentCard::BeforeSerpent(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		SetBasePowerToughness(pTarget, 4, 4, TRUE);
	return false;
}

//____________________________________________________________________________
//
CSuddenSpinneretsCard::CSuddenSpinneretsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sudden Spinnerets"), CardType::Instant, nID)
{
	// Target creature gets +1/+3 until end of turn. Put a reach counter on it. Untap it.
	AddCreatureInstant(this, GREEN_MANA_TEXT, Characteristic::Positive, &CSuddenSpinneretsCard::BeforePump);
}

bool CSuddenSpinneretsCard::BeforePump(CAbilityAction* pAction)
{
	PumpWithKeywordCounter(pAction, +1, +3, REACH_COUNTER);
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		CCardOrientationModifier(FALSE).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CSuffocatingFumesCard::CSuffocatingFumesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Suffocating Fumes"), CardType::Instant, nID)
{
	// Creatures your opponents control get -1/-1 until end of turn.
	AddInstant(this, _T("2") BLACK_MANA_TEXT, &CSuffocatingFumesCard::BeforeShrink);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CSuffocatingFumesCard::BeforeShrink(CAbilityAction* pAction)
{
	PumpOpponentsCreatures(GetGame(), pAction->GetController(), -1, -1);
	return true;
}

//____________________________________________________________________________
//
CThwarttheEnemyCard::CThwarttheEnemyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Thwart the Enemy"), CardType::Instant, nID)
{
	// Prevent all damage that would be dealt this turn by creatures your opponents control.
	// Partial: only the creatures they control as it resolves (they deal no combat or noncombat damage this turn).
	AddInstant(this, _T("2") GREEN_MANA_TEXT, &CThwarttheEnemyCard::BeforePrevent);
}

bool CThwarttheEnemyCard::BeforePrevent(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent == pAction->GetController())
			continue;
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), pOpponent, TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
		{
			PumpCreature(creatures.GetAt(i), 0, 0, CreatureKeyword::DealNoCombatDamage);
			PumpCreature(creatures.GetAt(i), 0, 0, CreatureKeyword::DealNoNoncombatDamage);
		}
	}
	return true;
}

//____________________________________________________________________________
//
CUnexpectedFangsCard::CUnexpectedFangsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Unexpected Fangs"), CardType::Instant, nID)
{
	// Put a +1/+1 counter and a lifelink counter on target creature.
	AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Positive, &CUnexpectedFangsCard::BeforeCounters);
}

bool CUnexpectedFangsCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
	{
		AddPlusCounter(pTarget, 1);
		CCardCounterModifier(LIFELINK_COUNTER, +1).ApplyTo(pTarget);
	}
	return false;
}

//____________________________________________________________________________
//
CWilloftheAllHunterCard::CWilloftheAllHunterCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Will of the All-Hunter"), CardType::Instant, nID)
{
	// Target creature gets +2/+2 until end of turn. If it's blocking, instead put two +1/+1 counters on it.
	AddCreatureInstant(this, _T("1") WHITE_MANA_TEXT, Characteristic::Positive, &CWilloftheAllHunterCard::BeforePump);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CWilloftheAllHunterCard::BeforePump(CAbilityAction* pAction)
{
	CCreatureCard* pTarget = dynamic_cast<CCreatureCard*>(GetFirstCardTarget(pAction));
	if (!pTarget)
		return false;
	if (pTarget->IsBlocking())
		AddPlusCounter(pTarget, 2);
	else
		PumpCreature(pTarget, +2, +2);
	return false;
}

//____________________________________________________________________________
//
CWiltCard::CWiltCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Wilt"), CardType::Instant, nID)
{
	// Destroy target artifact or enchantment.
	AddMoveInstant(this, _T("1") GREEN_MANA_TEXT,
		new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false), ZoneId::Graveyard, MoveType::Destroy);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

//____________________________________________________________________________
//
CZenithFlareCard::CZenithFlareCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Zenith Flare"), CardType::Instant, nID)
{
	// Zenith Flare deals X damage to any target and you gain X life, where X is the number of cards with a cycling ability in
	// your graveyard.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant,
			_T("2") RED_MANA_TEXT WHITE_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), TRUE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CZenithFlareCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CZenithFlareCard::BeforeDamage(CAbilityAction* pAction)
{
	CCardFilter filter(_T("a card with cycling"), _T("cards with cycling"), new HasCyclingAbilityComparer);
	int nX = filter.CountIncluded(pAction->GetController()->GetZoneById(ZoneId::Graveyard)->GetCardContainer());
	if (nX > 0)
	{
		DealDamageToAnyTarget(this, pAction, nX);
		GainLife(this, pAction->GetController(), nX);
	}
	return false;
}

//____________________________________________________________________________
//
// "Whenever you cycle another card, <effect>" (CWhenCardCycled, as Astral Slide; the context excludes this card)
template <class T>
static void AddCycleAnotherTrigger(T* pCard,
	bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, CCard*, CPlayer*) const, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardCycled > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(typename TriggeredAbility::ContextFunction(pCard, context));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CCheckpointOfficerCard::CCheckpointOfficerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Checkpoint Officer"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(2))
{
	// {1}{W}, {T}: Tap target creature.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this,
			_T("1") WHITE_MANA_TEXT,
			new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCheckpointOfficerCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

bool CCheckpointOfficerCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CCubwardenCard::CCubwardenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cubwarden"), CardType::Creature, CREATURE_TYPE(Cat), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(5))
{
	// Mutate {2}{W}{W}. Whenever this creature mutates, create two 1/1 white Cat creature tokens with lifelink.
	// Not implemented: Mutate (see the pending tasks).

	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);
}

//____________________________________________________________________________
//
CDaysquadMarshalCard::CDaysquadMarshalCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Daysquad Marshal"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, create a 1/1 white Human Soldier creature token.
	AddEnterTrigger(this, &CDaysquadMarshalCard::BeforeSoldier);
}

bool CDaysquadMarshalCard::BeforeSoldier(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), HUMAN_SOLDIER_A_TOKEN_NAME, HUMAN_SOLDIER_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CDrannithHealerCard::CDrannithHealerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Drannith Healer"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Whenever you cycle another card, you gain 1 life.
	AddCycleAnotherTrigger(this, &CDrannithHealerCard::SetCycleContext, &CDrannithHealerCard::BeforeLife);

	// Cycling {1}
	AddCycling(this, _T("1"));
}

bool CDrannithHealerCard::SetCycleContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const
{
	return pCard != this;
}

bool CDrannithHealerCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CDrannithMagistrateCard::CDrannithMagistrateCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Drannith Magistrate"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(3))
	, m_NotInHandFilter(_T("a card that isn't in a hand"), _T("cards that aren't in a hand"), new NotInHandComparer)
{
	// Your opponents can't cast spells from anywhere other than their hands. (as Gaddock Teeg)
	counted_ptr<CPlayerEffectEnchantment> cpAbility(
		::CreateObject<CPlayerEffectEnchantment>(this,
			PlayerEffectType::CantPlaySpells,
			reinterpret_cast<int>(&m_NotInHandFilter)));
	cpAbility->SetAffectOpponentsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CFlourishingFoxCard::CFlourishingFoxCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Flourishing Fox"), CardType::Creature, CREATURE_TYPE(Fox), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Whenever you cycle another card, put a +1/+1 counter on this creature.
	AddCycleAnotherTrigger(this, &CFlourishingFoxCard::SetCycleContext, &CFlourishingFoxCard::BeforeCounter);

	// Cycling {1}
	AddCycling(this, _T("1"));
}

bool CFlourishingFoxCard::SetCycleContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const
{
	return pCard != this;
}

bool CFlourishingFoxCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CGarrisonCatCard::CGarrisonCatCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Garrison Cat"), CardType::Creature, CREATURE_TYPE(Cat), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
{
	// When this creature dies, create a 1/1 white Human Soldier creature token.
	AddDiesTrigger(this, &CGarrisonCatCard::BeforeSoldier);
}

bool CGarrisonCatCard::BeforeSoldier(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), HUMAN_SOLDIER_A_TOKEN_NAME, HUMAN_SOLDIER_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CHelicaGliderCard::CHelicaGliderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Helica Glider"), CardType::Creature, CREATURE_TYPE2(Nightmare, Squirrel), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CHelicaGliderCard::OnSelected))
{
	// This creature enters with your choice of a flying counter or a first strike counter on it.
	// Partial: the counter is put by a trigger after it enters.
	AddEnterTrigger(this, &CHelicaGliderCard::BeforeChoose);
}

bool CHelicaGliderCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 0;
	entry.strText = _T("Put a flying counter on it");
	entries.push_back(entry);
	entry.dwContext = 1;
	entry.strText = _T("Put a first strike counter on it");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CHelicaGliderCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(it->dwContext == 0 ? FLYING_COUNTER : FIRST_STRIKE_COUNTER, +1).ApplyTo(this);
}

//____________________________________________________________________________
//
CHuntmasterLigerCard::CHuntmasterLigerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Huntmaster Liger"), CardType::Creature, CREATURE_TYPE(Cat), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(4))
{
	// Mutate {2}{W}. Whenever this creature mutates, other creatures you control get +X/+X until end of turn, where X is
	// the number of times this creature has mutated.
	// Not implemented: Mutate (see the pending tasks).
}

//____________________________________________________________________________
//
CImposingVantasaurCard::CImposingVantasaurCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Imposing Vantasaur"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("5") WHITE_MANA_TEXT, Power(3), Life(6))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Cycling {1}
	AddCycling(this, _T("1"));
}

//____________________________________________________________________________
//
CKeensightMentorCard::CKeensightMentorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Keensight Mentor"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(1), Life(4))
{
	// When this creature enters, put a vigilance counter on target non-Human creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CKeensightMentorCard::BeforeVigilance, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new CreatureTypeComparer(CREATURE_TYPE(Human), false));
	pTargeting->SetIncludeControllerCardsOnly();

	// {1}{W}, {T}: Put a +1/+1 counter on each creature you control with vigilance.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("1") WHITE_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on each creature you control with vigilance. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKeensightMentorCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CKeensightMentorCard::BeforeVigilance(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(VIGILANCE_COUNTER, +1).ApplyTo(pTarget);
	return false;
}

bool CKeensightMentorCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && pCreature->GetCreatureKeyword()->Vigilance())
			AddPlusCounter(pCreature, 1);
	}
	return true;
}

//____________________________________________________________________________
//
CLuminousBroodmothCard::CLuminousBroodmothCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Luminous Broodmoth"), CardType::Creature, CREATURE_TYPE(Insect), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(4))
{
	// Whenever a creature you control without flying dies, return it to the battlefield under its owner's control with a
	// flying counter on it. (the card in nValue1)
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CLuminousBroodmothCard::SetDiesContext));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CLuminousBroodmothCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CLuminousBroodmothCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (!pCreature || !pCard->GetCardType().IsCreature() || pCard->GetCardType().IsToken() || pCreature->GetCreatureKeyword()->Flying())
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CLuminousBroodmothCard::BeforeReturn(TriggeredAbility::TriggeredActionType* pAction)
{
	CCard* pCard = (CCard*)pAction->GetTriggerContext().nValue1;
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return true;

	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pCard->GetOwner()).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(FLYING_COUNTER, +1).ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
CMajesticAuricornCard::CMajesticAuricornCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Majestic Auricorn"), CardType::Creature, CREATURE_TYPE(Unicorn), nID,
		_T("4") WHITE_MANA_TEXT, Power(4), Life(4))
{
	// Mutate {3}{W}. Whenever this creature mutates, you gain 4 life.
	// Not implemented: Mutate (see the pending tasks).

	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);
}

//____________________________________________________________________________
//
CManedServalCard::CManedServalCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Maned Serval"), CardType::Creature, CREATURE_TYPE(Cat), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(4))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);
}

//____________________________________________________________________________
//
CPatagiaTigerCard::CPatagiaTigerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Patagia Tiger"), CardType::Creature, CREATURE_TYPE(Cat), nID,
		_T("4") WHITE_MANA_TEXT, Power(3), Life(4))
{
	// When this creature enters, target Human you control gets +2/+2 until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CPatagiaTigerCard::BeforePump, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Human), false));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CPatagiaTigerCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pTarget, +2, +2);
	return false;
}

//____________________________________________________________________________
//
CPerimeterSergeantCard::CPerimeterSergeantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Perimeter Sergeant"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(2))
{
	// Whenever this creature attacks, other Humans you control get +1/+0 until end of turn.
	AddSelfAttackTrigger(this, &CPerimeterSergeantCard::BeforePump);
}

bool CPerimeterSergeantCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i) != this && CreatureTypeComparer(CREATURE_TYPE(Human), false)(creatures.GetAt(i)))
			PumpCreature(creatures.GetAt(i), +1, 0);
	return true;
}

//____________________________________________________________________________
//
CSavaiSabertoothCard::CSavaiSabertoothCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Savai Sabertooth"), CardType::Creature, CREATURE_TYPE(Cat), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(1))
{
}

//____________________________________________________________________________
//
CSnareTacticianCard::CSnareTacticianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Snare Tactician"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// Whenever you cycle a card, tap target creature an opponent controls.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardCycled > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSnareTacticianCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

bool CSnareTacticianCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CSplendorMareCard::CSplendorMareCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Splendor Mare"), CardType::Creature, CREATURE_TYPE2(Elk, Unicorn), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// Cycling {1}{W}
	AddCycling(this, _T("1") WHITE_MANA_TEXT);

	// When you cycle this card, put a lifelink counter on target creature you control. (as the cycling triggers of Onslaught)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenThisCardCycled > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSplendorMareCard::BeforeLifelink));
	AddAbility(cpAbility.GetPointer());
}

bool CSplendorMareCard::BeforeLifelink(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(LIFELINK_COUNTER, +1).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CStormwildCapridorCard::CStormwildCapridorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Stormwild Capridor"), CardType::Creature, CREATURE_TYPE2(Bird, Goat), nID,
		_T("2") WHITE_MANA_TEXT, Power(1), Life(3))
{
	// If noncombat damage would be dealt to this creature, prevent that damage. Put a +1/+1 counter on this creature for
	// each 1 damage prevented this way.
	// Not implemented: the engine has no damage replacement.
}

//____________________________________________________________________________
//
CValiantRescuerCard::CValiantRescuerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Valiant Rescuer"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(1))
	, m_nTurn(-1)
{
	// Whenever you cycle another card for the first time each turn, create a 1/1 white Human Soldier creature token.
	AddCycleAnotherTrigger(this, &CValiantRescuerCard::SetCycleContext, &CValiantRescuerCard::BeforeSoldier);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool CValiantRescuerCard::SetCycleContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const
{
	if (pCard == this || m_nTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CValiantRescuerCard::BeforeSoldier(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), HUMAN_SOLDIER_A_TOKEN_NAME, HUMAN_SOLDIER_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CVulpikeetCard::CVulpikeetCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Vulpikeet"), CardType::Creature, CREATURE_TYPE2(Fox, Bird), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// Mutate {2}{W}. Whenever this creature mutates, put a +1/+1 counter on it.
	// Not implemented: Mutate (see the pending tasks).
}

//____________________________________________________________________________
//
// "When you cycle this card, put a <keyword> counter on target creature you control." (as Splendor Mare)
template <class T>
static void AddCycleKeywordCounterTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenThisCardCycled > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CAlmightyBrushwaggCard::CAlmightyBrushwaggCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Almighty Brushwagg"), CardType::Creature, CREATURE_TYPE(Brushwagg), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// {3}{G}: This creature gets +3/+3 until end of turn.
	AddPumpAbility(this, _T("3") GREEN_MANA_TEXT, _T("This creature gets +3/+3 until end of turn. Activates"),
		&CAlmightyBrushwaggCard::BeforePump);
}

bool CAlmightyBrushwaggCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +3, +3);
	return true;
}

//____________________________________________________________________________
//
CAuspiciousStarrixCard::CAuspiciousStarrixCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Auspicious Starrix"), CardType::Creature, CREATURE_TYPE2(Elk, Beast), nID,
		_T("4") GREEN_MANA_TEXT, Power(6), Life(6))
{
	// Mutate {5}{G}. Whenever this creature mutates, exile cards from the top of your library until you exile X permanent
	// cards, where X is the number of times this creature has mutated. Put those permanent cards onto the battlefield.
	// Not implemented: Mutate (see the pending tasks).
}

//____________________________________________________________________________
//
CBristlingBoarCard::CBristlingBoarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bristling Boar"), CardType::Creature, CREATURE_TYPE(Boar), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(3))
{
	// This creature can't be blocked by more than one creature.
	GetCreatureKeyword()->AddCantBeBlockedByMultiple(FALSE);
}

//____________________________________________________________________________
//
CEssenceSymbioteCard::CEssenceSymbioteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Essence Symbiote"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Whenever a creature you control mutates, put a +1/+1 counter on that creature and you gain 2 life.
	// Not implemented: Mutate (see the pending tasks).
}

//____________________________________________________________________________
//
CExcavationMoleCard::CExcavationMoleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Excavation Mole"), CardType::Creature, CREATURE_TYPE(Mole), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, mill three cards.
	AddEnterTrigger(this, &CExcavationMoleCard::BeforeMill);
}

bool CExcavationMoleCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CExuberantWolfbearCard::CExuberantWolfbearCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Exuberant Wolfbear"), CardType::Creature, CREATURE_TYPE2(Wolf, Bear), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(4))
{
	// Whenever this creature attacks, you may have the base power and toughness of target Human you control become equal
	// to this creature's power and toughness until end of turn.
	// Partial: it isn't optional (the target is a Human you control).
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CExuberantWolfbearCard::BeforeBase, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Human), false));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CExuberantWolfbearCard::BeforeBase(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		SetBasePowerToughness(pTarget, (int)GetPower(), (int)GetToughness(), TRUE);
	return false;
}

//____________________________________________________________________________
//
CFertilidCard::CFertilidCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fertilid"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("2") GREEN_MANA_TEXT, Power(0), Life(0))
{
	// This creature enters with two +1/+1 counters on it.
	GetCounterContainer()->ScheduleCounter(_T("+1/+1"), 2, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// {1}{G}, Remove a +1/+1 counter from this creature: Target player searches their library for a basic land card, puts it
	// onto the battlefield tapped, then shuffles.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this,
			_T("1") GREEN_MANA_TEXT,
			FALSE_CARD_COMPARER, TRUE));
	cpAbility->GetCost().AddCounterCost(GetCounterContainer()->GetCounter(_T("+1/+1")), -1);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFertilidCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool CFertilidCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		SearchToBattlefield(GetGame(), pPlayer, 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	return false;
}

//____________________________________________________________________________
//
CFlycatcherGiraffidCard::CFlycatcherGiraffidCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Flycatcher Giraffid"), CardType::Creature, CREATURE_TYPE2(Antelope, Lizard), nID,
		_T("4") GREEN_MANA_TEXT, Power(3), Life(5))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CFlycatcherGiraffidCard::OnSelected))
{
	// This creature enters with your choice of a reach counter or a vigilance counter on it.
	// Partial: the counter is put by a trigger after it enters (as Helica Glider).
	AddEnterTrigger(this, &CFlycatcherGiraffidCard::BeforeChoose);
}

bool CFlycatcherGiraffidCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 0;
	entry.strText = _T("Put a reach counter on it");
	entries.push_back(entry);
	entry.dwContext = 1;
	entry.strText = _T("Put a vigilance counter on it");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CFlycatcherGiraffidCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(it->dwContext == 0 ? REACH_COUNTER : VIGILANCE_COUNTER, +1).ApplyTo(this);
}

//____________________________________________________________________________
//
CGemrazerCard::CGemrazerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gemrazer"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(4))
{
	// Mutate {1}{G}{G}. Whenever this creature mutates, destroy target artifact or enchantment an opponent controls.
	// Not implemented: Mutate (see the pending tasks).

	// Reach, trample
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);
}

//____________________________________________________________________________
//
CGlowstoneRecluseCard::CGlowstoneRecluseCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Glowstone Recluse"), CardType::Creature, CREATURE_TYPE(Spider), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
{
	// Mutate {3}{G}. Whenever this creature mutates, put two +1/+1 counters on it.
	// Not implemented: Mutate (see the pending tasks).

	// Reach
	GetCreatureKeyword()->AddReach(FALSE);
}

//____________________________________________________________________________
//
CGreaterSandwurmCard::CGreaterSandwurmCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Greater Sandwurm"), CardType::Creature, CREATURE_TYPE(Wurm), nID,
		_T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(7), Life(7))
	, m_BlockerFilter(_T("a creature with power 3 or greater"), _T("creatures with power 3 or greater"),
		new CreaturePowerComparer<std::greater_equal<int>>(3))
{
	// This creature can't be blocked by creatures with power 2 or less. (the filter has the creatures that can block it)
	GetCreatureKeyword()->AddUnblockable(FALSE, &m_BlockerFilter);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

//____________________________________________________________________________
//
CHoneyMammothCard::CHoneyMammothCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Honey Mammoth"), CardType::Creature, CREATURE_TYPE(Elephant), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(6))
{
	// When this creature enters, you gain 4 life.
	AddEnterTrigger(this, &CHoneyMammothCard::BeforeLife);
}

bool CHoneyMammothCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 4);
	return true;
}

//____________________________________________________________________________
//
CHornbashMentorCard::CHornbashMentorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hornbash Mentor"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, put a trample counter on target non-Human creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CHornbashMentorCard::BeforeTrample, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new CreatureTypeComparer(CREATURE_TYPE(Human), false));
	pTargeting->SetIncludeControllerCardsOnly();

	// {2}{G}, {T}: Put a +1/+1 counter on each creature you control with trample.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("2") GREEN_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on each creature you control with trample. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHornbashMentorCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CHornbashMentorCard::BeforeTrample(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(TRAMPLE_COUNTER, +1).ApplyTo(pTarget);
	return false;
}

bool CHornbashMentorCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && pCreature->GetCreatureKeyword()->Trample())
			AddPlusCounter(pCreature, 1);
	}
	return true;
}

//____________________________________________________________________________
//
CHumbleNaturalistCard::CHumbleNaturalistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Humble Naturalist"), CardType::Creature, CREATURE_TYPE2(Human, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(3))
{
	// {T}: Add one mana of any color. Spend this mana only to cast a creature spell.
	// Partial: the mana can be spent on anything (the engine has no mana with spending restrictions).
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CIvyElementalCard::CIvyElementalCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ivy Elemental"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		GREEN_MANA_TEXT, Power(0), Life(0))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CIvyElementalCard::OnZoneChanged))
	, m_nX(0)
{
	// {X}{G}. This creature enters with X +1/+1 counters on it.
	// (creature spell with {X} as Hydroid Krasis: the main spell can't be cast, the X spell remembers X when it resolves and
	// the creature gets the counters when it enters)
	AddPlayableIf(this, GetSpells().GetAt(0), &CIvyElementalCard::Never);

	counted_ptr<CGenericSpell> cpSpell(
		::CreateObject<CGenericSpell>(this, AbilityType::Creature, GREEN_MANA_TEXT));
	cpSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpSpell->SetToZoneIfSuccess(ZoneId::Battlefield, TRUE);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIvyElementalCard::BeforeResolution));
	AddSpell(cpSpell.GetPointer());

	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
}

bool CIvyElementalCard::BeforeResolution(CAbilityAction* pAction)
{
	m_nX = GetX(pAction);
	return true;
}

void CIvyElementalCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;

	if (pFromZone->GetZoneId() != ZoneId::Battlefield && pToZone->GetZoneId() == ZoneId::Battlefield)
	{
		if (moveType == MoveType::Cast && m_nX > 0)
			CCardCounterModifier(_T("+1/+1"), m_nX).ApplyTo(this);
		m_nX = 0;
	}
}

//____________________________________________________________________________
//
CKoglatheTitanApeCard::CKoglatheTitanApeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kogla, the Titan Ape"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Ape), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(7), Life(6))
{
	{
		// When Kogla enters, it fights up to one target creature you don't control.
		CTargeting* pTargeting = AddEnterTargetTrigger(this, &CKoglatheTitanApeCard::BeforeFight, false, Characteristic::Negative);
		pTargeting->SetIncludeNonControllerCardsOnly();
		pTargeting->SetSubjectCount(0, 1);
	}
	{
		// Whenever Kogla attacks, destroy target artifact or enchantment defending player controls.
		// (an artifact or enchantment an opponent controls)
		CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CKoglatheTitanApeCard::BeforeDestroy, Characteristic::Negative);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false));
		pTargeting->SetIncludeNonControllerCardsOnly();
	}
	{
		// {1}{G}: Return target Human you control to its owner's hand. Kogla gains indestructible until end of turn.
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this,
				_T("1") GREEN_MANA_TEXT,
				new AndCardComparer(new AnyCreatureComparer, new CreatureTypeComparer(CREATURE_TYPE(Human), false)), FALSE));
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKoglatheTitanApeCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CKoglatheTitanApeCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield && GetZoneId() == ZoneId::Battlefield)
		Fight(this, pTarget);
	return false;
}

bool CKoglatheTitanApeCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pTarget, pAction->GetController());
	return false;
}

bool CKoglatheTitanApeCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	if (GetZoneId() == ZoneId::Battlefield)
		GetCardKeyword()->AddIndestructible(TRUE);
	return false;
}

//____________________________________________________________________________
//
CMigratoryGreathornCard::CMigratoryGreathornCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Migratory Greathorn"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("3") GREEN_MANA_TEXT, Power(3), Life(4))
{
	// Mutate {2}{G}. Whenever this creature mutates, search your library for a basic land card, put it onto the battlefield
	// tapped, then shuffle.
	// Not implemented: Mutate (see the pending tasks).
}

//____________________________________________________________________________
//
CMosscoatGoriakCard::CMosscoatGoriakCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mosscoat Goriak"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(4))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);
}

//____________________________________________________________________________
//
CTitanothRexCard::CTitanothRexCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Titanoth Rex"), CardType::Creature, CREATURE_TYPE2(Dinosaur, Beast), nID,
		_T("7") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(11), Life(11))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Cycling {1}{G}
	AddCycling(this, _T("1") GREEN_MANA_TEXT);

	// When you cycle this card, put a trample counter on target creature you control.
	AddCycleKeywordCounterTrigger(this, &CTitanothRexCard::BeforeTrample);
}

bool CTitanothRexCard::BeforeTrample(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(TRAMPLE_COUNTER, +1).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
// Puts the chosen keyword counter on pCard (the "enters with your choice of a ... counter" creatures)
static void AddChosenKeywordCounter(CCard* pCard, const std::vector<SelectionEntry>& selection, LPCTSTR strCounter1, LPCTSTR strCounter2)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && pCard->GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(it->dwContext == 0 ? strCounter1 : strCounter2, +1).ApplyTo(pCard);
}

//____________________________________________________________________________
//
CBlisterspitGremlinCard::CBlisterspitGremlinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blisterspit Gremlin"), CardType::Creature, CREATURE_TYPE(Gremlin), nID,
		RED_MANA_TEXT, Power(1), Life(1))
{
	// {1}, {T}: This creature deals 1 damage to each opponent.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("1")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("This creature deals 1 damage to each opponent. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBlisterspitGremlinCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());

	// Whenever you cast a noncreature spell, untap this creature.
	AddNoncreatureCastTrigger(this, &CBlisterspitGremlinCard::BeforeUntap);
}

bool CBlisterspitGremlinCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 1);
	return true;
}

bool CBlisterspitGremlinCard::BeforeUntap(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(FALSE).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CCloudpiercerCard::CCloudpiercerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cloudpiercer"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("4") RED_MANA_TEXT, Power(5), Life(4))
{
	// Mutate {3}{R}. Whenever this creature mutates, you may discard a card. If you do, draw a card.
	// Not implemented: Mutate (see the pending tasks).

	// Reach
	GetCreatureKeyword()->AddReach(FALSE);
}

//____________________________________________________________________________
//
CDrannithStingerCard::CDrannithStingerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Drannith Stinger"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// Whenever you cycle another card, this creature deals 1 damage to each opponent.
	AddCycleAnotherTrigger(this, &CDrannithStingerCard::SetCycleContext, &CDrannithStingerCard::BeforeDamage);

	// Cycling {1}
	AddCycling(this, _T("1"));
}

bool CDrannithStingerCard::SetCycleContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const
{
	return pCard != this;
}

bool CDrannithStingerCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CEverquillPhoenixCard::CEverquillPhoenixCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Everquill Phoenix"), CardType::Creature, CREATURE_TYPE(Phoenix), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
{
	// Mutate {3}{R}. Whenever this creature mutates, create a red artifact token named Feather with "{1}, Sacrifice this
	// token: Return target Phoenix card from your graveyard to the battlefield tapped."
	// Not implemented: Mutate (see the pending tasks).
}

//____________________________________________________________________________
//
CFerociousTigorillaCard::CFerociousTigorillaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ferocious Tigorilla"), CardType::Creature, CREATURE_TYPE2(Cat, Ape), nID,
		_T("3") RED_MANA_TEXT, Power(4), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CFerociousTigorillaCard::OnSelected))
{
	// This creature enters with your choice of a trample counter or a menace counter on it.
	// Partial: the counter is put by a trigger after it enters (as Helica Glider).
	AddEnterTrigger(this, &CFerociousTigorillaCard::BeforeChoose);
}

bool CFerociousTigorillaCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 0;
	entry.strText = _T("Put a trample counter on it");
	entries.push_back(entry);
	entry.dwContext = 1;
	entry.strText = _T("Put a menace counter on it");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CFerociousTigorillaCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	AddChosenKeywordCounter(this, selection, TRAMPLE_COUNTER, MENACE_COUNTER);
}

//____________________________________________________________________________
//
CFrenziedRaptorCard::CFrenziedRaptorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Frenzied Raptor"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("2") RED_MANA_TEXT, Power(4), Life(2))
{
}

//____________________________________________________________________________
//
CFrillscareMentorCard::CFrillscareMentorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Frillscare Mentor"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, put a menace counter on target non-Human creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CFrillscareMentorCard::BeforeMenace, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new CreatureTypeComparer(CREATURE_TYPE(Human), false));
	pTargeting->SetIncludeControllerCardsOnly();

	// {2}{R}, {T}: Put a +1/+1 counter on each creature you control with menace.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("2") RED_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on each creature you control with menace. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFrillscareMentorCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CFrillscareMentorCard::BeforeMenace(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(MENACE_COUNTER, +1).ApplyTo(pTarget);
	return false;
}

bool CFrillscareMentorCard::BeforeCounters(CAbilityAction* pAction)
{
	CreatureKeywordComparer menace(CreatureKeyword::CantBeBlockedBy1, false);
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (menace(creatures.GetAt(i)))
			AddPlusCounter(creatures.GetAt(i), 1);
	return true;
}

//____________________________________________________________________________
//
CLavaSerpentCard::CLavaSerpentCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lava Serpent"), CardType::Creature, CREATURE_TYPE2(Elemental, Serpent), nID,
		_T("5") RED_MANA_TEXT, Power(5), Life(5))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Cycling {2}
	AddCycling(this, _T("2"));
}

//____________________________________________________________________________
//
CMomentumRumblerCard::CMomentumRumblerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Momentum Rumbler"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(3))
{
	// Whenever this creature attacks, if it doesn't have first strike, put a first strike counter on it.
	// Whenever this creature attacks, if it has first strike, it gains double strike until end of turn.
	// (one trigger: the condition is checked as it resolves)
	AddSelfAttackTrigger(this, &CMomentumRumblerCard::BeforeStrike);
}

bool CMomentumRumblerCard::BeforeStrike(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	if (GetCreatureKeyword()->FirstStrike())
		PumpCreature(this, 0, 0, CreatureKeyword::DoubleStrike);
	else
		CCardCounterModifier(FIRST_STRIKE_COUNTER, +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CPorcuparrotCard::CPorcuparrotCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Porcuparrot"), CardType::Creature, CREATURE_TYPE2(Bird, Beast), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(4))
{
	// Mutate {2}{R}. {T}: This creature deals X damage to any target, where X is the number of times this creature has
	// mutated.
	// Not implemented: Mutate (see the pending tasks); without it X is always 0.
}

//____________________________________________________________________________
//
CPricklyMarmosetCard::CPricklyMarmosetCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Prickly Marmoset"), CardType::Creature, CREATURE_TYPE(Monkey), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3))
{
	// First strike
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// Whenever you cycle a card, this creature gets +2/+0 until end of turn.
	AddWheneverYouCycleTrigger(this, &CPricklyMarmosetCard::BeforePump, false);
}

bool CPricklyMarmosetCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +2, 0);
	return true;
}

//____________________________________________________________________________
//
CPyroceratopsCard::CPyroceratopsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pyroceratops"), CardType::Creature, CREATURE_TYPE2(Elemental, Dinosaur), nID,
		_T("3") RED_MANA_TEXT, Power(2), Life(3))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever you cast a noncreature spell, put a +1/+1 counter on this creature.
	AddNoncreatureCastTrigger(this, &CPyroceratopsCard::BeforeCounter);
}

bool CPyroceratopsCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CRootingMolochCard::CRootingMolochCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rooting Moloch"), CardType::Creature, CREATURE_TYPE(Lizard), nID,
		_T("4") RED_MANA_TEXT, Power(4), Life(4))
{
	// When this creature enters, exile target card with a cycling ability from your graveyard. Until the end of your next
	// turn, you may play that card.
	// Not implemented: the engine can't play cards from exile.

	// Cycling {2}
	AddCycling(this, _T("2"));
}

//____________________________________________________________________________
//
CSanctuarySmasherCard::CSanctuarySmasherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sanctuary Smasher"), CardType::Creature, CREATURE_TYPE2(Rhino, Beast), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(6), Life(4))
{
	// First strike
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// Cycling {2}{R}
	AddCycling(this, _T("2") RED_MANA_TEXT);

	// When you cycle this card, put a first strike counter on target creature you control.
	AddCycleKeywordCounterTrigger(this, &CSanctuarySmasherCard::BeforeFirstStrike);
}

bool CSanctuarySmasherCard::BeforeFirstStrike(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(FIRST_STRIKE_COUNTER, +1).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CSpelleaterWolverineCard::CSpelleaterWolverineCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spelleater Wolverine"), CardType::Creature, CREATURE_TYPE(Wolverine), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(2))
{
	// This creature has double strike as long as there are three or more instant and/or sorcery cards in your graveyard.
	// (as Lovestruck Beast: a static ability on itself with the condition in a comparer)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new ThreeInstantsSorceriesComparer),
			Power(+0), Life(+0), CreatureKeyword::DoubleStrike));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CYidaroWanderingMonsterCard::CYidaroWanderingMonsterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Yidaro, Wandering Monster"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dinosaur, Turtle), nID,
		_T("5") RED_MANA_TEXT RED_MANA_TEXT, Power(8), Life(8))
{
	// Trample, haste
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Cycling {1}{R}
	AddCycling(this, _T("1") RED_MANA_TEXT);

	// When you cycle this card, shuffle it into your library from your graveyard. If you've cycled a card named Yidaro,
	// Wandering Monster four or more times this game, put it onto the battlefield from your graveyard instead.
	// Partial: the trigger resolves after the cycling draw, and only the cycles of this same card are counted.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenThisCardCycled > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CYidaroWanderingMonsterCard::BeforeShuffle));
	AddAbility(cpAbility.GetPointer());
}

bool CYidaroWanderingMonsterCard::BeforeShuffle(CAbilityAction* pAction)
{
	// The number of cycles of each card (a counter would be removed when it changes zones)
	static std::map<const CCard*, int> cycles;
	int nCycles = ++cycles[this];

	if (GetZoneId() != ZoneId::Graveyard)
		return true;

	CPlayer* pOwner = GetOwner();
	if (nCycles >= 4)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	else
	{
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
		pOwner->GetZoneById(ZoneId::Library)->Shuffle();
	}
	return true;
}

//____________________________________________________________________________
//
// Removes all the counters of pCard (Blitz Leech)
static void RemoveAllCounters(CCard* pCard)
{
	std::vector<std::pair<CString, int> > counters;
	pCard->GetCounterContainer()->ForEachCounter([&counters](Counter* pCounter)
	{
		if (pCounter->GetCount() > 0)
			counters.push_back(std::make_pair(pCounter->GetName(), pCounter->GetCount()));
	});
	for (size_t i = 0; i < counters.size(); ++i)
		CCardCounterModifier(counters[i].first, -counters[i].second).ApplyTo(pCard);
}

//____________________________________________________________________________
//
CBlitzLeechCard::CBlitzLeechCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blitz Leech"), CardType::Creature, CREATURE_TYPE(Leech), nID,
		_T("5") BLACK_MANA_TEXT, Power(5), Life(2))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, target creature an opponent controls gets -2/-2 until end of turn. Remove all counters from
	// that creature.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CBlitzLeechCard::BeforeShrink, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CBlitzLeechCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	PumpCreature(pTarget, -2, -2);
	if (pTarget->GetZoneId() == ZoneId::Battlefield)
		RemoveAllCounters(pTarget);
	return false;
}

//____________________________________________________________________________
//
CBootNipperCard::CBootNipperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Boot Nipper"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CBootNipperCard::OnSelected))
{
	// This creature enters with your choice of a deathtouch counter or a lifelink counter on it.
	// Partial: the counter is put by a trigger after it enters (as Helica Glider).
	AddEnterTrigger(this, &CBootNipperCard::BeforeChoose);
}

bool CBootNipperCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 0;
	entry.strText = _T("Put a deathtouch counter on it");
	entries.push_back(entry);
	entry.dwContext = 1;
	entry.strText = _T("Put a lifelink counter on it");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CBootNipperCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	AddChosenKeywordCounter(this, selection, DEATHTOUCH_COUNTER, LIFELINK_COUNTER);
}

//____________________________________________________________________________
//
CBushmeatPoacherCard::CBushmeatPoacherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bushmeat Poacher"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("3") BLACK_MANA_TEXT, Power(2), Life(4))
	, m_SacrificeFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new NegateCardComparer(new SpecificCardComparer(this))))
{
	// {1}, {T}, Sacrifice another creature: You gain life equal to the sacrificed creature's toughness. Draw a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("1")));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpAbility->SetAbilityText(_T("You gain life equal to the sacrificed creature's toughness. Draw a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBushmeatPoacherCard::BeforeLife));
	AddAbility(cpAbility.GetPointer());
}

bool CBushmeatPoacherCard::BeforeLife(CAbilityAction* pAction)
{
	// (the toughness of the sacrificed creature, as Severed Strands)
	int nToughness = 0;
	const CCountedCardContainer* pSacrificed = pAction->GetCostConfigEntry().GetSacrificeCards();
	if (pSacrificed)
		for (int i = 0; i < pSacrificed->GetSize(); ++i)
		{
			const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pSacrificed->GetAt(i));
			if (pCreature)
				nToughness += GET_INTEGER(pCreature->GetLastKnownToughness());
		}
	if (nToughness > 0)
		GainLife(this, pAction->GetController(), nToughness);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CCavernWhispererCard::CCavernWhispererCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cavern Whisperer"), CardType::Creature, CREATURE_TYPE(Nightmare), nID,
		_T("4") BLACK_MANA_TEXT, Power(4), Life(4))
{
	// Mutate {3}{B}. Whenever this creature mutates, each opponent discards a card.
	// Not implemented: Mutate (see the pending tasks).

	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
}

//____________________________________________________________________________
//
CChitteringHarvesterCard::CChitteringHarvesterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Chittering Harvester"), CardType::Creature, CREATURE_TYPE(Nightmare), nID,
		_T("5") BLACK_MANA_TEXT, Power(4), Life(6))
{
	// Mutate {4}{B}. Whenever this creature mutates, each opponent sacrifices a creature of their choice.
	// Not implemented: Mutate (see the pending tasks).
}

//____________________________________________________________________________
//
CDirgeBatCard::CDirgeBatCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Dirge Bat"), CardType::Creature, CREATURE_TYPE(Bat), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
{
	// Mutate {4}{B}{B}. Whenever this creature mutates, destroy target creature or planeswalker an opponent controls.
	// Not implemented: Mutate (see the pending tasks).

	// Flash
	GetCardKeyword()->AddFlash(FALSE);
}

//____________________________________________________________________________
//
CDurableCoilbugCard::CDurableCoilbugCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Durable Coilbug"), CardType::Creature, CREATURE_TYPE(Insect), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// {4}{B}: Return this card from your graveyard to your hand. (as Jungle Creeper)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("4") BLACK_MANA_TEXT));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetAbilityText(_T("Return this card from your graveyard to your hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDurableCoilbugCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CDurableCoilbugCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CDuskfangMentorCard::CDuskfangMentorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Duskfang Mentor"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("2") BLACK_MANA_TEXT, Power(1), Life(3))
{
	// When this creature enters, put a lifelink counter on target non-Human creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CDuskfangMentorCard::BeforeLifelink, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new CreatureTypeComparer(CREATURE_TYPE(Human), false));
	pTargeting->SetIncludeControllerCardsOnly();

	// {1}{B}, {T}: Put a +1/+1 counter on each creature you control with lifelink.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("1") BLACK_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on each creature you control with lifelink. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDuskfangMentorCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CDuskfangMentorCard::BeforeLifelink(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(LIFELINK_COUNTER, +1).ApplyTo(pTarget);
	return false;
}

bool CDuskfangMentorCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i)->GetCardKeyword()->HasLifelink())
			AddPlusCounter(creatures.GetAt(i), 1);
	return true;
}

//____________________________________________________________________________
//
CGloomPangolinCard::CGloomPangolinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gloom Pangolin"), CardType::Creature, CREATURE_TYPE2(Nightmare, Pangolin), nID,
		_T("2") BLACK_MANA_TEXT, Power(1), Life(5))
{
}

//____________________________________________________________________________
//
CGrimdancerCard::CGrimdancerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Grimdancer"), CardType::Creature, CREATURE_TYPE(Nightmare), nID,
		_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGrimdancerCard::OnSelected))
{
	// This creature enters with your choice of two different counters on it from among menace, deathtouch, and lifelink.
	// Partial: the counters are put by a trigger after it enters (as Helica Glider).
	AddEnterTrigger(this, &CGrimdancerCard::BeforeChoose);
}

bool CGrimdancerCard::BeforeChoose(CAbilityAction* pAction)
{
	static LPCTSTR texts[] = { _T("A menace counter"), _T("A deathtouch counter"), _T("A lifelink counter") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 3; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.strText = texts[i];
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 2, 2, NULL, pAction->GetController());
	return true;
}

void CGrimdancerCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	static LPCTSTR counters[] = { MENACE_COUNTER, DEATHTOUCH_COUNTER, LIFELINK_COUNTER };
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && it->dwContext < 3 && GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(counters[it->dwContext], +1).ApplyTo(this);
}

//____________________________________________________________________________
//
CHuntedNightmareCard::CHuntedNightmareCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hunted Nightmare"), CardType::Creature, CREATURE_TYPE(Nightmare), nID,
		_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(5))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CHuntedNightmareCard::OnSelected))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// When this creature enters, target opponent puts a deathtouch counter on a creature they control.
	// Partial: the opponent is the next player (as in a two-player game).
	AddEnterTrigger(this, &CHuntedNightmareCard::BeforeChoose);
}

bool CHuntedNightmareCard::BeforeChoose(CAbilityAction* pAction)
{
	CPlayer* pOpponent = GetGame()->GetNextPlayer(pAction->GetController());
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pOpponent, TRUE, creatures);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)creatures.GetAt(i);
		entry.cpAssociatedCard = creatures.GetAt(i);
		entry.strText.Format(_T("Put a deathtouch counter on %s"), creatures.GetAt(i)->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pOpponent);
	return true;
}

void CHuntedNightmareCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard->GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(DEATHTOUCH_COUNTER, +1).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CInsatiableHemophageCard::CInsatiableHemophageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Insatiable Hemophage"), CardType::Creature, CREATURE_TYPE(Nightmare), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(3))
{
	// Mutate {2}{B}. Whenever this creature mutates, each opponent loses X life and you gain X life, where X is the number of
	// times this creature has mutated.
	// Not implemented: Mutate (see the pending tasks).

	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);
}

//____________________________________________________________________________
//
CLurkingDeadeyeCard::CLurkingDeadeyeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lurking Deadeye"), CardType::Creature, CREATURE_TYPE2(Human, Assassin), nID,
		_T("3") BLACK_MANA_TEXT, Power(4), Life(2))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, destroy target creature that was dealt damage this turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CLurkingDeadeyeCard::BeforeDestroy, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new DamagedThisTurnComparer);
}

bool CLurkingDeadeyeCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pTarget, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CNightsquadCommandoCard::CNightsquadCommandoCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nightsquad Commando"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
{
	// When this creature enters, if you attacked this turn, create a 1/1 white Human Soldier creature token. (as Raid)
	AddEnterIfTrigger(this, &CNightsquadCommandoCard::SetRaidContext, &CNightsquadCommandoCard::BeforeSoldier);
}

bool CNightsquadCommandoCard::SetRaidContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return HasRaid(GetController()) == TRUE;
}

bool CNightsquadCommandoCard::BeforeSoldier(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), HUMAN_SOLDIER_A_TOKEN_NAME, HUMAN_SOLDIER_A_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSerratedScorpionCard::CSerratedScorpionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Serrated Scorpion"), CardType::Creature, CREATURE_TYPE(Scorpion), nID,
		BLACK_MANA_TEXT, Power(1), Life(2))
{
	// When this creature dies, it deals 2 damage to each opponent and you gain 2 life.
	AddDiesTrigger(this, &CSerratedScorpionCard::BeforeDrain);
}

bool CSerratedScorpionCard::BeforeDrain(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 2);
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CVoidBeckonerCard::CVoidBeckonerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Void Beckoner"), CardType::Creature, CREATURE_TYPE2(Nightmare, Horror), nID,
		_T("6") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(8), Life(8))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Cycling {2}{B}
	AddCycling(this, _T("2") BLACK_MANA_TEXT);

	// When you cycle this card, put a deathtouch counter on target creature you control.
	AddCycleKeywordCounterTrigger(this, &CVoidBeckonerCard::BeforeDeathtouch);
}

bool CVoidBeckonerCard::BeforeDeathtouch(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(DEATHTOUCH_COUNTER, +1).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CWhisperSquadCard::CWhisperSquadCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Whisper Squad"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// {1}{B}: Search your library for a card named Whisper Squad, put it onto the battlefield tapped, then shuffle.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("1") BLACK_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Search your library for a card named Whisper Squad. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWhisperSquadCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool CWhisperSquadCard::BeforeSearch(CAbilityAction* pAction)
{
	CCardFilter filter(_T("a card named Whisper Squad"), _T("cards named Whisper Squad"), new CardNameComparer(_T("Whisper Squad")));
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &filter, TRUE);
	return true;
}

//____________________________________________________________________________
//
CZagothMambaCard::CZagothMambaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Zagoth Mamba"), CardType::Creature, CREATURE_TYPE2(Nightmare, Snake), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// Mutate {1}{B}{B}. Whenever this creature mutates, target creature an opponent controls gets -2/-2 until end of turn.
	// Not implemented: Mutate (see the pending tasks).
}

//____________________________________________________________________________
//
CAegisTurtleCard::CAegisTurtleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Aegis Turtle"), CardType::Creature, CREATURE_TYPE(Turtle), nID,
		BLUE_MANA_TEXT, Power(0), Life(5))
{
}

//____________________________________________________________________________
//
CArchipelagoreCard::CArchipelagoreCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Archipelagore"), CardType::Creature, CREATURE_TYPE(Leviathan), nID,
		_T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(7), Life(7))
{
	// Mutate {5}{U}. Whenever this creature mutates, tap up to X target creatures, where X is the number of times this
	// creature has mutated. Those creatures don't untap during their controller's next untap step.
	// Not implemented: Mutate (see the pending tasks).
}

//____________________________________________________________________________
//
CAvianOddityCard::CAvianOddityCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Avian Oddity"), CardType::Creature, CREATURE_TYPE(Bird), nID,
		_T("3") BLUE_MANA_TEXT, Power(2), Life(4))
{
	// Cycling {2}{U}
	AddCycling(this, _T("2") BLUE_MANA_TEXT);

	// When you cycle this card, put a flying counter on target creature you control.
	AddCycleKeywordCounterTrigger(this, &CAvianOddityCard::BeforeFlying);
}

bool CAvianOddityCard::BeforeFlying(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(FLYING_COUNTER, +1).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CCrystaceanCard::CCrystaceanCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Crystacean"), CardType::Creature, CREATURE_TYPE(Crab), nID,
		_T("3") BLUE_MANA_TEXT, Power(1), Life(6))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);
}

//____________________________________________________________________________
//
CDreamtailHeronCard::CDreamtailHeronCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Dreamtail Heron"), CardType::Creature, CREATURE_TYPE2(Elemental, Bird), nID,
		_T("4") BLUE_MANA_TEXT, Power(3), Life(4))
{
	// Mutate {3}{U}. Whenever this creature mutates, draw a card.
	// Not implemented: Mutate (see the pending tasks).
}

//____________________________________________________________________________
//
CFacetReaderCard::CFacetReaderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Facet Reader"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(2))
{
	// {1}, {T}: Draw a card, then discard a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("1")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Draw a card, then discard a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFacetReaderCard::BeforeLoot));
	AddAbility(cpAbility.GetPointer());
}

bool CFacetReaderCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGlimmerbellCard::CGlimmerbellCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Glimmerbell"), CardType::Creature, CREATURE_TYPE2(Elemental, Jellyfish), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// {1}{U}: Untap this creature.
	AddPumpAbility(this, _T("1") BLUE_MANA_TEXT, _T("Untap this creature. Activates"), &CGlimmerbellCard::BeforeUntap);
}

bool CGlimmerbellCard::BeforeUntap(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(FALSE).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CPhaseDolphinCard::CPhaseDolphinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Phase Dolphin"), CardType::Creature, CREATURE_TYPE2(Elemental, Whale), nID,
		_T("2") BLUE_MANA_TEXT, Power(1), Life(4))
{
	// Whenever this creature attacks, another target attacking creature can't be blocked this turn.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CPhaseDolphinCard::BeforeUnblockable, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
}

bool CPhaseDolphinCard::BeforeUnblockable(CAbilityAction* pAction)
{
	CCreatureCard* pTarget = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		pTarget->GetCreatureKeyword()->AddUnblockable(TRUE);
	return false;
}

//____________________________________________________________________________
//
CPollywogSymbioteCard::CPollywogSymbioteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pollywog Symbiote"), CardType::Creature, CREATURE_TYPE(Frog), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3))
{
	{
		// Each creature spell you cast costs {1} less to cast if it has mutate.
		counted_ptr<CConsLessManaEnchantment> cpAbility(
			::CreateObject<CConsLessManaEnchantment>(this, new HasMutateComparer, _T("1")));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}
	{
		// Whenever you cast a creature spell, if it has mutate, draw a card, then discard a card.
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new HasMutateComparer);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPollywogSymbioteCard::BeforeLoot));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CPollywogSymbioteCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CPouncingShoresharkCard::CPouncingShoresharkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pouncing Shoreshark"), CardType::Creature, CREATURE_TYPE2(Shark, Beast), nID,
		_T("4") BLUE_MANA_TEXT, Power(4), Life(3))
{
	// Mutate {3}{U}. Whenever this creature mutates, you may return target creature an opponent controls to its owner's hand.
	// Not implemented: Mutate (see the pending tasks).

	// Flash
	GetCardKeyword()->AddFlash(FALSE);
}

//____________________________________________________________________________
//
CSeaDasherOctopusCard::CSeaDasherOctopusCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sea-Dasher Octopus"), CardType::Creature, CREATURE_TYPE(Octopus), nID,
		_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Mutate {1}{U}.
	// Not implemented: Mutate (see the pending tasks).

	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Whenever this creature deals combat damage to a player, draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::PlayerEventCallback, &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSeaDasherOctopusCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CSeaDasherOctopusCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CThievingOtterCard::CThievingOtterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Thieving Otter"), CardType::Creature, CREATURE_TYPE(Otter), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Whenever this creature deals damage to an opponent, draw a card.
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CThievingOtterCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThievingOtterCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CThievingOtterCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	return pPlayer && pPlayer != GetController();
}

bool CThievingOtterCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CVoraciousGreatsharkCard::CVoraciousGreatsharkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Voracious Greatshark"), CardType::Creature, CREATURE_TYPE(Shark), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(4))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, counter target artifact or creature spell. (as Frilled Mystic)
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionCost(_T(""));
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Stack);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardKeywordComparer(CardKeyword::CantBeCountered, false)));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CWingfoldPteronCard::CWingfoldPteronCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wingfold Pteron"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("5") BLUE_MANA_TEXT, Power(3), Life(6))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CWingfoldPteronCard::OnSelected))
{
	// This creature enters with your choice of a flying counter or a hexproof counter on it.
	// Partial: the counter is put by a trigger after it enters (as Helica Glider).
	AddEnterTrigger(this, &CWingfoldPteronCard::BeforeChoose);
}

bool CWingfoldPteronCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 0;
	entry.strText = _T("Put a flying counter on it");
	entries.push_back(entry);
	entry.dwContext = 1;
	entry.strText = _T("Put a hexproof counter on it");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CWingfoldPteronCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	AddChosenKeywordCounter(this, selection, FLYING_COUNTER, HEXPROOF_COUNTER);
}

//____________________________________________________________________________
//
CWingspanMentorCard::CWingspanMentorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wingspan Mentor"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// When this creature enters, put a flying counter on target non-Human creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CWingspanMentorCard::BeforeFlying, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new CreatureTypeComparer(CREATURE_TYPE(Human), false));
	pTargeting->SetIncludeControllerCardsOnly();

	// {2}{U}, {T}: Put a +1/+1 counter on each creature you control with flying.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("2") BLUE_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on each creature you control with flying. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWingspanMentorCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CWingspanMentorCard::BeforeFlying(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(FLYING_COUNTER, +1).ApplyTo(pTarget);
	return false;
}

bool CWingspanMentorCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && pCreature->GetCreatureKeyword()->Flying())
			AddPlusCounter(pCreature, 1);
	}
	return true;
}

//____________________________________________________________________________
//
#define DINOSAUR_BEAST_A_TOKEN_NAME		_T("Dinosaur Beast (A)")
#define DINOSAUR_BEAST_A_TOKEN_ID		55169
#define CAT_BIRD_A_TOKEN_NAME			_T("Cat Bird (A)")
#define CAT_BIRD_A_TOKEN_ID				55170
#define BOUNTY_COUNTER_IKO				_T("bounty counter")

// The card types Umori can choose (for spells)
static const CardType UMORI_TYPES[] = { CardType::Creature, CardType::Artifact, CardType::_Enchantment, CardType::Instant,
	CardType::Sorcery, CardType::Planeswalker };
static LPCTSTR UMORI_TYPE_NAMES[] = { _T("Creature"), _T("Artifact"), _T("Enchantment"), _T("Instant"), _T("Sorcery"),
	_T("Planeswalker") };

bool ChosenCardTypeComparer::operator()(const CCard* value) const
{
	if (!m_pChoice || *m_pChoice < 0 || *m_pChoice >= 6)
		return false;
	return CardTypeComparer(UMORI_TYPES[*m_pChoice], false)(value);
}

// "Each opponent loses N life"
static void EachOpponentLosesLife(CCard* pSource, CPlayer* pPlayer, int nLife)
{
	CGame* pGame = pSource->GetGame();
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
		if (pGame->GetPlayer(ip) != pPlayer)
			LoseLife(pSource, pGame->GetPlayer(ip), nLife);
}

//____________________________________________________________________________
//
CAdaptiveShimmererCard::CAdaptiveShimmererCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Adaptive Shimmerer"), CardType::Creature, CREATURE_TYPE(Insect), nID,
		_T("5"), Power(0), Life(0))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// This creature enters with three +1/+1 counters on it.
	GetCounterContainer()->ScheduleCounter(_T("+1/+1"), 3, true, ZoneId::_AllZones, ZoneId::Battlefield, true);
}

//____________________________________________________________________________
//
CAlertHeedbonderCard::CAlertHeedbonderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Alert Heedbonder"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(4))
{
	// {1}{G/W}{G/W}
	AddHybridPermanentSpells(this, _T("1"), 2, GREEN_MANA_TEXT, WHITE_MANA_TEXT);

	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// At the beginning of your end step, you gain 1 life for each creature you control with vigilance.
	AddStepTrigger<CAlertHeedbonderCard>(this, NodeId::EndStep, false, NULL, &CAlertHeedbonderCard::BeforeLife);
}

bool CAlertHeedbonderCard::BeforeLife(CAbilityAction* pAction)
{
	int nCount = 0;
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && pCreature->GetCreatureKeyword()->Vigilance())
			++nCount;
	}
	if (nCount > 0)
		GainLife(this, pAction->GetController(), nCount);
	return true;
}

//____________________________________________________________________________
//
CBoneyardLurkerCard::CBoneyardLurkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Boneyard Lurker"), CardType::Creature, CREATURE_TYPE2(Nightmare, Beast), nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
{
	// Mutate {2}{B/G}{B/G}. Whenever this creature mutates, return target permanent card from your graveyard to your hand.
	// Not implemented: Mutate (see the pending tasks).
}

//____________________________________________________________________________
//
CBrokkosApexofForeverCard::CBrokkosApexofForeverCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Brokkos, Apex of Forever"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE3(Nightmare, Beast, Elemental), nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(6), Life(6))
{
	// Mutate {2}{U/B}{G}{G}. You may cast this card from your graveyard using its mutate ability.
	// Not implemented: Mutate (see the pending tasks).

	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);
}

//____________________________________________________________________________
//
CChevillBaneofMonstersCard::CChevillBaneofMonstersCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Chevill, Bane of Monsters"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Rogue), nID,
		BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(1), Life(3))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	{
		// At the beginning of your upkeep, if your opponents control no permanents with bounty counters on them, put a
		// bounty counter on target creature or planeswalker an opponent controls.
		// (the permanents that got a bounty counter from Chevill are remembered, as Athreos)
		CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::UpkeepStep, &CChevillBaneofMonstersCard::SetUpkeepContext,
			&CChevillBaneofMonstersCard::BeforeBounty, Characteristic::Negative);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
		pTargeting->SetIncludeNonControllerCardsOnly();
	}
	{
		// Whenever a permanent an opponent controls with a bounty counter on it dies, you gain 3 life and draw a card.
		counted_ptr<DiesTriggeredAbility> cpAbility(::CreateObject<DiesTriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

		cpAbility->SetOptionalType(DiesTriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(DiesTriggeredAbility::ContextFunction(this, &CChevillBaneofMonstersCard::SetDiesContext));
		cpAbility->SetBeforeResolveSelectionCallback(DiesTriggeredAbility::BeforeResolveSelectionCallback(this, &CChevillBaneofMonstersCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CChevillBaneofMonstersCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	for (std::set<CCard*>::const_iterator it = m_Bounties.begin(); it != m_Bounties.end(); ++it)
		if ((*it)->GetZoneId() == ZoneId::Battlefield && (*it)->GetController() != GetController() &&
			(*it)->GetCounterContainer()->GetCount(BOUNTY_COUNTER_IKO) > 0)
			return false;
	return true;
}

bool CChevillBaneofMonstersCard::BeforeBounty(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
	{
		CCardCounterModifier(BOUNTY_COUNTER_IKO, +1).ApplyTo(pTarget);
		m_Bounties.insert(pTarget);
	}
	return false;
}

bool CChevillBaneofMonstersCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || m_Bounties.find(pCard) == m_Bounties.end())
		return false;
	m_Bounties.erase(pCard);
	return pFromZone && pFromZone->GetPlayer() != GetController();
}

bool CChevillBaneofMonstersCard::BeforeDraw(DiesTriggeredAbility::TriggeredActionType* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CCrystallineGiantCard::CCrystallineGiantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Crystalline Giant"), CardType::_ArtifactCreature, CREATURE_TYPE(Giant), nID,
		_T("3"), Power(3), Life(3))
{
	// At the beginning of combat on your turn, choose a kind of counter at random that this creature doesn't have on it from
	// among flying, first strike, deathtouch, hexproof, lifelink, menace, reach, trample, vigilance, and +1/+1. Put a counter
	// of that kind on this creature.
	AddStepTrigger<CCrystallineGiantCard>(this, NodeId::BeginningOfCombatStep, false, NULL, &CCrystallineGiantCard::BeforeCounter);
}

bool CCrystallineGiantCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	static LPCTSTR counters[] = { FLYING_COUNTER, FIRST_STRIKE_COUNTER, DEATHTOUCH_COUNTER, HEXPROOF_COUNTER, LIFELINK_COUNTER,
		MENACE_COUNTER, REACH_COUNTER, TRAMPLE_COUNTER, VIGILANCE_COUNTER, _T("+1/+1") };
	std::vector<LPCTSTR> missing;
	for (int i = 0; i < 10; ++i)
		if (GetCounterContainer()->GetCount(counters[i]) == 0)
			missing.push_back(counters[i]);
	if (!missing.empty())
		CCardCounterModifier(missing[pAction->GetController()->GetRand() % (int)missing.size()], +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CCunningNightbonderCard::CCunningNightbonderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cunning Nightbonder"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
	, m_FlashFilter(_T("a spell with flash"), _T("spells with flash"), new CardKeywordComparer(CardKeyword::Flash, false))
{
	// {U/B}{U/B}
	AddHybridPermanentSpells(this, _T(""), 2, BLUE_MANA_TEXT, BLACK_MANA_TEXT);

	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	{
		// Spells with flash you cast cost {1} less to cast ...
		counted_ptr<CConsLessManaEnchantment> cpAbility(
			::CreateObject<CConsLessManaEnchantment>(this, new CardKeywordComparer(CardKeyword::Flash, false), _T("1")));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}
	{
		// ... and can't be countered. (as Prowling Serpopard)
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this,
				PlayerEffectType::SpellsCantBeCountered,
				reinterpret_cast<int>(&m_FlashFilter)));
		cpAbility->SetAffectControllerOnly();
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CFarfinderCard::CFarfinderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Farfinder"), CardType::Creature, CREATURE_TYPE(Fox), nID,
		_T("3"), Power(1), Life(1))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When this creature enters, you may search your library for a basic land card, reveal it, put it into your hand, then
	// shuffle.
	AddEnterTrigger(this, &CFarfinderCard::BeforeSearch, true);
}

bool CFarfinderCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

//____________________________________________________________________________
//
CFiendArtisanCard::CFiendArtisanCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fiend Artisan"), CardType::Creature, CREATURE_TYPE(Nightmare), nID,
		BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(1), Life(1))
	, m_SacrificeFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new NegateCardComparer(new SpecificCardComparer(this))))
{
	// {B/G}{B/G}
	AddHybridPermanentSpells(this, _T(""), 2, BLACK_MANA_TEXT, GREEN_MANA_TEXT);

	{
		// This creature gets +1/+1 for each creature card in your graveyard.
		counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
			::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this,
				ZoneId::Graveyard,
				new CardTypeComparer(CardType::Creature, false)));
		AddAbility(cpAbility.GetPointer());
	}

	// {X}{B/G}, {T}, Sacrifice another creature: Search your library for a creature card with mana value X or less, put it
	// onto the battlefield, then shuffle. Activate only as a sorcery. (an ability for each color of the hybrid mana)
	LPCTSTR mana[] = { BLACK_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				mana[i]));
		cpAbility->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetAbilityText(_T("Search your library for a creature card with mana value X or less. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFiendArtisanCard::BeforeSearch));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CFiendArtisanCard::BeforeSearch(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	CCardFilter filter(_T("a creature card with mana value X or less"), _T("creature cards with mana value X or less"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new ConvertedManaCostComparer<std::less_equal<int>>(nX)));
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &filter, FALSE);
	return true;
}

//____________________________________________________________________________
//
CFrondlandFelidarCard::CFrondlandFelidarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Frondland Felidar"), CardType::Creature, CREATURE_TYPE2(Cat, Beast), nID,
		_T("2") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(5))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Creatures you control with vigilance have "{1}, {T}: Tap target creature." (as Prismatic Omen)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new AnyCreatureComparer, new CreatureKeywordComparer(CreatureKeyword::Vigilance, false)),
			Power(+0), Life(+0), CreatureKeyword::Null));
	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
		CCardAbilityModifier::CreateAbilityCallback(this, &CFrondlandFelidarCard::CreateTapAbility)));
	AddAbility(cpAbility.GetPointer());
}

counted_ptr<CAbility> CFrondlandFelidarCard::CreateTapAbility(CCard* pCard)
{
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(pCard,
			_T("1"),
			new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFrondlandFelidarCard::BeforeTap));
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

bool CFrondlandFelidarCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CGeneralKudroofDrannithCard::CGeneralKudroofDrannithCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("General Kudro of Drannith"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGeneralKudroofDrannithCard::OnSelected))
	, m_HumanFilter(_T("a Human"), _T("Humans"),
		new AndCardComparer(new AnyCreatureComparer, new CreatureTypeComparer(CREATURE_TYPE(Human), false)))
{
	{
		// Other Humans you control get +1/+1.
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CreatureTypeComparer(CREATURE_TYPE(Human), false),
				Power(+1), Life(+1)));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// Whenever General Kudro or another Human you control enters, exile target card from an opponent's graveyard.
		// Partial: the card is chosen on resolution (it isn't a target).
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Human), false));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGeneralKudroofDrannithCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {2}, Sacrifice two Humans: Destroy target creature with power 4 or greater.
		counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(this, _T("2"),
				new AndCardComparer(new AnyCreatureComparer, new CreaturePowerComparer<std::greater_equal<int>>(4)),
				ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy));
		cpAbility->GetCost().AddSacrificeCardCost(2, &m_HumanFilter);
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CGeneralKudroofDrannithCard::BeforeExile(CAbilityAction* pAction)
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
			SelectionEntry entry;
			entry.dwContext = (DWORD)pGraveyard->GetAt(i);
			entry.cpAssociatedCard = pGraveyard->GetAt(i);
			entry.strText.Format(_T("Exile %s"), pGraveyard->GetAt(i)->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CGeneralKudroofDrannithCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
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
CGeneralsEnforcerCard::CGeneralsEnforcerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("General's Enforcer"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGeneralsEnforcerCard::OnSelected))
{
	{
		// Legendary Humans you control have indestructible.
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Human), false), new CardTypeComparer(CardType::Legendary, false)),
				Power(+0), Life(+0)));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Indestructible);
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {2}{W}{B}: Exile target card from a graveyard. If it was a creature card, create a 1/1 white Human Soldier creature
		// token.
		// Partial: the card is chosen on resolution (it isn't a target).
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT));
		cpAbility->SetAbilityText(_T("Exile a card from a graveyard. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGeneralsEnforcerCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CGeneralsEnforcerCard::BeforeExile(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pGraveyard = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
		{
			SelectionEntry entry;
			entry.dwContext = (DWORD)pGraveyard->GetAt(i);
			entry.cpAssociatedCard = pGraveyard->GetAt(i);
			entry.strText.Format(_T("Exile %s"), pGraveyard->GetAt(i)->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CGeneralsEnforcerCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (!it->bSelected || pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		BOOL bCreature = pCard->GetCardType().IsCreature();
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		if (bCreature && pCard->GetZoneId() == ZoneId::Exile)
			CTokenCreationModifier(GetGame(), HUMAN_SOLDIER_A_TOKEN_NAME, HUMAN_SOLDIER_A_TOKEN_ID, 1).ApplyTo(pSelectionPlayer);
	}
}

//____________________________________________________________________________
//
CGyrudaDoomofDepthsCard::CGyrudaDoomofDepthsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gyruda, Doom of Depths"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Demon, Kraken), nID,
		_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(6), Life(6))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGyrudaDoomofDepthsCard::OnSelected))
{
	// {4}{U/B}{U/B}
	AddHybridPermanentSpells(this, _T("4"), 2, BLUE_MANA_TEXT, BLACK_MANA_TEXT);

	// Companion - Your starting deck contains only cards with even mana values.
	// Not implemented: Companion (it changes how decks are built).

	// When Gyruda enters, each player mills four cards. Put a creature card with an even mana value from among the milled
	// cards onto the battlefield under your control.
	AddEnterTrigger(this, &CGyrudaDoomofDepthsCard::BeforeMill);
}

bool CGyrudaDoomofDepthsCard::BeforeMill(CAbilityAction* pAction)
{
	// The cards that will be milled (the top four of each library)
	CCountedCardContainer milled;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pLibrary = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Library);
		for (int i = pLibrary->GetSize() - 1; i >= 0 && i >= pLibrary->GetSize() - 4; --i)
			milled.AddCard(pLibrary->GetAt(i), CardPlacement::Top);
		Mill(GetGame()->GetPlayer(ip), 4);
	}

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < milled.GetSize(); ++i)
	{
		CCard* pCard = milled.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard || !pCard->GetCardType().IsCreature() || (int)pCard->GetConvertedManaCost() % 2 != 0)
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s onto the battlefield"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CGyrudaDoomofDepthsCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, FALSE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CIllunaApexofWishesCard::CIllunaApexofWishesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Illuna, Apex of Wishes"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE3(Beast, Elemental, Dinosaur), nID,
		_T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT, Power(6), Life(6))
{
	// Mutate {3}{R/G}{U}{U}. Whenever this creature mutates, exile cards from the top of your library until you exile a
	// nonland permanent card. Put that card onto the battlefield or into your hand.
	// Not implemented: Mutate (see the pending tasks).

	// Flying, trample
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);
}

//____________________________________________________________________________
//
CJeganthatheWellspringCard::CJeganthatheWellspringCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jegantha, the Wellspring"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elemental, Elk), nID,
		_T("4") RED_MANA_TEXT, Power(5), Life(5))
{
	// {4}{R/G}
	AddHybridPermanentSpells(this, _T("4"), 1, RED_MANA_TEXT, GREEN_MANA_TEXT);

	// Companion - No card in your starting deck has more than one of the same mana symbol in its mana cost.
	// Not implemented: Companion (it changes how decks are built).

	// {T}: Add {W}{U}{B}{R}{G}. This mana can't be spent to pay generic mana costs.
	// Partial: the mana can pay generic costs (the engine has no mana with spending restrictions).
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated,
			WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT));
	cpAbility->AddTapCost();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CJubilantSkybonderCard::CJubilantSkybonderCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Jubilant Skybonder"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
{
	// {1}{W/U}{W/U}
	AddHybridPermanentSpells(this, _T("1"), 2, WHITE_MANA_TEXT, BLUE_MANA_TEXT);

	// Creatures you control with flying have "Spells your opponents cast that target this creature cost {2} more to cast."
	// Not implemented: the engine has no cost increase depending on the targets.
}

//____________________________________________________________________________
//
CKaheeratheOrphanguardCard::CKaheeratheOrphanguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kaheera, the Orphanguard"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Cat, Beast), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(2))
{
	// {1}{G/W}{G/W}
	AddHybridPermanentSpells(this, _T("1"), 2, GREEN_MANA_TEXT, WHITE_MANA_TEXT);

	// Companion - Each creature card in your starting deck is a Cat, Elemental, Nightmare, Dinosaur, or Beast card.
	// Not implemented: Companion (it changes how decks are built).

	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Each other creature you control that's a Cat, Elemental, Nightmare, Dinosaur, or Beast gets +1/+1 and has vigilance.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new OrCardComparer(
				new OrCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Cat), false), new CreatureTypeComparer(CREATURE_TYPE(Elemental), false)),
				new OrCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Nightmare), false),
					new OrCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Dinosaur), false), new CreatureTypeComparer(CREATURE_TYPE(Beast), false)))),
			Power(+1), Life(+1), CreatureKeyword::Vigilance));
	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CKerugatheMacrosageCard::CKerugatheMacrosageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Keruga, the Macrosage"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dinosaur, Hippo), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(4))
{
	// {3}{G/U}{G/U}
	AddHybridPermanentSpells(this, _T("3"), 2, GREEN_MANA_TEXT, BLUE_MANA_TEXT);

	// Companion - Your starting deck contains only cards with mana value 3 or greater and land cards.
	// Not implemented: Companion (it changes how decks are built).

	// When Keruga enters, draw a card for each other permanent you control with mana value 3 or greater.
	AddEnterTrigger(this, &CKerugatheMacrosageCard::BeforeDraw);
}

bool CKerugatheMacrosageCard::BeforeDraw(CAbilityAction* pAction)
{
	int nCount = 0;
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i) != this && (int)pBattlefield->GetAt(i)->GetConvertedManaCost() >= 3)
			++nCount;
	if (nCount > 0)
		DrawCards(GetGame(), pAction->GetController(), nCount);
	return true;
}

//____________________________________________________________________________
//
CKinnanBonderProdigyCard::CKinnanBonderProdigyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kinnan, Bonder Prodigy"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Druid), nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
	, m_pManaAbility(NULL)
	, m_NonHumanFilter(_T("a non-Human creature card"), _T("non-Human creature cards"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Human), false))))
{
	{
		// Whenever you tap a nonland permanent for mana, add one mana of any type that permanent produced.
		// (as Heartbeat of Spring; partial: one more mana of each type produced)
		counted_ptr<ManaTriggeredAbility> cpAbility(::CreateObject<ManaTriggeredAbility>(this));

		cpAbility->SetOptionalType(ManaTriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
		cpAbility->SetTriggerToPlayerOption(TriggerToPlayerOption::TriggerToParameter1);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(ManaTriggeredAbility::ContextFunction(this, &CKinnanBonderProdigyCard::SetManaContext));
		m_pManaAbility = cpAbility.GetPointer();
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {5}{G}{U}: Look at the top five cards of your library. You may put a non-Human creature card from among them onto
		// the battlefield. Put the rest on the bottom of your library in a random order.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("5") GREEN_MANA_TEXT BLUE_MANA_TEXT));
		cpAbility->SetAbilityText(_T("Look at the top five cards of your library. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKinnanBonderProdigyCard::BeforeLook));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CKinnanBonderProdigyCard::SetManaContext(CTriggeredSpecialProdManaAbility::TriggerContextType& triggerContext,
	const CManaProductionAbilityAction* pManaAction) const
{
	return SetProduceAsTapped(m_pManaAbility, pManaAction);
}

bool CKinnanBonderProdigyCard::BeforeLook(CAbilityAction* pAction)
{
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 5,
		CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Bottom, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::AllPlayers, &m_NonHumanFilter,
		ZoneId::Battlefield, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CLabyrinthRaptorCard::CLabyrinthRaptorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Labyrinth Raptor"), CardType::Creature, CREATURE_TYPE2(Nightmare, Dinosaur), nID,
		BLACK_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	{
		// Whenever a creature you control with menace becomes blocked, defending player sacrifices a creature of their choice
		// that's blocking it.
		// Partial: the blocker that is sacrificed is the one reported by the blocking event.
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CLabyrinthRaptorCard::SetBlockedContext));
		cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CLabyrinthRaptorCard::BeforeSacrifice));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {B}{R}: Creatures you control with menace get +1/+0 until end of turn.
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				BLACK_MANA_TEXT RED_MANA_TEXT));
		cpAbility->SetAbilityText(_T("Creatures you control with menace get +1/+0 until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLabyrinthRaptorCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CLabyrinthRaptorCard::SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pAttacker, CCreatureCard* pBlocker) const
{
	if (!pAttacker || !pBlocker || pAttacker->GetController() != GetController() || !CreatureKeywordComparer(CreatureKeyword::CantBeBlockedBy1, false)(pAttacker))
		return false;
	triggerContext.nValue1 = (DWORD)pBlocker;
	return true;
}

bool CLabyrinthRaptorCard::BeforeSacrifice(TriggeredAbility::TriggeredActionType* pAction)
{
	CCard* pBlocker = (CCard*)pAction->GetTriggerContext().nValue1;
	if (pBlocker && pBlocker->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pBlocker->GetController()).ApplyTo(pBlocker);
	return true;
}

bool CLabyrinthRaptorCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && CreatureKeywordComparer(CreatureKeyword::CantBeBlockedBy1, false)(pCreature))
			PumpCreature(pCreature, +1, 0);
	}
	return true;
}

//____________________________________________________________________________
//
CLoreDrakkisCard::CLoreDrakkisCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lore Drakkis"), CardType::Creature, CREATURE_TYPE2(Lizard, Beast), nID,
		_T("1") BLUE_MANA_TEXT RED_MANA_TEXT, Power(2), Life(3))
{
	// Mutate {U/R}{U/R}. Whenever this creature mutates, return target instant or sorcery card from your graveyard to your hand.
	// Not implemented: Mutate (see the pending tasks).
}

//____________________________________________________________________________
//
CLurrusoftheDreamDenCard::CLurrusoftheDreamDenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lurrus of the Dream-Den"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Cat, Nightmare), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(2))
{
	// {1}{W/B}{W/B}
	AddHybridPermanentSpells(this, _T("1"), 2, WHITE_MANA_TEXT, BLACK_MANA_TEXT);

	// Companion - Each permanent card in your starting deck has mana value 2 or less.
	// Not implemented: Companion (it changes how decks are built).

	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// Once during each of your turns, you may cast a permanent spell with mana value 2 or less from your graveyard.
	// Not implemented: the engine can't give other cards a way to be cast from the graveyard.
}

//____________________________________________________________________________
//
CLutritheSpellchaserCard::CLutritheSpellchaserCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lutri, the Spellchaser"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elemental, Otter), nID,
		_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(2))
{
	// {1}{U/R}{U/R}
	AddHybridPermanentSpells(this, _T("1"), 2, BLUE_MANA_TEXT, RED_MANA_TEXT);

	// Companion - Each nonland card in your starting deck has a different name.
	// Not implemented: Companion (it changes how decks are built).

	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When Lutri enters, if you cast it, copy target instant or sorcery spell you control. You may choose new targets for the
	// copy.
	// Not implemented: copying a spell with new targets from a trigger.
}

//____________________________________________________________________________
//
CMysteriousEggCard::CMysteriousEggCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mysterious Egg"), CardType::Creature, CREATURE_TYPE(Egg), nID,
		_T("1"), Power(0), Life(2))
{
	// Whenever this creature mutates, put a +1/+1 counter on it.
	// Not implemented: Mutate (see the pending tasks).
}

//____________________________________________________________________________
//
CNecropantherCard::CNecropantherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Necropanther"), CardType::Creature, CREATURE_TYPE2(Cat, Nightmare), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
{
	// Mutate {2}{W/B}{W/B}. Whenever this creature mutates, return target creature card with mana value 3 or less from your
	// graveyard to the battlefield.
	// Not implemented: Mutate (see the pending tasks).
}

//____________________________________________________________________________
//
CNethroiApexofDeathCard::CNethroiApexofDeathCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nethroi, Apex of Death"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE3(Cat, Nightmare, Beast), nID,
		_T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(5))
{
	// Mutate {4}{G/W}{B}{B}. Whenever this creature mutates, return any number of target creature cards with total power 10
	// or less from your graveyard to the battlefield.
	// Not implemented: Mutate (see the pending tasks).

	// Deathtouch, lifelink
	GetCardKeyword()->AddDeathtouch(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);
}

//____________________________________________________________________________
//
CParcelbeastCard::CParcelbeastCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Parcelbeast"), CardType::Creature, CREATURE_TYPE2(Elemental, Beast), nID,
		_T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(4))
{
	// Mutate {G}{U}.
	// Not implemented: Mutate (see the pending tasks).

	// {1}, {T}: Look at the top card of your library. If it's a land card, you may put it onto the battlefield. If you don't
	// put the card onto the battlefield, put it into your hand.
	// Partial: a land is always put onto the battlefield.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("1")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Look at the top card of your library. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CParcelbeastCard::BeforeLook));
	AddAbility(cpAbility.GetPointer());
}

bool CParcelbeastCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;

	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);
	if (pTop->GetCardType().IsLand())
		CMoveCardModifier(ZoneId::Library, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pTop);
	else
		CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pTop);
	return true;
}

//____________________________________________________________________________
//
CProudWildbonderCard::CProudWildbonderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Proud Wildbonder"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(3))
{
	// {2}{R/G}{R/G}
	AddHybridPermanentSpells(this, _T("2"), 2, RED_MANA_TEXT, GREEN_MANA_TEXT);

	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Creatures you control with trample have "You may have this creature assign its combat damage as though it weren't
	// blocked."
	// Not implemented: the engine can't assign combat damage as though it weren't blocked.
}

//____________________________________________________________________________
//
CQuartzwoodCrasherCard::CQuartzwoodCrasherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Quartzwood Crasher"), CardType::Creature, CREATURE_TYPE2(Dinosaur, Beast), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(6))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever one or more creatures you control with trample deal combat damage to a player, create an X/X green Dinosaur
	// Beast creature token with trample, where X is the amount of damage those creatures dealt to that player.
	// Partial: a token for each creature (not one for all of them). (the damage in nValue1)
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CQuartzwoodCrasherCard::SetDamageContext));
	cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CQuartzwoodCrasherCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool CQuartzwoodCrasherCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CPlayer* pToPlayer, Damage damage) const
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pFromCard);
	if (!pCreature || !pCreature->GetCreatureKeyword()->Trample())
		return false;
	triggerContext.nValue1 = (DWORD)(-(int)damage.m_nLifeDelta);
	return (int)triggerContext.nValue1 > 0;
}

bool CQuartzwoodCrasherCard::BeforeToken(TriggeredAbility::TriggeredActionType* pAction)
{
	int nX = (int)pAction->GetTriggerContext().nValue1;
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), DINOSAUR_BEAST_A_TOKEN_NAME, DINOSAUR_BEAST_A_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (nX > 0)
			AddPlusCounter(tokens.GetAt(i), nX);
	return true;
}

//____________________________________________________________________________
//
CRegalLeosaurCard::CRegalLeosaurCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Regal Leosaur"), CardType::Creature, CREATURE_TYPE2(Dinosaur, Cat), nID,
		RED_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Mutate {1}{R/W}{R/W}. Whenever this creature mutates, other creatures you control get +2/+1 until end of turn.
	// Not implemented: Mutate (see the pending tasks).
}

//____________________________________________________________________________
//
CRielletheEverwiseCard::CRielletheEverwiseCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rielle, the Everwise"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") BLUE_MANA_TEXT RED_MANA_TEXT, Power(0), Life(3))
	, m_nTurn(-1)
{
	{
		// Rielle gets +1/+0 for each instant and sorcery card in your graveyard.
		counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
			::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this,
				ZoneId::Graveyard,
				new CardTypeComparer(CardType::Instant | CardType::Sorcery, false)));
		cpAbility->SetChangePowerOnly();
		AddAbility(cpAbility.GetPointer());
	}
	{
		// Whenever you discard one or more cards for the first time each turn, draw that many cards.
		// Partial: one card (the first discard of each turn).
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardDiscarded > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRielletheEverwiseCard::SetDiscardContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRielletheEverwiseCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CRielletheEverwiseCard::SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const
{
	if (pPlayer != GetController() || m_nTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CRielletheEverwiseCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSavaiThundermaneCard::CSavaiThundermaneCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Savai Thundermane"), CardType::Creature, CREATURE_TYPE2(Elemental, Cat), nID,
		RED_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(2))
{
	// Whenever you cycle a card, you may pay {2}. When you do, this creature deals 2 damage to target creature and you gain
	// 2 life. (the target is chosen when it triggers)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardCycled > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("2"));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSavaiThundermaneCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CSavaiThundermaneCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreature(this, pTarget, 2);
	GainLife(this, pAction->GetController(), 2);
	return false;
}

//____________________________________________________________________________
//
CSkullProphetCard::CSkullProphetCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skull Prophet"), CardType::Creature, CREATURE_TYPE2(Human, Druid), nID,
		BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(1))
{
	// {T}: Add {B} or {G}.
	LPCTSTR mana[] = { BLACK_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}

	// {T}: Mill two cards.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this,
			_T("")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Mill two cards. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSkullProphetCard::BeforeMill));
	AddAbility(cpAbility.GetPointer());
}

bool CSkullProphetCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CSkycatSovereignCard::CSkycatSovereignCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Skycat Sovereign"), CardType::Creature, CREATURE_TYPE2(Elemental, Cat), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(1), Life(1))
{
	{
		// This creature gets +1/+1 for each other creature you control with flying.
		counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
			::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this,
				ZoneId::Battlefield,
				new AndCardComparer(
					new AndCardComparer(new AnyCreatureComparer, new CreatureKeywordComparer(CreatureKeyword::Flying, false)),
					new NegateCardComparer(new SpecificCardComparer(this)))));
		AddAbility(cpAbility.GetPointer());
	}
	{
		// {2}{W}{U}: Create a 1/1 white Cat Bird creature token with flying.
		counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this, _T("2") WHITE_MANA_TEXT BLUE_MANA_TEXT,
				CAT_BIRD_A_TOKEN_NAME, CAT_BIRD_A_TOKEN_ID, 1));
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CSlitherwispCard::CSlitherwispCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Slitherwisp"), CardType::Creature, CREATURE_TYPE2(Elemental, Nightmare), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(2))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Whenever you cast another spell that has flash, you draw a card and each opponent loses 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSlitherwispCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSlitherwispCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CSlitherwispCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return pCard && pCard != this && pCard->GetCardKeyword()->HasFlash();
}

bool CSlitherwispCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	EachOpponentLosesLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSnapdaxApexoftheHuntCard::CSnapdaxApexoftheHuntCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Snapdax, Apex of the Hunt"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE3(Dinosaur, Cat, Nightmare), nID,
		_T("1") RED_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(5))
{
	// Mutate {2}{B/R}{W}{W}. Whenever this creature mutates, it deals 4 damage to target creature or planeswalker an opponent
	// controls and you gain 4 life.
	// Not implemented: Mutate (see the pending tasks).

	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);
}

//____________________________________________________________________________
//
CSonorousHowlbonderCard::CSonorousHowlbonderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sonorous Howlbonder"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(2))
{
	// {1}{B/R}{B/R}
	AddHybridPermanentSpells(this, _T("1"), 2, BLACK_MANA_TEXT, RED_MANA_TEXT);

	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Each creature you control with menace can't be blocked except by three or more creatures.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new AnyCreatureComparer, new CreatureKeywordComparer(CreatureKeyword::CantBeBlockedBy1, false)),
			Power(+0), Life(+0), CreatureKeyword::CantBeBlockedBy1Or2));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CSpriteDragonCard::CSpriteDragonCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Sprite Dragon"), CardType::Creature, CREATURE_TYPE2(Faerie, Dragon), nID,
		BLUE_MANA_TEXT RED_MANA_TEXT, Power(1), Life(1))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever you cast a noncreature spell, put a +1/+1 counter on this creature.
	AddNoncreatureCastTrigger(this, &CSpriteDragonCard::BeforeCounter);
}

bool CSpriteDragonCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CTrumpetingGnarrCard::CTrumpetingGnarrCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Trumpeting Gnarr"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(3))
{
	// Mutate {3}{G/U}{G/U}. Whenever this creature mutates, create a 3/3 green Beast creature token.
	// Not implemented: Mutate (see the pending tasks).
}

//____________________________________________________________________________
//
CUmoritheCollectorCard::CUmoritheCollectorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Umori, the Collector"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Ooze), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(5))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CUmoritheCollectorCard::OnSelected))
	, m_nChoice(-1)
{
	// {2}{B/G}{B/G}
	AddHybridPermanentSpells(this, _T("2"), 2, BLACK_MANA_TEXT, GREEN_MANA_TEXT);

	// Companion - Each nonland card in your starting deck shares a card type.
	// Not implemented: Companion (it changes how decks are built).

	// As Umori enters, choose a card type.
	// Partial: it's chosen by a trigger after it enters.
	AddEnterTrigger(this, &CUmoritheCollectorCard::BeforeChoose);

	// Spells you cast of the chosen type cost {1} less to cast.
	counted_ptr<CConsLessManaEnchantment> cpAbility(
		::CreateObject<CConsLessManaEnchantment>(this, new ChosenCardTypeComparer(&m_nChoice), _T("1")));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

bool CUmoritheCollectorCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 6; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.strText = UMORI_TYPE_NAMES[i];
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CUmoritheCollectorCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			m_nChoice = (int)it->dwContext;
}

//____________________________________________________________________________
//
CVadrokApexofThunderCard::CVadrokApexofThunderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vadrok, Apex of Thunder"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE3(Elemental, Dinosaur, Cat), nID,
		BLUE_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Mutate {1}{W/U}{R}{R}. Whenever this creature mutates, you may cast target noncreature card with mana value 3 or less
	// from your graveyard without paying its mana cost.
	// Not implemented: Mutate (see the pending tasks).

	// Flying, first strike
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddFirstStrike(FALSE);
}

//____________________________________________________________________________
//
CYorionSkyNomadCard::CYorionSkyNomadCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Yorion, Sky Nomad"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Bird, Serpent), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(5))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CYorionSkyNomadCard::OnSelected))
{
	// {3}{W/U}{W/U}
	AddHybridPermanentSpells(this, _T("3"), 2, WHITE_MANA_TEXT, BLUE_MANA_TEXT);

	// Companion - Your starting deck contains at least twenty cards more than the minimum deck size.
	// Not implemented: Companion (it changes how decks are built).

	// When Yorion enters, exile any number of other nonland permanents you own and control. Return those cards to the
	// battlefield at the beginning of the next end step. (as Long Road Home)
	AddEnterTrigger(this, &CYorionSkyNomadCard::BeforeChoose);
}

bool CYorionSkyNomadCard::BeforeChoose(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard == this || pCard->GetCardType().IsLand() || pCard->GetOwner() != pController)
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Exile %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, (int)entries.size(), NULL, pController);
	return true;
}

void CYorionSkyNomadCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (!it->bSelected || pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		if (pCard->GetZoneId() != ZoneId::Exile)
			continue;
		CScheduledCardModifier pReturn = CScheduledCardModifier(GetGame(),
			new CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer),
			TurnNumberDelta(-1), NodeId::EndStep, false, CScheduledCardModifier::Operation::ApplyToLater);
		pReturn.ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CZirdatheDawnwakerCard::CZirdatheDawnwakerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Zirda, the Dawnwaker"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elemental, Fox), nID,
		_T("1") RED_MANA_TEXT RED_MANA_TEXT, Power(3), Life(3))
{
	// {1}{R/W}{R/W}
	AddHybridPermanentSpells(this, _T("1"), 2, RED_MANA_TEXT, WHITE_MANA_TEXT);

	// Companion - Each permanent card in your starting deck has an activated ability.
	// Not implemented: Companion (it changes how decks are built).

	// Abilities you activate that aren't mana abilities cost {2} less to activate. This effect can't reduce the mana in that
	// cost to less than one mana.
	// Not implemented: the engine has no cost reduction for abilities.

	// {1}, {T}: Target creature can't block this turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this,
			_T("1"),
			new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CZirdatheDawnwakerCard::BeforeCantBlock));
	AddAbility(cpAbility.GetPointer());
}

bool CZirdatheDawnwakerCard::BeforeCantBlock(CAbilityAction* pAction)
{
	CCreatureCard* pTarget = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		pTarget->GetCreatureKeyword()->AddCantBlock(TRUE);
	return false;
}

//____________________________________________________________________________
//
