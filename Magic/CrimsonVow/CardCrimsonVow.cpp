#include "stdafx.h"
#include "CardCrimsonVow.h"

#define new DEBUG_NEW

#define DEFINE_CARD(C)	\
	if (!_tcslen(strCardName))	\
	{ cardClassNames.push_back(_T(#C)); }	\
	else	\
	if (!_tcsicmp(strCardName, _T(#C))) { cpCard = counted_ptr<CCard>(new C(pGame, uID)); break; }

//____________________________________________________________________________
//
// Helpers (from Ixalan, see no_vale/PATRONES_MOTOR.md)

// Classes of Adventures in the Forgotten Realms (CClassSupport) and the combat damage trigger (from CardForgottenRealms.h)
#define CLASS_LEVEL_TRIGGER_ID		60390	// + the level (60392, 60393)
#define CLASS_LEVEL_COUNTER			_T("level counter")
typedef
	TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
					   CWhenSelfDamageDealt::PlayerEventCallback, &CWhenSelfDamageDealt::SetPlayerEventCallback > AfrCombatDamageAbility;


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
#define BEAST_O_TOKEN_NAME				_T("Beast (O)")
#define BEAST_O_TOKEN_ID				55037
#define SHARK_A_TOKEN_NAME				_T("Shark (A)")
#define SHARK_A_TOKEN_ID				55166
#define KRAKEN_C_TOKEN_NAME				_T("Kraken (C)")
#define KRAKEN_C_TOKEN_ID				55167
#define DINOSAUR_BA_TOKEN_NAME			_T("Dinosaur (BA)")
#define DINOSAUR_BA_TOKEN_ID			64167
#define FORESHADOW_COUNTER_IKO			_T("foreshadow counter")
#define DINOSAUR_B_TOKEN_NAME			_T("Dinosaur (B)")
#define DINOSAUR_B_TOKEN_ID				55168
#define DINOSAUR_BEAST_A_TOKEN_NAME		_T("Dinosaur Beast (A)")
#define DINOSAUR_BEAST_A_TOKEN_ID		55169
#define CAT_BIRD_A_TOKEN_NAME			_T("Cat Bird (A)")
#define CAT_BIRD_A_TOKEN_ID				55170
#define BOUNTY_COUNTER_IKO				_T("bounty counter")
#define SOUL_COUNTER	_T("soul counter")
#define ELEMENTAL_BB_TOKEN_NAME	_T("Elemental (BB)")
#define ELEMENTAL_BB_TOKEN_ID	64168
#define KOR_WARRIOR_A_TOKEN_NAME	_T("Kor Warrior (A)")
#define KOR_WARRIOR_A_TOKEN_ID		55177
#define ELEMENTAL_BC_TOKEN_NAME		_T("Elemental (BC)")
#define ELEMENTAL_BC_TOKEN_ID		64169
#define CAT_BEAST_A_TOKEN_NAME		_T("Cat Beast (A)")
#define CAT_BEAST_A_TOKEN_ID		55178
#define ELEMENTAL_BD_TOKEN_NAME		_T("Elemental (BD)")
#define ELEMENTAL_BD_TOKEN_ID		64170
#define DRAKE_B_TOKEN_NAME			_T("Drake (B)")
#define DRAKE_B_TOKEN_ID			2960
#define ANGEL_WARRIOR_A_TOKEN_NAME	_T("Angel Warrior (A)")
#define ANGEL_WARRIOR_A_TOKEN_ID	55179
#define ILLUSION_E_TOKEN_NAME		_T("Illusion (E)")
#define ILLUSION_E_TOKEN_ID			55180
#define CAT_I_TOKEN_NAME	_T("Cat (I)")
#define CAT_I_TOKEN_ID		55181
#define INSECT_J_TOKEN_NAME		_T("Insect (J)")
#define INSECT_J_TOKEN_ID		55080
#define GOBLIN_CONSTRUCT_A_TOKEN_NAME	_T("Goblin Construct (A)")
#define GOBLIN_CONSTRUCT_A_TOKEN_ID		55182
#define HYDRA_B_TOKEN_NAME			_T("Hydra (B)")
#define HYDRA_B_TOKEN_ID			55183
#define PLANT_C_TOKEN_NAME			_T("Plant (C)")
#define PLANT_C_TOKEN_ID			55066
#define CONSTRUCT_B_TOKEN_NAME		_T("Construct (B)")
#define CONSTRUCT_B_TOKEN_ID		55091
#define SHAPESHIFTER_AB_TOKEN_NAME	_T("Shapeshifter (AB)")
#define SHAPESHIFTER_AB_TOKEN_ID	64171
#define TROLL_WARRIOR_A_TOKEN_NAME	_T("Troll Warrior (A)")
#define TROLL_WARRIOR_A_TOKEN_ID	55184
#define SPIRIT_S_TOKEN_NAME			_T("Spirit (S)")
#define SPIRIT_S_TOKEN_ID			55076
#define TYVAR_KELL_EMBLEM_NAME		_T("Tyvar Kell Emblem")
#define TYVAR_KELL_EMBLEM_ID		61170
#define HUMAN_WARRIOR_B_TOKEN_NAME		_T("Human Warrior (B)")
#define HUMAN_WARRIOR_B_TOKEN_ID		55185
#define SHAPESHIFTER_B_TOKEN_NAME		_T("Shapeshifter (B)")
#define SHAPESHIFTER_B_TOKEN_ID			55186
#define DEMON_BERSERKER_A_TOKEN_NAME	_T("Demon Berserker (A)")
#define DEMON_BERSERKER_A_TOKEN_ID		55187
#define BIRD_M_TOKEN_NAME				_T("Bird (M)")
#define BIRD_M_TOKEN_ID					55188
#define BEAR_D_TOKEN_NAME				_T("Bear (D)")
#define BEAR_D_TOKEN_ID					55189
#define ANGEL_M_TOKEN_NAME				_T("Angel (M)")
#define ANGEL_M_TOKEN_ID				55117
#define ZOMBIE_BERSERKER_A_TOKEN_NAME		_T("Zombie Berserker (A)")
#define ZOMBIE_BERSERKER_A_TOKEN_ID			55190
#define DWARF_BERSERKER_A_TOKEN_NAME		_T("Dwarf Berserker (A)")
#define DWARF_BERSERKER_A_TOKEN_ID			55191
#define GIANT_WIZARD_A_TOKEN_NAME			_T("Giant Wizard (A)")
#define GIANT_WIZARD_A_TOKEN_ID				55192
#define REPLICATED_RING_TOKEN_NAME			_T("Replicated Ring")
#define REPLICATED_RING_TOKEN_ID			55193
#define CAT_H_TOKEN_NAME					_T("Cat (H)")
#define CAT_H_TOKEN_ID						55173
#define COLOSSAL_PLOW_VEHICLE_NAME			_T("Colossal Plow (Vehicle)")
#define COLOSSAL_PLOW_VEHICLE_ID			64172
#define ESIKAS_CHARIOT_VEHICLE_NAME			_T("Esika's Chariot (Vehicle)")
#define ESIKAS_CHARIOT_VEHICLE_ID			64173
#define FUNERAL_LONGBOAT_VEHICLE_NAME		_T("Funeral Longboat (Vehicle)")
#define FUNERAL_LONGBOAT_VEHICLE_ID			64174
#define GILDED_ASSAULT_CART_VEHICLE_NAME	_T("Gilded Assault Cart (Vehicle)")
#define GILDED_ASSAULT_CART_VEHICLE_ID		64175
#define RAIDERS_KARVE_VEHICLE_NAME			_T("Raiders' Karve (Vehicle)")
#define RAIDERS_KARVE_VEHICLE_ID			64176
#define DRAGON_J_TOKEN_NAME		_T("Dragon (J)")
#define DRAGON_J_TOKEN_ID		55062
#define THE_OMENKEEL_VEHICLE_NAME	_T("The Omenkeel (Vehicle)")
#define THE_OMENKEEL_VEHICLE_ID		64177
#define KOMAS_COIL_TOKEN_NAME		_T("Koma's Coil")
#define KOMAS_COIL_TOKEN_ID			55194
#define ICY_MANALITH_TOKEN_NAME		_T("Icy Manalith")
#define ICY_MANALITH_TOKEN_ID		55195
#define FRACTAL_A_TOKEN_NAME		_T("Fractal (A)")
#define FRACTAL_A_TOKEN_ID			55196
#define ELEMENTAL_BE_TOKEN_NAME		_T("Elemental (BE)")
#define ELEMENTAL_BE_TOKEN_ID		55197
#define INKLING_A_TOKEN_NAME		_T("Inkling (A)")
#define INKLING_A_TOKEN_ID			55198
#define SPIRIT_U_TOKEN_NAME			_T("Spirit (U)")
#define SPIRIT_U_TOKEN_ID			55199
#define PEST_A_TOKEN_NAME			_T("Pest (A)")
#define PEST_A_TOKEN_ID				55200
#define FRACTAL_B_TOKEN_NAME		_T("Fractal (B)")
#define FRACTAL_B_TOKEN_ID			64178
#define CHANDRA_THE_FIREBRAND_EFFECT_NAME	_T("Chandra, the Firebrand Effect")
#define CHANDRA_THE_FIREBRAND_EFFECT_ID		61018
#define AVATAR_B_TOKEN_NAME			_T("Avatar (B)")
#define AVATAR_B_TOKEN_ID			55201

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

//
// Puts the chosen keyword counter on pCard (the "enters with your choice of a ... counter" creatures)
static void AddChosenKeywordCounter(CCard* pCard, const std::vector<SelectionEntry>& selection, LPCTSTR strCounter1, LPCTSTR strCounter2)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && pCard->GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(it->dwContext == 0 ? strCounter1 : strCounter2, +1).ApplyTo(pCard);
}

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

static LPCTSTR UMORI_TYPE_NAMES[] = { _T("Creature"), _T("Artifact"), _T("Enchantment"), _T("Instant"), _T("Sorcery"),
	_T("Planeswalker") };


// "Each opponent loses N life"
static void EachOpponentLosesLife(CCard* pSource, CPlayer* pPlayer, int nLife)
{
	CGame* pGame = pSource->GetGame();
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
		if (pGame->GetPlayer(ip) != pPlayer)
			LoseLife(pSource, pGame->GetPlayer(ip), nLife);
}

//
// Phasing (as Reality Ripple in Mirage and CUntapNode): the permanent goes to the _PhasedOut zone of its controller. With
// bPhaseFlag it phases in during its controller's next untap step; without it, it stays phased out until the flag is added
// (Teferi, Timeless Voyager).
static void PhaseOut(CCard* pCard, BOOL bPhaseFlag)
{
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;

	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::_PhasedOut, FALSE, MoveType::Phasing);
	pModifier.ApplyTo(pCard);

	if (bPhaseFlag)
	{
		CCardFlagModifier pFlagModifier = CCardFlagModifier();
		pFlagModifier.GetModifier().SetToAdd(CardFlag::PhaseFlag);
		pFlagModifier.GetModifier().SetOneTurnOnly(FALSE);
		pFlagModifier.GetModifier().SetAdditionData(pCard->GetInstanceID());
		pFlagModifier.ApplyTo(pCard);
	}
}

//
// The number of Shrines pPlayer controls
static int CountShrines(CPlayer* pPlayer)
{
	if (!pPlayer)
		return 0;

	int nCount = 0;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (CardTypeComparer(CardType::Shrine, false)(pBattlefield->GetAt(i)))
			++nCount;
	return nCount;
}

//
// The total power of the creatures the controller of pCard controls (Volcanic Salvo)
static int CountTotalPower(CCard* pCard)
{
	CCountedCardContainer creatures;
	GetCreatures(pCard->GetGame(), pCard->GetController(), TRUE, creatures);

	int nTotal = 0;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && GET_INTEGER(pCreature->GetPower()) > 0)
			nTotal += GET_INTEGER(pCreature->GetPower());
	}
	return nTotal;
}

//
// nValue1 of the trigger context of a triggered ability's action (read from a resolution callback)
static int GetTriggerValue1(CAbilityAction* pAction)
{
	CTriggeredAbility<>::TriggeredActionType* pTriggeredAction = dynamic_cast<CTriggeredAbility<>::TriggeredActionType*>(pAction);
	return pTriggeredAction ? (int)pTriggeredAction->GetTriggerContext().nValue1 : 0;
}

// Prowess (as Amonkhet and Eldritch Moon)
static void AddProwess(CCreatureCard* pCard)
{
	typedef
		TTriggeredAbility< CTriggeredModifyCreatureAbility, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("non-creatures")));
	cpAbility->GetPowerModifier().SetPowerDelta(Power(+1));
	cpAbility->GetLifeModifier().SetLifeDelta(Life(+1));
	cpAbility->GetLifeModifier().SetPreventable(PreventableType::NotPreventable);
	cpAbility->AddAbilityTag(AbilityTag::CreatureChange);
	pCard->AddAbility(cpAbility.GetPointer());
}

// The controller of the card controls fewer than four artifacts (Gadrak, the Crown-Scourge)
struct FewerThanFourArtifactsComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		CCardFilter artifacts(_T("an artifact"), _T("artifacts"), new CardTypeComparer(CardType::Artifact, false));
		return artifacts.CountIncluded(value->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) < 4;
	}

	virtual FewerThanFourArtifactsComparer* Clone() const
	{
		return new FewerThanFourArtifactsComparer();
	}
};

// "Whenever a source you control deals noncombat damage to an opponent" (the damage in nValue1)
static bool IsNoncombatDamageToOpponent(CTriggeredAbility<>::TriggerContextType& triggerContext, Damage damage)
{
	if (!(damage.m_DamageType & DamageType::NonCombatDamage).Any() || damage.m_nLifeDelta >= Life(0))
		return false;
	triggerContext.nValue1 = (DWORD)GET_INTEGER(-damage.m_nLifeDelta);
	return true;
}

//
// "Remembers the turn a creature died": a trigger that never triggers and works in any zone (as Life Goes On)
template <class T>
static void AddDeathCounter(T* pCard,
	bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, CCard*, CZone*, CZone*, CPlayer*, MoveType) const,
	BOOL bYoursOnly)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));

	if (bYoursOnly)
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(pCard, context));
	pCard->AddAbility(cpAbility.GetPointer());
}

// An opponent of the card's controller has eight or more cards in their graveyard (Thieves' Guild Enforcer)
struct OpponentEightInGraveyardComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		CGame* pGame = value->GetGame();
		for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
		{
			CPlayer* pPlayer = pGame->GetPlayer(ip);
			if (pPlayer != value->GetController() && pPlayer->GetZoneById(ZoneId::Graveyard)->GetSize() >= 8)
				return true;
		}
		return false;
	}

	virtual OpponentEightInGraveyardComparer* Clone() const
	{
		return new OpponentEightInGraveyardComparer();
	}
};

//
// A "Whenever you draw a card" trigger with a context function (the second draw of each turn...)
template <class T>
static void AddDrawContextTrigger(T* pCard,
	bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, CPlayer*, CCard*, CPlayer*) const,
	bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(pCard, context));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

//
// Searches pPlayer's library for a card named strName and puts it into their hand (without shuffling)
static void SearchLibraryNamedToHand(CPlayer* pPlayer, LPCTSTR strName)
{
	CZone* pLibrary = pPlayer->GetZoneById(ZoneId::Library);
	for (int i = 0; i < pLibrary->GetSize(); ++i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		if (pCard->GetPrintedCardName() == strName)
		{
			CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
			return;
		}
	}
}

// A modal double-faced land (Pathway): "{T}: Add <front mana>" on the front face, and the back face played as a land with
// "{T}: Add <back mana>"
static void SetupPathway(CCard* pCard, CModalDoubleFacedFaces* pFaces, LPCTSTR strFrontMana, LPCTSTR strBackMana)
{
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(pCard, _T(""), AbilityType::Activated, strFrontMana));
	cpAbility->AddTapCost();
	pFaces->SetFace(cpAbility.GetPointer(), TRUE);
	pCard->AddAbility(cpAbility.GetPointer());

	pFaces->AddBackFaceLand(FALSE);
	pFaces->AddBackFaceManaAbility(strBackMana);
}

// "Landfall - Whenever a land you control enters, <effect>" (as Steppe Lynx in Zendikar)
template <class T>
static void AddLandfallTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), bool bOptional = false)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::_AllZones, ZoneId::Battlefield));

	cpAbility->SetOptionalType(bOptional ? TriggeredAbility::OptionalType::Optional : TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// The number of Equipment pPlayer controls
static int CountEquipment(CPlayer* pPlayer)
{
	CCardFilter equipment(_T("an Equipment"), _T("Equipment"), new CardTypeComparer(CardType::Equipment, false));
	return equipment.CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
}

// Party (rule 700.8): the number of creatures in pPlayer's party, up to one each of Cleric, Rogue, Warrior and Wizard. A
// creature with several of those types counts once, for the role that gives the highest result (rule 700.8b): the best
// assignment of the creatures to the four roles (the creatures are grouped by the roles they can fill).
static int CountPartyRoles(int masks[16], int nRole)
{
	if (nRole == 4)
		return 0;

	// This role empty
	int nBest = CountPartyRoles(masks, nRole + 1);
	if (nBest == 3 - nRole)
		return nBest;

	// Or a creature that can fill it
	for (int m = 1; m < 16; ++m)
	{
		if (!masks[m] || !(m & (1 << nRole)))
			continue;
		--masks[m];
		int n = 1 + CountPartyRoles(masks, nRole + 1);
		++masks[m];
		if (n > nBest)
			nBest = n;
		if (nBest == 4 - nRole)
			break;
	}
	return nBest;
}

static int CountParty(CPlayer* pPlayer)
{
	if (!pPlayer)
		return 0;

	const CreatureType roles[] = { CREATURE_TYPE(Cleric), CREATURE_TYPE(Rogue), CREATURE_TYPE(Warrior), CREATURE_TYPE(Wizard) };
	int masks[16] = { 0 };
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!pCard->GetCardType().IsCreature())
			continue;

		int nMask = 0;
		for (int r = 0; r < 4; ++r)
			if (CreatureTypeComparer(roles[r], false)(pCard))
				nMask |= 1 << r;
		if (nMask)
			++masks[nMask];
	}
	return CountPartyRoles(masks, 0);
}

// The party of the controller of pCard (for CCountReduction)
static int CountYourParty(CCard* pCard)
{
	return CountParty(pCard->GetController());
}

// "You have a full party"
static BOOL HasFullParty(CPlayer* pPlayer)
{
	return CountParty(pPlayer) == 4;
}

//
// The controller of the card has at least N creatures in their party (Ravager's Mace)
struct PartyAtLeastComparer : public CardComparer
{
	PartyAtLeastComparer(int nCount) : m_nCount(nCount) {}

	virtual bool operator()(const CCard* value) const
	{
		return CountParty(value->GetController()) >= m_nCount;
	}

	virtual PartyAtLeastComparer* Clone() const
	{
		return new PartyAtLeastComparer(m_nCount);
	}

protected:
	int m_nCount;
};

// A bonus of the equipped creature that depends on a condition: a static ability for the creatures equipped by pEquipment
// that match pCondition (Mind Carver, Relic Axe, Ravager's Mace)
static void AddConditionalEquipBonus(CCard* pEquipment, CardComparer* pCondition, int nPower, int nToughness)
{
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(pEquipment,
			new AndCardComparer(new EquippedByComparer(pEquipment), pCondition),
			Power(nPower), Life(nToughness)));
	pEquipment->AddAbility(cpAbility.GetPointer());
}

// The land back face of a modal double-faced card: played as a land (tapped; with bPayLife, also "As this land enters, you
// may pay 3 life. If you don't, it enters tapped": a version paying 3 life untapped), with "{T}: Add <mana>"
static void SetupLandBackFace(CModalDoubleFacedFaces* pFaces, LPCTSTR strMana, BOOL bPayLife)
{
	if (bPayLife)
		pFaces->AddBackFaceLand(FALSE, 3);
	pFaces->AddBackFaceLand(TRUE);
	pFaces->AddBackFaceManaAbility(strMana);
}

// "You may play N additional lands this turn" (as CPlayExtraLandSpell)
static void PlayExtraLandsThisTurn(CPlayer* pPlayer, int nCount)
{
	if (nCount <= 0)
		return;
	CMainNode* pMainNode = (CMainNode*)pPlayer->GetGraph()->GetNodeById(NodeId::MainPhaseStep);
	pMainNode->SetMaxLandCount(pMainNode->GetMaxLandCount() + nCount, TRUE);
}

// "This spell costs {1} less to cast for each creature in your party": one version of the spell for each reduction (as
// Volcanic Salvo in M21, with CCountReduction); create builds and adds the spell with the given cost
template <class T>
static void AddPartyReductionSpells(T* pCard, std::list<CCountReduction>& reductions, int nGeneric, LPCTSTR strColored,
	CSpell* (T::*create)(LPCTSTR))
{
	for (int k = 0; k <= 4 && k <= nGeneric; ++k)
	{
		CString strCost = MakeCost(nGeneric - k, strColored);
		CSpell* pSpell = (pCard->*create)((LPCTSTR)strCost);
		if (k > 0)
			pSpell->SetMainSpell(FALSE);

		reductions.push_back(CCountReduction(pCard, &CountYourParty, k, k == 4 || k == nGeneric));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(pSpell,
				CPlayableIfTrait::PlayableCallback(&reductions.back(), &CCountReduction::IsPlayable)));
		pSpell->Add(cpTrait.GetPointer());
	}
}

// The controller of the card has eight or more cards in their graveyard (Lullmage's Domination)
struct ControllerEightInGraveyardComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		return value->GetController()->GetZoneById(ZoneId::Graveyard)->GetSize() >= 8;
	}

	virtual ControllerEightInGraveyardComparer* Clone() const
	{
		return new ControllerEightInGraveyardComparer();
	}
};

// A Cleric, Rogue, Warrior or Wizard (a party member)
static CardComparer* NewPartyTypeComparer()
{
	return new OrCardComparer(
		new OrCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Cleric), false), new CreatureTypeComparer(CREATURE_TYPE(Rogue), false)),
		new OrCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Warrior), false), new CreatureTypeComparer(CREATURE_TYPE(Wizard), false)));
}

//
// The creature blocked this turn (Sizzling Barrage)
struct BlockedThisTurnComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		const CCreatureCard* pCreature = dynamic_cast<const CCreatureCard*>(pCard);
		return pCreature && pCreature->GetCardType().IsCreature() &&
			(pCreature->IsBlocking() || pCreature->GetCreatureFlag()->HasBlocked());
	}

	virtual BlockedThisTurnComparer* Clone() const
	{
		return new BlockedThisTurnComparer;
	}
};

// The greatest power among the creatures pPlayer controls (Inscription of Abundance)
static int GreatestPower(CGame* pGame, CPlayer* pPlayer)
{
	int nGreatest = 0;
	CCountedCardContainer creatures;
	GetCreatures(pGame, pPlayer, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && GET_INTEGER(pCreature->GetPower()) > nGreatest)
			nGreatest = GET_INTEGER(pCreature->GetPower());
	}
	return nGreatest;
}

// nValue2 of the trigger context of a triggered ability's action (read from a resolution callback, as GetTriggerValue1)
static int GetTriggerValue2(CAbilityAction* pAction)
{
	CTriggeredAbility<>::TriggeredActionType* pTriggeredAction = dynamic_cast<CTriggeredAbility<>::TriggeredActionType*>(pAction);
	return pTriggeredAction ? (int)pTriggeredAction->GetTriggerContext().nValue2 : 0;
}

// "Landfall - Whenever a land you control enters, <effect on target>" (the callback does the effect and returns false)
template <class T>
static CTargeting* AddLandfallTargetTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), Characteristic characteristic)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::_AllZones, ZoneId::Battlefield));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return &cpAbility->GetTargeting();
}

// "Landfall - Whenever a land you control enters, <effect>" with a condition in the context function (the creature face of
// a modal double-faced card)
template <class T>
static void AddLandfallIfTrigger(T* pCard,
	bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, CCard*, CZone*, CZone*, CPlayer*, MoveType) const,
	bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::_AllZones, ZoneId::Battlefield));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
	cpAbility->SetContextFunction(typename TriggeredAbility::ContextFunction(pCard, context));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

//
// "Whenever you cast a kicked spell, <effect>" (as Bloodstone Goblin, Roost of Drakes; the class has SetKickedSpellContext)
// Note: it doesn't see the kicked spells made as a second spell ("Casts kicked").
template <class T>
static void AddKickedSpellCastTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), bool bOptional = false)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(bOptional ? TriggeredAbility::OptionalType::Optional : TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("cards")));
	cpAbility->SetContextFunction(typename TriggeredAbility::ContextFunction(pCard, &T::SetKickedSpellContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// "Whenever you cast an instant, sorcery, or Wizard spell, <effect>" (the context, optional, checks a condition)
template <class T>
static void AddInstantSorceryWizardCastTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), bool bOptional,
	bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, CCard*) const = NULL)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(bOptional ? TriggeredAbility::OptionalType::Optional : TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
		new OrCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false),
			new CreatureTypeComparer(CREATURE_TYPE(Wizard), false)));
	if (context)
		cpAbility->SetContextFunction(typename TriggeredAbility::ContextFunction(pCard, context));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

static bool IsKickedSpell(CCard* pCard)
{
	return pCard && !pCard->GetLastCastingCostConfigEntry().GetOptionalManaCosts().empty();
}

// Creates nCount tokens with nCounters +1/+1 counters each (X/X tokens made from 0/0 ones)
static void CreateTokensWithCounters(CCard* pSource, CPlayer* pPlayer, LPCTSTR strName, UINT nID, int nCount, int nCounters)
{
	if (nCount <= 0)
		return;
	CCountedCardContainer tokens;
	CTokenCreationModifier(pSource->GetGame(), strName, nID, nCount, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pPlayer);
	if (nCounters <= 0)
		return;
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(_T("+1/+1"), nCounters).ApplyTo(tokens.GetAt(i));
}

// Snow mana {S} (the engine has no snow mana; decided with the user, it's approximated): the untapped snow lands pPlayer
// controls. A cost with {S} is paid as {1}, and the spell or ability needs at least that many untapped snow lands.
static int CountUntappedSnowLands(CPlayer* pPlayer)
{
	if (!pPlayer)
		return 0;
	int nCount = 0;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (CardTypeComparer(CardType::Snow, false)(pCard) && CardTypeComparer(CardType::_Land, false)(pCard) &&
			!pCard->GetOrientation()->IsTapped())
			++nCount;
	}
	return nCount;
}

// A land ability "Activate only as a sorcery"
static void SetSorcerySpeed(CAbility* pAbility)
{
	pAbility->SetAbilityType((pAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
}

// The card targets of a triggered ability (a Saga chapter) or of a spell
static void GetAnyCardTargets(CAbilityAction* pAction, CCountedCardContainer& cards)
{
	CTargetActionCommon* pTargetAction = dynamic_cast<CTargetActionCommon*>(pAction);
	if (pTargetAction)
		pTargetAction->GetTargetGroup().GetCardSubjects(cards);
}

// Exchanges the control of two permanents (as Switcheroo in M13)
static void ExchangeControl(CGame* pGame, CCard* pCard1, CCard* pCard2)
{
	if (!pCard1 || !pCard2 || pCard1->GetZoneId() != ZoneId::Battlefield || pCard2->GetZoneId() != ZoneId::Battlefield)
		return;
	CPlayer* pPlayer1 = pCard1->GetController();
	CPlayer* pPlayer2 = pCard2->GetController();
	if (pPlayer1 == pPlayer2)
		return;
	CTransferControlModifier(pGame, pCard1, pCard1).ApplyTo(pPlayer2);
	CTransferControlModifier(pGame, pCard2, pCard2).ApplyTo(pPlayer1);
}

// "Target creature card from your graveyard" for a Saga chapter
static void SetGraveyardCreatureTarget(CTargeting* pTargeting)
{
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

// "Target opponent" or "target player" for a Saga chapter
static void SetPlayerTarget(CTargeting* pTargeting, BOOL bOpponentsOnly)
{
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	pTargeting->SetIncludePlayers(TRUE);
	if (bOpponentsOnly)
		pTargeting->SetIncludeOpponentPlayersOnly();
}

// An Equipment with its equip ability and bonus (CInPlaySpellCard with CardType::Equipment)
static CEquipAbility* AddSimpleEquip(CCard* pEquipment, LPCTSTR strCost, int nPower, int nToughness, CreatureKeyword keywords)
{
	counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(pEquipment, strCost));
	AddEquipBonus(cpAbility.GetPointer(), pEquipment, nPower, nToughness, keywords);
	pEquipment->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

//
// The snow lands pPlayer controls. The amount of {S} spent to cast a spell is approximated with them (the engine has no snow
// mana), up to nMax ({S} symbols of the cost)
static int CountSnowLands(CPlayer* pPlayer, int nMax)
{
	if (!pPlayer)
		return 0;
	CCardFilter snowLands(_T("a snow land"), _T("snow lands"),
		new AndCardComparer(new CardTypeComparer(CardType::Snow, false), new CardTypeComparer(CardType::_Land, false)));
	int nCount = snowLands.CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	return nCount < nMax ? nCount : nMax;
}

// The snow permanents pPlayer controls
static int CountSnowPermanents(CPlayer* pPlayer)
{
	if (!pPlayer)
		return 0;
	CCardFilter snow(_T("a snow permanent"), _T("snow permanents"), new CardTypeComparer(CardType::Snow, false));
	return snow.CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
}

// The choice of a creature type (as Icon of Ancestry in M20): the computer chooses among the types of its creatures; a human,
// among all the types
static void AddCreatureTypeSelection(CCard* pCard, CSelectionSupport& selection, CPlayer* pPlayer, DWORD dwContext)
{
	BOOL bComputer = pCard->GetGame()->IsThinking() || pPlayer->IsComputer();
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
	std::vector<SelectionEntry> entries;
	for (int i = 1; i < SingleCreatureType::_SingleTypeCount; ++i)
	{
		SingleCreatureType::Enum creatureType = (SingleCreatureType::Enum)i;

		BOOL bAdd = !bComputer;
		CZone* zones[] = { pBattlefield, pGraveyard };
		for (int z = 0; z < 2 && !bAdd; ++z)
			for (int k = 0; k < zones[z]->GetSize() && !bAdd; ++k)
			{
				CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(zones[z]->GetAt(k));
				if (pCreature && pCreature->GetCardType().IsCreature() && pCreature->GetCreatureType().HasType(creatureType))
					bAdd = TRUE;
			}

		if (bAdd)
		{
			SelectionEntry entry;
			entry.dwContext = creatureType;
			entry.strText.Format(_T("select %s for %s"), SingleCreatureType(creatureType).ToString(), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}

	if (!entries.empty())
		selection.AddSelectionRequest(entries, 1, 1, NULL, pPlayer, dwContext);
}

//
// An instant on target creature or planeswalker (the callback does the effect and returns false)
template <class T>
static CTargetSpell* AddCreatureOrPlaneswalkerInstant(T* pCard, LPCTSTR strCost, bool (T::*callback)(CAbilityAction*))
{
	CTargetSpell* pSpell = AddCreatureInstant(pCard, strCost, Characteristic::Negative, callback);
	pSpell->GetTargeting()->GetSubjectCardFilter().RemoveAllComparers();
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	return pSpell;
}

//
// "Whenever you cast your second spell each turn": CWhenSpellCast fires after the count of spells cast this turn is increased
template <class T>
static void AddSecondSpellTrigger(T* pCard,
	bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, CCard*) const, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("cards")));
	cpAbility->SetContextFunction(typename TriggeredAbility::ContextFunction(pCard, context));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// "When this modal double-faced card enters" without the stack, to start or end the static abilities of its faces (the front
// face abilities don't work with the back face up)
template <class T>
static void AddFaceStaticsTrigger(T* pCard,
	bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, CZone*, CZone*, CPlayer*, MoveType) const)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetSkipStack(TRUE);
	cpAbility->SetContextFunction(typename TriggeredAbility::ContextFunction(pCard, context));
	pCard->AddAbility(cpAbility.GetPointer());
}

// Starts the static abilities of the face that is up and ends the other face's ones
static void UpdateFaceStatics(BOOL bBackFaceUp, const std::vector<CEnchantment*>& front, const std::vector<CEnchantment*>& back)
{
	for (size_t i = 0; i < front.size(); ++i)
		bBackFaceUp ? front[i]->EndEnchantment() : front[i]->StartEnchantment();
	for (size_t i = 0; i < back.size(); ++i)
		bBackFaceUp ? back[i]->StartEnchantment() : back[i]->EndEnchantment();
}

//
// "{T}: Add one mana of any color" (five mana abilities)
static void AddAnyColorTapAbilities(CCard* pCard, CModalDoubleFacedFaces* pFaces)
{
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(pCard, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		if (pFaces)
			pFaces->SetFace(cpAbility.GetPointer(), TRUE);
		pCard->AddAbility(cpAbility.GetPointer());
	}
}

static int CountYourDragons(CCard* pCard)
{
	if (!pCard->GetController())
		return 0;
	CCountedCardContainer dragons;
	GetCreaturesOfType(pCard->GetGame(), pCard->GetController(), CREATURE_TYPE(Dragon), dragons);
	return dragons.GetSize();
}

// "Whenever you activate a boast ability" (BOAST_TRIGGER_ID, fired by CStack; as AddWheneverYouExertTrigger)
template <class T>
static void AddWheneverYouBoastTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));
	cpAbility->GetTrigger().SetTriggerIndex(BOAST_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer());
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(pCard));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// A boast ability without targets (the callback does the effect)
template <class T>
static CAbility* AddBoast(T* pCard, CBoastSupport& boast, LPCTSTR strCost, LPCTSTR strText, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(pCard, strCost));
	cpAbility->SetAbilityText(strText);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	boast.SetBoastAbility(cpAbility.GetPointer());
	pCard->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

//
// The greatest number of creatures pPlayer controls that have a creature type in common (as Basalt Ravager)
static int CountGreatestSharedCreatureType(CGame* pGame, CPlayer* pPlayer)
{
	CCountedCardContainer creatures;
	GetCreatures(pGame, pPlayer, TRUE, creatures);
	int nGreatest = 0;
	for (int t = 1; t < SingleCreatureType::_SingleTypeCount; ++t)
	{
		CreatureTypeComparer ofType(SingleCreatureType((SingleCreatureType::Enum)t), false);
		int nCount = 0;
		for (int i = 0; i < creatures.GetSize(); ++i)
			if (ofType(creatures.GetAt(i)))
				++nCount;
		if (nCount > nGreatest)
			nGreatest = nCount;
	}
	return nGreatest;
}

// The front face of a modal double-faced card is up (the cards counted by its front face's abilities)
struct FrontFaceUpComparer : public CardComparer
{
	FrontFaceUpComparer(const CCard* pCard) : m_pCard(pCard) {}

	virtual bool operator()(const CCard* value) const
	{
		CModalDoubleFacedFaces* pFaces = CModalDoubleFacedFaces::Find(m_pCard);
		return !pFaces || !pFaces->IsBackFaceUp();
	}

	virtual FrontFaceUpComparer* Clone() const
	{
		return new FrontFaceUpComparer(m_pCard);
	}

	const CCard* m_pCard;
};

// A foretold card (exiled by its foretell ability)
struct ForetoldCardComparer : public CardComparer
{
	virtual bool operator()(const CCard* value) const
	{
		CForetellSupport* pForetell = CForetellSupport::Find(value);
		return pForetell && pForetell->IsForetoldCard();
	}

	virtual ForetoldCardComparer* Clone() const
	{
		return new ForetoldCardComparer();
	}
};

// An instant or sorcery card with the same name as a card in the graveyard of the controller of m_pCard (Frostpyre Arcanist)
struct SameNameInGraveyardComparer : public CardComparer
{
	SameNameInGraveyardComparer(const CCard* pCard) : m_pCard(pCard) {}

	virtual bool operator()(const CCard* value) const
	{
		if (!CardTypeComparer(CardType::Instant | CardType::Sorcery, false)(value) || !m_pCard->GetController())
			return false;
		CZone* pGraveyard = m_pCard->GetController()->GetZoneById(ZoneId::Graveyard);
		CString strName = value->GetCardName(FALSE);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
			if (pGraveyard->GetAt(i)->GetCardName(FALSE) == strName)
				return true;
		return false;
	}

	virtual SameNameInGraveyardComparer* Clone() const
	{
		return new SameNameInGraveyardComparer(m_pCard);
	}

	const CCard* m_pCard;
};

// "It doesn't untap during its controller's next untap step" (TapAndSkipUntap without tapping)
static void SkipNextUntapStep(CCard* pCard)
{
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;

	CScheduledCardModifier pSkip = CScheduledCardModifier(pCard->GetGame(),
		new CCardKeywordModifier(CardKeyword::NoUntapInUntapPhase, TRUE, FALSE),
		TurnNumberDelta(-1), NodeId::UpkeepStep, true, CScheduledCardModifier::Operation::ApplyToNowRemoveLater,
		CScheduledCardModifier::DeltaOption::CustomPlayerTurn, pCard->GetController());
	pSkip.ApplyTo(pCard);
}

// Affinity for snow lands
static int CountYourSnowLands(CCard* pCard)
{
	return CountSnowLands(pCard->GetController(), 1000);
}

// The card type chosen by Alrund (index of the selection)
static CardType AlrundCardType(int nIndex)
{
	switch (nIndex)
	{
	case 0:		return CardType::Artifact;
	case 1:		return CardType::Creature;
	case 2:		return CardType::_Enchantment;
	case 3:		return CardType::Instant;
	case 4:		return CardType::_Land;
	case 5:		return CardType::Planeswalker;
	default:	return CardType::Sorcery;
	}
}

// Magecraft - "Whenever you cast or copy an instant or sorcery spell, <effect>" (as Ral, Storm Conduit).
// Partial: copies don't trigger it.
template <class T>
static void AddMagecraftTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	AddInstantSorceryCastTrigger(pCard, callback);
}

// Magecraft with a target: returns the targeting (no comparer: the card adds its filter, e.g. AnyCreatureComparer and
// SetIncludeControllerCardsOnly for "target creature you control"). The callback does the effect with
// pAction->GetAssociatedCard() (or GetAssociatedPlayer() with SetIncludePlayers) and returns false.
template <class T>
static CTargeting* AddMagecraftTargetTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), Characteristic characteristic)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return &cpAbility->GetTargeting();
}

// The spell has {X} in its cost
static void SetX(CSpell* pSpell)
{
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
}

// A sorcery with hybrid mana (as Alara Reborn): one spell for each combination of the nHybrid symbols {C1/C2} (the first one
// is the main spell); bX: the cost has {X}
template <class T>
static void AddHybridSorcery(T* pCard, LPCTSTR strGeneric, int nHybrid, LPCTSTR strColor1, LPCTSTR strColor2,
	bool (T::*callback)(CAbilityAction*), BOOL bX = FALSE)
{
	std::vector<CString> costs;
	GetHybridCosts(strGeneric, nHybrid, strColor1, strColor2, costs);
	for (size_t i = 0; i < costs.size(); ++i)
	{
		CGenericSpell* pSpell = AddSorcery(pCard, costs[i], callback);
		if (bX)
			SetX(pSpell);
		if (i > 0)
			pSpell->SetMainSpell(FALSE);
	}
}

// Creates nCount tokens for pPlayer
static void CreateTokens(CGame* pGame, CPlayer* pPlayer, LPCTSTR strName, UINT uID, int nCount)
{
	if (pPlayer && nCount > 0)
		CTokenCreationModifier(pGame, strName, uID, nCount).ApplyTo(pPlayer);
}

// The first opponent of pPlayer ("an opponent" in a two-player game)
static CPlayer* GetFirstOpponent(CGame* pGame, CPlayer* pPlayer)
{
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
		if (pGame->GetPlayer(ip) != pPlayer)
			return pGame->GetPlayer(ip);
	return NULL;
}

// The player discards any number of cards, then draws that many cards (returns the number)
static int DiscardAnyThenDraw(CGame* pGame, CPlayer* pPlayer)
{
	CZone* pHand = pPlayer->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	ChooseAndMove(pGame, pPlayer, ZoneId::Hand, 0, nBefore, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	int nDiscarded = nBefore - pHand->GetSize();
	if (nDiscarded > 0)
		DrawCards(pGame, pPlayer, nDiscarded);
	return nDiscarded;
}

// The card was cast: its player has cast an instant or sorcery spell this turn
static BOOL CastInstantOrSorceryThisTurn(CPlayer* pPlayer)
{
	return pPlayer->GetCertainTypeCastedCount(CardType::Instant | CardType::Sorcery) > 0;
}

// "{U/R}{U/R}, Discard this card: Create a Treasure token." from the hand (one ability for each combination, as Tetzimoc)
template <class T>
static void AddDiscardTreasureAbilities(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	std::vector<CString> costs;
	GetHybridCosts(_T(""), 2, BLUE_MANA_TEXT, RED_MANA_TEXT, costs);
	for (size_t i = 0; i < costs.size(); ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(pCard, costs[i]));
		cpAbility->SetPlayableFrom(ZoneId::Hand);
		cpAbility->GetCost().AddDiscardThisCardCost(pCard);
		cpAbility->SetAbilityText(_T("Discard this card: Create a Treasure token. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
		pCard->AddAbility(cpAbility.GetPointer());
	}
}

// The first card subject of the group (NULL if none) and its first player subject (NULL if none)
static CCard* GetGroupCard(const CSubjectGroup& group)
{
	CCountedCardContainer cards;
	group.GetCardSubjects(cards);
	return cards.GetSize() > 0 ? cards.GetAt(0) : NULL;
}

static CPlayer* GetGroupPlayer(const CSubjectGroup& group)
{
	return group.PlayerSubjectBegin() != group.PlayerSubjectEnd() ? const_cast<CPlayer*>(*group.PlayerSubjectBegin()) : NULL;
}

// Damage to the card (a creature or a planeswalker) or the player of the group
static void DealDamageToGroup(CCard* pSource, const CSubjectGroup& group, int nDamage)
{
	CPlayer* pPlayer = GetGroupPlayer(group);
	if (pPlayer)
		DealDamageToPlayer(pSource, pPlayer, nDamage);
	else
	{
		CCard* pCard = GetGroupCard(group);
		if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
			DealDamageToCreatureOrPlaneswalker(pSource, pCard, nDamage);
	}
}

// "This creature gets +P/+T as long as you control eight or more lands."
static void AddLandsBonus(CCard* pCard, int nLands, int nPower, int nToughness)
{
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(pCard,
			new SpecificCardComparer(pCard),
			Power(nPower), Life(nToughness)));

	cpAbility->SetConditionWork();
	cpAbility->GetConditionFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
	cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
	cpAbility->SetConditionValue(nLands);
	pCard->AddAbility(cpAbility.GetPointer());
}

// A creature with one hybrid symbol among fixed colored symbols ({1}{B}{B/G}{G}): one more spell with the other cost
static void AddAltCostSpell(CCard* pCard, LPCTSTR strCost)
{
	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(pCard, pCard->GetSpells().GetAt(0)->GetAbilityType(), strCost, TRUE));
	cpSpell->SetMainSpell(FALSE);
	pCard->AddSpell(cpSpell.GetPointer());
}

// "Whenever one or more cards leave your graveyard": the cards that leave together (the same turn, step and stack) trigger
// it once (as Fuming Effigy)
static bool IsNewGraveyardLeave(CGame* pGame, int& nLastTurn, int& nLastStackSize, int& nLastTopActionID, int& nLastNode)
{
	CStack& stack = pGame->GetStack();
	int nTurn = pGame->GetGameTurnNumber();
	int nStackSize = stack.GetStackSize();
	int nTopActionID = nStackSize ? stack.GetTopAction()->GetActionID() : -1;
	CNode* pNode = pGame->GetCurrentNode();
	int nNode = reinterpret_cast<int>(pNode);	// the current step (its node object)

	if (nTurn == nLastTurn && nStackSize == nLastStackSize && nTopActionID == nLastTopActionID && nNode == nLastNode)
		return false;

	nLastTurn = nTurn;
	nLastStackSize = nStackSize;
	nLastTopActionID = nTopActionID;
	nLastNode = nNode;
	return true;
}

// The stack action of the spell (for CTriggeredCopyCastAbility1, as Cloven Casting)
static void SetCopiedSpell(CGame* pGame, CTriggeredCopyCastAbility1::TriggerContextType& triggerContext, CCard* pCard)
{
	triggerContext.m_pCard = pCard;
	const CStack& stack = pGame->GetStack();
	for (int l = 0; l < stack.GetStackSize(); ++l)
	{
		triggerContext.m_pStackAction = const_cast<CStackAbilityAction*>(stack.GetStackAction(l).GetPointer());
		if (triggerContext.m_pStackAction->IsSpell() && (triggerContext.m_pStackAction->GetAbility()->GetCard() == pCard))
			break;
	}
}

// The rest of the cards looked at go to the bottom of the library in a random order (no random numbers while thinking)
static void PutOnBottomRandomly(CPlayer* pPlayer, CCountedCardContainer& cards)
{
	CCountedCardContainer rest;
	while (cards.GetSize() > 0)
	{
		int nIndex = pPlayer->GetGame()->IsThinking() ? 0 : (int)(pPlayer->GetRand() % cards.GetSize());
		CCard* pCard = cards.GetAt(nIndex);
		cards.RemoveCard(pCard);
		if (pCard->GetZoneId() == ZoneId::Library)
			rest.AddCard(pCard, CardPlacement::Top);
	}
	if (rest.GetSize() > 0)
		pPlayer->GetZoneById(ZoneId::Library)->ReorderCards(rest, CardPlacement::Bottom);
}

//
// "If mana from a Treasure was spent to cast this spell": the engine doesn't know where the mana came from, so the spell has a
// second version that sacrifices a Treasure instead of paying one mana symbol (as if that Treasure paid it)
static void SetTreasureVersion(CSpell* pSpell)
{
	pSpell->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("Treasures")));
	pSpell->SetAbilityText(_T("Casts with mana from a Treasure"));
	pSpell->SetMainSpell(FALSE);
}

//
// Pack tactics: the total power of the attacking creatures pPlayer controls (checked as the ability resolves, once every attacker
// is declared)
static int TotalAttackingPower(CPlayer* pPlayer)
{
	int nTotal = 0;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pBattlefield->GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature() && pCreature->IsAttacking())
			nTotal += (int)pCreature->GetPower();
	}
	return nTotal;
}

//
// "Whenever this creature deals combat damage to a player, <effect>" (as Daring Saboteur)
template <class T>
static void AddCombatDamagePlayerTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<AfrCombatDamageAbility> cpAbility(::CreateObject<AfrCombatDamageAbility>(pCard));
	cpAbility->SetOptionalType(AfrCombatDamageAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// The abilities of each face of a transforming double-faced creature (as Shadows over Innistrad): AddPlayableIf with these
static CPlayableIfTrait::PlayableCallback FirstFaceCallback(CDoubleFacedCreatureCard* pCard)
{
	return CPlayableIfTrait::PlayableCallback(pCard, &CDoubleFacedCreatureCard::CanPlayFirstFace);
}

static CPlayableIfTrait::PlayableCallback SecondFaceCallback(CDoubleFacedCreatureCard* pCard)
{
	return CPlayableIfTrait::PlayableCallback(pCard, &CDoubleFacedCreatureCard::CanPlaySecondFace);
}

// "Whenever day becomes night or night becomes day, <effect>" (CDayNightSupport fires DAY_NIGHT_TRIGGER_ID)
template <class T>
static CAbility* AddDayNightTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), bool bOptional = false)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->GetTrigger().SetTriggerIndex(DAY_NIGHT_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(bOptional ? TriggeredAbility::OptionalType::Optional : TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

// "Whenever day becomes night or night becomes day, <effect on a target>": returns the targeting (no comparer); the callback
// does the effect with pAction->GetAssociatedCard() and returns false
template <class T>
static CTargeting* AddDayNightTargetTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), Characteristic characteristic)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->GetTrigger().SetTriggerIndex(DAY_NIGHT_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return &cpAbility->GetTargeting();
}

// Coven: "if you control three or more creatures with different powers"
static BOOL HasCoven(CPlayer* pPlayer)
{
	std::set<int> powers;
	const CCountedCardContainer& battlefield = pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(battlefield.GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature())
			powers.insert((int)pCreature->GetPower());
	}
	return powers.size() >= 3;
}

// "If it's night" / "if it's day"
static BOOL IsNight(CGame* pGame)
{
	return CDayNightSupport::IsNight(pGame);
}

static BOOL IsDay(CGame* pGame)
{
	return CDayNightSupport::IsDay(pGame);
}

//
// The abilities of each face of a double-faced planeswalker (as Arlinn Kord in Shadows over Innistrad)
static void AddFaceTrait(CAbility* pAbility, CCard* pCard, CPlayableIfTrait::PlayableCallback callback)
{
	counted_ptr<CPlayableIfTrait> cpTrait(::CreateObject<CPlayableIfTrait>(pAbility, callback));
	pAbility->Add(cpTrait.GetPointer());
}

//
// Flashback (as Innistrad: Travel Preparations): a second spell, castable only from the graveyard; its name "Flashback" makes
// the stack exile the card when it leaves the stack
static CSpell* SetFlashback(CSpell* pSpell)
{
	pSpell->SetAbilityName(_T("Flashback"));
	pSpell->SetAbilityText(_T("Flashback. Casts"));
	pSpell->SetGraveyardOnly();
	pSpell->SetMainSpell(FALSE);
	return pSpell;
}

// A sorcery on target card in your graveyard (the callback does the effect and returns false)
template <class T>
static CTargetSpell* AddGraveyardSorcery(T* pCard, LPCTSTR strCost, CardComparer* pComparer, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(pCard, AbilityType::Sorcery,
			strCost,
			pComparer, FALSE));

	cpSpell->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// The creatures on the battlefield (Vanquish the Horde)
static int CountAllCreatures(CCard* pCard)
{
	int nCount = 0;
	CGame* pGame = pCard->GetGame();
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
	{
		const CCountedCardContainer& battlefield = pGame->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
			if (battlefield.GetAt(i)->GetCardType().IsCreature())
				++nCount;
	}
	return nCount;
}

//
// Creates a 2/2 black Zombie creature token with decayed (Zombie (W))
static void CreateDecayedZombie(CGame* pGame, CPlayer* pPlayer)
{
	if (pPlayer)
		CTokenCreationModifier(pGame, _T("Zombie (W)"), 55212, 1).ApplyTo(pPlayer);
}

//
// The keywords of the back face of a double-faced creature (as Shadows over Innistrad)
static void SetSecondFaceKeywords(CDoubleFacedCreatureCard* pCard, CreatureKeyword toAdd, CreatureKeyword toRemove = CreatureKeyword::Null)
{
	CCreatureKeywordModifier* pModifier = new CCreatureKeywordModifier;
	pModifier->GetModifier().SetToAdd(toAdd);
	pModifier->GetModifier().SetToRemove(toRemove);
	pModifier->GetModifier().SetOneTurnOnly(FALSE);
	pCard->AddCreatureModifier(pModifier);
}

// The creature types of the back face: adds one and removes up to two of the front face
static void SetSecondFaceTypes(CDoubleFacedCreatureCard* pCard, SingleCreatureType toAdd, SingleCreatureType toRemove1,
	SingleCreatureType toRemove2 = SingleCreatureType::Null)
{
	if (toAdd != SingleCreatureType::Null)
		pCard->AddCreatureModifier(new CCreatureTypeModifier(toAdd, TRUE));
	if (toRemove1 != SingleCreatureType::Null)
		pCard->AddCreatureModifier(new CCreatureTypeModifier(toRemove1, FALSE));
	if (toRemove2 != SingleCreatureType::Null)
		pCard->AddCreatureModifier(new CCreatureTypeModifier(toRemove2, FALSE));
}

// The creatures you control that attacked this turn (Search Party Captain)
static int CountAttackedThisTurn(CCard* pCard)
{
	int nCount = 0;
	const CCountedCardContainer& battlefield = pCard->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(battlefield.GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature() && pCreature->AttackedThisTurn())
			++nCount;
	}
	return nCount;
}

//
// "{N}, Sacrifice this creature: Destroy target artifact or enchantment."
static void AddSacrificeDestroyArtifactAbility(CCard* pCard, LPCTSTR strCost)
{
	counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(pCard, strCost,
			new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false),
			ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy));

	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	pCard->AddAbility(cpAbility.GetPointer());
}

//
// The number of colors of a mask (GetColorsAmongPermanents)
static int CountColorBits(int nMask)
{
	int nCount = 0;
	for (int c = 0; c < 5; ++c)
		if (nMask & (1 << c))
			++nCount;
	return nCount;
}

// The number of colors of a card
static int CountCardColors(const CCard* pCard)
{
	static const CManaPool::Color colors[] = { CManaPool::Color::White, CManaPool::Color::Blue, CManaPool::Color::Black,
		CManaPool::Color::Red, CManaPool::Color::Green };
	int nCount = 0;
	for (int c = 0; c < 5; ++c)
		if (pCard->IsColor(colors[c]))
			++nCount;
	return nCount;
}

// "Discard up to two cards, then draw that many cards" (Obsessive Astronomer, as Cathartic Pyre)
static void DiscardUpToTwoThenDraw(CGame* pGame, CPlayer* pPlayer)
{
	int nBefore = pPlayer->GetZoneById(ZoneId::Hand)->GetSize();
	ChooseAndMove(pGame, pPlayer, ZoneId::Hand, 0, 2, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	DrawCards(pGame, pPlayer, nBefore - pPlayer->GetZoneById(ZoneId::Hand)->GetSize());
}

//
// The card targets of a spell or a triggered ability (TTriggeredTargetAction and CTargetSpellAction derive from
// CTargetActionCommon): for triggered abilities with several targets
static void GetActionCardTargets(CAbilityAction* pAction, CCountedCardContainer& cards)
{
	CTargetActionCommon* pTargetAction = dynamic_cast<CTargetActionCommon*>(pAction);
	if (pTargetAction)
		pTargetAction->GetTargetGroup().GetCardSubjects(cards);
}

// "Each opponent loses N life and you gain N life"
static void DrainOpponentsAndGain(CCard* pSource, CPlayer* pController, int nLife)
{
	CGame* pGame = pSource->GetGame();
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
		if (pGame->GetPlayer(ip) != pController)
			LoseLife(pSource, pGame->GetPlayer(ip), nLife);
	GainLife(pSource, pController, nLife);
}

//
// Pumps every creature pPlayer controls until end of turn
static void PumpYourCreatures(CPlayer* pPlayer, int nPower, int nToughness, CreatureKeyword keyword = CreatureKeyword::Null)
{
	const CCountedCardContainer& battlefield = pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	CCountedCardContainer creatures;
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsCreature())
			creatures.AddCard(battlefield.GetAt(i), CardPlacement::Top);
	for (int i = 0; i < creatures.GetSize(); ++i)
		PumpCreature(creatures.GetAt(i), nPower, nToughness, keyword);
}

// The Wolves and Werewolves pPlayer controls
static int CountWolvesAndWerewolves(CPlayer* pPlayer)
{
	CreatureTypeComparer wolves(CREATURE_TYPE2(Wolf, Werewolf), false);
	const CCountedCardContainer& battlefield = pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	int nCount = 0;
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsCreature() && wolves(battlefield.GetAt(i)))
			++nCount;
	return nCount;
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


CSnowDualBase::CSnowDualBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landTypes, LPCTSTR strMana1, LPCTSTR strMana2)
	: CNonbasicLandCard(pGame, strCardName, nID, CardType::NonbasicLand | CardType::Snow | landTypes)
{
	// ({T}: Add {C1} or {C2}.)
	AddTapManaAbility(this, strMana1);
	AddTapManaAbility(this, strMana2);

	// This land enters tapped.
	SetIntoPlayTapped();
}


CRuneBase::CRuneBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, int nPower, int nToughness,
	CreatureKeyword creatureKeyword, CardKeyword cardKeyword)
	: CEnchantCard(pGame, strCardName, CardType::EnchantPermanent, nID, strCost,
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Equipment, false)))
{
	// Enchant permanent (a creature or an Equipment: the Aura does nothing on other permanents). (as Quiet Disrepair)
	m_pEnchantSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);

	// When this Aura enters, draw a card.
	AddEnterTrigger(this, &CRuneBase::BeforeDraw);

	// As long as enchanted permanent is a creature, it <bonus>. As long as enchanted permanent is an Equipment, it has
	// "Equipped creature <bonus>." (the bonus is given to the creature enchanted by the Rune or equipped by the enchanted
	// Equipment)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new RuneBearerComparer(this),
			Power(nPower), Life(nToughness), creatureKeyword));
	if (cardKeyword != CardKeyword::Null)
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(cardKeyword);
	AddAbility(cpAbility.GetPointer());
}

bool CRuneBase::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}


CTokenEquipmentBase::CTokenEquipmentBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, LPCTSTR strPayCost,
	LPCTSTR strTokenName, UINT uTokenID, LPCTSTR strEquipCost, int nPower, int nToughness, CreatureKeyword keywords)
	: CInPlaySpellCard(pGame, strCardName, CardType::Artifact | CardType::Equipment, nID, strCost, AbilityType::Artifact)
	, m_strTokenName(strTokenName)
	, m_uTokenID(uTokenID)
{
	// When this Equipment enters, you may pay <cost>. If you do, create <token>, then attach this Equipment to it.
	// (as Ancestral Blade in M20, paying the cost as Mishra's Self-Replicator)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(strPayCost);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTokenEquipmentBase::BeforeToken));
	AddAbility(cpAbility.GetPointer());

	// Equipped creature gets +P/+T (and keywords). Equip <cost>
	AddSimpleEquip(this, strEquipCost, nPower, nToughness, keywords);
}

bool CTokenEquipmentBase::BeforeToken(CAbilityAction* pAction)
{
	CreateTokenAndAttach(this, pAction->GetController(), m_strTokenName, m_uTokenID);
	return true;
}


CLearnSupport::CLearnSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_Selection(pCard->GetGame(), CSelectionSupport::SelectionCallback(this, &CLearnSupport::OnLearnSelected))
{
}

void CLearnSupport::Learn(CPlayer* pPlayer)
{
	std::vector<SelectionEntry> entries;

	SelectionEntry entry;
	entry.dwContext = 0;
	entry.strText = _T("Don't learn");
	entries.push_back(entry);

	if (pPlayer->GetZoneById(ZoneId::Hand)->GetSize() > 0)
	{
		SelectionEntry discard;
		discard.dwContext = 1;
		discard.strText = _T("Discard a card, then draw a card");
		entries.push_back(discard);
	}

	// A Lesson card you own from outside the game (each name once)
	std::set<CString> names;
	CZone* pSideboard = pPlayer->GetZoneById(ZoneId::_Sideboard);
	for (int i = 0; pSideboard && i < pSideboard->GetSize(); ++i)
	{
		CCard* pCard = pSideboard->GetAt(i);
		if (!CardTypeComparer(CardType::Lesson, false)(pCard) || pCard->GetOwner() != pPlayer)
			continue;
		CString strName = pCard->GetCardName(FALSE);
		if (names.find(strName) != names.end())
			continue;
		names.insert(strName);

		SelectionEntry lesson;
		lesson.dwContext = (DWORD)pCard;
		lesson.cpAssociatedCard = pCard;
		lesson.strText.Format(_T("Put %s into your hand"), (LPCTSTR)strName);
		entries.push_back(lesson);
	}

	if (entries.size() == 1)
		return;

	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pPlayer);
}

void CLearnSupport::OnLearnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			if (it->dwContext == 0)
				return;

			CGame* pGame = m_pCard->GetGame();
			if (it->dwContext == 1)
			{
				// You may discard a card. If you do, draw a card.
				CZone* pHand = pSelectionPlayer->GetZoneById(ZoneId::Hand);
				int nBefore = pHand->GetSize();
				DiscardCards(pGame, pSelectionPlayer, 1);
				if (pHand->GetSize() < nBefore)
					DrawCards(pGame, pSelectionPlayer, 1);
				return;
			}

			// Reveal a Lesson card you own from outside the game and put it into your hand
			CCard* pLesson = (CCard*)it->dwContext;
			if (pLesson->GetZoneId() == ZoneId::_Sideboard)
				pLesson->Move(pSelectionPlayer->GetZoneById(ZoneId::Hand), pSelectionPlayer, MoveType::Others);
			return;
		}
}


CStxCommandBase::CStxCommandBase(CGame* pGame, LPCTSTR strCardName, UINT nID, BOOL bInstant)
	: CCard(pGame, strCardName, bInstant ? CardType::Instant : CardType::Sorcery, nID)
	, m_AbilityType(bInstant ? AbilityType::Instant : AbilityType::Sorcery)
{
}

void CStxCommandBase::AddModeSpells(LPCTSTR strCost)
{
	for (int nMode1 = 0; nMode1 < 4; ++nMode1)
		for (int nMode2 = nMode1 + 1; nMode2 < 4; ++nMode2)
		{
			if (!ModeAvailable(nMode1) || !ModeAvailable(nMode2))
				continue;

			CString strText;
			strText.Format(_T("%s + %s"), GetModeText(nMode1), GetModeText(nMode2));

			CSpell* pSpell = NULL;
			if (ModeHasTargets(nMode1) && ModeHasTargets(nMode2))
			{
				counted_ptr<CDoubleTargetSpell> cpSpell(
					::CreateObject<CDoubleTargetSpell>(this, m_AbilityType, strCost,
						NewModeComparer(nMode1), ModeTargetsPlayers(nMode1),
						NewModeComparer(nMode2), ModeTargetsPlayers(nMode2), _T("")));
				SetupModeTargeting(cpSpell->GetTargeting1(), nMode1);
				SetupModeTargeting(cpSpell->GetTargeting2(), nMode2);
				pSpell = cpSpell.GetPointer();
				AddSpell(pSpell);
			}
			else if (ModeHasTargets(nMode1) || ModeHasTargets(nMode2))
			{
				int nMode = ModeHasTargets(nMode1) ? nMode1 : nMode2;
				counted_ptr<CTargetSpell> cpSpell(
					::CreateObject<CTargetSpell>(this, m_AbilityType, strCost, NewModeComparer(nMode), ModeTargetsPlayers(nMode)));
				SetupModeTargeting(cpSpell->GetTargeting(), nMode);
				pSpell = cpSpell.GetPointer();
				AddSpell(pSpell);
			}
			else
			{
				counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(this, m_AbilityType, strCost));
				pSpell = cpSpell.GetPointer();
				AddSpell(pSpell);
			}

			pSpell->SetAbilityText(strText);
			pSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStxCommandBase::BeforeModes));
			if (!m_Spells.empty())
				pSpell->SetMainSpell(FALSE);
			m_Spells.push_back(std::make_pair((const CAbility*)pSpell, nMode1 * 4 + nMode2));
		}
}

bool CStxCommandBase::BeforeModes(CAbilityAction* pAction)
{
	for (size_t i = 0; i < m_Spells.size(); ++i)
		if (m_Spells[i].first == pAction->GetAbility())
		{
			int nMode1 = m_Spells[i].second / 4;
			int nMode2 = m_Spells[i].second % 4;

			CSubjectGroup empty;
			const CSubjectGroup* pGroup1 = &empty;
			const CSubjectGroup* pGroup2 = &empty;
			CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
			CTargetSpellAction* pTargetAction = dynamic_cast<CTargetSpellAction*>(pAction);
			if (pDoubleAction)
			{
				pGroup1 = &pDoubleAction->GetTargetGroup1();
				pGroup2 = &pDoubleAction->GetTargetGroup2();
			}
			else if (pTargetAction)
			{
				if (ModeHasTargets(nMode1))
					pGroup1 = &pTargetAction->GetTargetGroup();
				else
					pGroup2 = &pTargetAction->GetTargetGroup();
			}

			ApplyMode(nMode1, *pGroup1, pAction);
			ApplyMode(nMode2, *pGroup2, pAction);
			break;
		}
	return false;
}


CClassSupport::CClassSupport(CCard* pClass)
	: m_pClass(pClass)
{
	for (int i = 0; i < 4; ++i)
		m_pLevelAbilities[i] = NULL;

	// When the Class enters (level 1), the static abilities of the higher levels end (without the stack)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pClass));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetSkipStack(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CClassSupport::SetEnterContext));
	pClass->AddAbility(cpAbility.GetPointer());
}

CAbility* CClassSupport::AddLevelAbility(int nLevel, LPCTSTR strCost)
{
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(m_pClass, strCost));

	CString strText;
	strText.Format(_T("Level %d. Activates"), nLevel);
	cpAbility->SetAbilityText(strText);
	SetSorcerySpeed(cpAbility.GetPointer());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CClassSupport::BeforeLevelUp));

	counted_ptr<CPlayableIfTrait> cpTrait(::CreateObject<CPlayableIfTrait>(cpAbility.GetPointer(),
		CPlayableIfTrait::PlayableCallback(this, nLevel == 2 ? &CClassSupport::CanLevel2 : &CClassSupport::CanLevel3)));
	cpAbility->Add(cpTrait.GetPointer());

	m_pClass->AddAbility(cpAbility.GetPointer());
	if (nLevel >= 0 && nLevel < 4)
		m_pLevelAbilities[nLevel] = cpAbility.GetPointer();
	return cpAbility.GetPointer();
}

void CClassSupport::AddLevelStatic(int nLevel, CEnchantment* pEnchantment)
{
	m_Statics.push_back(std::make_pair(nLevel, pEnchantment));
}

CAbility* CClassSupport::AddBecomesLevelTrigger(int nLevel, CAbility::ResolutionStartedCallback callback)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pClass));

	cpAbility->GetTrigger().SetTriggerIndex(CLASS_LEVEL_TRIGGER_ID + nLevel);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(m_pClass));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(callback);
	m_pClass->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

CTargeting* CClassSupport::AddBecomesLevelTargetTrigger(int nLevel, CAbility::ResolutionStartedCallback callback, Characteristic characteristic)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pClass));

	cpAbility->GetTrigger().SetTriggerIndex(CLASS_LEVEL_TRIGGER_ID + nLevel);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(m_pClass));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetResolutionStartedCallback(callback);
	m_pClass->AddAbility(cpAbility.GetPointer());
	return &cpAbility->GetTargeting();
}

int CClassSupport::GetLevel() const
{
	const Counter* pCounter = m_pClass->GetCounterContainer()->GetCounter(CLASS_LEVEL_COUNTER);
	return 1 + (pCounter ? pCounter->GetCount() : 0);
}

BOOL CClassSupport::CanLevel2(BOOL bIncludeTricks)
{
	return GetLevel() == 1;
}

BOOL CClassSupport::CanLevel3(BOOL bIncludeTricks)
{
	return GetLevel() == 2;
}

bool CClassSupport::BeforeLevelUp(CAbilityAction* pAction)
{
	int nLevel = 0;
	for (int i = 2; i < 4; ++i)
		if (m_pLevelAbilities[i] && m_pLevelAbilities[i] == pAction->GetAbility())
			nLevel = i;

	if (nLevel == 0 || m_pClass->GetZoneId() != ZoneId::Battlefield || GetLevel() != nLevel - 1)
		return true;

	CCardCounterModifier(CLASS_LEVEL_COUNTER, +1).ApplyTo(m_pClass);
	Update();

	// "When this Class becomes level N"
	CSpecialEffectModifier pLevel(m_pClass, CLASS_LEVEL_TRIGGER_ID + nLevel);
	pLevel.ApplyTo(m_pClass);
	return true;
}

bool CClassSupport::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	Update();
	return false;
}

void CClassSupport::Update() const
{
	if (m_pClass->GetZoneId() != ZoneId::Battlefield)
		return;

	int nLevel = GetLevel();
	for (size_t i = 0; i < m_Statics.size(); ++i)
	{
		if (nLevel >= m_Statics[i].first)
			m_Statics[i].second->StartEnchantment();
		else
			m_Statics[i].second->EndEnchantment();
	}
}

//____________________________________________________________________________
//
// Helpers (Innistrad: Crimson Vow)

// Training: "Whenever this creature attacks with another creature with greater power, put a +1/+1 counter on this creature."
// An attack trigger whose callback calls DoTraining(this) (it returns true if the creature trained: "whenever this creature
// trains"). The attackers are checked as the ability resolves (all of them are declared by then).
template <class T>
static void AddTraining(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	AddSelfAttackTrigger(pCard, callback);
}

// Training: checks the attackers and puts the counter; returns whether the creature trained
static bool DoTraining(CCreatureCard* pCreature)
{
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield || !pCreature->IsAttacking())
		return false;
	int nPower = GET_INTEGER(pCreature->GetPower());
	const CCountedCardContainer& battlefield = pCreature->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CCreatureCard* pOther = dynamic_cast<CCreatureCard*>(battlefield.GetAt(i));
		if (pOther && pOther != pCreature && pOther->IsAttacking() && GET_INTEGER(pOther->GetPower()) > nPower)
		{
			CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCreature);
			return true;	// it trained
		}
	}
	return false;
}

// Exploit: "When this creature enters, you may sacrifice a creature." Returns the sacrificed creature (NULL if none): the
// card calls it from its enter trigger and then does "when you exploit a creature" (the reflexive trigger, without the stack)
static CCard* Exploit(CGame* pGame, CPlayer* pPlayer)
{
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	CCountedCardContainer before;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		before.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);

	ChooseAndMove(pGame, pPlayer, ZoneId::Battlefield, 0, 1, CCardFilter::GetFilter(_T("creatures")), ZoneId::Graveyard, MoveType::Sacrifice);

	for (int i = 0; i < before.GetSize(); ++i)
	{
		CCard* pCard = before.GetAt(i);
		if (pCard->GetCardType().IsCreature() && pCard->GetZoneId() != ZoneId::Battlefield)
			return pCard;
	}
	return NULL;
}

// Creates N Blood tokens (predefined token, Card4.h)
static void CreateBlood(CGame* pGame, CPlayer* pPlayer, int nCount = 1)
{
	if (pPlayer && nCount > 0)
		CTokenCreationModifier(pGame, BLOOD_TOKEN_NAME, BLOOD_TOKEN_ID, nCount).ApplyTo(pPlayer);
}

//____________________________________________________________________________
//
counted_ptr<CCard> CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID)
{
	counted_ptr<CCard> cpCard;
	do
	{
		DEFINE_CARD(CDeathcapGladeCard);
		DEFINE_CARD(CDreamrootCascadeCard);
		DEFINE_CARD(CShatteredSanctumCard);
		DEFINE_CARD(CStormcarvedCoastCard);
		DEFINE_CARD(CSundownPassCard);
		DEFINE_CARD(CVoldarenEstateCard);
		DEFINE_CARD(CChandraDressedtoKillCard);
		DEFINE_CARD(CKayaGeistHunterCard);
		DEFINE_CARD(CSorintheMirthlessCard);
		DEFINE_CARD(CCircleofConfinementCard);
		DEFINE_CARD(CCradleofSafetyCard);
		DEFINE_CARD(CCrawlingInfestationCard);
		DEFINE_CARD(CDyingtoServeCard);
		DEFINE_CARD(CFearofDeathCard);
		DEFINE_CARD(CGiftofFangsCard);
		DEFINE_CARD(CGloriousSunriseCard);
		DEFINE_CARD(CHallowedHauntingCard);
		DEFINE_CARD(CHowlingMoonCard);
		DEFINE_CARD(CLaidtoRestCard);
		DEFINE_CARD(CNaturesEmbraceCard);
		DEFINE_CARD(CNecrodualityCard);
		DEFINE_CARD(CNurturingPresenceCard);
		DEFINE_CARD(CShelteringBoughsCard);
		DEFINE_CARD(CSigardasImprisonmentCard);
		DEFINE_CARD(CStensiaUprisingCard);
		DEFINE_CARD(CSupernaturalRescueCard);
		DEFINE_CARD(CWeddingAnnouncementCard);
		DEFINE_CARD(CWeddingFestivityCard);
		DEFINE_CARD(CBloodFountainCard);
		DEFINE_CARD(CBoardedWindowCard);
		DEFINE_CARD(CBridesGownCard);
		DEFINE_CARD(CCeremonialKnifeCard);
		DEFINE_CARD(CGroomsFineryCard);
		DEFINE_CARD(CHoneymoonHearseCard);
		DEFINE_CARD(CHonoredHeirloomCard);
		DEFINE_CARD(CInvestigatorsJournalCard);
		DEFINE_CARD(CLanternoftheLostCard);
		DEFINE_CARD(CSanguineStatuetteCard);
		DEFINE_CARD(CSpikedRipsawCard);
		DEFINE_CARD(CWeddingInvitationCard);
		DEFINE_CARD(CAimfortheHeadCard);
		DEFINE_CARD(CAlchemistsGambitCard);
		DEFINE_CARD(CAncestralAngerCard);
		DEFINE_CARD(CArmtheCatharsCard);
		DEFINE_CARD(CBloodyBetrayalCard);
		DEFINE_CARD(CByInvitationOnlyCard);
		DEFINE_CARD(CCartographersSurveyCard);
		DEFINE_CARD(CChangeofFortuneCard);
		DEFINE_CARD(CConsumingTideCard);
		DEFINE_CARD(CDemonicBargainCard);
		DEFINE_CARD(CDigUpCard);
		DEFINE_CARD(CDreadFugueCard);
		DEFINE_CARD(CEdgarsAwakeningCard);
		DEFINE_CARD(CEndtheFestivitiesCard);
		DEFINE_CARD(CGrislyRitualCard);
		DEFINE_CARD(CInspiredIdeaCard);
		DEFINE_CARD(CIntotheNightCard);
		DEFINE_CARD(CLacerateFleshCard);
		DEFINE_CARD(CMarkovRetributionCard);
		DEFINE_CARD(CPathofPerilCard);
		DEFINE_CARD(CPointedDiscussionCard);
		DEFINE_CARD(CRetrieveCard);
		DEFINE_CARD(CSanctifyCard);
		DEFINE_CARD(CVampiresKissCard);
		DEFINE_CARD(CWitnesstheFutureCard);
		DEFINE_CARD(CAlchemistsRetrievalCard);
		DEFINE_CARD(CBleedDryCard);
		DEFINE_CARD(CChilloftheGraveCard);
		DEFINE_CARD(CFierceRetributionCard);
		DEFINE_CARD(CFlameBlessedBoltCard);
		DEFINE_CARD(CGeistlightSnareCard);
		DEFINE_CARD(CLanternFlareCard);
		DEFINE_CARD(CLunarRejectionCard);
		DEFINE_CARD(CMassiveMightCard);
		DEFINE_CARD(CParasiticGraspCard);
		DEFINE_CARD(CPiercingLightCard);
		DEFINE_CARD(CRendingFlameCard);
		DEFINE_CARD(CScatteredThoughtsCard);
		DEFINE_CARD(CSerpentineAmbushCard);
		DEFINE_CARD(CSyphonEssenceCard);
		DEFINE_CARD(CThirstforDiscoveryCard);
		DEFINE_CARD(CUndyingMaliceCard);
		DEFINE_CARD(CValorousStanceCard);
		DEFINE_CARD(CVampiresVengeanceCard);
		DEFINE_CARD(CWashAwayCard);
		DEFINE_CARD(CWingedPortentCard);
		DEFINE_CARD(CWitchsWebCard);
		DEFINE_CARD(CWolfStrikeCard);
		DEFINE_CARD(CAngelicQuartermasterCard);
		DEFINE_CARD(CCemeteryProtectorCard);
		DEFINE_CARD(CDawnhartGeistCard);
		DEFINE_CARD(CDistractingGeistCard);
		DEFINE_CARD(CCleverDistractionCard);
		DEFINE_CARD(CDrogskolInfantryCard);
		DEFINE_CARD(CDrogskolArmamentsCard);
		DEFINE_CARD(CEstwaldShieldbasherCard);
		DEFINE_CARD(CFaithboundJudgeCard);
		DEFINE_CARD(CSinnersJudgmentCard);
		DEFINE_CARD(CFleetingSpiritCard);
		DEFINE_CARD(CGryffRiderCard);
		DEFINE_CARD(CGryffwingCavalryCard);
		DEFINE_CARD(CHeronBlessedGeistCard);
		DEFINE_CARD(CHeronofHopeCard);
		DEFINE_CARD(CHopefulInitiateCard);
		DEFINE_CARD(CKatildaDawnhartMartyrCard);
		DEFINE_CARD(CKatildasRisingDawnCard);
		DEFINE_CARD(CKindlyAncestorCard);
		DEFINE_CARD(CAncestorsEmbraceCard);
		DEFINE_CARD(CMilitiaRallierCard);
		DEFINE_CARD(CNebelgastBeguilerCard);
		DEFINE_CARD(COllenbockEscortCard);
		DEFINE_CARD(CPanickedBystanderCard);
		DEFINE_CARD(CCacklingCulpritCard);
		DEFINE_CARD(CParishBladeTraineeCard);
		DEFINE_CARD(CResistanceSquadCard);
		DEFINE_CARD(CSaviorofOllenbockCard);
		DEFINE_CARD(CTravelingMinisterCard);
		DEFINE_CARD(CTwinbladeGeistCard);
		DEFINE_CARD(CTwinbladeInvocationCard);
		DEFINE_CARD(CUnholyOfficiantCard);
		DEFINE_CARD(CVampireSlayerCard);
		DEFINE_CARD(CVoiceoftheBlessedCard);
		DEFINE_CARD(CWelcomingVampireCard);
		DEFINE_CARD(CApprenticeSharpshooterCard);
		DEFINE_CARD(CAscendantPackleaderCard);
		DEFINE_CARD(CAvabruckCaretakerCard);
		DEFINE_CARD(CHollowhengeHuntmasterCard);
		DEFINE_CARD(CBrambleWurmCard);
		DEFINE_CARD(CCemeteryProwlerCard);
		DEFINE_CARD(CCloakedCadetCard);
		DEFINE_CARD(CCultivatorColossusCard);
		DEFINE_CARD(CDawnhartDiscipleCard);
		DEFINE_CARD(CFlourishingHunterCard);
		DEFINE_CARD(CHamletVanguardCard);
		DEFINE_CARD(CHiveheartShamanCard);
		DEFINE_CARD(CHookhandMarinerCard);
		DEFINE_CARD(CRiphookRaiderCard);
		DEFINE_CARD(CHowlpackPiperCard);
		DEFINE_CARD(CWildsongHowlerCard);
		DEFINE_CARD(CInfestationExpertCard);
		DEFINE_CARD(CInfestedWerewolfCard);
		DEFINE_CARD(CMoldgrafMillipedeCard);
		DEFINE_CARD(COakshadeStalkerCard);
		DEFINE_CARD(CMoonlitAmbusherCard);
		DEFINE_CARD(CPacksongPupCard);
		DEFINE_CARD(CReclusiveTaxidermistCard);
		DEFINE_CARD(CRuralRecruitCard);
		DEFINE_CARD(CSawbladeSlingerCard);
		DEFINE_CARD(CSporebackWolfCard);
		DEFINE_CARD(CSporeCrawlerCard);
		DEFINE_CARD(CToxicScorpionCard);
		DEFINE_CARD(CUlvenwaldOddityCard);
		DEFINE_CARD(CUlvenwaldBehemothCard);
		DEFINE_CARD(CWeaverofBlossomsCard);
		DEFINE_CARD(CBlossomCladWerewolfCard);
		DEFINE_CARD(CWolfkinOutcastCard);
		DEFINE_CARD(CWeddingCrasherCard);
		DEFINE_CARD(CAlluringSuitorCard);
		DEFINE_CARD(CDeadlyDancerCard);
		DEFINE_CARD(CBallistaWatcherCard);
		DEFINE_CARD(CBallistaWielderCard);
		DEFINE_CARD(CBelligerentGuestCard);
		DEFINE_CARD(CBloodHypnotistCard);
		DEFINE_CARD(CBloodPetalCelebrantCard);
		DEFINE_CARD(CCemeteryGatekeeperCard);
		DEFINE_CARD(CCreepyPuppeteerCard);
		DEFINE_CARD(CDaybreakCombatantsCard);
		DEFINE_CARD(CDominatingVampireCard);
		DEFINE_CARD(CFalkenrathCelebrantsCard);
		DEFINE_CARD(CFearfulVillagerCard);
		DEFINE_CARD(CFearsomeWerewolfCard);
		DEFINE_CARD(CFrenziedDevilsCard);
		DEFINE_CARD(CHungryRidgewolfCard);
		DEFINE_CARD(CIllTemperedLonerCard);
		DEFINE_CARD(CHowlpackAvengerCard);
		DEFINE_CARD(CKessigFlamebreatherCard);
		DEFINE_CARD(CKessigWolfriderCard);
		DEFINE_CARD(CLambholtRaconteurCard);
		DEFINE_CARD(CLambholtRavagerCard);
		DEFINE_CARD(CLightningWolfCard);
		DEFINE_CARD(CManaformHellkiteCard);
		DEFINE_CARD(COliviasAttendantsCard);
		DEFINE_CARD(CPyreSpawnCard);
		DEFINE_CARD(CRuneboundWolfCard);
		DEFINE_CARD(CVolatileArsonistCard);
		DEFINE_CARD(CDireStrainAnarchistCard);
		DEFINE_CARD(CVoldarenEpicureCard);
		DEFINE_CARD(CWearyPrisonerCard);
		DEFINE_CARD(CWrathfulJailbreakerCard);
		DEFINE_CARD(CArchghoulofThrabenCard);
		DEFINE_CARD(CBloodcrazedSocialiteCard);
		DEFINE_CARD(CBloodswornSquireCard);
		DEFINE_CARD(CBloodswornKnightCard);
		DEFINE_CARD(CBloodvialPurveyorCard);
		DEFINE_CARD(CCatapultFodderCard);
		DEFINE_CARD(CCatapultCaptainCard);
		DEFINE_CARD(CConcealingCurtainsCard);
		DEFINE_CARD(CRevealingEyeCard);
		DEFINE_CARD(CCourierBatCard);
		DEFINE_CARD(CDesperateFarmerCard);
		DEFINE_CARD(CDepravedHarvesterCard);
		DEFINE_CARD(CDiregrafScavengerCard);
		DEFINE_CARD(CDreadfeastDemonCard);
		DEFINE_CARD(CFalkenrathForebearCard);
		DEFINE_CARD(CFellStingerCard);
		DEFINE_CARD(CGluttonousGuestCard);
		DEFINE_CARD(CGrafReaverCard);
		DEFINE_CARD(CHeadlessRiderCard);
		DEFINE_CARD(CHenrikaDomnathiCard);
		DEFINE_CARD(CHenrikaInfernalSeerCard);
		DEFINE_CARD(CInnocentTravelerCard);
		DEFINE_CARD(CMaliciousInvaderCard);
		DEFINE_CARD(CMindleechGhoulCard);
		DEFINE_CARD(CPersistentSpecimenCard);
		DEFINE_CARD(CRaggedRecluseCard);
		DEFINE_CARD(COdiousWitchCard);
		DEFINE_CARD(CRestlessBloodseekerCard);
		DEFINE_CARD(CBloodsoakedRevelerCard);
		DEFINE_CARD(CRotTideGargantuaCard);
		DEFINE_CARD(CSkulkingKillerCard);
		DEFINE_CARD(CToxrilltheCorrosiveCard);
		DEFINE_CARD(CUndeadButlerCard);
		DEFINE_CARD(CUnhallowedPhalanxCard);
		DEFINE_CARD(CVoldarenBloodcasterCard);
		DEFINE_CARD(CBloodbatSummonerCard);
		DEFINE_CARD(CWeddingSecurityCard);
		DEFINE_CARD(CBindingGeistCard);
		DEFINE_CARD(CSpectralBindingCard);
		DEFINE_CARD(CBiolumeEggCard);
		DEFINE_CARD(CBiolumeSerpentCard);
		DEFINE_CARD(CCemeteryIlluminatorCard);
		DEFINE_CARD(CCobbledLancerCard);
		DEFINE_CARD(CCruelWitnessCard);
		DEFINE_CARD(CDiverSkaabCard);
		DEFINE_CARD(CDreadlightMonstrosityCard);
		DEFINE_CARD(CDreamshackleGeistCard);
		DEFINE_CARD(CGeralfVisionaryStitcherCard);
		DEFINE_CARD(CGutterSkulkerCard);
		DEFINE_CARD(CGutterShortcutCard);
		DEFINE_CARD(CHullbreakerHorrorCard);
		DEFINE_CARD(CLanternBearerCard);
		DEFINE_CARD(CLanternsLiftCard);
		DEFINE_CARD(CMischievousCatgeistCard);
		DEFINE_CARD(CCatlikeCuriosityCard);
		DEFINE_CARD(COverchargedAmalgamCard);
		DEFINE_CARD(CPatchworkCrawlerCard);
		DEFINE_CARD(CRepositorySkaabCard);
		DEFINE_CARD(CScreamingSwarmCard);
		DEFINE_CARD(CSelhoffEntomberCard);
		DEFINE_CARD(CSkywarpSkaabCard);
		DEFINE_CARD(CSteelcladSpiritCard);
		DEFINE_CARD(CStitchedAssistantCard);
		DEFINE_CARD(CStormchaserDrakeCard);
		DEFINE_CARD(CWanderlightSpiritCard);
		DEFINE_CARD(CWhisperingWizardCard);
		DEFINE_CARD(CWretchedThrongCard);
		DEFINE_CARD(CAncientLumberknotCard);
		DEFINE_CARD(CAnjeMaidofDishonorCard);
		DEFINE_CARD(CBloodServitorCard);
		DEFINE_CARD(CBloodtitheHarvesterCard);
		DEFINE_CARD(CBrineComberCard);
		DEFINE_CARD(CBrineboundGiftCard);
		DEFINE_CARD(CChildofthePackCard);
		DEFINE_CARD(CSavagePackmateCard);
		DEFINE_CARD(CDorotheaVengefulVictimCard);
		DEFINE_CARD(CDorotheasRetributionCard);
		DEFINE_CARD(CEdgarCharmedGroomCard);
		DEFINE_CARD(CEdgarMarkovsCoffinCard);
		DEFINE_CARD(CForebodingStatueCard);
		DEFINE_CARD(CForsakenThresherCard);
		DEFINE_CARD(CHalanaandAlenaPartnersCard);
		DEFINE_CARD(CMarkovPurifierCard);
		DEFINE_CARD(CMarkovWaltzerCard);
		DEFINE_CARD(COdricBloodCursedCard);
		DEFINE_CARD(COldRutsteinCard);
		DEFINE_CARD(COliviaCrimsonBrideCard);
		DEFINE_CARD(CRunoStromkirkCard);
		DEFINE_CARD(CKrothussLordoftheDeepCard);
		DEFINE_CARD(CSigardianPaladinCard);
		DEFINE_CARD(CSkullSkaabCard);
		DEFINE_CARD(CTorensFistoftheAngelsCard);
		DEFINE_CARD(CVilespawnSpiderCard);
		DEFINE_CARD(CWanderingMindCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
CSlowlandBase::CSlowlandBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2)
	: CNonbasicLandCard(pGame, strCardName, nID)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CSlowlandBase::OnZoneChanged))
{
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	LPCTSTR manas[] = { strMana1, strMana2 };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, manas[i]));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}
}

void CSlowlandBase::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pCard != this)
		return;

	// Enters tapped unless you control two or more other lands (this land is already on the battlefield)
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	if (pFromZone->GetZoneId() != ZoneId::Battlefield && pToZone->GetZoneId() == ZoneId::Battlefield &&
		CCardFilter::GetFilter(_T("lands"))->CountIncluded(pBattlefield->GetCardContainer()) < 3)
	{
		GetOrientation()->Tap();
	}
}

//____________________________________________________________________________
//
CDeathcapGladeCard::CDeathcapGladeCard(CGame* pGame, UINT nID)
	: CSlowlandBase(pGame, _T("Deathcap Glade"), nID, BLACK_MANA_TEXT, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CDreamrootCascadeCard::CDreamrootCascadeCard(CGame* pGame, UINT nID)
	: CSlowlandBase(pGame, _T("Dreamroot Cascade"), nID, GREEN_MANA_TEXT, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CShatteredSanctumCard::CShatteredSanctumCard(CGame* pGame, UINT nID)
	: CSlowlandBase(pGame, _T("Shattered Sanctum"), nID, WHITE_MANA_TEXT, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CStormcarvedCoastCard::CStormcarvedCoastCard(CGame* pGame, UINT nID)
	: CSlowlandBase(pGame, _T("Stormcarved Coast"), nID, BLUE_MANA_TEXT, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CSundownPassCard::CSundownPassCard(CGame* pGame, UINT nID)
	: CSlowlandBase(pGame, _T("Sundown Pass"), nID, RED_MANA_TEXT, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
// The Vampires a card's controller controls (Voldaren Estate)
static int CountYourVampires(CCard* pCard)
{
	if (!pCard->GetController())
		return 0;
	CreatureTypeComparer vampires(CREATURE_TYPE(Vampire), false);
	const CCountedCardContainer& battlefield = pCard->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	int nCount = 0;
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsCreature() && vampires(battlefield.GetAt(i)))
			++nCount;
	return nCount;
}

CVoldarenEstateCard::CVoldarenEstateCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Voldaren Estate"), nID)
{
	// {T}: Add {C}.
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, _T("1")));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}

	// {T}, Pay 1 life: Add one mana of any color. Spend this mana only to cast a Vampire spell.
	// Partial: the mana can be spent on anything (there is no restricted mana); the life is lost as the ability resolves (as
	// Altar of the Pantheon).
	LPCTSTR manas[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, manas[i]));
		cpAbility->AddTapCost();
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVoldarenEstateCard::BeforeLoseLife));
		AddAbility(cpAbility.GetPointer());
	}

	// {5}, {T}: Create a Blood token. This ability costs {1} less to activate for each Vampire you control.
	// (one version for each reduction, as Seafloor Stalker)
	for (int k = 0; k <= 5; ++k)
	{
		CString strCost;
		if (5 - k > 0)
			strCost.Format(_T("%d"), 5 - k);
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, (LPCTSTR)strCost));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Create a Blood token. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVoldarenEstateCard::BeforeBlood));

		m_Reductions.push_back(CCountReduction(this, &CountYourVampires, k, k == 5));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(cpAbility.GetPointer(), CPlayableIfTrait::PlayableCallback(&m_Reductions.back(), &CCountReduction::IsPlayable)));
		cpAbility->Add(cpTrait.GetPointer());
		AddAbility(cpAbility.GetPointer());
	}
}

bool CVoldarenEstateCard::BeforeLoseLife(CAbilityAction* pAction)
{
	LoseLife(this, pAction->GetController(), 1);
	return true;
}

bool CVoldarenEstateCard::BeforeBlood(CAbilityAction* pAction)
{
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CChandraDressedtoKillCard::CChandraDressedtoKillCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Chandra, Dressed to Kill"), nID,
		_T("1") RED_MANA_TEXT RED_MANA_TEXT,
		PlaneswalkerType::Chandra, 3)
{
	// +1: Add {R}. Chandra deals 1 damage to up to one target player or planeswalker.
	{
		CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, +1,
			new CardTypeComparer(CardType::Planeswalker, false), TRUE, Characteristic::Negative,
			&CChandraDressedtoKillCard::BeforeManaDamage);
		pAbility->GetTargeting()->SetSubjectCount(0, 1);
	}

	// +1: Exile the top card of your library. If it's red, you may cast it this turn.
	// Not implemented: cards can't be cast from exile.

	// -7: Exile the top five cards of your library. You may cast red spells from among them this turn. You get an emblem with
	// "Whenever you cast a red spell, this emblem deals X damage to any target, where X is the amount of mana spent to cast that
	// spell."
	// Partial: only the emblem (cards can't be cast from exile, so the top five cards aren't exiled).
	AddEmblemLoyaltyAbility(this, -7, _T("Chandra, Dressed to Kill Emblem"), 61183,
		_T("-7: You get an emblem with 'Whenever you cast a red spell, this emblem deals X damage to any target, where X is the amount of mana spent to cast that spell.'"));
}

bool CChandraDressedtoKillCard::BeforeManaDamage(CAbilityAction* pAction)
{
	CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(RED_MANA_TEXT)).ApplyTo(pAction->GetController());
	if (pAction->GetAssociatedCard() || pAction->GetAssociatedPlayer())
		DealDamageToAnyTarget(this, pAction, 1);
	return false;
}

//____________________________________________________________________________
//
CKayaGeistHunterCard::CKayaGeistHunterCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Kaya, Geist Hunter"), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT,
		PlaneswalkerType::Kaya, 3)
{
	// +1: Creatures you control gain deathtouch until end of turn. Put a +1/+1 counter on up to one target creature token you
	// control.
	{
		CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, +1,
			new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Token, false)), FALSE,
			Characteristic::Positive, &CKayaGeistHunterCard::BeforeDeathtouch);
		pAbility->GetTargeting()->SetSubjectCount(0, 1);
		pAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	}

	// -2: Until end of turn, if one or more tokens would be created under your control, twice that many of those tokens are
	// created instead. (as Primal Vigor, only for its controller and until end of turn)
	{
		counted_ptr<CActivatedAbility<CPlayerEffectSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CPlayerEffectSpell>>(this, _T(""),
				PlayerEffectType::DoubleTokensAlways, TRUE, 1));
		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), -2);
		cpAbility->SetAffectControllerOnly();
		cpAbility->SetAbilityText(_T("-2: Until end of turn, if one or more tokens would be created under your control, twice that many of those tokens are created instead."));
		AddAbility(cpAbility.GetPointer());
	}

	// -6: Exile all cards from all graveyards, then create a 1/1 white Spirit creature token with flying for each card exiled this
	// way.
	AddLoyaltyAbility(this, -6, _T("-6: Exile all cards from all graveyards, then create a 1/1 white Spirit creature token with flying for each card exiled this way."),
		&CKayaGeistHunterCard::BeforeExileGraveyards);
}

bool CKayaGeistHunterCard::BeforeDeathtouch(CAbilityAction* pAction)
{
	const CCountedCardContainer& battlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	CCountedCardContainer creatures;
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsCreature())
			creatures.AddCard(battlefield.GetAt(i), CardPlacement::Top);
	for (int i = 0; i < creatures.GetSize(); ++i)
		creatures.GetAt(i)->GetCardKeyword()->AddDeathtouch(TRUE);

	CCard* pToken = pAction->GetAssociatedCard();
	if (pToken && pToken->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pToken);
	return false;
}

bool CKayaGeistHunterCard::BeforeExileGraveyards(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pGraveyard = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
			cards.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
	}
	int nExiled = 0;
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(cards.GetAt(i));
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Exile)
			++nExiled;
	}
	CreateTokens(GetGame(), pAction->GetController(), _T("Spirit (S)"), 55076, nExiled);
	return true;
}

//____________________________________________________________________________
//
CSorintheMirthlessCard::CSorintheMirthlessCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Sorin the Mirthless"), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT,
		PlaneswalkerType::Sorin, 4)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSorintheMirthlessCard::OnSelected))
{
	// +1: Look at the top card of your library. You may reveal that card and put it into your hand. If you do, you lose life equal
	// to its mana value.
	AddLoyaltyAbility(this, +1, _T("+1: Look at the top card of your library. You may reveal that card and put it into your hand. If you do, you lose life equal to its mana value."),
		&CSorintheMirthlessCard::BeforeLook);

	// -2: Create a 2/3 black Vampire creature token with flying and lifelink.
	{
		counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this, _T(""), _T("Vampire (G)"), 55219, 1));
		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), -2);
		AddAbility(cpAbility.GetPointer());
	}

	// -7: Sorin deals 13 damage to any target. You gain 13 life.
	AddTargetLoyaltyAbility(this, -7, NewCreatureOrPlaneswalkerComparer(), TRUE, Characteristic::Negative,
		&CSorintheMirthlessCard::BeforeDamage);
}

bool CSorintheMirthlessCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;
	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.cpAssociatedCard = pTop;
		entry.strText.Format(_T("Put %s into your hand and lose %d life"), (LPCTSTR)pTop->GetCardName(TRUE), (int)pTop->GetConvertedManaCost());
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Leave it on top of your library");
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController, (DWORD)pTop);
	return true;
}

void CSorintheMirthlessCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pTop = (CCard*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && it->dwContext == 1 && pTop && pTop->GetZoneId() == ZoneId::Library)
		{
			int nManaValue = pTop->GetConvertedManaCost();
			CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pTop);
			LoseLife(this, pSelectionPlayer, nManaValue);
		}
}

bool CSorintheMirthlessCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 13);
	GainLife(this, pAction->GetController(), 13);
	return false;
}

//____________________________________________________________________________
//
CCircleofConfinementCard::CCircleofConfinementCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Circle of Confinement"), CardType::GlobalEnchantment, nID,
		_T("1") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, exile target creature an opponent controls with mana value 3 or less until this enchantment
	// leaves the battlefield. (as Portable Hole)
	{
		CTargeting* pTargeting = AddEnterTargetTrigger(this, &CCircleofConfinementCard::BeforeExile, false, Characteristic::Negative);
		pTargeting->GetSubjectCardFilter().AddComparer(new ConvertedManaCostComparer<std::less_equal<int>>(3));
		pTargeting->SetIncludeNonControllerCardsOnly();
		AddLeaveTrigger(this, &CCircleofConfinementCard::BeforeReturn);
	}

	// Whenever an opponent casts a Vampire spell with the same name as a card exiled with this enchantment, you gain 2 life.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorOpponentsOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCircleofConfinementCard::SetCastContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCircleofConfinementCard::BeforeGainLife));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CCircleofConfinementCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CCircleofConfinementCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

bool CCircleofConfinementCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (!pCard || !CreatureTypeComparer(CREATURE_TYPE(Vampire), false)(pCard))
		return false;
	for (int i = 0; i < m_Exiled.GetSize(); ++i)
		if (m_Exiled.GetAt(i)->GetCardName(FALSE) == pCard->GetCardName(FALSE))
			return true;
	return false;
}

bool CCircleofConfinementCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CCradleofSafetyCard::CCradleofSafetyCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Cradle of Safety"), nID,
		_T("1") BLUE_MANA_TEXT,
		Power(+1), Life(+1))
{
	// Flash. Enchant creature you control
	GetCardKeyword()->AddFlash(FALSE);
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetIncludeControllerCardsOnly();

	// When this Aura enters, enchanted creature gains hexproof until end of turn.
	AddEnterTrigger(this, &CCradleofSafetyCard::BeforeHexproof);
}

bool CCradleofSafetyCard::BeforeHexproof(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		pCreature->GetCardKeyword()->AddHexproof(TRUE);
	return true;
}

//____________________________________________________________________________
//
CCrawlingInfestationCard::CCrawlingInfestationCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Crawling Infestation"), CardType::GlobalEnchantment, nID,
		_T("2") GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_nLastTurn(-1)
{
	// At the beginning of your upkeep, you may mill two cards.
	AddStepTrigger<CCrawlingInfestationCard>(this, NodeId::UpkeepStep, true, NULL, &CCrawlingInfestationCard::BeforeMill);

	// Whenever one or more creature cards are put into your graveyard from anywhere during your turn, create a 1/1 green Insect
	// creature token. This ability triggers only once each turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Graveyard));
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCrawlingInfestationCard::SetGraveyardContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCrawlingInfestationCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool CCrawlingInfestationCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 2);
	return true;
}

bool CCrawlingInfestationCard::SetGraveyardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || !pCard->GetCardType().IsCreature() || GetGame()->GetActivePlayer() != GetController())
		return false;
	int nTurn = GetGame()->GetGameTurnNumber();
	if (nTurn == m_nLastTurn)
		return false;
	m_nLastTurn = nTurn;
	return true;
}

bool CCrawlingInfestationCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Insect (G)"), 62011, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CDyingtoServeCard::CDyingtoServeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Dying to Serve"), CardType::GlobalEnchantment, nID,
		_T("2") BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_nLastTurn(-1)
{
	// Whenever you discard one or more cards, create a tapped 2/2 black Zombie creature token. This ability triggers only once
	// each turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardDiscarded > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDyingtoServeCard::SetDiscardContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDyingtoServeCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool CDyingtoServeCard::SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (nTurn == m_nLastTurn)
		return false;
	m_nLastTurn = nTurn;
	return true;
}

bool CDyingtoServeCard::BeforeToken(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), _T("Zombie (P)"), 55009, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CFearofDeathCard::CFearofDeathCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Fear of Death"), nID,
		_T("1") BLUE_MANA_TEXT,
		Power(+0), Life(+0))
{
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

	// When this Aura enters, mill two cards.
	AddEnterTrigger(this, &CFearofDeathCard::BeforeMill);

	// Enchanted creature gets -X/-0, where X is the number of cards in your graveyard. (one -1/-0 bonus for each card, up to 40)
	for (int n = 1; n <= 40; ++n)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new EnchantedByComparer(this), new GraveyardAtLeastComparer(this, n)),
				Power(-1), Life(+0)));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CFearofDeathCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CGiftofFangsCard::CGiftofFangsCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Gift of Fangs"), nID,
		BLACK_MANA_TEXT,
		Power(+0), Life(+0))
{
	// Enchanted creature gets +2/+2 as long as it's a Vampire. Otherwise, it gets -2/-2.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new EnchantedByComparer(this), new CreatureTypeComparer(CREATURE_TYPE(Vampire), false)),
				Power(+2), Life(+2)));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new EnchantedByComparer(this), new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Vampire), false))),
				Power(-2), Life(-2)));
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CGloriousSunriseCard::CGloriousSunriseCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Glorious Sunrise"), CardType::GlobalEnchantment, nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGloriousSunriseCard::OnSelected))
{
	// At the beginning of combat on your turn, choose one -
	// * Creatures you control get +1/+1 and gain trample until end of turn.
	// * Target land gains "{T}: Add {G}{G}{G}" until end of turn. (not implemented: abilities can't be granted to a land)
	// * Draw a card if you control a creature with power 3 or greater.
	// * You gain 3 life.
	// (the mode is chosen as the ability resolves)
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CGloriousSunriseCard::SetCombatContext, &CGloriousSunriseCard::BeforeChoose);
}

bool CGloriousSunriseCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetActivePlayer() == GetController();
}

bool CGloriousSunriseCard::BeforeChoose(CAbilityAction* pAction)
{
	LPCTSTR texts[] = { _T("Creatures you control get +1/+1 and gain trample until end of turn"),
		_T("Draw a card if you control a creature with power 3 or greater"), _T("You gain 3 life") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 3; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.strText = texts[i];
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CGloriousSunriseCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		const CCountedCardContainer& battlefield = pSelectionPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		if (it->dwContext == 0)
		{
			CCountedCardContainer creatures;
			for (int i = 0; i < battlefield.GetSize(); ++i)
				if (battlefield.GetAt(i)->GetCardType().IsCreature())
					creatures.AddCard(battlefield.GetAt(i), CardPlacement::Top);
			for (int i = 0; i < creatures.GetSize(); ++i)
				PumpCreature(creatures.GetAt(i), 1, 1, CreatureKeyword::Trample);
		}
		else if (it->dwContext == 1)
		{
			CreaturePowerComparer<std::greater_equal<int>> power3(3);
			for (int i = 0; i < battlefield.GetSize(); ++i)
				if (power3(battlefield.GetAt(i)))
				{
					DrawCards(GetGame(), pSelectionPlayer, 1);
					break;
				}
		}
		else
			GainLife(this, pSelectionPlayer, 3);
	}
}

//____________________________________________________________________________
//
CHallowedHauntingCard::CHallowedHauntingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Hallowed Haunting"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// As long as you control seven or more enchantments, creatures you control have flying and vigilance.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AnyCreatureComparer,
				Power(+0), Life(+0), CreatureKeyword::Flying | CreatureKeyword::Vigilance));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->SetConditionWork();
		cpAbility->GetConditionFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
		cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
		cpAbility->SetConditionValue(7);
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you cast an enchantment spell, create a white Spirit Cleric creature token with "This token's power and toughness
	// are each equal to the number of Spirits you control."
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHallowedHauntingCard::BeforeToken));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CHallowedHauntingCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Spirit Cleric (A)"), 55220, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CHowlingMoonCard::CHowlingMoonCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Howling Moon"), CardType::GlobalEnchantment, nID,
		_T("2") GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	// At the beginning of combat on your turn, target Wolf or Werewolf you control gets +2/+2 until end of turn.
	{
		CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::BeginningOfCombatStep, &CHowlingMoonCard::SetCombatContext,
			&CHowlingMoonCard::BeforePump, Characteristic::Positive);
		pTargeting->GetSubjectCardFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE2(Wolf, Werewolf), false));
		pTargeting->SetIncludeControllerCardsOnly();
	}

	// Whenever an opponent casts their second spell each turn, create a 2/2 green Wolf creature token.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorOpponentsOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHowlingMoonCard::SetCastContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHowlingMoonCard::BeforeWolf));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CHowlingMoonCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetActivePlayer() == GetController();
}

bool CHowlingMoonCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 2, 2);
	return false;
}

bool CHowlingMoonCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	// The spell count already includes this spell
	return pCard && pCard->GetController() && pCard->GetController()->GetTurnCastedSpellCount() == 2;
}

bool CHowlingMoonCard::BeforeWolf(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), _T("Wolf (K)"), 55004, 1);
	return true;
}

//____________________________________________________________________________
//
CLaidtoRestCard::CLaidtoRestCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Laid to Rest"), CardType::GlobalEnchantment, nID,
		_T("3") GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	// Whenever a Human you control dies, draw a card.
	AddAnotherCreatureDiesTrigger(this, &CLaidtoRestCard::SetHumanContext, &CLaidtoRestCard::BeforeDraw);

	// Whenever a creature you control with a +1/+1 counter on it dies, you gain 2 life. (the counters it had as it left the
	// battlefield: GetLastKnownp11Counters)
	AddAnotherCreatureDiesTrigger(this, &CLaidtoRestCard::SetCounterContext, &CLaidtoRestCard::BeforeGainLife);
}

bool CLaidtoRestCard::SetHumanContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && CreatureTypeComparer(CREATURE_TYPE(Human), false)(pCard);
}

bool CLaidtoRestCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CLaidtoRestCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard->GetLastKnownp11Counters() > 0;
}

bool CLaidtoRestCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CNaturesEmbraceCard::CNaturesEmbraceCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Nature's Embrace"), nID,
		_T("2") GREEN_MANA_TEXT,
		Power(+2), Life(+2))
{
	// Enchant creature or land. As long as enchanted permanent is a creature, it gets +2/+2. As long as enchanted permanent is a
	// land, it has "{T}: Add two mana of any one color."
	// Partial: it can only enchant creatures (mana abilities can't be granted to a land).
}

//____________________________________________________________________________
//
CNecrodualityCard::CNecrodualityCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Necroduality"), CardType::GlobalEnchantment, nID,
		_T("3") BLUE_MANA_TEXT, AbilityType::Enchantment)
{
	// Whenever a nontoken Zombie you control enters, create a token that's a copy of that creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Zombie), false));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CNecrodualityCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNecrodualityCard::BeforeCopy));
	AddAbility(cpAbility.GetPointer());
}

bool CNecrodualityCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || !pCard->GetCardType().IsCreature() || pCard->GetCardType().IsToken())
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CNecrodualityCard::BeforeCopy(CAbilityAction* pAction)
{
	// (as Mishra's Self-Replicator: the copy is controlled by this card's controller)
	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCopyModifier(GetGame(), this).ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
CNurturingPresenceCard::CNurturingPresenceCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Nurturing Presence"), nID,
		_T("1") WHITE_MANA_TEXT,
		Power(+0), Life(+0))
{
	// When this Aura enters, create a 1/1 white Spirit creature token with flying.
	AddEnterTrigger(this, &CNurturingPresenceCard::BeforeToken);

	// Enchanted creature has "Whenever a creature you control enters, this creature gets +1/+1 until end of turn." (the trigger
	// belongs to the Aura, as Infernal Scarring)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CNurturingPresenceCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNurturingPresenceCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CNurturingPresenceCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Spirit (S)"), 55076, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CNurturingPresenceCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CCard* pCreature = GetEnchantedOn();
	return pCreature && pCard && pCard->GetController() == pCreature->GetController();
}

bool CNurturingPresenceCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCreature, 1, 1);
	return true;
}

//____________________________________________________________________________
//
CShelteringBoughsCard::CShelteringBoughsCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Sheltering Boughs"), nID,
		_T("2") GREEN_MANA_TEXT,
		Power(+1), Life(+3))
{
	// When this Aura enters, draw a card.
	AddEnterTrigger(this, &CShelteringBoughsCard::BeforeDraw);
}

bool CShelteringBoughsCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSigardasImprisonmentCard::CSigardasImprisonmentCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Sigarda's Imprisonment"), nID,
		_T("2") WHITE_MANA_TEXT,
		Power(+0), Life(+0), CreatureKeyword::CantAttack | CreatureKeyword::CantBlock)
{
	// Enchanted creature can't attack or block.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

	// {4}{W}: Exile enchanted creature. Create a Blood token.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4") WHITE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Exile enchanted creature. Create a Blood token. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSigardasImprisonmentCard::BeforeExile));
	AddAbility(cpAbility.GetPointer());
}

bool CSigardasImprisonmentCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCreature);
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CStensiaUprisingCard::CStensiaUprisingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Stensia Uprising"), CardType::GlobalEnchantment, nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CStensiaUprisingCard::OnSelected))
{
	// At the beginning of your end step, create a 1/1 red Human creature token. Then if you control exactly thirteen permanents,
	// you may sacrifice this enchantment. When you do, it deals 7 damage to any target.
	// Partial: the 7 damage are dealt to each opponent (no target).
	AddStepTrigger<CStensiaUprisingCard>(this, NodeId::EndStep, false, NULL, &CStensiaUprisingCard::BeforeToken);
}

bool CStensiaUprisingCard::BeforeToken(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CTokenCreationModifier(GetGame(), _T("Human (D)"), 55086, 1).ApplyTo(pController);

	if (GetZoneId() != ZoneId::Battlefield || pController->GetZoneById(ZoneId::Battlefield)->GetSize() != 13)
		return true;

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Sacrifice Stensia Uprising: 7 damage to each opponent");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText = _T("Don't sacrifice it");
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CStensiaUprisingCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && it->dwContext == 1 && GetZoneId() == ZoneId::Battlefield)
		{
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pSelectionPlayer).ApplyTo(this);
			DamageEachOpponent(this, pSelectionPlayer, 7);
		}
}

//____________________________________________________________________________
//
CSupernaturalRescueCard::CSupernaturalRescueCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Supernatural Rescue"), nID,
		_T("3") WHITE_MANA_TEXT,
		Power(+1), Life(+2))
{
	// This spell has flash as long as you control a Spirit.
	// Not implemented: the Aura spell can't get flash with a condition.

	// Enchant creature you control. Enchanted creature gets +1/+2.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetIncludeControllerCardsOnly();

	// When you cast this spell, tap up to two target creatures you don't control. (as Hatchery Spider)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Stack));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting().SetSubjectCount(0, 2);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSupernaturalRescueCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

bool CSupernaturalRescueCard::BeforeTap(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(TRUE).ApplyTo(targets.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CWeddingAnnouncementCard::CWeddingAnnouncementCard(CGame* pGame, UINT nID)
	: CDoubleFacedInPlaySpellCard(pGame, _T("Wedding Announcement"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT, _T("Wedding Festivity"), AbilityType::Enchantment)
{
	// At the beginning of your end step, put an invitation counter on this enchantment. If you attacked with two or more
	// creatures this turn, draw a card. Otherwise, create a 1/1 white Human creature token. Then if this enchantment has three or
	// more invitation counters on it, transform it.
	AddStepTrigger(this, NodeId::EndStep, false, &CWeddingAnnouncementCard::SetEndStepContext, &CWeddingAnnouncementCard::BeforeInvitation);

	// Wedding Festivity: Creatures you control get +1/+1.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new AnyCreatureComparer, new BackFaceUpComparer(this)),
			Power(+1), Life(+1)));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

bool CWeddingAnnouncementCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return !GetOrientation()->IsSecondFaced();
}

bool CWeddingAnnouncementCard::BeforeInvitation(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield || GetOrientation()->IsSecondFaced())
		return true;
	CPlayer* pController = pAction->GetController();
	CCardCounterModifier(_T("invitation counter"), +1).ApplyTo(this);

	// The creatures you control that attacked this turn
	int nAttacked = 0;
	const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(battlefield.GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature() && pCreature->AttackedThisTurn())
			++nAttacked;
	}
	if (nAttacked >= 2)
		DrawCards(GetGame(), pController, 1);
	else
		CTokenCreationModifier(GetGame(), _T("Human (C)"), 62013, 1).ApplyTo(pController);

	if (GetCounterContainer()->GetCounter(_T("invitation counter"))->GetCount() >= 3)
		CFaceTransformModifier().ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CWeddingFestivityCard::CWeddingFestivityCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Wedding Festivity"), CardType::GlobalEnchantment, nID,
		_T(""), AbilityType::Enchantment)
{
	AddCardType(CardType::White, CardType::_ColorMask);
}

//____________________________________________________________________________
//
// The "Bride's Gown" / "Groom's Finery" equip ability: +2/+0, and +0/+2 and a keyword as long as the other Equipment is attached
// to a creature you control
static void AddWeddingEquipment(CCard* pCard, LPCTSTR strOther, CreatureKeyword creatureKeyword, CardKeyword cardKeyword)
{
	// Equipped creature gets +2/+0. Equip {2}
	counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(pCard, _T("2")));
	AddEquipBonus(cpAbility.GetPointer(), pCard, 2, 0, CreatureKeyword::Null);
	pCard->AddAbility(cpAbility.GetPointer());

	// It gets an additional +0/+2 and has <keyword> as long as an Equipment named <other> is attached to a creature you control.
	counted_ptr<CPwrTghAttrEnchantment> cpBonus(
		::CreateObject<CPwrTghAttrEnchantment>(pCard,
			new AndCardComparer(new EquippedByComparer(pCard), new NamedEquipmentAttachedComparer(pCard, strOther)),
			Power(+0), Life(+2), creatureKeyword));
	if (cardKeyword != CardKeyword::Null)
	{
		cpBonus->GetCardKeywordMod().GetModifier().SetToAdd(cardKeyword);
		cpBonus->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);
	}
	pCard->AddAbility(cpBonus.GetPointer());
}

//____________________________________________________________________________
//
CBloodFountainCard::CBloodFountainCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Blood Fountain"), CardType::Artifact, nID,
		BLACK_MANA_TEXT, AbilityType::Artifact)
{
	// When this artifact enters, create a Blood token.
	AddEnterTrigger(this, &CBloodFountainCard::BeforeBlood);

	// {3}{B}, {T}, Sacrifice this artifact: Return up to two target creature cards from your graveyard to your hand.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("3") BLACK_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetSubjectCount(0, 2);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBloodFountainCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CBloodFountainCard::BeforeBlood(CAbilityAction* pAction)
{
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CBloodFountainCard::BeforeReturn(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(targets.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CBoardedWindowCard::CBoardedWindowCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Boarded Window"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
{
	// Creatures attacking you get -1/-0. (the attacking creatures of the opponents, in a two-player game)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AttackingCreatureComparer,
				Power(-1), Life(+0)));
		cpAbility->SetAffectOpponentCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of each end step, if you were dealt 4 or more damage this turn, exile this artifact.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBoardedWindowCard::SetEndStepContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBoardedWindowCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CBoardedWindowCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GET_INTEGER(GetController()->GetDamageTakenThisTurn()) >= 4;
}

bool CBoardedWindowCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CBridesGownCard::CBridesGownCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Bride's Gown"), CardType::Artifact | CardType::Equipment, nID,
		_T("1") WHITE_MANA_TEXT, AbilityType::Artifact)
{
	// Equipped creature gets +2/+0. It gets an additional +0/+2 and has first strike as long as an Equipment named Groom's Finery
	// is attached to a creature you control. Equip {2}
	AddWeddingEquipment(this, _T("Groom's Finery"), CreatureKeyword::FirstStrike, CardKeyword::Null);
}

//____________________________________________________________________________
//
CCeremonialKnifeCard::CCeremonialKnifeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Ceremonial Knife"), CardType::Artifact | CardType::Equipment, nID,
		_T("1"), AbilityType::Artifact)
{
	// Equipped creature gets +1/+0. Equip {2}
	{
		counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("2")));
		AddEquipBonus(cpAbility.GetPointer(), this, 1, 0, CreatureKeyword::Null);
		AddAbility(cpAbility.GetPointer());
	}

	// Equipped creature has "Whenever this creature deals combat damage, create a Blood token." (the triggers belong to the
	// Equipment, as Sixth Sense: damage to a player and damage to a creature)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new EquippedByComparer(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCeremonialKnifeCard::BeforeBlood));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::CreatureEventCallback, &CWhenDamageDealt::SetCreatureEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new EquippedByComparer(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCeremonialKnifeCard::BeforeBlood));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CCeremonialKnifeCard::BeforeBlood(CAbilityAction* pAction)
{
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CGroomsFineryCard::CGroomsFineryCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Groom's Finery"), CardType::Artifact | CardType::Equipment, nID,
		_T("1") BLACK_MANA_TEXT, AbilityType::Artifact)
{
	// Equipped creature gets +2/+0. It gets an additional +0/+2 and has deathtouch as long as an Equipment named Bride's Gown is
	// attached to a creature you control. Equip {2}
	AddWeddingEquipment(this, _T("Bride's Gown"), CreatureKeyword::Null, CardKeyword::Deathtouch);
}

//____________________________________________________________________________
//
CHoneymoonHearseCard::CHoneymoonHearseCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Honeymoon Hearse"), CardType::Artifact, nID,
		_T("2") RED_MANA_TEXT, AbilityType::Artifact)
	, m_UntappedCreatureFilter(_T("an untapped creature"), _T("untapped creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new TappedComparer)))
{
	// Trample (the animation token has it)
	// Tap two untapped creatures you control: This Vehicle becomes an artifact creature until end of turn.
	// (as the Gideons: CIsAlsoAAbility with the ATokens token Honeymoon Hearse (Vehicle), 5/5 with trample)
	counted_ptr<CIsAlsoAAbility> cpAbility(
		::CreateObject<CIsAlsoAAbility>(this,
			_T(""),
			_T("Honeymoon Hearse (Vehicle)"), 64192));
	cpAbility->GetCost().AddTapCardCost(2, &m_UntappedCreatureFilter);
	cpAbility->SetAbilityText(_T("This Vehicle becomes a 5/5 artifact creature with trample until end of turn. Activates"));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CHonoredHeirloomCard::CHonoredHeirloomCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Honored Heirloom"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
{
	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);

	// {2}, {T}: Exile target card from a graveyard.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), new TrueCardComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHonoredHeirloomCard::BeforeExile));
	AddAbility(cpAbility.GetPointer());
}

bool CHonoredHeirloomCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CInvestigatorsJournalCard::CInvestigatorsJournalCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Investigator's Journal"), CardType::Artifact | CardType::Clue, nID,
		_T("2"), AbilityType::Artifact)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CInvestigatorsJournalCard::OnZoneChanged))
{
	// This artifact enters with a number of suspect counters on it equal to the greatest number of creatures a player controls.
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// {2}, {T}, Remove a suspect counter from this artifact: Draw a card.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddCounterCost(GetCounterContainer()->GetCounter(_T("suspect counter")), -1);
		cpAbility->SetAbilityText(_T("Draw a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CInvestigatorsJournalCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}, Sacrifice this artifact: Draw a card.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
		cpAbility->AddSacrificeCost();
		cpAbility->SetAbilityText(_T("Sacrifice: draw a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CInvestigatorsJournalCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

void CInvestigatorsJournalCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield)
		return;

	int nMax = 0;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		const CCountedCardContainer& battlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		int nCount = 0;
		for (int i = 0; i < battlefield.GetSize(); ++i)
			if (battlefield.GetAt(i)->GetCardType().IsCreature())
				++nCount;
		if (nCount > nMax)
			nMax = nCount;
	}
	if (nMax > 0)
		CCardCounterModifier(_T("suspect counter"), nMax).ApplyTo(this);
}

bool CInvestigatorsJournalCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CLanternoftheLostCard::CLanternoftheLostCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Lantern of the Lost"), CardType::Artifact, nID,
		_T("1"), AbilityType::Artifact)
{
	// When this artifact enters, exile target card from a graveyard.
	{
		CTargeting* pTargeting = AddEnterTargetTrigger(this, &CLanternoftheLostCard::BeforeExile, false, Characteristic::Negative);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
		pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	}

	// {1}, {T}, Exile this artifact: Exile all cards from all graveyards, then draw a card.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
		cpAbility->AddTapCost();
		cpAbility->AddExileCost();
		cpAbility->SetAbilityText(_T("Exile all cards from all graveyards, then draw a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLanternoftheLostCard::BeforeExileAll));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CLanternoftheLostCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

bool CLanternoftheLostCard::BeforeExileAll(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pGraveyard = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
			cards.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
	}
	for (int i = 0; i < cards.GetSize(); ++i)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(cards.GetAt(i));
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSanguineStatuetteCard::CSanguineStatuetteCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Sanguine Statuette"), CardType::Artifact, nID,
		_T("1") RED_MANA_TEXT, AbilityType::Artifact)
{
	// When this artifact enters, create a Blood token.
	AddEnterTrigger(this, &CSanguineStatuetteCard::BeforeBlood);

	// Whenever you sacrifice a Blood token, you may have this artifact become a 3/3 Vampire artifact creature with haste until end
	// of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Blood, false));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSanguineStatuetteCard::SetSacrificeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSanguineStatuetteCard::BeforeAnimate));
	AddAbility(cpAbility.GetPointer());
}

bool CSanguineStatuetteCard::BeforeBlood(CAbilityAction* pAction)
{
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CSanguineStatuetteCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Sacrifice && pCard && pCard->GetCardType().IsToken();
}

bool CSanguineStatuetteCard::BeforeAnimate(CAbilityAction* pAction)
{
	// (as Sydri: IsAlsoA until the cleanup step)
	if (GetZoneId() != ZoneId::Battlefield || GetIsAlsoA())
		return true;
	CCardIsAlsoAModifier* pModifier = new CCardIsAlsoAModifier(_T("Sanguine Statuette (Vampire)"), 64193, pAction->GetController());
	pModifier->ApplyTo(this);
	CScheduledCardModifier pRemove = CScheduledCardModifier(GetGame(), pModifier,
		TurnNumberDelta(-1), NodeId::CleanupStep2, true, CScheduledCardModifier::Operation::RemoveFromLater);
	pRemove.ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CSpikedRipsawCard::CSpikedRipsawCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Spiked Ripsaw"), CardType::Artifact | CardType::Equipment, nID,
		_T("2") GREEN_MANA_TEXT, AbilityType::Artifact)
{
	// Equipped creature gets +3/+3. Equip {3}
	{
		counted_ptr<CEquipAbility> cpAbility(::CreateObject<CEquipAbility>(this, _T("3")));
		AddEquipBonus(cpAbility.GetPointer(), this, 3, 3, CreatureKeyword::Null);
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever equipped creature attacks, you may sacrifice a Forest. If you do, that creature gains trample until end of turn.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
							   CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSpikedRipsawCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSpikedRipsawCard::BeforeSacrifice));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSpikedRipsawCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pCreature, AttackSubject attacked) const
{
	if (!pCreature || !EquippedByComparer(this)(pCreature))
		return false;
	triggerContext.nValue1 = (DWORD)pCreature;
	return true;
}

bool CSpikedRipsawCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pCreature = (CCard*)GetTriggerValue1(pAction);
	const CCardFilter* pForests = CCardFilter::GetFilter(_T("Forests"));
	int nBefore = pForests->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, pForests, ZoneId::Graveyard, MoveType::Sacrifice);
	int nAfter = pForests->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	if (nAfter < nBefore && pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCreature, 0, 0, CreatureKeyword::Trample);
	return true;
}

//____________________________________________________________________________
//
CWeddingInvitationCard::CWeddingInvitationCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Wedding Invitation"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
{
	// When this artifact enters, draw a card.
	AddEnterTrigger(this, &CWeddingInvitationCard::BeforeDraw);

	// {T}, Sacrifice this artifact: Target creature can't be blocked this turn. If it's a Vampire, it also gains lifelink until end
	// of turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWeddingInvitationCard::BeforeUnblockable));
	AddAbility(cpAbility.GetPointer());
}

bool CWeddingInvitationCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CWeddingInvitationCard::BeforeUnblockable(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return false;
	pCreature->GetCreatureKeyword()->AddUnblockable(TRUE);
	if (CreatureTypeComparer(CREATURE_TYPE(Vampire), false)(pCreature))
		pCreature->GetCardKeyword()->AddLifelink(TRUE);
	return false;
}

//____________________________________________________________________________
//
// Cleave: "You may cast this spell for its cleave cost. If you do, remove the words in square brackets." (a second spell)
static CSpell* SetCleave(CSpell* pSpell)
{
	pSpell->SetAbilityText(_T("Cleave. Casts"));
	pSpell->SetMainSpell(FALSE);
	return pSpell;
}

//____________________________________________________________________________
//
CAimfortheHeadCard::CAimfortheHeadCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Aim for the Head"), CardType::Sorcery, nID)
{
	// Choose one -
	// * Exile target Zombie.
	AddMoveSorcery(this, _T("2") BLACK_MANA_TEXT, new CreatureTypeComparer(CREATURE_TYPE(Zombie), false), ZoneId::Exile, MoveType::Others)
		->SetAbilityText(_T("Exile target Zombie. Casts"));
	// * Target opponent exiles two cards from their hand.
	CTargetSpell* pSpell = AddPlayerSorcery(this, _T("2") BLACK_MANA_TEXT, &CAimfortheHeadCard::BeforeExileHand);
	pSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
	pSpell->SetAbilityText(_T("Target opponent exiles two cards from their hand. Casts"));
}

bool CAimfortheHeadCard::BeforeExileHand(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		ChooseAndMove(GetGame(), pPlayer, ZoneId::Hand, 2, 2, CCardFilter::GetFilter(_T("cards")), ZoneId::Exile, MoveType::Others);
	return false;
}

//____________________________________________________________________________
//
CAlchemistsGambitCard::CAlchemistsGambitCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Alchemist's Gambit"), CardType::Sorcery, nID)
{
	// Take an extra turn after this one. During that turn, damage can't be prevented. [At the beginning of that turn's end step,
	// you lose the game.] Exile Alchemist's Gambit. (as Chance for Glory)
	// Partial: damage can be prevented during that turn.
	for (int nCleave = 0; nCleave < 2; ++nCleave)
	{
		counted_ptr<CPlayerEffectSpell> cpSpell(
			::CreateObject<CPlayerEffectSpell>(this, AbilityType::Sorcery,
				nCleave ? _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT : _T("1") RED_MANA_TEXT RED_MANA_TEXT,
				PlayerEffectType::TimeWalk, false, 1));

		cpSpell->SetAffectControllerOnly();
		if (!nCleave)
			cpSpell->GetResolutionModifier().CPlayerModifiers::Add(
				new CScheduledPlayerModifier(GetGame(),
					new CPlayerLostModifier,
					TurnNumberDelta(+1), NodeId::EndStep,
					CScheduledPlayerModifier::Operation::ApplyToLater));
		cpSpell->SetToZoneIfSuccess(ZoneId::Exile, TRUE);
		if (nCleave)
			SetCleave(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
	AddCardType(CardType::Red, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CAncestralAngerCard::CAncestralAngerCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ancestral Anger"), CardType::Sorcery, nID)
{
	// Target creature gains trample and gets +X/+0 until end of turn, where X is 1 plus the number of cards named Ancestral Anger in
	// your graveyard. Draw a card.
	AddCreatureSorcery(this, RED_MANA_TEXT, Characteristic::Positive, &CAncestralAngerCard::BeforePump);
}

bool CAncestralAngerCard::BeforePump(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	int nX = 1;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		if (pGraveyard->GetAt(i)->GetCardName(FALSE) == _T("Ancestral Anger"))
			++nX;
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, nX, 0, CreatureKeyword::Trample);
	DrawCards(GetGame(), pController, 1);
	return false;
}

//____________________________________________________________________________
//
CArmtheCatharsCard::CArmtheCatharsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Arm the Cathars"), CardType::Sorcery, nID)
{
	// Until end of turn, target creature gets +3/+3, up to one other target creature gets +2/+2, and up to one other target
	// creature gets +1/+1. Those creatures gain vigilance until end of turn. (in the order the targets are chosen)
	CTargetSpell* pSpell = AddCreatureSorcery(this, _T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Characteristic::Positive, &CArmtheCatharsCard::BeforePump);
	pSpell->GetTargeting()->SetSubjectCount(1, 3);
}

bool CArmtheCatharsCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize() && i < 3; ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			PumpCreature(targets.GetAt(i), 3 - i, 3 - i, CreatureKeyword::Vigilance);
	return false;
}

//____________________________________________________________________________
//
CBloodyBetrayalCard::CBloodyBetrayalCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Bloody Betrayal"), CardType::Sorcery, nID)
{
	// Gain control of target creature until end of turn. Untap that creature. It gains haste until end of turn. Create a Blood
	// token.
	AddCreatureSorcery(this, _T("2") RED_MANA_TEXT, Characteristic::Negative, &CBloodyBetrayalCard::BeforeControl);
}

bool CBloodyBetrayalCard::BeforeControl(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		GainControlUntilEndOfTurn(this, pCard);
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CByInvitationOnlyCard::CByInvitationOnlyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("By Invitation Only"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CByInvitationOnlyCard::OnSelected))
{
	// Choose a number between 0 and 13. Each player sacrifices that many creatures of their choice.
	AddSorcery(this, _T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, &CByInvitationOnlyCard::BeforeChoose);
}

bool CByInvitationOnlyCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	for (int n = 0; n <= 13; ++n)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)n;
		entry.strText.Format(_T("Each player sacrifices %d creatures"), n);
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CByInvitationOnlyCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int n = 0;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			n = (int)it->dwContext;
	if (n <= 0)
		return;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		ChooseAndMove(GetGame(), GetGame()->GetPlayer(ip), ZoneId::Battlefield, n, n, CCardFilter::GetFilter(_T("creatures")),
			ZoneId::Graveyard, MoveType::Sacrifice);
}

//____________________________________________________________________________
//
CCartographersSurveyCard::CCartographersSurveyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cartographer's Survey"), CardType::Sorcery, nID)
{
	// Look at the top seven cards of your library. Put up to two land cards from among them onto the battlefield tapped. Put the
	// rest on the bottom of your library in a random order. (partial: in the order you choose)
	AddSorcery(this, _T("3") GREEN_MANA_TEXT, &CCartographersSurveyCard::BeforeLook);
}

bool CCartographersSurveyCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	CCountedCardContainer before;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		before.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);

	// (as Gishath, Sun's Avatar)
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 7,
		CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Bottom, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(2),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::AllPlayers, CCardFilter::GetFilter(_T("lands")),
		ZoneId::Battlefield, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pController);

	// The lands enter tapped
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!before.HasCard(pCard) && pCard->GetCardType().IsLand())
			CCardOrientationModifier(TRUE).ApplyTo(pCard);
	}
	return true;
}

//____________________________________________________________________________
//
CChangeofFortuneCard::CChangeofFortuneCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Change of Fortune"), CardType::Sorcery, nID)
{
	// Discard your hand, then draw a card for each card you've discarded this turn.
	AddSorcery(this, _T("3") RED_MANA_TEXT, &CChangeofFortuneCard::BeforeDiscard);
}

bool CChangeofFortuneCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	CCountedCardContainer cards;
	for (int i = 0; i < pHand->GetSize(); ++i)
		cards.AddCard(pHand->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < cards.GetSize(); ++i)
		CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard).ApplyTo(cards.GetAt(i));
	int nDiscarded = pController->GetTurnDiscardCount();
	if (nDiscarded < cards.GetSize())
		nDiscarded = cards.GetSize();
	DrawCards(GetGame(), pController, nDiscarded);
	return true;
}

//____________________________________________________________________________
//
CConsumingTideCard::CConsumingTideCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Consuming Tide"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CConsumingTideCard::OnSelected))
{
	// Each player chooses a nonland permanent they control. Return all nonland permanents not chosen this way to their owners'
	// hands. Then you draw a card for each opponent who has more cards in their hand than you.
	AddSorcery(this, _T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CConsumingTideCard::BeforeResolution);
}

bool CConsumingTideCard::BeforeResolution(CAbilityAction* pAction)
{
	m_Chosen.RemoveAll();
	RequestChoice(0, pAction->GetController());
	return true;
}

void CConsumingTideCard::RequestChoice(int nPlayerIndex, CPlayer* pCaster)
{
	// Each player in turn (chained selections, as Slaughter the Strong)
	for (; nPlayerIndex < GetGame()->GetPlayerCount(); ++nPlayerIndex)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(nPlayerIndex);
		std::vector<SelectionEntry> entries;
		const CCountedCardContainer& battlefield = pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
		{
			CCard* pCard = battlefield.GetAt(i);
			if (pCard->GetCardType().IsLand())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Keep %s"), (LPCTSTR)pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
		if (!entries.empty())
		{
			m_Selection.AddSelectionRequest(entries, 1, 1, this, pPlayer, (DWORD)nPlayerIndex, (DWORD)pCaster);
			return;
		}
	}
	Finish(pCaster);
}

void CConsumingTideCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			m_Chosen.AddCard((CCard*)it->dwContext, CardPlacement::Top);
	RequestChoice((int)dwContext1 + 1, (CPlayer*)dwContext2);
}

void CConsumingTideCard::Finish(CPlayer* pCaster)
{
	CCountedCardContainer toReturn;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		const CCountedCardContainer& battlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
			if (!battlefield.GetAt(i)->GetCardType().IsLand() && !m_Chosen.HasCard(battlefield.GetAt(i)))
				toReturn.AddCard(battlefield.GetAt(i), CardPlacement::Top);
	}
	for (int i = 0; i < toReturn.GetSize(); ++i)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(toReturn.GetAt(i));
	m_Chosen.RemoveAll();

	int nDraw = 0;
	int nHand = pCaster->GetZoneById(ZoneId::Hand)->GetSize();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pCaster && GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Hand)->GetSize() > nHand)
			++nDraw;
	DrawCards(GetGame(), pCaster, nDraw);
}

//____________________________________________________________________________
//
CDemonicBargainCard::CDemonicBargainCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Demonic Bargain"), CardType::Sorcery, nID)
{
	// Exile the top thirteen cards of your library, then search your library for a card. Put that card into your hand, then
	// shuffle.
	AddSorcery(this, _T("2") BLACK_MANA_TEXT, &CDemonicBargainCard::BeforeSearch);
}

bool CDemonicBargainCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	for (int i = 0; i < 13 && pLibrary->GetSize() > 0; ++i)
		CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pLibrary->GetAt(pLibrary->GetSize() - 1));
	SearchToHand(GetGame(), pController, 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CDigUpCard::CDigUpCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Dig Up"), CardType::Sorcery, nID)
{
	// Search your library for a [basic land] card, [reveal it,] put it into your hand, then shuffle.
	AddSorcery(this, GREEN_MANA_TEXT, &CDigUpCard::BeforeBasic);
	// Cleave {1}{B}{B}{G}
	SetCleave(AddSorcery(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT, &CDigUpCard::BeforeAny));
	AddCardType(CardType::Green, CardType::_ColorMask);
}

bool CDigUpCard::BeforeBasic(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

bool CDigUpCard::BeforeAny(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CDreadFugueCard::CDreadFugueCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Dread Fugue"), CardType::Sorcery, nID)
	, m_CheapFilter(_T("a nonland card with mana value 2 or less"), _T("nonland cards with mana value 2 or less"),
		new AndCardComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), new ConvertedManaCostComparer<std::less_equal<int>>(2)))
	, m_NonlandFilter(_T("a nonland card"), _T("nonland cards"), new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)))
{
	// Target player reveals their hand. You choose a nonland card from it [with mana value 2 or less]. That player discards that
	// card. (as Dark Inquiry)
	for (int nCleave = 0; nCleave < 2; ++nCleave)
	{
		counted_ptr<CTargetPlayerDiscardCardSpell> cpSpell(
			::CreateObject<CTargetPlayerDiscardCardSpell>(this, AbilityType::Sorcery,
				nCleave ? _T("2") BLACK_MANA_TEXT : BLACK_MANA_TEXT,
				1, MoveType::Discard, ZoneId::Graveyard, TRUE, FALSE, nCleave ? &m_NonlandFilter : &m_CheapFilter));
		if (nCleave)
			SetCleave(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

//____________________________________________________________________________
//
CEdgarsAwakeningCard::CEdgarsAwakeningCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Edgar's Awakening"), CardType::Sorcery, nID)
{
	// Return target creature card from your graveyard to the battlefield.
	counted_ptr<CTargetMoveCardSpell> cpSpell(
		::CreateObject<CTargetMoveCardSpell>(this, AbilityType::Sorcery,
			_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT,
			new AnyCreatureComparer,
			ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others));
	cpSpell->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	AddSpell(cpSpell.GetPointer());

	// When you discard this card, you may pay {B}. When you do, return target creature card from your graveyard to your hand.
	// Not implemented.
}

//____________________________________________________________________________
//
CEndtheFestivitiesCard::CEndtheFestivitiesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("End the Festivities"), CardType::Sorcery, nID)
{
	// End the Festivities deals 1 damage to each opponent and each creature and planeswalker they control.
	AddSorcery(this, RED_MANA_TEXT, &CEndtheFestivitiesCard::BeforeDamage);
}

bool CEndtheFestivitiesCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent == pController)
			continue;
		DealDamageToPlayer(this, pOpponent, 1);
		const CCountedCardContainer& battlefield = pOpponent->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		CCountedCardContainer permanents;
		for (int i = 0; i < battlefield.GetSize(); ++i)
			if (battlefield.GetAt(i)->GetCardType().IsCreature() || battlefield.GetAt(i)->GetCardType().IsPlaneswalker())
				permanents.AddCard(battlefield.GetAt(i), CardPlacement::Top);
		for (int i = 0; i < permanents.GetSize(); ++i)
			DealDamageToCreatureOrPlaneswalker(this, permanents.GetAt(i), 1);
	}
	return true;
}

//____________________________________________________________________________
//
CGrislyRitualCard::CGrislyRitualCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Grisly Ritual"), CardType::Sorcery, nID)
{
	// Destroy target creature or planeswalker. Create two Blood tokens.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
			_T("5") BLACK_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGrislyRitualCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());
}

bool CGrislyRitualCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	CreateBlood(GetGame(), pAction->GetController(), 2);
	return false;
}

//____________________________________________________________________________
//
CInspiredIdeaCard::CInspiredIdeaCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Inspired Idea"), CardType::Sorcery, nID)
{
	// Draw three cards. [Your maximum hand size is reduced by three for the rest of the game.]
	// Partial: the maximum hand size isn't reduced.
	AddSorcery(this, _T("2") BLUE_MANA_TEXT, &CInspiredIdeaCard::BeforeDraw);
	// Cleave {3}{U}{U}
	SetCleave(AddSorcery(this, _T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CInspiredIdeaCard::BeforeDraw));
}

bool CInspiredIdeaCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CIntotheNightCard::CIntotheNightCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Into the Night"), CardType::Sorcery, nID)
{
	// It becomes night. Discard any number of cards, then draw that many cards plus one.
	AddSorcery(this, _T("3") RED_MANA_TEXT, &CIntotheNightCard::BeforeNight);
}

bool CIntotheNightCard::BeforeNight(CAbilityAction* pAction)
{
	CDayNightSupport::BecomeNight(GetGame(), this);
	CPlayer* pController = pAction->GetController();
	int nBefore = pController->GetZoneById(ZoneId::Hand)->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, nBefore, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	int nDiscarded = nBefore - pController->GetZoneById(ZoneId::Hand)->GetSize();
	DrawCards(GetGame(), pController, nDiscarded + 1);
	return true;
}

//____________________________________________________________________________
//
CLacerateFleshCard::CLacerateFleshCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Lacerate Flesh"), CardType::Sorcery, nID)
{
	// Lacerate Flesh deals 4 damage to target creature. Create a number of Blood tokens equal to the amount of excess damage dealt
	// to that creature this way.
	AddCreatureSorcery(this, _T("4") RED_MANA_TEXT, Characteristic::Negative, &CLacerateFleshCard::BeforeDamage);
}

bool CLacerateFleshCard::BeforeDamage(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return false;
	// The excess damage: the damage beyond what is needed to destroy it (its current toughness, with the damage already marked)
	int nExcess = 4 - GET_INTEGER(pCreature->GetToughness());
	DealDamageToCreature(this, pCreature, 4);
	if (nExcess > 0)
		CreateBlood(GetGame(), pAction->GetController(), nExcess);
	return false;
}

//____________________________________________________________________________
//
CMarkovRetributionCard::CMarkovRetributionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Markov Retribution"), CardType::Sorcery, nID)
{
	// Choose one or both -
	// * Creatures you control get +1/+0 until end of turn.
	AddSorcery(this, _T("2") RED_MANA_TEXT, &CMarkovRetributionCard::BeforePumpAll)
		->SetAbilityText(_T("Creatures you control get +1/+0 until end of turn. Casts"));
	// * Target Vampire you control deals damage equal to its power to another target creature.
	AddDamageSpell(FALSE)->SetAbilityText(_T("Target Vampire you control deals damage equal to its power to another target creature. Casts"));
	// * Both
	AddDamageSpell(TRUE)->SetAbilityText(_T("Both modes. Casts"));
}

CSpell* CMarkovRetributionCard::AddDamageSpell(BOOL bBoth)
{
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery,
			_T("2") RED_MANA_TEXT,
			new CreatureTypeComparer(CREATURE_TYPE(Vampire), false), FALSE,
			new AnyCreatureComparer, FALSE, _T("")));

	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this,
		bBoth ? &CMarkovRetributionCard::BeforeBoth : &CMarkovRetributionCard::BeforeDamage));
	cpSpell->SetMainSpell(FALSE);
	AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

bool CMarkovRetributionCard::BeforePumpAll(CAbilityAction* pAction)
{
	const CCountedCardContainer& battlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	CCountedCardContainer creatures;
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsCreature())
			creatures.AddCard(battlefield.GetAt(i), CardPlacement::Top);
	for (int i = 0; i < creatures.GetSize(); ++i)
		PumpCreature(creatures.GetAt(i), 1, 0);
	return true;
}

bool CMarkovRetributionCard::BeforeDamage(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleTargetAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleTargetAction)
		return true;
	CCountedCardContainer vampires, creatures;
	pDoubleTargetAction->GetTargetGroup1().GetCardSubjects(vampires);
	pDoubleTargetAction->GetTargetGroup2().GetCardSubjects(creatures);
	CCreatureCard* pVampire = vampires.GetSize() > 0 ? dynamic_cast<CCreatureCard*>(vampires.GetAt(0)) : NULL;
	CCard* pCreature = creatures.GetSize() > 0 ? creatures.GetAt(0) : NULL;
	if (pVampire && pCreature && pVampire != pCreature && pVampire->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreature(pVampire, pCreature, GET_INTEGER(pVampire->GetPower()));
	return false;
}

bool CMarkovRetributionCard::BeforeBoth(CAbilityAction* pAction)
{
	BeforePumpAll(pAction);
	return BeforeDamage(pAction);
}

//____________________________________________________________________________
//
CPathofPerilCard::CPathofPerilCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Path of Peril"), CardType::Sorcery, nID)
{
	// Destroy all creatures [with mana value 2 or less].
	AddSorcery(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CPathofPerilCard::BeforeDestroyCheap);
	// Cleave {4}{W}{B}
	SetCleave(AddSorcery(this, _T("4") WHITE_MANA_TEXT BLACK_MANA_TEXT, &CPathofPerilCard::BeforeDestroyAll));
	AddCardType(CardType::Black, CardType::_ColorMask);
}

bool CPathofPerilCard::BeforeDestroyCheap(CAbilityAction* pAction)
{
	DestroyAll(GetGame(), AndCardComparer(new AnyCreatureComparer, new ConvertedManaCostComparer<std::less_equal<int>>(2)));
	return true;
}

bool CPathofPerilCard::BeforeDestroyAll(CAbilityAction* pAction)
{
	DestroyAll(GetGame(), AnyCreatureComparer());
	return true;
}

//____________________________________________________________________________
//
CPointedDiscussionCard::CPointedDiscussionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Pointed Discussion"), CardType::Sorcery, nID)
{
	// You draw two cards, lose 2 life, then create a Blood token.
	AddSorcery(this, _T("2") BLACK_MANA_TEXT, &CPointedDiscussionCard::BeforeDraw);
}

bool CPointedDiscussionCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	LoseLife(this, pAction->GetController(), 2);
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CRetrieveCard::CRetrieveCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Retrieve"), CardType::Sorcery, nID)
{
	// Return up to one target creature card and up to one target noncreature permanent card from your graveyard to your hand.
	// Exile Retrieve.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery,
			_T("2") GREEN_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new AndCardComparer(new CardTypeComparer(CardType::_Permanent, false), new NegateCardComparer(new CardTypeComparer(CardType::Creature, false))),
			FALSE, _T("")));

	cpSpell->GetTargeting1()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting2()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting2()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetToZoneIfSuccess(ZoneId::Exile, TRUE);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRetrieveCard::BeforeReturn));
	AddSpell(cpSpell.GetPointer());
}

bool CRetrieveCard::BeforeReturn(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	CDoubleTargetSpellAction* pDoubleTargetAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (pDoubleTargetAction)
	{
		pDoubleTargetAction->GetTargetGroup1().GetCardSubjects(cards);
		pDoubleTargetAction->GetTargetGroup2().GetCardSubjects(cards);
	}
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(cards.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CSanctifyCard::CSanctifyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sanctify"), CardType::Sorcery, nID)
{
	// Destroy target artifact or enchantment. You gain 3 life.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
			_T("1") WHITE_MANA_TEXT,
			new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSanctifyCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());
}

bool CSanctifyCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	GainLife(this, pAction->GetController(), 3);
	return false;
}

//____________________________________________________________________________
//
CVampiresKissCard::CVampiresKissCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Vampire's Kiss"), CardType::Sorcery, nID)
{
	// Target player loses 2 life and you gain 2 life. Create two Blood tokens.
	AddPlayerSorcery(this, _T("1") BLACK_MANA_TEXT, &CVampiresKissCard::BeforeDrain);
}

bool CVampiresKissCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		LoseLife(this, pPlayer, 2);
	GainLife(this, pAction->GetController(), 2);
	CreateBlood(GetGame(), pAction->GetController(), 2);
	return false;
}

//____________________________________________________________________________
//
CWitnesstheFutureCard::CWitnesstheFutureCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Witness the Future"), CardType::Sorcery, nID)
{
	// Target player shuffles up to four target cards from their graveyard into their library. You look at the top four cards of
	// your library, then put one of those cards into your hand and the rest on the bottom of your library in a random order.
	// Partial: up to four target cards from graveyards (without the target player); the rest go to the bottom in the order you
	// choose.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
			_T("2") BLUE_MANA_TEXT,
			new TrueCardComparer, FALSE));
	cpSpell->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting()->SetSubjectCount(0, 4);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Neutral);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWitnesstheFutureCard::BeforeShuffle));
	AddSpell(cpSpell.GetPointer());
}

bool CWitnesstheFutureCard::BeforeShuffle(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCard* pCard = targets.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		CPlayer* pOwner = pCard->GetOwner();
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others).ApplyTo(pCard);
		pOwner->GetZoneById(ZoneId::Library)->Shuffle();
	}
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 4, 1, 1, CCardFilter::GetFilter(_T("cards")));
	return false;
}

//____________________________________________________________________________
//
CAlchemistsRetrievalCard::CAlchemistsRetrievalCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Alchemist's Retrieval"), CardType::Instant, nID)
{
	// Return target nonland permanent [you control] to its owner's hand.
	for (int nCleave = 0; nCleave < 2; ++nCleave)
	{
		CTargetSpell* pSpell = AddCreatureInstant(this, nCleave ? _T("1") BLUE_MANA_TEXT : BLUE_MANA_TEXT,
			nCleave ? Characteristic::Negative : Characteristic::Positive, &CAlchemistsRetrievalCard::BeforeReturn);
		pSpell->GetTargeting()->GetSubjectCardFilter().RemoveAllComparers();
		pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
		if (nCleave)
			SetCleave(pSpell);
		else
			pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	}
}

bool CAlchemistsRetrievalCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CBleedDryCard::CBleedDryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Bleed Dry"), CardType::Instant, nID)
{
	// Target creature gets -13/-13 until end of turn. If that creature would die this turn, exile it instead.
	AddCreatureInstant(this, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Characteristic::Negative, &CBleedDryCard::BeforeShrink);
}

bool CBleedDryCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	// (as Necrotic Wound in Guilds of Ravnica)
	CReplacementKeywordModifier pModifier;
	pModifier.GetModifier().SetOneTurnOnly(TRUE);
	pModifier.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
	pModifier.ApplyTo(pCard);

	PumpCreature(pCard, -13, -13);
	return false;
}

//____________________________________________________________________________
//
CChilloftheGraveCard::CChilloftheGraveCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Chill of the Grave"), CardType::Instant, nID)
{
	// This spell costs {1} less to cast if you control a Zombie.
	// Tap target creature. It doesn't untap during its controller's next untap step. Draw a card.
	CTargetSpell* pFull = AddCreatureInstant(this, _T("2") BLUE_MANA_TEXT, Characteristic::Negative, &CChilloftheGraveCard::BeforeTap);
	AddPlayableIf(this, pFull, &CChilloftheGraveCard::CanPayFull);

	CTargetSpell* pReduced = AddCreatureInstant(this, _T("1") BLUE_MANA_TEXT, Characteristic::Negative, &CChilloftheGraveCard::BeforeTap);
	pReduced->SetMainSpell(FALSE);
	AddPlayableIf(this, pReduced, &CChilloftheGraveCard::CanPayReduced);
}

BOOL CChilloftheGraveCard::CanPayFull(BOOL bIncludeTricks)
{
	return !ControlsType(GetController(), CREATURE_TYPE(Zombie));
}

BOOL CChilloftheGraveCard::CanPayReduced(BOOL bIncludeTricks)
{
	return ControlsType(GetController(), CREATURE_TYPE(Zombie));
}

bool CChilloftheGraveCard::BeforeTap(CAbilityAction* pAction)
{
	TapAndSkipUntap(pAction->GetAssociatedCard());
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CFierceRetributionCard::CFierceRetributionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fierce Retribution"), CardType::Instant, nID)
{
	// Destroy target [attacking] creature.
	AddMoveInstant(this, _T("1") WHITE_MANA_TEXT, new AttackingCreatureComparer, ZoneId::Graveyard, MoveType::Destroy);
	// Cleave {5}{W}
	SetCleave(AddMoveInstant(this, _T("5") WHITE_MANA_TEXT, new AnyCreatureComparer, ZoneId::Graveyard, MoveType::Destroy));
}

//____________________________________________________________________________
//
CFlameBlessedBoltCard::CFlameBlessedBoltCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Flame-Blessed Bolt"), CardType::Instant, nID)
{
	// Flame-Blessed Bolt deals 2 damage to target creature or planeswalker. If that creature or planeswalker would die this turn,
	// exile it instead.
	AddCreatureOrPlaneswalkerInstant(this, RED_MANA_TEXT, &CFlameBlessedBoltCard::BeforeDamage);
}

bool CFlameBlessedBoltCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CReplacementKeywordModifier pModifier;
	pModifier.GetModifier().SetOneTurnOnly(TRUE);
	pModifier.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
	pModifier.ApplyTo(pCard);

	DealDamageToCreatureOrPlaneswalker(this, pCard, 2);
	return false;
}

//____________________________________________________________________________
//
CGeistlightSnareCard::CGeistlightSnareCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Geistlight Snare"), CardType::Instant, nID)
{
	// This spell costs {1} less to cast if you control a Spirit. It also costs {1} less to cast if you control an enchantment.
	// Counter target spell unless its controller pays {3}. (as Mana Leak; one version per reduction)
	static LPCTSTR costs[] = { _T("2") BLUE_MANA_TEXT, _T("1") BLUE_MANA_TEXT, BLUE_MANA_TEXT };
	for (int nReduction = 0; nReduction < 3; ++nReduction)
	{
		counted_ptr<CCounterSpell> cpSpell(
			::CreateObject<CCounterSpell>(this, AbilityType::Instant,
				costs[nReduction],
				new TrueCardComparer));

		cpSpell->SetCanBeDenied();
		cpSpell->GetDenialCost().SetManaCost(_T("3"));
		if (nReduction > 0)
			cpSpell->SetMainSpell(FALSE);
		AddSpell(cpSpell.GetPointer());
		AddPlayableIf(this, cpSpell.GetPointer(),
			nReduction == 0 ? &CGeistlightSnareCard::IsReduction0 :
			nReduction == 1 ? &CGeistlightSnareCard::IsReduction1 : &CGeistlightSnareCard::IsReduction2);
	}
}

int CGeistlightSnareCard::GetReduction() const
{
	CPlayer* pController = GetController();
	int nReduction = ControlsType(pController, CREATURE_TYPE(Spirit)) ? 1 : 0;
	const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsEnchantment())
		{
			++nReduction;
			break;
		}
	return nReduction;
}

BOOL CGeistlightSnareCard::IsReduction0(BOOL bIncludeTricks)
{
	return GetReduction() == 0;
}

BOOL CGeistlightSnareCard::IsReduction1(BOOL bIncludeTricks)
{
	return GetReduction() == 1;
}

BOOL CGeistlightSnareCard::IsReduction2(BOOL bIncludeTricks)
{
	return GetReduction() == 2;
}

//____________________________________________________________________________
//
CLanternFlareCard::CLanternFlareCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Lantern Flare"), CardType::Instant, nID)
{
	// Lantern Flare deals X damage to target creature or planeswalker and you gain X life. [X is the number of creatures you
	// control.]
	AddCreatureOrPlaneswalkerInstant(this, _T("1") WHITE_MANA_TEXT, &CLanternFlareCard::BeforeCount);
	// Cleave {X}{R}{W}
	CTargetSpell* pCleave = AddCreatureOrPlaneswalkerInstant(this, RED_MANA_TEXT WHITE_MANA_TEXT, &CLanternFlareCard::BeforeX);
	pCleave->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	SetCleave(pCleave);
	AddCardType(CardType::White, CardType::_ColorMask);
}

bool CLanternFlareCard::BeforeCount(CAbilityAction* pAction)
{
	DoFlare(pAction, CountCreatures(GetGame(), pAction->GetController()));
	return false;
}

bool CLanternFlareCard::BeforeX(CAbilityAction* pAction)
{
	DoFlare(pAction, GetX(pAction));
	return false;
}

void CLanternFlareCard::DoFlare(CAbilityAction* pAction, int nX)
{
	if (nX <= 0)
		return;
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreatureOrPlaneswalker(this, pCard, nX);
	GainLife(this, pAction->GetController(), nX);
}

//____________________________________________________________________________
//
CLunarRejectionCard::CLunarRejectionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Lunar Rejection"), CardType::Instant, nID)
{
	// Return target [Wolf or Werewolf] creature to its owner's hand. Draw a card.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("1") BLUE_MANA_TEXT, Characteristic::Negative, &CLunarRejectionCard::BeforeReturn);
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE2(Wolf, Werewolf), false));
	// Cleave {3}{U}
	SetCleave(AddCreatureInstant(this, _T("3") BLUE_MANA_TEXT, Characteristic::Negative, &CLunarRejectionCard::BeforeReturn));
}

bool CLunarRejectionCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CMassiveMightCard::CMassiveMightCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Massive Might"), CardType::Instant, nID)
{
	// Target creature gets +2/+2 and gains trample until end of turn.
	AddPumpInstant(this, GREEN_MANA_TEXT, +2, +2, CreatureKeyword::Trample);
}

//____________________________________________________________________________
//
CParasiticGraspCard::CParasiticGraspCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Parasitic Grasp"), CardType::Instant, nID)
{
	// Parasitic Grasp deals 3 damage to target [Human] creature. You gain 3 life.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Negative, &CParasiticGraspCard::BeforeDamage);
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Human), false));
	// Cleave {1}{B}{B}
	SetCleave(AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, Characteristic::Negative, &CParasiticGraspCard::BeforeDamage));
}

bool CParasiticGraspCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreature(this, pCard, 3);
	GainLife(this, pAction->GetController(), 3);
	return false;
}

//____________________________________________________________________________
//
CPiercingLightCard::CPiercingLightCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Piercing Light"), CardType::Instant, nID)
{
	// Piercing Light deals 2 damage to target attacking or blocking creature. Scry 1.
	CTargetSpell* pSpell = AddCreatureInstant(this, WHITE_MANA_TEXT, Characteristic::Negative, &CPiercingLightCard::BeforeDamage);
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new AttackingBlockingCreatureComparer);
}

bool CPiercingLightCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreature(this, pCard, 2);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CRendingFlameCard::CRendingFlameCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rending Flame"), CardType::Instant, nID)
{
	// Rending Flame deals 5 damage to target creature or planeswalker. If that permanent is a Spirit, Rending Flame also deals 2
	// damage to that permanent's controller.
	AddCreatureOrPlaneswalkerInstant(this, _T("2") RED_MANA_TEXT, &CRendingFlameCard::BeforeDamage);
}

bool CRendingFlameCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	bool bSpirit = CreatureTypeComparer(CREATURE_TYPE(Spirit), false)(pCard);
	CPlayer* pController = pCard->GetController();
	DealDamageToCreatureOrPlaneswalker(this, pCard, 5);
	if (bSpirit)
		DealDamageToPlayer(this, pController, 2);
	return false;
}

//____________________________________________________________________________
//
CScatteredThoughtsCard::CScatteredThoughtsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Scattered Thoughts"), CardType::Instant, nID)
{
	// Look at the top four cards of your library. Put two of those cards into your hand and the rest into your graveyard.
	AddInstant(this, _T("3") BLUE_MANA_TEXT, &CScatteredThoughtsCard::BeforeLook);
}

bool CScatteredThoughtsCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nCount = pController->GetZoneById(ZoneId::Library)->GetSize();
	if (nCount > 4)
		nCount = 4;
	if (nCount <= 0)
		return true;
	int nToHand = nCount < 2 ? nCount : 2;

	// (as Ral, Izzet Viceroy)
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, nCount, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(nToHand), MaximumValue(nToHand),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::PrimaryPlayer, CCardFilter::GetFilter(_T("cards")),
		ZoneId::Hand, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.SetReorderInformation(true, ZoneId::Graveyard, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
	pModifier.ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CSerpentineAmbushCard::CSerpentineAmbushCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Serpentine Ambush"), CardType::Instant, nID)
{
	// Until end of turn, target creature becomes a blue Serpent with base power and toughness 5/5.
	// Partial: only the base power and toughness change (it doesn't become a blue Serpent).
	AddCreatureInstant(this, _T("1") BLUE_MANA_TEXT, Characteristic::Positive, &CSerpentineAmbushCard::BeforeChange);
}

bool CSerpentineAmbushCard::BeforeChange(CAbilityAction* pAction)
{
	SetBasePowerToughness(pAction->GetAssociatedCard(), 5, 5, TRUE);
	return false;
}

//____________________________________________________________________________
//
CSyphonEssenceCard::CSyphonEssenceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Syphon Essence"), CardType::Instant, nID)
{
	// Counter target creature or planeswalker spell. Create a Blood token. (as Essence Capture)
	counted_ptr<CCounterSpell> cpSpell(
		::CreateObject<CCounterSpell>(this, AbilityType::Instant,
			_T("2") BLUE_MANA_TEXT,
			new CardTypeComparer(CardType::Creature | CardType::Planeswalker, false)));

	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSyphonEssenceCard::BeforeCounter));
	AddSpell(cpSpell.GetPointer());
}

bool CSyphonEssenceCard::BeforeCounter(CAbilityAction* pAction)
{
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CThirstforDiscoveryCard::CThirstforDiscoveryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Thirst for Discovery"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CThirstforDiscoveryCard::OnSelected))
{
	// Draw three cards. Then discard two cards unless you discard a basic land card.
	AddInstant(this, _T("2") BLUE_MANA_TEXT, &CThirstforDiscoveryCard::BeforeDraw);
}

bool CThirstforDiscoveryCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 3);

	const CCardFilter* pBasicLands = CCardFilter::GetFilter(_T("basic lands"));
	if (pBasicLands->CountIncluded(pController->GetZoneById(ZoneId::Hand)->GetCardContainer()) == 0)
	{
		ChooseAndMove(GetGame(), pController, ZoneId::Hand, 2, 2, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
		return true;
	}

	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.strText = _T("Discard a basic land card");
	entries.push_back(entry);
	entry.dwContext = 2;
	entry.strText = _T("Discard two cards");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CThirstforDiscoveryCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Hand, 1, 1, CCardFilter::GetFilter(_T("basic lands")), ZoneId::Graveyard, MoveType::Discard);
		else
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Hand, 2, 2, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	}
}

//____________________________________________________________________________
//
CUndyingMaliceCard::CUndyingMaliceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Undying Malice"), CardType::Instant, nID)
	, m_pTarget(NULL)
	, m_nTurn(-1)
{
	// Until end of turn, target creature gains "When this creature dies, return it to the battlefield tapped under its owner's
	// control with a +1/+1 counter on it."
	AddCreatureInstant(this, BLACK_MANA_TEXT, Characteristic::Positive, &CUndyingMaliceCard::BeforeGrant);

	// The granted ability: a trigger of this card in the graveyard that remembers the creature until end of turn (as Abnormal
	// Endurance in M19)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));

	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CUndyingMaliceCard::SetTriggerContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUndyingMaliceCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CUndyingMaliceCard::BeforeGrant(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	m_pTarget = pCard;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CUndyingMaliceCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard == m_pTarget && GetGame()->GetGameTurnNumber() == m_nTurn;
}

bool CUndyingMaliceCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = m_pTarget;
	m_pTarget = NULL;
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others);
		pModifier.SetTapped(TRUE);
		pModifier.ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	}
	return true;
}

//____________________________________________________________________________
//
CValorousStanceCard::CValorousStanceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Valorous Stance"), CardType::Instant, nID)
{
	// Choose one -
	// * Target creature gains indestructible until end of turn.
	AddCreatureInstant(this, _T("1") WHITE_MANA_TEXT, Characteristic::Positive, &CValorousStanceCard::BeforeIndestructible)
		->SetAbilityText(_T("Target creature gains indestructible until end of turn. Casts"));
	// * Destroy target creature with toughness 4 or greater.
	CTargetMoveCardSpell* pDestroy = AddMoveInstant(this, _T("1") WHITE_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new CreatureToughnessComparer<std::greater_equal<int>>(4)),
		ZoneId::Graveyard, MoveType::Destroy);
	pDestroy->SetAbilityText(_T("Destroy target creature with toughness 4 or greater. Casts"));
	pDestroy->SetMainSpell(FALSE);
}

bool CValorousStanceCard::BeforeIndestructible(CAbilityAction* pAction)
{
	GainCardKeyword(pAction->GetAssociatedCard(), CardKeyword::Indestructible);
	return false;
}

//____________________________________________________________________________
//
CVampiresVengeanceCard::CVampiresVengeanceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Vampires' Vengeance"), CardType::Instant, nID)
{
	// Vampires' Vengeance deals 2 damage to each non-Vampire creature. Create a Blood token.
	AddInstant(this, _T("2") RED_MANA_TEXT, &CVampiresVengeanceCard::BeforeDamage);
}

bool CVampiresVengeanceCard::BeforeDamage(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		const CCountedCardContainer& battlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
		{
			CCard* pCard = battlefield.GetAt(i);
			if (pCard->GetCardType().IsCreature() && !CreatureTypeComparer(CREATURE_TYPE(Vampire), false)(pCard))
				creatures.AddCard(pCard, CardPlacement::Top);
		}
	}
	for (int i = 0; i < creatures.GetSize(); ++i)
		DealDamageToCreature(this, creatures.GetAt(i), 2);
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CWashAwayCard::CWashAwayCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Wash Away"), CardType::Instant, nID)
{
	// Counter target spell [that wasn't cast from its owner's hand].
	// (the normal version checks that the spell that put it on the stack can't be cast from the hand)
	for (int nCleave = 0; nCleave < 2; ++nCleave)
	{
		counted_ptr<CCounterSpell> cpSpell(
			::CreateObject<CCounterSpell>(this, AbilityType::Instant,
				nCleave ? _T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT : BLUE_MANA_TEXT,
				nCleave ? (CardComparer*)new TrueCardComparer : (CardComparer*)new NotCastFromHandComparer));
		if (nCleave)
			SetCleave(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

//____________________________________________________________________________
//
CWingedPortentCard::CWingedPortentCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Winged Portent"), CardType::Instant, nID)
{
	// Draw a card for each creature you control [with flying].
	AddInstant(this, _T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CWingedPortentCard::BeforeDrawFlyers);
	// Cleave {4}{G}{U}
	SetCleave(AddInstant(this, _T("4") GREEN_MANA_TEXT BLUE_MANA_TEXT, &CWingedPortentCard::BeforeDrawAll));
	AddCardType(CardType::Blue, CardType::_ColorMask);
}

bool CWingedPortentCard::BeforeDrawFlyers(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), CountFlyers(GetGame(), pAction->GetController()));
	return true;
}

bool CWingedPortentCard::BeforeDrawAll(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), CountCreatures(GetGame(), pAction->GetController()));
	return true;
}

//____________________________________________________________________________
//
CWitchsWebCard::CWitchsWebCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Witch's Web"), CardType::Instant, nID)
{
	// Target creature gets +3/+3 and gains reach until end of turn. Untap it.
	AddCreatureInstant(this, _T("1") GREEN_MANA_TEXT, Characteristic::Positive, &CWitchsWebCard::BeforePump);
}

bool CWitchsWebCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	PumpCreature(pCard, +3, +3, CreatureKeyword::Reach);
	CCardOrientationModifier(FALSE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CWolfStrikeCard::CWolfStrikeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Wolf Strike"), CardType::Instant, nID)
{
	// Target creature you control gets +2/+0 until end of turn if it's night. Then it deals damage equal to its power to target
	// creature you don't control.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant,
			_T("2") GREEN_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new AnyCreatureComparer, FALSE, _T("")));

	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWolfStrikeCard::BeforeStrike));
	AddSpell(cpSpell.GetPointer());
}

bool CWolfStrikeCard::BeforeStrike(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard1);
	if (!pCreature)
		return false;
	if (IsNight(GetGame()))
		PumpCreature(pCreature, +2, 0);
	if (pCard2)
		DealDamageToCreature(pCreature, pCard2, GET_INTEGER(pCreature->GetPower()));
	return false;
}

//____________________________________________________________________________
//
// The main card types of a card (artifact, creature, enchantment, instant, land, planeswalker, sorcery) as a bit mask, so that
// two cards "share a card type" (an Aura and a global enchantment are both enchantments)
static int GetMainCardTypes(const CCard* pCard)
{
	CardType cardType = pCard->GetCardType();
	return (cardType.IsArtifact() ? 0x01 : 0) | (cardType.IsCreature() ? 0x02 : 0) | (cardType.IsEnchantment() ? 0x04 : 0) |
		(cardType.IsInstant() ? 0x08 : 0) | (cardType.IsLand() ? 0x10 : 0) | (cardType.IsPlaneswalker() ? 0x20 : 0) |
		(cardType.IsSorcery() ? 0x40 : 0);
}

//____________________________________________________________________________
//
CAngelicQuartermasterCard::CAngelicQuartermasterCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Angelic Quartermaster"), CardType::Creature, CREATURE_TYPE2(Angel, Soldier), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, put a +1/+1 counter on each of up to two other target creatures.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CAngelicQuartermasterCard::BeforeCounters, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetSubjectCount(0, 2);
}

bool CAngelicQuartermasterCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(targets.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CCemeteryProtectorCard::CCemeteryProtectorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cemetery Protector"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CCemeteryProtectorCard::OnSelected))
	, m_pExiled(NULL)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, exile a card from a graveyard.
	AddEnterTrigger(this, &CCemeteryProtectorCard::BeforeExile);

	// Whenever you play a land or cast a spell, if it shares a card type with the exiled card, create a 1/1 white Human creature
	// token. (a land played: a land that enters from your hand)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCemeteryProtectorCard::SetSpellContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCemeteryProtectorCard::BeforeToken));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Hand, ZoneId::Battlefield));

		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("lands")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCemeteryProtectorCard::SetLandContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCemeteryProtectorCard::BeforeToken));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CCemeteryProtectorCard::BeforeExile(CAbilityAction* pAction)
{
	m_pExiled = NULL;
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
			entry.strText.Format(_T("Exile %s"), (LPCTSTR)pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CCemeteryProtectorCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile)
			m_pExiled = pCard;
	}
}

bool CCemeteryProtectorCard::SharesType(const CCard* pCard) const
{
	return pCard && m_pExiled && m_pExiled->GetZoneId() == ZoneId::Exile && (GetMainCardTypes(pCard) & GetMainCardTypes(m_pExiled)) != 0;
}

bool CCemeteryProtectorCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return SharesType(pCard);
}

bool CCemeteryProtectorCard::SetLandContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return SharesType(pCard);
}

bool CCemeteryProtectorCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), HUMAN_C_TOKEN_NAME, HUMAN_C_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CDawnhartGeistCard::CDawnhartGeistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dawnhart Geist"), CardType::Creature, CREATURE_TYPE2(Spirit, Warlock), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(3))
{
	// Whenever you cast an enchantment spell, you gain 2 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDawnhartGeistCard::BeforeGainLife));
	AddAbility(cpAbility.GetPointer());
}

bool CDawnhartGeistCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CDistractingGeistCard::CDistractingGeistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Distracting Geist"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(1))
{
	// Whenever this creature attacks, tap target creature defending player controls.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CDistractingGeistCard::BeforeTap, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// Disturb {4}{W}
	// Not implemented: the engine can't transform a creature into an Aura (Clever Distraction).
}

bool CDistractingGeistCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

CCleverDistractionCard::CCleverDistractionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Clever Distraction"), CardType::EnchantCreature, nID)
{
	// The back face of Distracting Geist (only shown; Disturb isn't implemented)
	AddCardType(CardType::White, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CDrogskolInfantryCard::CDrogskolInfantryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Drogskol Infantry"), CardType::Creature, CREATURE_TYPE2(Spirit, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Disturb {3}{W}
	// Not implemented: the engine can't transform a creature into an Aura (Drogskol Armaments).
}

CDrogskolArmamentsCard::CDrogskolArmamentsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Drogskol Armaments"), CardType::EnchantCreature, nID)
{
	// The back face of Drogskol Infantry (only shown; Disturb isn't implemented)
	AddCardType(CardType::White, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CEstwaldShieldbasherCard::CEstwaldShieldbasherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Estwald Shieldbasher"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("3") WHITE_MANA_TEXT, Power(4), Life(2))
{
	// Whenever this creature attacks, you may pay {1}. If you do, it gains indestructible until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEstwaldShieldbasherCard::BeforeIndestructible));
	AddAbility(cpAbility.GetPointer());
}

bool CEstwaldShieldbasherCard::BeforeIndestructible(CAbilityAction* pAction)
{
	GainCardKeyword(this, CardKeyword::Indestructible);
	return true;
}

//____________________________________________________________________________
//
CFaithboundJudgeCard::CFaithboundJudgeCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Faithbound Judge"), CardType::Creature, CREATURE_TYPE2(Spirit, Soldier), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
{
	// Defender, flying, vigilance
	// As long as this creature has three or more judgment counters on it, it can attack as though it didn't have defender.
	// (defender only applies with fewer than three counters, as Thoughtbound Phantasm in Guilds of Ravnica)
	GetCreatureKeyword()->AddVigilance(FALSE);
	counted_ptr<CPwrTghAttrEnchantment> cpDefender(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this),
				new NegateCardComparer(new CardCounterComparer<std::greater_equal<int>>(_T("judgment counter"), 3))),
			Power(+0), Life(+0), CreatureKeyword::Defender));
	AddAbility(cpDefender.GetPointer());

	// At the beginning of your upkeep, if this creature has two or fewer judgment counters on it, put a judgment counter on it.
	AddStepTrigger(this, NodeId::UpkeepStep, false, &CFaithboundJudgeCard::SetUpkeepContext, &CFaithboundJudgeCard::BeforeCounter);

	// Disturb {5}{W}{W}
	// Not implemented: the engine can't transform a creature into an Aura (Sinner's Judgment).
}

bool CFaithboundJudgeCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return CountCounters(this, _T("judgment counter")) <= 2;
}

bool CFaithboundJudgeCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && CountCounters(this, _T("judgment counter")) <= 2)
		CCardCounterModifier(_T("judgment counter"), +1).ApplyTo(this);
	return true;
}

CSinnersJudgmentCard::CSinnersJudgmentCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sinner's Judgment"), CardType::EnchantCreature, nID)
{
	// The back face of Faithbound Judge (only shown; Disturb isn't implemented)
	AddCardType(CardType::White, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CFleetingSpiritCard::CFleetingSpiritCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fleeting Spirit"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(1))
{
	// {W}, Exile three cards from your graveyard: This creature gains first strike until end of turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, WHITE_MANA_TEXT));

		cpAbility->GetCost().AddExileGraveyardCardCost(3, CCardFilter::GetFilter(_T("cards")));
		cpAbility->SetAbilityText(_T("This creature gains first strike until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFleetingSpiritCard::BeforeFirstStrike));
		AddAbility(cpAbility.GetPointer());
	}

	// Discard a card: Exile this creature. Return it to the battlefield under its owner's control at the beginning of the next
	// end step. (the return as Long Road Home in Amonkhet)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));

		cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
		cpAbility->SetAbilityText(_T("Exile this creature. Return it at the beginning of the next end step. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFleetingSpiritCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CFleetingSpiritCard::BeforeFirstStrike(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 0, 0, CreatureKeyword::FirstStrike);
	return true;
}

bool CFleetingSpiritCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(this);
	if (GetZoneId() != ZoneId::Exile)
		return true;

	CScheduledCardModifier pModifier = CScheduledCardModifier(GetGame(),
		new CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others),
		TurnNumberDelta(-1), NodeId::EndStep, false, CScheduledCardModifier::Operation::ApplyToLater);
	pModifier.ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CGryffRiderCard::CGryffRiderCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Gryff Rider"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(1))
{
	// Flying. Training
	AddTraining(this, &CGryffRiderCard::BeforeTraining);
}

bool CGryffRiderCard::BeforeTraining(CAbilityAction* pAction)
{
	DoTraining(this);
	return true;
}

//____________________________________________________________________________
//
CGryffwingCavalryCard::CGryffwingCavalryCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Gryffwing Cavalry"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Flying. Training
	AddTraining(this, &CGryffwingCavalryCard::BeforeTraining);

	// Whenever this creature attacks, you may pay {1}{W}. If you do, target attacking creature without flying gains flying until
	// end of turn.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
								 CWhenSelfAttackedBlocked::AttackEventCallback,
								 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1") WHITE_MANA_TEXT);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(
		new NegateCardComparer(new CreatureKeywordComparer(CreatureKeyword::Flying, false)));
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGryffwingCavalryCard::BeforeFlying));
	AddAbility(cpAbility.GetPointer());
}

bool CGryffwingCavalryCard::BeforeTraining(CAbilityAction* pAction)
{
	DoTraining(this);
	return true;
}

bool CGryffwingCavalryCard::BeforeFlying(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 0, 0, CreatureKeyword::Flying);
	return false;
}

//____________________________________________________________________________
//
CHeronBlessedGeistCard::CHeronBlessedGeistCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Heron-Blessed Geist"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("4") WHITE_MANA_TEXT, Power(3), Life(3))
{
	m_ThisCardFilter.AddComparer(new SpecificCardComparer(this));

	// {3}{W}, Exile this card from your graveyard: Create two 1/1 white Spirit creature tokens with flying. Activate only if you
	// control an enchantment and only as a sorcery. (the cost as Scavenge)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") WHITE_MANA_TEXT));

	cpAbility->SetGraveyardOnly();
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_ThisCardFilter);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Create two 1/1 white Spirit creature tokens with flying. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHeronBlessedGeistCard::BeforeTokens));
	AddPlayableIf(this, cpAbility.GetPointer(), &CHeronBlessedGeistCard::CanActivate);
	AddAbility(cpAbility.GetPointer());
}

BOOL CHeronBlessedGeistCard::CanActivate(BOOL bIncludeTricks)
{
	CPlayer* pController = GetController();
	if (!pController)
		return FALSE;
	const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsEnchantment())
			return TRUE;
	return FALSE;
}

bool CHeronBlessedGeistCard::BeforeTokens(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), SPIRIT_S_TOKEN_NAME, SPIRIT_S_TOKEN_ID, 2).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
bool CHeronofHopeCard::s_bGaining = false;

CHeronofHopeCard::CHeronofHopeCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Heron of Hope"), CardType::Creature, CREATURE_TYPE(Bird), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// If you would gain life, you gain that much life plus 1 instead. (as Angel of Vitality in M20)
	// Partial: there are no replacement effects on life; whenever you gain life, you gain 1 more life (without the stack).
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHeronofHopeCard::SetLifeContext));
		cpAbility->SetBeforeResolveSelectionCallback(TriggeredAbility::BeforeResolveSelectionCallback(this, &CHeronofHopeCard::BeforeGainLife));	// (SetSkipStack: no ResolutionStartedCallback)
		AddAbility(cpAbility.GetPointer());
	}

	// {1}{W}: This creature gains lifelink until end of turn.
	AddSelfAbility(this, _T("1") WHITE_MANA_TEXT, _T("This creature gains lifelink until end of turn. Activates"), &CHeronofHopeCard::BeforeLifelink);
}

bool CHeronofHopeCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	const CPlayer* pPlayer, Life nFromLife, Life nToLife) const
{
	return !s_bGaining && nToLife > nFromLife;
}

bool CHeronofHopeCard::BeforeGainLife(CTriggeredAbility<>::TriggeredActionType* pAction)
{
	s_bGaining = true;
	GainLife(this, pAction->GetController(), 1);
	s_bGaining = false;
	return true;
}

bool CHeronofHopeCard::BeforeLifelink(CAbilityAction* pAction)
{
	GainCardKeyword(this, CardKeyword::Lifelink);
	return true;
}

//____________________________________________________________________________
//
CHopefulInitiateCard::CHopefulInitiateCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hopeful Initiate"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		WHITE_MANA_TEXT, Power(1), Life(2))
{
	// Training
	AddTraining(this, &CHopefulInitiateCard::BeforeTraining);

	// {2}{W}, Remove two +1/+1 counters from among creatures you control: Destroy target artifact or enchantment.
	// Partial: the two counters are removed from two different creatures.
	counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(this, _T("2") WHITE_MANA_TEXT,
			new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false),
			ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy));

	cpAbility->GetCost().AddAnyCardCounterCost(_T("+1/+1"), -1, 2, CCardFilter::GetFilter(_T("creatures")));
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	AddAbility(cpAbility.GetPointer());
}

bool CHopefulInitiateCard::BeforeTraining(CAbilityAction* pAction)
{
	DoTraining(this);
	return true;
}

//____________________________________________________________________________
//
CKatildaDawnhartMartyrCard::CKatildaDawnhartMartyrCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Katilda, Dawnhart Martyr"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Spirit, Warlock), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(0), Life(0))
{
	// Flying, lifelink, protection from Vampires
	// Partial: no protection from Vampires.
	GetCardKeyword()->AddLifelink(FALSE);

	// Katilda's power and toughness are each equal to the number of permanents you control that are Spirits and/or enchantments.
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Battlefield,
			new OrCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Spirit), false), new CardTypeComparer(CardType::_Enchantment, false))));
	AddAbility(cpAbility.GetPointer());

	// Disturb {3}{W}{W}
	// Not implemented: the engine can't transform a creature into an Aura (Katilda's Rising Dawn).
}

CKatildasRisingDawnCard::CKatildasRisingDawnCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Katilda's Rising Dawn"), CardType::EnchantCreature | CardType::Legendary, nID)
{
	// The back face of Katilda, Dawnhart Martyr (only shown; Disturb isn't implemented)
	AddCardType(CardType::White, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CKindlyAncestorCard::CKindlyAncestorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kindly Ancestor"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// Disturb {1}{W}
	// Not implemented: the engine can't transform a creature into an Aura (Ancestor's Embrace).
}

CAncestorsEmbraceCard::CAncestorsEmbraceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ancestor's Embrace"), CardType::EnchantCreature, nID)
{
	// The back face of Kindly Ancestor (only shown; Disturb isn't implemented)
	AddCardType(CardType::White, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CMilitiaRallierCard::CMilitiaRallierCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Militia Rallier"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// This creature can't attack alone.
	// Not implemented: the engine has no "can't attack alone".

	// Whenever this creature attacks, untap target creature.
	AddSelfAttackTargetTrigger(this, &CMilitiaRallierCard::BeforeUntap, Characteristic::Positive);
}

bool CMilitiaRallierCard::BeforeUntap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(FALSE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CNebelgastBeguilerCard::CNebelgastBeguilerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nebelgast Beguiler"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("4") WHITE_MANA_TEXT, Power(2), Life(5))
{
	// {W}, {T}: Tap target creature.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, WHITE_MANA_TEXT, new AnyCreatureComparer, FALSE));

	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardOrientationModifier(TRUE));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
COllenbockEscortCard::COllenbockEscortCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ollenbock Escort"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Sacrifice this creature: Target creature you control with a +1/+1 counter on it gains lifelink and indestructible until end
	// of turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""),
			new AndCardComparer(new AnyCreatureComparer, new CardCounterComparer<std::greater_equal<int>>(_T("+1/+1"), 1)), FALSE));

	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COllenbockEscortCard::BeforeProtect));
	AddAbility(cpAbility.GetPointer());
}

bool COllenbockEscortCard::BeforeProtect(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	GainCardKeyword(pCard, CardKeyword::Lifelink);
	GainCardKeyword(pCard, CardKeyword::Indestructible);
	return false;
}

//____________________________________________________________________________
//
CPanickedBystanderCard::CPanickedBystanderCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Panicked Bystander"), CardType::Creature, CREATURE_TYPE2(Human, Peasant), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2), Power(3), Life(5), _T("Cackling Culprit"))
{
	// (both faces) Whenever this creature or another creature you control dies, you gain 1 life.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPanickedBystanderCard::BeforeGainLife));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, if you gained 3 or more life this turn, transform this creature.
	AddStepTrigger(this, NodeId::EndStep, false, &CPanickedBystanderCard::SetEndContext, &CPanickedBystanderCard::BeforeTransform);

	// Cackling Culprit: 3/5 Human Rogue; {1}{B}: This creature gains deathtouch until end of turn.
	// Partial: the back face stays white.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT));

		cpAbility->SetAbilityText(_T("This creature gains deathtouch until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPanickedBystanderCard::BeforeDeathtouch));
		AddFaceTrait(cpAbility.GetPointer(), this, SecondFaceCallback(this));
		AddAbility(cpAbility.GetPointer());
	}
	SetSecondFaceTypes(this, SingleCreatureType::Rogue, SingleCreatureType::Peasant);
}

bool CPanickedBystanderCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

bool CPanickedBystanderCard::SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return !GetOrientation()->IsSecondFaced() && GetController()->GetLifeGainThisTurn() >= Life(3);
}

bool CPanickedBystanderCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		CFaceTransformModifier().ApplyTo(this);
	return true;
}

bool CPanickedBystanderCard::BeforeDeathtouch(CAbilityAction* pAction)
{
	GainCardKeyword(this, CardKeyword::Deathtouch);
	return true;
}

CCacklingCulpritCard::CCacklingCulpritCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Cackling Culprit"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T(""), Power(3), Life(5), Power(2), Life(2), _T("Panicked Bystander"))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CParishBladeTraineeCard::CParishBladeTraineeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Parish-Blade Trainee"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(2))
{
	// Training
	AddTraining(this, &CParishBladeTraineeCard::BeforeTraining);

	// When this creature dies, put its counters on target creature you control.
	// Partial: only its +1/+1 counters.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CParishBladeTraineeCard::BeforeCounters, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CParishBladeTraineeCard::BeforeTraining(CAbilityAction* pAction)
{
	DoTraining(this);
	return true;
}

bool CParishBladeTraineeCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nCounters = GetLastKnownp11Counters();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nCounters > 0)
		AddPlusCounter(pCard, nCounters);
	return false;
}

//____________________________________________________________________________
//
CResistanceSquadCard::CResistanceSquadCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Resistance Squad"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, if you control another Human, draw a card.
	AddEnterIfTrigger(this, &CResistanceSquadCard::SetEnterContext, &CResistanceSquadCard::BeforeDraw);
}

bool CResistanceSquadCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	const CCountedCardContainer& battlefield = GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CCard* pCard = battlefield.GetAt(i);
		if (pCard != this && pCard->GetCardType().IsCreature() && CreatureTypeComparer(CREATURE_TYPE(Human), false)(pCard))
			return true;
	}
	return false;
}

bool CResistanceSquadCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSaviorofOllenbockCard::CSaviorofOllenbockCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Savior of Ollenbock"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(1), Life(2))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSaviorofOllenbockCard::OnSelected))
{
	// Training. Whenever this creature trains, exile up to one other target creature from the battlefield or creature card from
	// a graveyard.
	// Partial: the card is chosen as the training resolves (it isn't a target).
	AddTraining(this, &CSaviorofOllenbockCard::BeforeTraining);

	// When this creature leaves the battlefield, put the exiled cards onto the battlefield under their owners' control.
	AddLeaveTrigger(this, &CSaviorofOllenbockCard::BeforeReturn);
}

bool CSaviorofOllenbockCard::BeforeTraining(CAbilityAction* pAction)
{
	if (!DoTraining(this))
		return true;

	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		ZoneId zones[] = { ZoneId::Battlefield, ZoneId::Graveyard };
		for (int iz = 0; iz < 2; ++iz)
		{
			CZone* pZone = pPlayer->GetZoneById(zones[iz]);
			for (int i = 0; i < pZone->GetSize(); ++i)
			{
				CCard* pCard = pZone->GetAt(i);
				if (pCard == this || !pCard->GetCardType().IsCreature())
					continue;
				SelectionEntry entry;
				entry.dwContext = (DWORD)pCard;
				entry.cpAssociatedCard = pCard;
				entry.strText.Format(_T("Exile %s"), (LPCTSTR)pCard->GetCardName(TRUE));
				entries.push_back(entry);
			}
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pAction->GetController());
	return true;
}

void CSaviorofOllenbockCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() == ZoneId::Battlefield)
			ExileUntilLeaves(m_Exiled, pCard, pSelectionPlayer);
		else if (pCard->GetZoneId() == ZoneId::Graveyard)
		{
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
			if (pCard->GetZoneId() == ZoneId::Exile)
				m_Exiled.AddCard(pCard, CardPlacement::Top);
		}
	}
}

bool CSaviorofOllenbockCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTravelingMinisterCard::CTravelingMinisterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Traveling Minister"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
{
	// {T}: Target creature gets +1/+0 until end of turn. You gain 1 life. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new AnyCreatureComparer, FALSE));

	cpAbility->AddTapCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTravelingMinisterCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CTravelingMinisterCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, +1, 0);
	GainLife(this, pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CTwinbladeGeistCard::CTwinbladeGeistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Twinblade Geist"), CardType::Creature, CREATURE_TYPE2(Spirit, Warrior), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// Disturb {2}{W}
	// Not implemented: the engine can't transform a creature into an Aura (Twinblade Invocation).
}

CTwinbladeInvocationCard::CTwinbladeInvocationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Twinblade Invocation"), CardType::EnchantCreature, nID)
{
	// The back face of Twinblade Geist (only shown; Disturb isn't implemented)
	AddCardType(CardType::White, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CUnholyOfficiantCard::CUnholyOfficiantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Unholy Officiant"), CardType::Creature, CREATURE_TYPE2(Vampire, Cleric), nID,
		WHITE_MANA_TEXT, Power(1), Life(2))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// {4}{W}: Put a +1/+1 counter on this creature.
	AddSelfAbility(this, _T("4") WHITE_MANA_TEXT, _T("Put a +1/+1 counter on this creature. Activates"), &CUnholyOfficiantCard::BeforeCounter);
}

bool CUnholyOfficiantCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this);
	return true;
}

//____________________________________________________________________________
//
CVampireSlayerCard::CVampireSlayerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vampire Slayer"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Whenever this creature deals damage to a Vampire, destroy that creature.
	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVampireSlayerCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVampireSlayerCard::BeforeDestroy));
	AddAbility(cpAbility.GetPointer());
}

bool CVampireSlayerCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pToCreature, Damage damage) const
{
	if (!pToCreature || !CreatureTypeComparer(CREATURE_TYPE(Vampire), false)(pToCreature))
		return false;
	triggerContext.nValue1 = (DWORD)pToCreature;
	return true;
}

bool CVampireSlayerCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CVoiceoftheBlessedCard::CVoiceoftheBlessedCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Voice of the Blessed"), CardType::Creature, CREATURE_TYPE2(Spirit, Cleric), nID,
		WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Whenever you gain life, put a +1/+1 counter on this creature.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVoiceoftheBlessedCard::SetLifeContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVoiceoftheBlessedCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// As long as this creature has four or more +1/+1 counters on it, it has flying and vigilance.
	CreatureKeyword keywords[] = { CreatureKeyword::Flying, CreatureKeyword::Vigilance };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new CardCounterComparer<std::greater_equal<int>>(_T("+1/+1"), 4)),
				Power(+0), Life(+0), keywords[i]));
		AddAbility(cpAbility.GetPointer());
	}

	// As long as this creature has ten or more +1/+1 counters on it, it has indestructible.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new CardCounterComparer<std::greater_equal<int>>(_T("+1/+1"), 10)),
				Power(+0), Life(+0), CreatureKeyword::Null));
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Indestructible);
		AddAbility(cpAbility.GetPointer());
	}
}

bool CVoiceoftheBlessedCard::SetLifeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	const CPlayer* pPlayer, Life nFromLife, Life nToLife) const
{
	return nToLife > nFromLife;
}

bool CVoiceoftheBlessedCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this);
	return true;
}

//____________________________________________________________________________
//
CWelcomingVampireCard::CWelcomingVampireCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Welcoming Vampire"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(3))
	, m_nTurn(-1)
{
	// Whenever one or more other creatures you control with power 2 or less enter, draw a card. This ability triggers only once
	// each turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWelcomingVampireCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWelcomingVampireCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CWelcomingVampireCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (!pCreature || pCard == this || GET_INTEGER(pCreature->GetPower()) > 2)
		return false;
	if (GetGame()->GetGameTurnNumber() == m_nTurn)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CWelcomingVampireCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
#define BOAR_D_TOKEN_NAME		_T("Boar (D)")
#define BOAR_D_TOKEN_ID			55221

// Exiles a card chosen from a graveyard into "exiled" (Cemetery Prowler)
static void AddGraveyardExileRequest(CGame* pGame, CSelectionSupport& selection, CCard* pSource, CPlayer* pPlayer)
{
	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
	{
		CZone* pGraveyard = pGame->GetPlayer(ip)->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
		{
			CCard* pCard = pGraveyard->GetAt(i);
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Exile %s"), (LPCTSTR)pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		selection.AddSelectionRequest(entries, 1, 1, pSource, pPlayer);
}

// The number of other nontoken Humans pPlayer controls
static int CountOtherNontokenHumans(CCard* pSource, CPlayer* pPlayer)
{
	int n = 0;
	const CCountedCardContainer& battlefield = pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CCard* pCard = battlefield.GetAt(i);
		if (pCard != pSource && pCard->GetCardType().IsCreature() && !pCard->GetCardType().IsToken() &&
			CreatureTypeComparer(CREATURE_TYPE(Human), false)(pCard))
			++n;
	}
	return n;
}

//____________________________________________________________________________
//
CApprenticeSharpshooterCard::CApprenticeSharpshooterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Apprentice Sharpshooter"), CardType::Creature, CREATURE_TYPE2(Human, Archer), nID,
		_T("2") GREEN_MANA_TEXT, Power(1), Life(4))
{
	// Reach. Training
	GetCreatureKeyword()->AddReach(FALSE);
	AddTraining(this, &CApprenticeSharpshooterCard::BeforeTraining);
}

bool CApprenticeSharpshooterCard::BeforeTraining(CAbilityAction* pAction)
{
	DoTraining(this);
	return true;
}

//____________________________________________________________________________
//
CAscendantPackleaderCard::CAscendantPackleaderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ascendant Packleader"), CardType::Creature, CREATURE_TYPE(Wolf), nID,
		GREEN_MANA_TEXT, Power(2), Life(1))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CAscendantPackleaderCard::OnZoneChanged))
{
	// This creature enters with a +1/+1 counter on it if you control a permanent with mana value 4 or greater. (as AEther Figment)
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// Whenever you cast a spell with mana value 4 or greater, put a +1/+1 counter on this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAscendantPackleaderCard::SetSpellContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAscendantPackleaderCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

void CAscendantPackleaderCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pCard != this)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield)
		return;

	const CCountedCardContainer& battlefield = GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i) != this && battlefield.GetAt(i)->GetConvertedManaCost() >= 4)
		{
			AddPlusCounter(this);
			break;
		}
}

bool CAscendantPackleaderCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return pCard && pCard->GetConvertedManaCost() >= 4;
}

bool CAscendantPackleaderCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this);
	return true;
}

//____________________________________________________________________________
//
CAvabruckCaretakerCard::CAvabruckCaretakerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Avabruck Caretaker"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4), Power(6), Life(6), _T("Hollowhenge Huntmaster"))
	, m_DayNight(this)
{
	// Hexproof (both faces). Daybound (CDayNightSupport)
	GetCardKeyword()->AddHexproof(FALSE);

	// At the beginning of combat on your turn, put two +1/+1 counters on another target creature you control.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::BeginningOfCombatStep, &CAvabruckCaretakerCard::SetFrontContext,
		&CAvabruckCaretakerCard::BeforeTargetCounters, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();

	// Hollowhenge Huntmaster: Other permanents you control have hexproof.
	// Partial: only the creatures you control.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new NegateCardComparer(new SpecificCardComparer(this)), new BackFaceUpComparer(this)),
				Power(+0), Life(+0), CreatureKeyword::Null));
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Hexproof);
		cpAbility->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Hollowhenge Huntmaster: At the beginning of combat on your turn, put two +1/+1 counters on each creature you control.
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CAvabruckCaretakerCard::SetBackContext, &CAvabruckCaretakerCard::BeforeAllCounters);

	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

bool CAvabruckCaretakerCard::SetFrontContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return !GetOrientation()->IsSecondFaced();
}

bool CAvabruckCaretakerCard::SetBackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetOrientation()->IsSecondFaced() == TRUE;
}

bool CAvabruckCaretakerCard::BeforeTargetCounters(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 2);
	return false;
}

bool CAvabruckCaretakerCard::BeforeAllCounters(CAbilityAction* pAction)
{
	const CCountedCardContainer& battlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	CCountedCardContainer creatures;
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsCreature())
			creatures.AddCard(battlefield.GetAt(i), CardPlacement::Top);
	for (int i = 0; i < creatures.GetSize(); ++i)
		AddPlusCounter(creatures.GetAt(i), 2);
	return true;
}

CHollowhengeHuntmasterCard::CHollowhengeHuntmasterCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Hollowhenge Huntmaster"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(6), Life(6), Power(4), Life(4), _T("Avabruck Caretaker"))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCardKeyword()->AddHexproof(FALSE);
}

//____________________________________________________________________________
//
CBrambleWurmCard::CBrambleWurmCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bramble Wurm"), CardType::Creature, CREATURE_TYPE(Wurm), nID,
		_T("6") GREEN_MANA_TEXT, Power(7), Life(6))
{
	m_ThisCardFilter.AddComparer(new SpecificCardComparer(this));

	// Reach, trample
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, you gain 5 life.
	AddEnterTrigger(this, &CBrambleWurmCard::BeforeGainLife);

	// {2}{G}, Exile this card from your graveyard: You gain 5 life. (the cost as Scavenge)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") GREEN_MANA_TEXT));

	cpAbility->SetGraveyardOnly();
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_ThisCardFilter);
	cpAbility->SetAbilityText(_T("You gain 5 life. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBrambleWurmCard::BeforeGainLife));
	AddAbility(cpAbility.GetPointer());
}

bool CBrambleWurmCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 5);
	return true;
}

//____________________________________________________________________________
//
CCemeteryProwlerCard::CCemeteryProwlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cemetery Prowler"), CardType::Creature, CREATURE_TYPE(Wolf), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CCemeteryProwlerCard::OnSelected))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever this creature enters or attacks, exile a card from a graveyard.
	AddEnterTrigger(this, &CCemeteryProwlerCard::BeforeExile);
	AddSelfAttackTrigger(this, &CCemeteryProwlerCard::BeforeExile);

	// Spells you cast cost {1} less to cast for each card type they share with cards exiled with this creature. (one {1} reduction
	// for each card type)
	for (int nType = 0; nType < 6; ++nType)
	{
		counted_ptr<CConsLessManaEnchantment> cpAbility(
			::CreateObject<CConsLessManaEnchantment>(this, new ExiledCardTypeComparer(&m_Exiled, nType), _T("1")));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}
}

bool CCemeteryProwlerCard::BeforeExile(CAbilityAction* pAction)
{
	AddGraveyardExileRequest(GetGame(), m_Selection, this, pAction->GetController());
	return true;
}

void CCemeteryProwlerCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile)
			m_Exiled.AddCard(pCard, CardPlacement::Top);
	}
}

//____________________________________________________________________________
//
CCloakedCadetCard::CCloakedCadetCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cloaked Cadet"), CardType::Creature, CREATURE_TYPE2(Human, Ranger), nID,
		_T("4") GREEN_MANA_TEXT, Power(2), Life(4))
	, m_nTurn(-1)
{
	// Training
	AddTraining(this, &CCloakedCadetCard::BeforeTraining);

	// Whenever one or more +1/+1 counters are put on one or more Humans you control, draw a card. This ability triggers only once
	// each turn. (as Fathom Mage in Gatecrash)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().SetOnIncreaseOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCloakedCadetCard::SetCounterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCloakedCadetCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CCloakedCadetCard::BeforeTraining(CAbilityAction* pAction)
{
	DoTraining(this);
	return true;
}

bool CCloakedCadetCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value)
{
	if (!pFromCard || n_value <= old || _tcscmp(name, _T("+1/+1")) != 0)
		return false;
	if (!pFromCard->GetCardType().IsCreature() || !CreatureTypeComparer(CREATURE_TYPE(Human), false)(pFromCard))
		return false;
	if (GetGame()->GetGameTurnNumber() == m_nTurn)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CCloakedCadetCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CCultivatorColossusCard::CCultivatorColossusCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cultivator Colossus"), CardType::Creature, CREATURE_TYPE2(Plant, Beast), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(0), Life(0))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Cultivator Colossus's power and toughness are each equal to the number of lands you control.
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Battlefield, new CardTypeComparer(CardType::_Land, false)));
	AddAbility(cpAbility.GetPointer());

	// When this creature enters, you may put a land card from your hand onto the battlefield tapped. If you do, draw a card and
	// repeat this process.
	AddEnterTrigger(this, &CCultivatorColossusCard::BeforeLands);
}

bool CCultivatorColossusCard::BeforeLands(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int nRepeat = 0; nRepeat < 60; ++nRepeat)
	{
		CCountedCardContainer before;
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			before.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);

		ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 1, CCardFilter::GetFilter(_T("lands")), ZoneId::Battlefield, MoveType::Others);

		CCard* pLand = NULL;
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (!before.HasCard(pBattlefield->GetAt(i)) && pBattlefield->GetAt(i)->GetCardType().IsLand())
				pLand = pBattlefield->GetAt(i);
		if (!pLand)
			break;
		CCardOrientationModifier(TRUE).ApplyTo(pLand);
		DrawCards(GetGame(), pController, 1);
	}
	return true;
}

//____________________________________________________________________________
//
CDawnhartDiscipleCard::CDawnhartDiscipleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dawnhart Disciple"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Whenever another Human you control enters, this creature gets +1/+1 until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Human), false));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDawnhartDiscipleCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDawnhartDiscipleCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CDawnhartDiscipleCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this && pCard->GetCardType().IsCreature();
}

bool CDawnhartDiscipleCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +1, +1);
	return true;
}

//____________________________________________________________________________
//
CFlourishingHunterCard::CFlourishingHunterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Flourishing Hunter"), CardType::Creature, CREATURE_TYPE2(Wolf, Spirit), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(6))
{
	// When this creature enters, you gain life equal to the greatest toughness among other creatures you control.
	AddEnterTrigger(this, &CFlourishingHunterCard::BeforeGainLife);
}

bool CFlourishingHunterCard::BeforeGainLife(CAbilityAction* pAction)
{
	int nGreatest = 0;
	const CCountedCardContainer& battlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(battlefield.GetAt(i));
		if (pCreature && pCreature != this && pCreature->GetCardType().IsCreature() && GET_INTEGER(pCreature->GetToughness()) > nGreatest)
			nGreatest = GET_INTEGER(pCreature->GetToughness());
	}
	if (nGreatest > 0)
		GainLife(this, pAction->GetController(), nGreatest);
	return true;
}

//____________________________________________________________________________
//
CHamletVanguardCard::CHamletVanguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hamlet Vanguard"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") GREEN_MANA_TEXT, Power(1), Life(1))
	, m_Ward(this)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CHamletVanguardCard::OnZoneChanged))
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// This creature enters with two +1/+1 counters on it for each other nontoken Human you control. (as AEther Figment)
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
}

void CHamletVanguardCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pCard != this)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield)
		return;

	int nHumans = CountOtherNontokenHumans(this, GetController());
	if (nHumans > 0)
		AddPlusCounter(this, 2 * nHumans);
}

//____________________________________________________________________________
//
CHiveheartShamanCard::CHiveheartShamanCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hiveheart Shaman"), CardType::Creature, CREATURE_TYPE2(Human, Shaman), nID,
		_T("3") GREEN_MANA_TEXT, Power(3), Life(5))
	, m_LandFilter(_T("a basic land card that doesn't share a land type with a land you control"),
		_T("basic land cards that don't share a land type with a land you control"),
		new AndCardComparer(new CardTypeComparer(CardType::BasicLand, false), new NoSharedLandTypeComparer(this)))
{
	// Whenever this creature attacks, you may search your library for a basic land card that doesn't share a land type with a land
	// you control, put that card onto the battlefield, then shuffle.
	AddSelfAttackTrigger(this, &CHiveheartShamanCard::BeforeSearch, true);

	// {5}{G}: Create a 1/1 green Insect creature token. Put X +1/+1 counters on it, where X is the number of basic land types among
	// lands you control. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("5") GREEN_MANA_TEXT));

	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Create a 1/1 green Insect creature token with X +1/+1 counters. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHiveheartShamanCard::BeforeInsect));
	AddAbility(cpAbility.GetPointer());
}

bool CHiveheartShamanCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &m_LandFilter, FALSE);
	return true;
}

bool CHiveheartShamanCard::BeforeInsect(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CardType basicTypes[] = { CardType::Plains, CardType::Island, CardType::Swamp, CardType::Mountain, CardType::Forest };
	int nX = 0;
	const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int t = 0; t < 5; ++t)
		for (int i = 0; i < battlefield.GetSize(); ++i)
			if (battlefield.GetAt(i)->GetCardType().IsLand() && (battlefield.GetAt(i)->GetCardType() & basicTypes[t]).Any())
			{
				++nX;
				break;
			}

	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), INSECT_J_TOKEN_NAME, INSECT_J_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
	if (nX > 0)
		for (int i = 0; i < tokens.GetSize(); ++i)
			AddPlusCounter(tokens.GetAt(i), nX);
	return true;
}

//____________________________________________________________________________
//
CHookhandMarinerCard::CHookhandMarinerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Hookhand Mariner"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(4), Power(6), Life(4), _T("Riphook Raider"))
	, m_BlockerFilter(_T("a creature with power 3 or greater"), _T("creatures with power 3 or greater"),
		new OrCardComparer(new CreaturePowerComparer<std::greater_equal<int>>(3), new NegateCardComparer(new BackFaceUpComparer(this))))
	, m_DayNight(this)
{
	// Daybound (CDayNightSupport)
	// Riphook Raider: This creature can't be blocked by creatures with power 2 or less. (any creature can block the front face)
	GetCreatureKeyword()->AddUnblockable(FALSE, &m_BlockerFilter);

	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

CRiphookRaiderCard::CRiphookRaiderCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Riphook Raider"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(6), Life(4), Power(4), Life(4), _T("Hookhand Mariner"))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CHowlpackPiperCard::CHowlpackPiperCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Howlpack Piper"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("3") GREEN_MANA_TEXT, Power(2), Life(2), Power(4), Life(4), _T("Wildsong Howler"))
	, m_DayNight(this)
{
	// This spell can't be countered.
	GetCardKeyword()->AddCantBeCountered(FALSE);

	// {1}{G}, {T}: You may put a creature card from your hand onto the battlefield. If it's a Wolf or Werewolf, untap this creature.
	// Activate only as a sorcery.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") GREEN_MANA_TEXT));

		cpAbility->AddTapCost();
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetAbilityText(_T("You may put a creature card from your hand onto the battlefield. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHowlpackPiperCard::BeforePutCreature));
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		AddAbility(cpAbility.GetPointer());
	}

	// Wildsong Howler: Whenever this creature enters or transforms into Wildsong Howler, look at the top six cards of your library.
	// You may reveal a creature card from among them and put it into your hand. Put the rest on the bottom of your library in a
	// random order. (partial: in the order you choose)
	AddEnterIfTrigger(this, &CHowlpackPiperCard::SetEnterContext, &CHowlpackPiperCard::BeforeLook);
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetTriggerIndex(TRANSFORM_TRIGGER_ID);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
		cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHowlpackPiperCard::SetTransformContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHowlpackPiperCard::BeforeLook));
		AddAbility(cpAbility.GetPointer());
	}

	// Daybound (CDayNightSupport)
	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

bool CHowlpackPiperCard::BeforePutCreature(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	CCountedCardContainer before;
	for (int i = 0; i < pHand->GetSize(); ++i)
		before.AddCard(pHand->GetAt(i), CardPlacement::Top);

	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 1, CCardFilter::GetFilter(_T("creatures")), ZoneId::Battlefield, MoveType::Others);

	for (int i = 0; i < before.GetSize(); ++i)
	{
		CCard* pCard = before.GetAt(i);
		if (pCard->GetZoneId() == ZoneId::Battlefield && CreatureTypeComparer(CREATURE_TYPE2(Wolf, Werewolf), false)(pCard))
		{
			if (GetZoneId() == ZoneId::Battlefield)
				CCardOrientationModifier(FALSE).ApplyTo(this);
			break;
		}
	}
	return true;
}

bool CHowlpackPiperCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetOrientation()->IsSecondFaced() == TRUE;
}

bool CHowlpackPiperCard::SetTransformContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	// Transformed into Wildsong Howler (the back face)
	return GetZoneId() == ZoneId::Battlefield && GetOrientation()->IsSecondFaced();
}

bool CHowlpackPiperCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 6, 0, 1, CCardFilter::GetFilter(_T("creatures")));
	return true;
}

CWildsongHowlerCard::CWildsongHowlerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Wildsong Howler"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(4), Life(4), Power(2), Life(2), _T("Howlpack Piper"))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CInfestationExpertCard::CInfestationExpertCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Infestation Expert"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("4") GREEN_MANA_TEXT, Power(3), Life(4), Power(4), Life(5), _T("Infested Werewolf"))
	, m_DayNight(this)
{
	// Whenever this creature enters or attacks, create a 1/1 green Insect creature token. (Infested Werewolf: two tokens)
	// Daybound (CDayNightSupport)
	AddEnterTrigger(this, &CInfestationExpertCard::BeforeInsects);
	AddSelfAttackTrigger(this, &CInfestationExpertCard::BeforeInsects);

	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

bool CInfestationExpertCard::BeforeInsects(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), INSECT_J_TOKEN_NAME, INSECT_J_TOKEN_ID, GetOrientation()->IsSecondFaced() ? 2 : 1);
	return true;
}

CInfestedWerewolfCard::CInfestedWerewolfCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Infested Werewolf"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(4), Life(5), Power(3), Life(4), _T("Infestation Expert"))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CMoldgrafMillipedeCard::CMoldgrafMillipedeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Moldgraf Millipede"), CardType::Creature, CREATURE_TYPE2(Insect, Horror), nID,
		_T("4") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, mill three cards, then put a +1/+1 counter on this creature for each creature card in your
	// graveyard.
	AddEnterTrigger(this, &CMoldgrafMillipedeCard::BeforeMill);
}

bool CMoldgrafMillipedeCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	Mill(pController, 3);
	int n = CountCreatureCardsInGraveyard(pController);
	if (n > 0 && GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, n);
	return true;
}

//____________________________________________________________________________
//
COakshadeStalkerCard::COakshadeStalkerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Oakshade Stalker"), CardType::Creature, CREATURE_TYPE3(Human, Ranger, Werewolf), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3), Power(6), Life(3), _T("Moonlit Ambusher"))
	, m_DayNight(this)
{
	// You may cast this spell as though it had flash if you pay {2} more to cast it. (a second spell at instant speed that puts
	// the card onto the battlefield, as Ghalta)
	// Partial: that spell is cast as an instant.
	counted_ptr<CGenericSpell> cpSpell(
		::CreateObject<CGenericSpell>(this, AbilityType::Instant, _T("4") GREEN_MANA_TEXT));
	cpSpell->SetToZoneIfSuccess(ZoneId::Battlefield, TRUE);
	cpSpell->SetAbilityText(_T("Flash for {2} more. Casts"));
	cpSpell->SetMainSpell(FALSE);
	AddSpell(cpSpell.GetPointer());

	// Daybound (CDayNightSupport)
	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human, SingleCreatureType::Ranger);
}

CMoonlitAmbusherCard::CMoonlitAmbusherCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Moonlit Ambusher"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(6), Life(3), Power(3), Life(3), _T("Oakshade Stalker"))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CPacksongPupCard::CPacksongPupCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Packsong Pup"), CardType::Creature, CREATURE_TYPE(Wolf), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// At the beginning of combat on your turn, if you control another Wolf or Werewolf, put a +1/+1 counter on this creature.
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CPacksongPupCard::SetCombatContext, &CPacksongPupCard::BeforeCounter);

	// When this creature dies, you gain life equal to its power.
	AddDiesTrigger(this, &CPacksongPupCard::BeforeGainLife);
}

bool CPacksongPupCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	const CCountedCardContainer& battlefield = GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CCard* pCard = battlefield.GetAt(i);
		if (pCard != this && pCard->GetCardType().IsCreature() && CreatureTypeComparer(CREATURE_TYPE2(Wolf, Werewolf), false)(pCard))
			return true;
	}
	return false;
}

bool CPacksongPupCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this);
	return true;
}

bool CPacksongPupCard::BeforeGainLife(CAbilityAction* pAction)
{
	int nPower = GET_INTEGER(GetLastKnownPower());
	if (nPower > 0)
		GainLife(this, pAction->GetController(), nPower);
	return true;
}

//____________________________________________________________________________
//
CReclusiveTaxidermistCard::CReclusiveTaxidermistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Reclusive Taxidermist"), CardType::Creature, CREATURE_TYPE2(Human, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(2))
{
	// This creature gets +3/+2 as long as there are four or more creature cards in your graveyard.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new CreatureCardsInGraveyardComparer(this, 4)),
			Power(+3), Life(+2), CreatureKeyword::Null));
	AddAbility(cpAbility.GetPointer());

	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);
}

//____________________________________________________________________________
//
CRuralRecruitCard::CRuralRecruitCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rural Recruit"), CardType::Creature, CREATURE_TYPE2(Human, Peasant), nID,
		_T("3") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// Training
	AddTraining(this, &CRuralRecruitCard::BeforeTraining);

	// When this creature enters, create a 3/1 green Boar creature token.
	AddEnterTrigger(this, &CRuralRecruitCard::BeforeBoar);
}

bool CRuralRecruitCard::BeforeTraining(CAbilityAction* pAction)
{
	DoTraining(this);
	return true;
}

bool CRuralRecruitCard::BeforeBoar(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), BOAR_D_TOKEN_NAME, BOAR_D_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CSawbladeSlingerCard::CSawbladeSlingerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sawblade Slinger"), CardType::Creature, CREATURE_TYPE2(Human, Archer), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(3))
{
	// When this creature enters, choose up to one - Destroy target artifact an opponent controls; or this creature fights target
	// Zombie an opponent controls. (one target: an artifact is destroyed, a Zombie is fought)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSawbladeSlingerCard::BeforeMode, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new OrCardComparer(new CardTypeComparer(CardType::Artifact, false),
		new AndCardComparer(new AnyCreatureComparer, new CreatureTypeComparer(CREATURE_TYPE(Zombie), false))));
	pTargeting->SetIncludeNonControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CSawbladeSlingerCard::BeforeMode(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (pCard->GetCardType().IsArtifact())
		DestroyPermanent(pCard, pAction->GetController());
	else if (GetZoneId() == ZoneId::Battlefield)
		Fight(this, pCard);
	return false;
}

//____________________________________________________________________________
//
CSporebackWolfCard::CSporebackWolfCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sporeback Wolf"), CardType::Creature, CREATURE_TYPE(Wolf), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_DuringYourTurn(this)
{
	// During your turn, this creature gets +0/+2.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this, new SpecificCardComparer(this), Power(+0), Life(+2), CreatureKeyword::Null));
	AddAbility(cpAbility.GetPointer());
	m_DuringYourTurn.Add(cpAbility.GetPointer());
	m_DuringYourTurn.AddTurnTriggers();
}

//____________________________________________________________________________
//
CSporeCrawlerCard::CSporeCrawlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spore Crawler"), CardType::Creature, CREATURE_TYPE(Fungus), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(2))
{
	// When this creature dies, draw a card.
	AddDiesTrigger(this, &CSporeCrawlerCard::BeforeDraw);
}

bool CSporeCrawlerCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CToxicScorpionCard::CToxicScorpionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Toxic Scorpion"), CardType::Creature, CREATURE_TYPE(Scorpion), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// When this creature enters, another target creature you control gains deathtouch until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CToxicScorpionCard::BeforeDeathtouch, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CToxicScorpionCard::BeforeDeathtouch(CAbilityAction* pAction)
{
	GainCardKeyword(pAction->GetAssociatedCard(), CardKeyword::Deathtouch);
	return false;
}

//____________________________________________________________________________
//
CUlvenwaldOddityCard::CUlvenwaldOddityCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Ulvenwald Oddity"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4), Power(8), Life(8), _T("Ulvenwald Behemoth"))
{
	// Trample, haste (both faces)
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// {5}{G}{G}: Transform this creature.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT));

		cpAbility->SetAbilityText(_T("Transform this creature. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUlvenwaldOddityCard::BeforeTransform));
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		AddAbility(cpAbility.GetPointer());
	}

	// Ulvenwald Behemoth: Other creatures you control get +1/+1 and have trample and haste.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new NegateCardComparer(new SpecificCardComparer(this)), new BackFaceUpComparer(this)),
				Power(+1), Life(+1), CreatureKeyword::Trample | CreatureKeyword::Haste));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	SetSecondFaceTypes(this, SingleCreatureType::Horror, SingleCreatureType::Null);
}

bool CUlvenwaldOddityCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		CFaceTransformModifier().ApplyTo(this);
	return true;
}

CUlvenwaldBehemothCard::CUlvenwaldBehemothCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Ulvenwald Behemoth"), CardType::Creature, CREATURE_TYPE2(Beast, Horror), nID,
		_T(""), Power(8), Life(8), Power(4), Life(4), _T("Ulvenwald Oddity"))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
}

//____________________________________________________________________________
//
CWeaverofBlossomsCard::CWeaverofBlossomsCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Weaver of Blossoms"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3), Power(3), Life(4), _T("Blossom-Clad Werewolf"))
	, m_DayNight(this)
{
	// {T}: Add one mana of any color. (Blossom-Clad Werewolf: {T}: Add two mana of any one color.)
	LPCTSTR manas[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int nFace = 0; nFace < 2; ++nFace)
		for (int i = 0; i < 5; ++i)
		{
			CString strMana = manas[i];
			if (nFace)
				strMana += manas[i];
			counted_ptr<CManaProductionAbility> cpAbility(
				::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, (LPCTSTR)strMana));
			cpAbility->AddTapCost();
			AddFaceTrait(cpAbility.GetPointer(), this, nFace ? SecondFaceCallback(this) : FirstFaceCallback(this));
			AddAbility(cpAbility.GetPointer());
		}

	// Daybound (CDayNightSupport)
	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

CBlossomCladWerewolfCard::CBlossomCladWerewolfCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Blossom-Clad Werewolf"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(3), Life(4), Power(2), Life(3), _T("Weaver of Blossoms"))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CWolfkinOutcastCard::CWolfkinOutcastCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Wolfkin Outcast"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("5") GREEN_MANA_TEXT, Power(5), Life(4), Power(6), Life(5), _T("Wedding Crasher"))
	, m_DayNight(this)
{
	// This spell costs {2} less to cast if you control a Wolf or Werewolf. (as Academy Journeymage)
	AddPlayableIf(this, GetSpells().GetAt(0), &CWolfkinOutcastCard::CanPayFull);
	{
		counted_ptr<CSpell> cpSpell(
			::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), _T("3") GREEN_MANA_TEXT, TRUE));
		cpSpell->SetMainSpell(FALSE);
		AddPlayableIf(this, cpSpell.GetPointer(), &CWolfkinOutcastCard::CanPayReduced);
		AddSpell(cpSpell.GetPointer());
	}

	// Wedding Crasher: Whenever this creature or another Wolf or Werewolf you control dies, draw a card.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE2(Wolf, Werewolf), false));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWolfkinOutcastCard::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWolfkinOutcastCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// Daybound (CDayNightSupport)
	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

BOOL CWolfkinOutcastCard::CanPayFull(BOOL bIncludeTricks)
{
	return !ControlsType(GetController(), CREATURE_TYPE2(Wolf, Werewolf));
}

BOOL CWolfkinOutcastCard::CanPayReduced(BOOL bIncludeTricks)
{
	return ControlsType(GetController(), CREATURE_TYPE2(Wolf, Werewolf));
}

bool CWolfkinOutcastCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	// Wedding Crasher only (for this creature itself, the face it had on the battlefield)
	if (!pCard->GetCardType().IsCreature())
		return false;
	return GetOrientation()->IsSecondFaced() == TRUE;
}

bool CWolfkinOutcastCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

CWeddingCrasherCard::CWeddingCrasherCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Wedding Crasher"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(6), Life(5), Power(5), Life(4), _T("Wolfkin Outcast"))
{
	AddCardType(CardType::Green, CardType::_ColorMask);
}

//____________________________________________________________________________
//
#define WOLF_N_TOKEN_NAME				_T("Wolf (N)")
#define WOLF_N_TOKEN_ID					55222
#define DRAGON_ILLUSION_A_TOKEN_NAME	_T("Dragon Illusion (A)")
#define DRAGON_ILLUSION_A_TOKEN_ID		55223

// The attacking creatures pPlayer controls
static void GetAttackingCreatures(CPlayer* pPlayer, CCountedCardContainer& attackers)
{
	const CCountedCardContainer& battlefield = pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(battlefield.GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature() && pCreature->IsAttacking())
			attackers.AddCard(pCreature, CardPlacement::Top);
	}
}

// "<cost>: This creature deals N damage to any target" (the callback does the effect and returns false)
template <class T>
static CActivatedAbility<CTargetSpell>* AddAnyTargetAbility(T* pCard, LPCTSTR strCost, BOOL bTap, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(pCard, strCost, NewCreatureOrPlaneswalkerComparer(), TRUE));

	if (bTap)
		cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

//____________________________________________________________________________
//
CAlluringSuitorCard::CAlluringSuitorCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Alluring Suitor"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3), Power(3), Life(3), _T("Deadly Dancer"))
	, m_nTurn(-1)
{
	// When you attack with exactly two creatures, transform this creature. (one trigger per combat; the attackers are counted as
	// it resolves)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
							   CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAlluringSuitorCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAlluringSuitorCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}

	// Deadly Dancer: Trample
	SetSecondFaceKeywords(this, CreatureKeyword::Trample);

	// Deadly Dancer: When this creature transforms into Deadly Dancer, add {R}{R}. Until end of turn, you don't lose this mana as
	// steps and phases end.
	// Partial: the mana is lost as steps and phases end.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetTriggerIndex(TRANSFORM_TRIGGER_ID);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
		cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAlluringSuitorCard::SetTransformContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAlluringSuitorCard::BeforeMana));
		AddAbility(cpAbility.GetPointer());
	}

	// Deadly Dancer: {R}{R}: This creature and another target creature each get +1/+0 until end of turn.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, RED_MANA_TEXT RED_MANA_TEXT,
				new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))), FALSE));

		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAlluringSuitorCard::BeforePump));
		AddFaceTrait(cpAbility.GetPointer(), this, SecondFaceCallback(this));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CAlluringSuitorCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const
{
	if (GetOrientation()->IsSecondFaced() || GetGame()->GetGameTurnNumber() == m_nTurn)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CAlluringSuitorCard::BeforeTransform(CAbilityAction* pAction)
{
	CCountedCardContainer attackers;
	GetAttackingCreatures(pAction->GetController(), attackers);
	if (attackers.GetSize() == 2 && GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		CFaceTransformModifier().ApplyTo(this);
	return true;
}

bool CAlluringSuitorCard::SetTransformContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	return GetZoneId() == ZoneId::Battlefield && GetOrientation()->IsSecondFaced();
}

bool CAlluringSuitorCard::BeforeMana(CAbilityAction* pAction)
{
	CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(RED_MANA_TEXT RED_MANA_TEXT)).ApplyTo(pAction->GetController());
	return true;
}

bool CAlluringSuitorCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +1, 0);
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, +1, 0);
	return false;
}

CDeadlyDancerCard::CDeadlyDancerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Deadly Dancer"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T(""), Power(3), Life(3), Power(2), Life(3), _T("Alluring Suitor"))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
}

//____________________________________________________________________________
//
CBallistaWatcherCard::CBallistaWatcherCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Ballista Watcher"), CardType::Creature, CREATURE_TYPE3(Human, Soldier, Werewolf), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(3), Power(5), Life(5), _T("Ballista Wielder"))
	, m_DayNight(this)
{
	// {2}{R}, {T}: This creature deals 1 damage to any target.
	AddFaceTrait(AddAnyTargetAbility(this, _T("2") RED_MANA_TEXT, TRUE, &CBallistaWatcherCard::BeforeDamage), this, FirstFaceCallback(this));

	// Ballista Wielder: {2}{R}: This creature deals 1 damage to any target. A creature dealt damage this way can't block this turn.
	AddFaceTrait(AddAnyTargetAbility(this, _T("2") RED_MANA_TEXT, FALSE, &CBallistaWatcherCard::BeforeDamageCantBlock), this, SecondFaceCallback(this));

	// Daybound (CDayNightSupport)
	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human, SingleCreatureType::Soldier);
}

bool CBallistaWatcherCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 1);
	return false;
}

bool CBallistaWatcherCard::BeforeDamageCantBlock(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 1);
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pAction->GetAssociatedPlayer() && pCard && pCard->GetZoneId() == ZoneId::Battlefield && pCard->GetCardType().IsCreature())
		PumpCreature(pCard, 0, 0, CreatureKeyword::CantBlock);
	return false;
}

CBallistaWielderCard::CBallistaWielderCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Ballista Wielder"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(5), Life(5), Power(4), Life(3), _T("Ballista Watcher"))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CBelligerentGuestCard::CBelligerentGuestCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Belligerent Guest"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(2))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever this creature deals combat damage to a player, create a Blood token.
	AddCombatDamagePlayerTrigger(this, &CBelligerentGuestCard::BeforeBlood);
}

bool CBelligerentGuestCard::BeforeBlood(CAbilityAction* pAction)
{
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBloodHypnotistCard::CBloodHypnotistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blood Hypnotist"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(3))
	, m_nTurn(-1)
{
	// This creature can't block.
	GetCreatureKeyword()->AddCantBlock(FALSE);

	// Whenever you sacrifice one or more Blood tokens, target creature can't block this turn. This ability triggers only once each
	// turn.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Blood, false));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBloodHypnotistCard::SetSacrificeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBloodHypnotistCard::BeforeCantBlock));
	AddAbility(cpAbility.GetPointer());
}

bool CBloodHypnotistCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Sacrifice || !pCard->GetCardType().IsToken())
		return false;
	if (GetGame()->GetGameTurnNumber() == m_nTurn)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CBloodHypnotistCard::BeforeCantBlock(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 0, 0, CreatureKeyword::CantBlock);
	return false;
}

//____________________________________________________________________________
//
CBloodPetalCelebrantCard::CBloodPetalCelebrantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blood Petal Celebrant"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1))
{
	// This creature has first strike as long as it's attacking.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new AttackingCreatureComparer),
			Power(+0), Life(+0), CreatureKeyword::FirstStrike));
	AddAbility(cpAbility.GetPointer());

	// When this creature dies, create a Blood token.
	AddDiesTrigger(this, &CBloodPetalCelebrantCard::BeforeBlood);
}

bool CBloodPetalCelebrantCard::BeforeBlood(CAbilityAction* pAction)
{
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CCemeteryGatekeeperCard::CCemeteryGatekeeperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cemetery Gatekeeper"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CCemeteryGatekeeperCard::OnSelected))
	, m_pExiled(NULL)
{
	// First strike
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// When this creature enters, exile a card from a graveyard. (as Cemetery Protector)
	AddEnterTrigger(this, &CCemeteryGatekeeperCard::BeforeExile);

	// Whenever a player plays a land or casts a spell, if it shares a card type with the exiled card, this creature deals 2 damage to
	// that player. (a land played: a land that enters from its owner's hand)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCemeteryGatekeeperCard::SetSpellContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCemeteryGatekeeperCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Hand, ZoneId::Battlefield));

		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("lands")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCemeteryGatekeeperCard::SetLandContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCemeteryGatekeeperCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CCemeteryGatekeeperCard::BeforeExile(CAbilityAction* pAction)
{
	m_pExiled = NULL;
	AddGraveyardExileRequest(GetGame(), m_Selection, this, pAction->GetController());
	return true;
}

void CCemeteryGatekeeperCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile)
			m_pExiled = pCard;
	}
}

bool CCemeteryGatekeeperCard::SharesType(const CCard* pCard) const
{
	return pCard && m_pExiled && m_pExiled->GetZoneId() == ZoneId::Exile && (GetMainCardTypes(pCard) & GetMainCardTypes(m_pExiled)) != 0;
}

bool CCemeteryGatekeeperCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (!SharesType(pCard))
		return false;
	triggerContext.nValue1 = (DWORD)pCard->GetController();
	return true;
}

bool CCemeteryGatekeeperCard::SetLandContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!SharesType(pCard))
		return false;
	triggerContext.nValue1 = (DWORD)pCard->GetController();
	return true;
}

bool CCemeteryGatekeeperCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)GetTriggerValue1(pAction);
	if (pPlayer)
		DealDamageToPlayer(this, pPlayer, 2);
	return true;
}

//____________________________________________________________________________
//
CCreepyPuppeteerCard::CCreepyPuppeteerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Creepy Puppeteer"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("3") RED_MANA_TEXT, Power(4), Life(3))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever this creature attacks, if you attacked with exactly one other creature this combat, you may have that creature's
	// base power and toughness become 4/3 until end of turn. (the attackers are counted as it resolves)
	AddSelfAttackTrigger(this, &CCreepyPuppeteerCard::BeforeChange, true);
}

bool CCreepyPuppeteerCard::BeforeChange(CAbilityAction* pAction)
{
	CCountedCardContainer attackers;
	GetAttackingCreatures(pAction->GetController(), attackers);
	attackers.RemoveCard(this);
	if (attackers.GetSize() == 1)
		SetBasePowerToughness(attackers.GetAt(0), 4, 3, TRUE);
	return true;
}

//____________________________________________________________________________
//
CDaybreakCombatantsCard::CDaybreakCombatantsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Daybreak Combatants"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(2))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// When this creature enters, target creature gets +2/+0 until end of turn.
	AddEnterTargetTrigger(this, &CDaybreakCombatantsCard::BeforePump, false, Characteristic::Positive);
}

bool CDaybreakCombatantsCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, +2, 0);
	return false;
}

//____________________________________________________________________________
//
CDominatingVampireCard::CDominatingVampireCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dominating Vampire"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("1") RED_MANA_TEXT RED_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, gain control of target creature with mana value less than or equal to the number of Vampires you
	// control until end of turn. Untap that creature. It gains haste until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CDominatingVampireCard::BeforeControl, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new ManaValueAtMostVampiresComparer(this));
}

bool CDominatingVampireCard::BeforeControl(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		GainControlUntilEndOfTurn(this, pCard);
	return false;
}

//____________________________________________________________________________
//
CFalkenrathCelebrantsCard::CFalkenrathCelebrantsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Falkenrath Celebrants"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("4") RED_MANA_TEXT, Power(4), Life(4))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// When this creature enters, create two Blood tokens.
	AddEnterTrigger(this, &CFalkenrathCelebrantsCard::BeforeBlood);
}

bool CFalkenrathCelebrantsCard::BeforeBlood(CAbilityAction* pAction)
{
	CreateBlood(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CFearfulVillagerCard::CFearfulVillagerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Fearful Villager"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3), Power(4), Life(3), _T("Fearsome Werewolf"))
	, m_DayNight(this)
{
	// Menace (both faces). Daybound (CDayNightSupport)
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

CFearsomeWerewolfCard::CFearsomeWerewolfCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Fearsome Werewolf"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(4), Life(3), Power(2), Life(3), _T("Fearful Villager"))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
}

//____________________________________________________________________________
//
CFrenziedDevilsCard::CFrenziedDevilsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Frenzied Devils"), CardType::Creature, CREATURE_TYPE(Devil), nID,
		_T("4") RED_MANA_TEXT, Power(3), Life(3))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever you cast a noncreature spell, this creature gets +2/+2 until end of turn.
	AddNoncreatureCastTrigger(this, &CFrenziedDevilsCard::BeforePump);
}

bool CFrenziedDevilsCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +2, +2);
	return true;
}

//____________________________________________________________________________
//
CHungryRidgewolfCard::CHungryRidgewolfCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hungry Ridgewolf"), CardType::Creature, CREATURE_TYPE(Wolf), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// As long as you control another Wolf or Werewolf, this creature gets +1/+0 and has trample.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new ControlsOtherWolfComparer(this)),
			Power(+1), Life(+0), CreatureKeyword::Trample));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CIllTemperedLonerCard::CIllTemperedLonerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Ill-Tempered Loner"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(3), Life(3), Power(4), Life(4), _T("Howlpack Avenger"))
	, m_nDamage(0)
	, m_DayNight(this)
{
	// Whenever this creature is dealt damage, it deals that much damage to any target. (Howlpack Avenger: whenever a permanent you
	// control is dealt damage)
	// Partial: Howlpack Avenger only sees the damage dealt to creatures you control.
	CTargeting* pTargeting = AddEnrageTargetTrigger(this, &CIllTemperedLonerCard::SetDamageContext, &CIllTemperedLonerCard::BeforeDamage,
		Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	pTargeting->SetIncludePlayers(TRUE);

	// {1}{R}: This creature gets +2/+0 until end of turn. (both faces)
	AddPumpAbility(this, _T("1") RED_MANA_TEXT, _T("This creature gets +2/+0 until end of turn. Activates"), &CIllTemperedLonerCard::BeforePump);

	// Daybound (CDayNightSupport)
	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

bool CIllTemperedLonerCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const
{
	if (!pToCreature)
		return false;
	if (GetOrientation()->IsSecondFaced())
	{
		if (pToCreature->GetController() != GetController())
			return false;
	}
	else if (pToCreature != this)
		return false;
	m_nDamage = -(int)damage.m_nLifeDelta;
	return m_nDamage > 0;
}

bool CIllTemperedLonerCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, m_nDamage);
	return false;
}

bool CIllTemperedLonerCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +2, 0);
	return true;
}

CHowlpackAvengerCard::CHowlpackAvengerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Howlpack Avenger"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(4), Life(4), Power(3), Life(3), _T("Ill-Tempered Loner"))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CKessigFlamebreatherCard::CKessigFlamebreatherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kessig Flamebreather"), CardType::Creature, CREATURE_TYPE2(Human, Shaman), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(3))
{
	// Whenever you cast a noncreature spell, this creature deals 1 damage to each opponent.
	AddNoncreatureCastTrigger(this, &CKessigFlamebreatherCard::BeforeDamage);
}

bool CKessigFlamebreatherCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CKessigWolfriderCard::CKessigWolfriderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kessig Wolfrider"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		RED_MANA_TEXT, Power(1), Life(2))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// {2}{R}, {T}, Exile three cards from your graveyard: Create a 3/2 red Wolf creature token.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") RED_MANA_TEXT));

	cpAbility->AddTapCost();
	cpAbility->GetCost().AddExileGraveyardCardCost(3, CCardFilter::GetFilter(_T("cards")));
	cpAbility->SetAbilityText(_T("Create a 3/2 red Wolf creature token. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKessigWolfriderCard::BeforeWolf));
	AddAbility(cpAbility.GetPointer());
}

bool CKessigWolfriderCard::BeforeWolf(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), WOLF_N_TOKEN_NAME, WOLF_N_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CLambholtRaconteurCard::CLambholtRaconteurCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Lambholt Raconteur"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("3") RED_MANA_TEXT, Power(2), Life(4), Power(4), Life(4), _T("Lambholt Ravager"))
	, m_DayNight(this)
{
	// Whenever you cast a noncreature spell, this creature deals 1 damage to each opponent. (Lambholt Ravager: 2 damage)
	// Daybound (CDayNightSupport)
	AddNoncreatureCastTrigger(this, &CLambholtRaconteurCard::BeforeDamage);

	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

bool CLambholtRaconteurCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), GetOrientation()->IsSecondFaced() ? 2 : 1);
	return true;
}

CLambholtRavagerCard::CLambholtRavagerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Lambholt Ravager"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(4), Life(4), Power(2), Life(4), _T("Lambholt Raconteur"))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CLightningWolfCard::CLightningWolfCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lightning Wolf"), CardType::Creature, CREATURE_TYPE(Wolf), nID,
		_T("3") RED_MANA_TEXT, Power(4), Life(3))
{
	// {1}{R}: This creature gains first strike until end of turn. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") RED_MANA_TEXT));

	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("This creature gains first strike until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLightningWolfCard::BeforeFirstStrike));
	AddAbility(cpAbility.GetPointer());
}

bool CLightningWolfCard::BeforeFirstStrike(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 0, 0, CreatureKeyword::FirstStrike);
	return true;
}

//____________________________________________________________________________
//
CManaformHellkiteCard::CManaformHellkiteCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Manaform Hellkite"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
{
	// Whenever you cast a noncreature spell, create an X/X red Dragon Illusion creature token with flying and haste, where X is the
	// amount of mana spent to cast that spell. Exile that token at the beginning of the next end step.
	// Partial: X is the mana value of the spell.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("non-creatures")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CManaformHellkiteCard::SetSpellContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CManaformHellkiteCard::BeforeDragon));
	AddAbility(cpAbility.GetPointer());
}

bool CManaformHellkiteCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	triggerContext.nValue1 = (DWORD)(pCard ? pCard->GetConvertedManaCost() : 0);
	return true;
}

bool CManaformHellkiteCard::BeforeDragon(CAbilityAction* pAction)
{
	int nX = GetTriggerValue1(pAction);
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), DRAGON_ILLUSION_A_TOKEN_NAME, DRAGON_ILLUSION_A_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
	for (int i = 0; i < tokens.GetSize(); ++i)
		SetBasePowerToughness(tokens.GetAt(i), nX, nX, FALSE);
	if (tokens.GetSize() > 0)
		CContainerEffectModifier(GetGame(), _T("End Step Exile Effect"), 61061, &tokens).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
COliviasAttendantsCard::COliviasAttendantsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Olivia's Attendants"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(6), Life(6))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever this creature deals damage, create that many Blood tokens. (damage to a player or a creature)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
							   CWhenSelfDamageDealt::PlayerEventCallback, &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &COliviasAttendantsCard::SetPlayerDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COliviasAttendantsCard::BeforeBlood));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
							   CWhenSelfDamageDealt::CreatureEventCallback, &CWhenSelfDamageDealt::SetCreatureEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &COliviasAttendantsCard::SetCreatureDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COliviasAttendantsCard::BeforeBlood));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}{R}: This creature deals 1 damage to any target.
	AddAnyTargetAbility(this, _T("2") RED_MANA_TEXT, FALSE, &COliviasAttendantsCard::BeforeDamage);
}

bool COliviasAttendantsCard::SetPlayerDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	triggerContext.nValue1 = (DWORD)(-(int)damage.m_nLifeDelta);
	return (int)triggerContext.nValue1 > 0;
}

bool COliviasAttendantsCard::SetCreatureDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, Damage damage) const
{
	triggerContext.nValue1 = (DWORD)(-(int)damage.m_nLifeDelta);
	return (int)triggerContext.nValue1 > 0;
}

bool COliviasAttendantsCard::BeforeBlood(CAbilityAction* pAction)
{
	int n = GetTriggerValue1(pAction);
	if (n > 0)
		CreateBlood(GetGame(), pAction->GetController(), n);
	return true;
}

bool COliviasAttendantsCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 1);
	return false;
}

//____________________________________________________________________________
//
CPyreSpawnCard::CPyreSpawnCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pyre Spawn"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(6), Life(4))
{
	// When this creature dies, it deals 3 damage to any target.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CPyreSpawnCard::BeforeDamage, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	pTargeting->SetIncludePlayers(TRUE);
}

bool CPyreSpawnCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 3);
	return false;
}

//____________________________________________________________________________
//
CRuneboundWolfCard::CRuneboundWolfCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Runebound Wolf"), CardType::Creature, CREATURE_TYPE(Wolf), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// {3}{R}, {T}: This creature deals damage equal to the number of Wolves and Werewolves you control to target opponent.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("3") RED_MANA_TEXT, new FalseCardComparer, TRUE));

	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRuneboundWolfCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CRuneboundWolfCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;
	int n = 0;
	const CCountedCardContainer& battlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsCreature() && CreatureTypeComparer(CREATURE_TYPE2(Wolf, Werewolf), false)(battlefield.GetAt(i)))
			++n;
	if (n > 0)
		DealDamageToPlayer(this, pPlayer, n);
	return false;
}

//____________________________________________________________________________
//
CVolatileArsonistCard::CVolatileArsonistCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Volatile Arsonist"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4), Power(5), Life(5), _T("Dire-Strain Anarchist"))
	, m_DayNight(this)
{
	// Menace, haste (both faces)
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever this creature attacks, it deals 1 damage to each of up to one target creature, up to one target player, and/or up to
	// one target planeswalker. (Dire-Strain Anarchist: 2 damage)
	// Partial: up to one target creature or planeswalker (not one of each) and up to one target player, in two triggers.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CVolatileArsonistCard::BeforeDamagePermanent, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	pTargeting->SetSubjectCount(0, 1);

	pTargeting = AddSelfAttackTargetTrigger(this, &CVolatileArsonistCard::BeforeDamagePlayer, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	pTargeting->SetIncludePlayers(TRUE);
	pTargeting->SetSubjectCount(0, 1);

	// Daybound (CDayNightSupport)
	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

bool CVolatileArsonistCard::BeforeDamagePermanent(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreatureOrPlaneswalker(this, pCard, GetOrientation()->IsSecondFaced() ? 2 : 1);
	return false;
}

bool CVolatileArsonistCard::BeforeDamagePlayer(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		DealDamageToPlayer(this, pPlayer, GetOrientation()->IsSecondFaced() ? 2 : 1);
	return false;
}

CDireStrainAnarchistCard::CDireStrainAnarchistCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Dire-Strain Anarchist"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(5), Life(5), Power(4), Life(4), _T("Volatile Arsonist"))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
}

//____________________________________________________________________________
//
CVoldarenEpicureCard::CVoldarenEpicureCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Voldaren Epicure"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		RED_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, it deals 1 damage to each opponent. Create a Blood token.
	AddEnterTrigger(this, &CVoldarenEpicureCard::BeforeDamage);
}

bool CVoldarenEpicureCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 1);
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CWearyPrisonerCard::CWearyPrisonerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Weary Prisoner"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("3") RED_MANA_TEXT, Power(2), Life(6), Power(6), Life(6), _T("Wrathful Jailbreaker"))
	, m_DayNight(this)
{
	// Defender. Daybound (CDayNightSupport)
	GetCreatureKeyword()->AddDefender(FALSE);

	// Wrathful Jailbreaker: This creature attacks each combat if able. (and it loses defender)
	SetSecondFaceKeywords(this, CreatureKeyword::MustAttackEachCombat, CreatureKeyword::Defender);
	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

CWrathfulJailbreakerCard::CWrathfulJailbreakerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Wrathful Jailbreaker"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(6), Life(6), Power(2), Life(6), _T("Weary Prisoner"))
{
	AddCardType(CardType::Red, CardType::_ColorMask);
	GetCreatureKeyword()->AddMustAttackEachCombat(FALSE);
}

//____________________________________________________________________________
//
#define SLUG_A_TOKEN_NAME		_T("Slug (A)")
#define SLUG_A_TOKEN_ID			55224
#define BLOOD_BAT_TOKEN_NAME	_T("Blood (Bat)")
#define BLOOD_BAT_TOKEN_ID		64194

// "You may sacrifice a Blood token": returns whether one was sacrificed
static bool SacrificeBlood(CGame* pGame, CPlayer* pPlayer)
{
	const CCardFilter* pBloods = CCardFilter::GetFilter(_T("Bloods"));
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	int nBefore = pBloods->CountIncluded(pBattlefield->GetCardContainer());
	ChooseAndMove(pGame, pPlayer, ZoneId::Battlefield, 0, 1, pBloods, ZoneId::Graveyard, MoveType::Sacrifice);
	return pBloods->CountIncluded(pBattlefield->GetCardContainer()) < nBefore;
}

// Each player in turn sacrifices a creature of their choice (only the opponents of pPlayer if bOpponentsOnly)
static void EachPlayerSacrificesCreature(CGame* pGame, CPlayer* pPlayer, BOOL bOpponentsOnly)
{
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
	{
		CPlayer* pOther = pGame->GetPlayer(ip);
		if (bOpponentsOnly && pOther == pPlayer)
			continue;
		ChooseAndMove(pGame, pOther, ZoneId::Battlefield, 1, 1, CCardFilter::GetFilter(_T("creatures")), ZoneId::Graveyard, MoveType::Sacrifice);
	}
}

//____________________________________________________________________________
//
CArchghoulofThrabenCard::CArchghoulofThrabenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Archghoul of Thraben"), CardType::Creature, CREATURE_TYPE2(Zombie, Cleric), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
	, m_ZombieCardFilter(_T("a Zombie card"), _T("Zombie cards"), new CreatureTypeComparer(CREATURE_TYPE(Zombie), false))
{
	// Whenever this creature or another Zombie you control dies, look at the top card of your library. If it's a Zombie card, you
	// may reveal it and put it into your hand. If you don't put the card into your hand, you may put it into your graveyard.
	// Partial: a card not put into your hand stays on top.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
		new AndCardComparer(new AnyCreatureComparer, new CreatureTypeComparer(CREATURE_TYPE(Zombie), false)));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CArchghoulofThrabenCard::BeforeLook));
	AddAbility(cpAbility.GetPointer());
}

bool CArchghoulofThrabenCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (pController->GetZoneById(ZoneId::Library)->GetSize() == 0)
		return true;

	// (as Gishath, Sun's Avatar)
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 1,
		CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::AllPlayers, &m_ZombieCardFilter,
		ZoneId::Hand, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CBloodcrazedSocialiteCard::CBloodcrazedSocialiteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bloodcrazed Socialite"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(3))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// When this creature enters, create a Blood token.
	AddEnterTrigger(this, &CBloodcrazedSocialiteCard::BeforeBlood);

	// Whenever this creature attacks, you may sacrifice a Blood token. If you do, it gets +2/+2 until end of turn.
	AddSelfAttackTrigger(this, &CBloodcrazedSocialiteCard::BeforeSacrifice);
}

bool CBloodcrazedSocialiteCard::BeforeBlood(CAbilityAction* pAction)
{
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CBloodcrazedSocialiteCard::BeforeSacrifice(CAbilityAction* pAction)
{
	if (SacrificeBlood(GetGame(), pAction->GetController()) && GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, +2, +2);
	return true;
}

//____________________________________________________________________________
//
CBloodswornSquireCard::CBloodswornSquireCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Bloodsworn Squire"), CardType::Creature, CREATURE_TYPE2(Vampire, Soldier), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(3), Power(0), Life(0), _T("Bloodsworn Knight"))
{
	// {1}{B}, Discard a card: This creature gains indestructible until end of turn. Tap it. Then if there are four or more creature
	// cards in your graveyard, transform this creature.
	// Partial: it doesn't transform (Bloodsworn Knight's power and toughness can't depend on its face).
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT));

	cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	cpAbility->SetAbilityText(_T("This creature gains indestructible until end of turn. Tap it. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBloodswornSquireCard::BeforeIndestructible));
	AddAbility(cpAbility.GetPointer());
}

bool CBloodswornSquireCard::BeforeIndestructible(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	GainCardKeyword(this, CardKeyword::Indestructible);
	CCardOrientationModifier(TRUE).ApplyTo(this);
	return true;
}

CBloodswornKnightCard::CBloodswornKnightCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Bloodsworn Knight"), CardType::Creature, CREATURE_TYPE2(Vampire, Knight), nID,
		_T(""), Power(0), Life(0), Power(3), Life(3), _T("Bloodsworn Squire"))
{
	// (only shown: Bloodsworn Squire doesn't transform)
	AddCardType(CardType::Black, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CBloodvialPurveyorCard::CBloodvialPurveyorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Bloodvial Purveyor"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(6))
{
	// Flying, trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever an opponent casts a spell, that player creates a Blood token.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetMonitorOpponentsOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBloodvialPurveyorCard::SetSpellContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBloodvialPurveyorCard::BeforeBlood));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever this creature attacks, it gets +1/+0 until end of turn for each Blood token defending player controls. (the Blood
	// tokens of its opponents)
	AddSelfAttackTrigger(this, &CBloodvialPurveyorCard::BeforePump);
}

bool CBloodvialPurveyorCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (!pCard)
		return false;
	triggerContext.nValue1 = (DWORD)pCard->GetController();
	return true;
}

bool CBloodvialPurveyorCard::BeforeBlood(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)GetTriggerValue1(pAction);
	if (pPlayer)
		CreateBlood(GetGame(), pPlayer, 1);
	return true;
}

bool CBloodvialPurveyorCard::BeforePump(CAbilityAction* pAction)
{
	int n = 0;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer != pAction->GetController())
			n += CCardFilter::GetFilter(_T("Bloods"))->CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	}
	if (n > 0 && GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, n, 0);
	return true;
}

//____________________________________________________________________________
//
CCatapultFodderCard::CCatapultFodderCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Catapult Fodder"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		_T("2") BLACK_MANA_TEXT, Power(1), Life(5), Power(2), Life(6), _T("Catapult Captain"))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// At the beginning of combat on your turn, if you control three or more creatures that each have toughness greater than their
	// power, transform this creature.
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CCatapultFodderCard::SetCombatContext, &CCatapultFodderCard::BeforeTransform);

	// Catapult Captain: {2}{B}, {T}, Sacrifice another creature: Target opponent loses life equal to the sacrificed creature's
	// toughness.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") BLACK_MANA_TEXT, new FalseCardComparer, TRUE));

	cpAbility->AddTapCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherCreatureFilter);
	cpAbility->GetTargeting()->SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCatapultFodderCard::BeforeLoseLife));
	AddFaceTrait(cpAbility.GetPointer(), this, SecondFaceCallback(this));
	AddAbility(cpAbility.GetPointer());
}

bool CCatapultFodderCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (GetOrientation()->IsSecondFaced())
		return false;
	int n = 0;
	const CCountedCardContainer& battlefield = GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(battlefield.GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature() &&
			GET_INTEGER(pCreature->GetToughness()) > GET_INTEGER(pCreature->GetPower()))
			++n;
	}
	return n >= 3;
}

bool CCatapultFodderCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		CFaceTransformModifier().ApplyTo(this);
	return true;
}

bool CCatapultFodderCard::BeforeLoseLife(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	const CCountedCardContainer* pSacrificed = pAction->GetCostConfigEntry().GetSacrificeCards();
	if (pPlayer && pSacrificed && pSacrificed->GetSize() > 0)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pSacrificed->GetAt(0));
		if (pCreature)
			LoseLife(this, pPlayer, GET_INTEGER(pCreature->GetLastKnownToughness()));
	}
	return false;
}

CCatapultCaptainCard::CCatapultCaptainCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Catapult Captain"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		_T(""), Power(2), Life(6), Power(1), Life(5), _T("Catapult Fodder"))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CConcealingCurtainsCard::CConcealingCurtainsCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Concealing Curtains"), CardType::Creature, CREATURE_TYPE(Wall), nID,
		BLACK_MANA_TEXT, Power(0), Life(4), Power(3), Life(4), _T("Revealing Eye"))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CConcealingCurtainsCard::OnSelected))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// {2}{B}: Transform this creature. Activate only as a sorcery.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLACK_MANA_TEXT));

		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetAbilityText(_T("Transform this creature. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CConcealingCurtainsCard::BeforeTransform));
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		AddAbility(cpAbility.GetPointer());
	}

	// Revealing Eye: Menace (and no defender)
	SetSecondFaceKeywords(this, CreatureKeyword::CantBeBlockedBy1, CreatureKeyword::Defender);
	SetSecondFaceTypes(this, SingleCreatureType::Eye, SingleCreatureType::Wall);
	AddCreatureModifier(new CCreatureTypeModifier(SingleCreatureType::Horror, TRUE));

	// Revealing Eye: When this creature transforms into Revealing Eye, target opponent reveals their hand. You may choose a nonland
	// card from it. If you do, that player discards that card, then draws a card.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetTriggerIndex(TRANSFORM_TRIGGER_ID);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
		cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
		cpAbility->GetTargeting().SetIncludePlayers(TRUE);
		cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CConcealingCurtainsCard::SetTransformContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CConcealingCurtainsCard::BeforeReveal));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CConcealingCurtainsCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		CFaceTransformModifier().ApplyTo(this);
	return true;
}

bool CConcealingCurtainsCard::SetTransformContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	return GetZoneId() == ZoneId::Battlefield && GetOrientation()->IsSecondFaced();
}

bool CConcealingCurtainsCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;
	std::vector<SelectionEntry> entries;
	CZone* pHand = pPlayer->GetZoneById(ZoneId::Hand);
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		if (pCard->GetCardType().IsLand())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Discard %s"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pAction->GetController(), (DWORD)pPlayer);
	return false;
}

void CConcealingCurtainsCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CPlayer* pPlayer = (CPlayer*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Hand)
			continue;
		CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard).ApplyTo(pCard);
		DrawCards(GetGame(), pPlayer, 1);
	}
}

CRevealingEyeCard::CRevealingEyeCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Revealing Eye"), CardType::Creature, CREATURE_TYPE2(Eye, Horror), nID,
		_T(""), Power(3), Life(4), Power(0), Life(4), _T("Concealing Curtains"))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
}

//____________________________________________________________________________
//
CCourierBatCard::CCourierBatCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Courier Bat"), CardType::Creature, CREATURE_TYPE(Bat), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, if you gained life this turn, return up to one target creature card from your graveyard to your
	// hand.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetSubjectCount(0, 1);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCourierBatCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCourierBatCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CCourierBatCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetController()->GetLifeGainThisTurn() > Life(0);
}

bool CCourierBatCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CDesperateFarmerCard::CDesperateFarmerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Desperate Farmer"), CardType::Creature, CREATURE_TYPE2(Human, Peasant), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(2), Power(4), Life(3), _T("Depraved Harvester"))
{
	// Lifelink (both faces)
	GetCardKeyword()->AddLifelink(FALSE);

	// When another creature you control dies, transform this creature.
	AddAnotherCreatureDiesTrigger(this, &CDesperateFarmerCard::SetDiesContext, &CDesperateFarmerCard::BeforeTransform);

	// Depraved Harvester: 4/3 Human Knight with lifelink
	SetSecondFaceTypes(this, SingleCreatureType::Knight, SingleCreatureType::Peasant);
}

bool CDesperateFarmerCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this && !GetOrientation()->IsSecondFaced();
}

bool CDesperateFarmerCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		CFaceTransformModifier().ApplyTo(this);
	return true;
}

CDepravedHarvesterCard::CDepravedHarvesterCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Depraved Harvester"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T(""), Power(4), Life(3), Power(2), Life(2), _T("Desperate Farmer"))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCardKeyword()->AddLifelink(FALSE);
}

//____________________________________________________________________________
//
CDiregrafScavengerCard::CDiregrafScavengerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Diregraf Scavenger"), CardType::Creature, CREATURE_TYPE2(Zombie, Bear), nID,
		_T("3") BLACK_MANA_TEXT, Power(2), Life(3))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// When this creature enters, exile up to one target card from a graveyard. If a creature card was exiled this way, each opponent
	// loses 2 life and you gain 2 life.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CDiregrafScavengerCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetSubjectCount(0, 1);
}

bool CDiregrafScavengerCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	BOOL bCreature = pCard->GetCardType().IsCreature();
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	if (bCreature && pCard->GetZoneId() == ZoneId::Exile)
		DrainOpponents(this, pAction->GetController(), 2, TRUE);
	return false;
}

//____________________________________________________________________________
//
CDreadfeastDemonCard::CDreadfeastDemonCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Dreadfeast Demon"), CardType::Creature, CREATURE_TYPE(Demon), nID,
		_T("5") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(6), Life(6))
	, m_NonDemonFilter(_T("a non-Demon creature"), _T("non-Demon creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Demon), false))))
{
	// At the beginning of your end step, sacrifice a non-Demon creature. If you do, create a token that's a copy of this creature.
	AddStepTrigger<CDreadfeastDemonCard>(this, NodeId::EndStep, false, NULL, &CDreadfeastDemonCard::BeforeSacrifice);
}

bool CDreadfeastDemonCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = m_NonDemonFilter.CountIncluded(pBattlefield->GetCardContainer());
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, &m_NonDemonFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	if (m_NonDemonFilter.CountIncluded(pBattlefield->GetCardContainer()) < nBefore)
		CCardCopyModifier(GetGame(), this).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CFalkenrathForebearCard::CFalkenrathForebearCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Falkenrath Forebear"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(1))
{
	// Flying. This creature can't block.
	GetCreatureKeyword()->AddCantBlock(FALSE);

	// Whenever this creature deals combat damage to a player, create a Blood token.
	AddCombatDamagePlayerTrigger(this, &CFalkenrathForebearCard::BeforeBlood);

	// {B}, Sacrifice two Blood tokens: Return this card from your graveyard to the battlefield.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, BLACK_MANA_TEXT));

	cpAbility->SetGraveyardOnly();
	cpAbility->GetCost().AddSacrificeCardCost(2, CCardFilter::GetFilter(_T("Bloods")));
	cpAbility->SetAbilityText(_T("Return this card from your graveyard to the battlefield. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFalkenrathForebearCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CFalkenrathForebearCard::BeforeBlood(CAbilityAction* pAction)
{
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CFalkenrathForebearCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CFellStingerCard::CFellStingerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fell Stinger"), CardType::Creature, CREATURE_TYPE2(Zombie, Scorpion), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Exploit. When this creature exploits a creature, target player draws two cards and loses 2 life.
	// Partial: you are the player who draws and loses life.
	AddEnterTrigger(this, &CFellStingerCard::BeforeExploit);
}

bool CFellStingerCard::BeforeExploit(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (Exploit(GetGame(), pController))
	{
		DrawCards(GetGame(), pController, 2);
		LoseLife(this, pController, 2);
	}
	return true;
}

//____________________________________________________________________________
//
CGluttonousGuestCard::CGluttonousGuestCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gluttonous Guest"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("2") BLACK_MANA_TEXT, Power(1), Life(4))
{
	// When this creature enters, create a Blood token.
	AddEnterTrigger(this, &CGluttonousGuestCard::BeforeBlood);

	// Whenever you sacrifice a Blood token, you gain 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Blood, false));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGluttonousGuestCard::SetSacrificeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGluttonousGuestCard::BeforeGainLife));
	AddAbility(cpAbility.GetPointer());
}

bool CGluttonousGuestCard::BeforeBlood(CAbilityAction* pAction)
{
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CGluttonousGuestCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Sacrifice && pCard->GetCardType().IsToken();
}

bool CGluttonousGuestCard::BeforeGainLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CGrafReaverCard::CGrafReaverCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Graf Reaver"), CardType::Creature, CREATURE_TYPE2(Zombie, Warrior), nID,
		_T("1") BLACK_MANA_TEXT, Power(3), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGrafReaverCard::OnSelected))
{
	// Exploit. When this creature exploits a creature, destroy target planeswalker.
	// Partial: the planeswalker is chosen as the exploit resolves (it isn't a target).
	AddEnterTrigger(this, &CGrafReaverCard::BeforeExploit);

	// At the beginning of your upkeep, this creature deals 1 damage to you.
	AddStepTrigger<CGrafReaverCard>(this, NodeId::UpkeepStep, false, NULL, &CGrafReaverCard::BeforeDamage);
}

bool CGrafReaverCard::BeforeExploit(CAbilityAction* pAction)
{
	if (!Exploit(GetGame(), pAction->GetController()))
		return true;

	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		const CCountedCardContainer& battlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
		{
			CCard* pCard = battlefield.GetAt(i);
			if (!pCard->GetCardType().IsPlaneswalker())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Destroy %s"), (LPCTSTR)pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CGrafReaverCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && ((CCard*)it->dwContext)->GetZoneId() == ZoneId::Battlefield)
			DestroyPermanent((CCard*)it->dwContext, pSelectionPlayer);
}

bool CGrafReaverCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToPlayer(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CHeadlessRiderCard::CHeadlessRiderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Headless Rider"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(1))
{
	// Whenever this creature or another nontoken Zombie you control dies, create a 2/2 black Zombie creature token.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
		new AndCardComparer(new AnyCreatureComparer, new CreatureTypeComparer(CREATURE_TYPE(Zombie), false)));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHeadlessRiderCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHeadlessRiderCard::BeforeZombie));
	AddAbility(cpAbility.GetPointer());
}

bool CHeadlessRiderCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard == this || !pCard->GetCardType().IsToken();
}

bool CHeadlessRiderCard::BeforeZombie(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), ZOMBIE_P_TOKEN_NAME, ZOMBIE_P_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CHenrikaDomnathiCard::CHenrikaDomnathiCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Henrika Domnathi"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Vampire), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(1), Life(3), Power(3), Life(4), _T("Henrika, Infernal Seer"))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CHenrikaDomnathiCard::OnSelected))
	, m_nChosen(0)
{
	// Flying (both faces)
	GetCreatureKeyword()->AddFlying(FALSE);

	// At the beginning of combat on your turn, choose one that hasn't been chosen - Each player sacrifices a creature of their
	// choice; You draw a card and you lose 1 life; Transform Henrika.
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CHenrikaDomnathiCard::SetCombatContext, &CHenrikaDomnathiCard::BeforeChoose);

	// Henrika, Infernal Seer: flying, deathtouch, lifelink
	AddCardModifier(new CCardKeywordModifier(CardKeyword::Deathtouch, TRUE, FALSE));
	AddCardModifier(new CCardKeywordModifier(CardKeyword::Lifelink, TRUE, FALSE));

	// Henrika, Infernal Seer: {1}{B}{B}: Each creature you control with flying, deathtouch, and/or lifelink gets +1/+0 until end of
	// turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT));

		cpAbility->SetAbilityText(_T("Each creature you control with flying, deathtouch, and/or lifelink gets +1/+0 until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHenrikaDomnathiCard::BeforePump));
		AddFaceTrait(cpAbility.GetPointer(), this, SecondFaceCallback(this));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CHenrikaDomnathiCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return !GetOrientation()->IsSecondFaced() && m_nChosen != 0x07;
}

bool CHenrikaDomnathiCard::BeforeChoose(CAbilityAction* pAction)
{
	LPCTSTR texts[] = { _T("Each player sacrifices a creature of their choice"), _T("You draw a card and you lose 1 life"),
		_T("Transform Henrika") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 3; ++i)
	{
		if (m_nChosen & (1 << i))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.strText = texts[i];
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CHenrikaDomnathiCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		int nMode = (int)it->dwContext;
		m_nChosen |= 1 << nMode;
		if (nMode == 0)
			EachPlayerSacrificesCreature(GetGame(), pSelectionPlayer, FALSE);
		else if (nMode == 1)
		{
			DrawCards(GetGame(), pSelectionPlayer, 1);
			LoseLife(this, pSelectionPlayer, 1);
		}
		else if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
			CFaceTransformModifier().ApplyTo(this);
	}
}

bool CHenrikaDomnathiCard::BeforePump(CAbilityAction* pAction)
{
	const CCountedCardContainer& battlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	CCountedCardContainer creatures;
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(battlefield.GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature() && (pCreature->GetCreatureKeyword()->Flying() ||
			pCreature->GetCardKeyword()->HasDeathtouch() || pCreature->GetCardKeyword()->HasLifelink()))
			creatures.AddCard(pCreature, CardPlacement::Top);
	}
	for (int i = 0; i < creatures.GetSize(); ++i)
		PumpCreature(creatures.GetAt(i), +1, 0);
	return true;
}

CHenrikaInfernalSeerCard::CHenrikaInfernalSeerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Henrika, Infernal Seer"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Vampire), nID,
		_T(""), Power(3), Life(4), Power(1), Life(3), _T("Henrika Domnathi"))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCardKeyword()->AddDeathtouch(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);
}

//____________________________________________________________________________
//
CInnocentTravelerCard::CInnocentTravelerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Innocent Traveler"), CardType::Creature, CREATURE_TYPE(Human), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(1), Life(3), Power(3), Life(3), _T("Malicious Invader"))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CInnocentTravelerCard::OnSelected))
{
	// At the beginning of your upkeep, any opponent may sacrifice a creature of their choice. If no one does, transform this creature.
	// (the opponent of a two-player game is asked)
	AddStepTrigger(this, NodeId::UpkeepStep, false, &CInnocentTravelerCard::SetUpkeepContext, &CInnocentTravelerCard::BeforeOffer);

	// Malicious Invader: flying; this creature gets +2/+0 as long as an opponent controls a Human.
	SetSecondFaceKeywords(this, CreatureKeyword::Flying);
	SetSecondFaceTypes(this, SingleCreatureType::Vampire, SingleCreatureType::Human);
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this),
				new AndCardComparer(new BackFaceUpComparer(this), new OpponentControlsHumanComparer(this))),
			Power(+2), Life(+0), CreatureKeyword::Null));
	AddAbility(cpAbility.GetPointer());
}

bool CInnocentTravelerCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return !GetOrientation()->IsSecondFaced();
}

bool CInnocentTravelerCard::BeforeOffer(CAbilityAction* pAction)
{
	CPlayer* pOpponent = GetGame()->GetNextPlayer(pAction->GetController());
	if (!pOpponent || CCardFilter::GetFilter(_T("creatures"))->CountIncluded(pOpponent->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) == 0)
	{
		Transform();
		return true;
	}

	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.strText.Format(_T("Sacrifice a creature (%s doesn't transform)"), (LPCTSTR)GetCardName(TRUE));
	entries.push_back(entry);
	entry.dwContext = 0;
	entry.strText.Format(_T("Don't sacrifice (%s transforms)"), (LPCTSTR)GetCardName(TRUE));
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pOpponent);
	return true;
}

void CInnocentTravelerCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
		{
			const CCardFilter* pCreatures = CCardFilter::GetFilter(_T("creatures"));
			CZone* pBattlefield = pSelectionPlayer->GetZoneById(ZoneId::Battlefield);
			int nBefore = pCreatures->CountIncluded(pBattlefield->GetCardContainer());
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Battlefield, 1, 1, pCreatures, ZoneId::Graveyard, MoveType::Sacrifice);
			if (pCreatures->CountIncluded(pBattlefield->GetCardContainer()) < nBefore)
				return;
		}
		Transform();
	}
}

void CInnocentTravelerCard::Transform()
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		CFaceTransformModifier().ApplyTo(this);
}

CMaliciousInvaderCard::CMaliciousInvaderCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Malicious Invader"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T(""), Power(3), Life(3), Power(1), Life(3), _T("Innocent Traveler"))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
}

//____________________________________________________________________________
//
CMindleechGhoulCard::CMindleechGhoulCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mindleech Ghoul"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Exploit. When this creature exploits a creature, each opponent exiles a card from their hand.
	AddEnterTrigger(this, &CMindleechGhoulCard::BeforeExploit);
}

bool CMindleechGhoulCard::BeforeExploit(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (!Exploit(GetGame(), pController))
		return true;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent != pController)
			ChooseAndMove(GetGame(), pOpponent, ZoneId::Hand, 1, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Exile, MoveType::Others);
	}
	return true;
}

//____________________________________________________________________________
//
CPersistentSpecimenCard::CPersistentSpecimenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Persistent Specimen"), CardType::Creature, CREATURE_TYPE(Skeleton), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// {2}{B}: Return this card from your graveyard to the battlefield tapped.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLACK_MANA_TEXT));

	cpAbility->SetGraveyardOnly();
	cpAbility->SetAbilityText(_T("Return this card from your graveyard to the battlefield tapped. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPersistentSpecimenCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CPersistentSpecimenCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others);
		pModifier.SetTapped(TRUE);
		pModifier.ApplyTo(this);
	}
	return true;
}

//____________________________________________________________________________
//
CRaggedRecluseCard::CRaggedRecluseCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Ragged Recluse"), CardType::Creature, CREATURE_TYPE2(Human, Peasant), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1), Power(3), Life(3), _T("Odious Witch"))
{
	// At the beginning of your end step, if you discarded a card this turn, transform this creature.
	AddStepTrigger(this, NodeId::EndStep, false, &CRaggedRecluseCard::SetEndContext, &CRaggedRecluseCard::BeforeTransform);

	// Odious Witch: Whenever this creature attacks, defending player loses 1 life and you gain 1 life.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
							   CWhenSelfAttackedBlocked::AttackEventCallback,
							   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRaggedRecluseCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRaggedRecluseCard::BeforeDrain));
		AddAbility(cpAbility.GetPointer());
	}

	SetSecondFaceTypes(this, SingleCreatureType::Warlock, SingleCreatureType::Peasant);
}

bool CRaggedRecluseCard::SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return !GetOrientation()->IsSecondFaced() && GetController()->GetTurnDiscardCount() > 0;
}

bool CRaggedRecluseCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		CFaceTransformModifier().ApplyTo(this);
	return true;
}

bool CRaggedRecluseCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return GetOrientation()->IsSecondFaced() == TRUE;
}

bool CRaggedRecluseCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 1, TRUE);
	return true;
}

COdiousWitchCard::COdiousWitchCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Odious Witch"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T(""), Power(3), Life(3), Power(2), Life(1), _T("Ragged Recluse"))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CRestlessBloodseekerCard::CRestlessBloodseekerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Restless Bloodseeker"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(3), Power(3), Life(3), _T("Bloodsoaked Reveler"))
{
	// (both faces) At the beginning of your end step, if you gained life this turn, create a Blood token.
	AddStepTrigger(this, NodeId::EndStep, false, &CRestlessBloodseekerCard::SetEndContext, &CRestlessBloodseekerCard::BeforeBlood);

	// Sacrifice two Blood tokens: Transform this creature. Activate only as a sorcery.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));

		cpAbility->GetCost().AddSacrificeCardCost(2, CCardFilter::GetFilter(_T("Bloods")));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetAbilityText(_T("Transform this creature. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRestlessBloodseekerCard::BeforeTransform));
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		AddAbility(cpAbility.GetPointer());
	}

	// Bloodsoaked Reveler: {4}{B}: Each opponent loses 2 life and you gain 2 life.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4") BLACK_MANA_TEXT));

		cpAbility->SetAbilityText(_T("Each opponent loses 2 life and you gain 2 life. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRestlessBloodseekerCard::BeforeDrain));
		AddFaceTrait(cpAbility.GetPointer(), this, SecondFaceCallback(this));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CRestlessBloodseekerCard::SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController()->GetLifeGainThisTurn() > Life(0);
}

bool CRestlessBloodseekerCard::BeforeBlood(CAbilityAction* pAction)
{
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CRestlessBloodseekerCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		CFaceTransformModifier().ApplyTo(this);
	return true;
}

bool CRestlessBloodseekerCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 2, TRUE);
	return true;
}

CBloodsoakedRevelerCard::CBloodsoakedRevelerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Bloodsoaked Reveler"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T(""), Power(3), Life(3), Power(1), Life(3), _T("Restless Bloodseeker"))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CRotTideGargantuaCard::CRotTideGargantuaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rot-Tide Gargantua"), CardType::Creature, CREATURE_TYPE2(Zombie, Kraken), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(4))
{
	// Exploit. When this creature exploits a creature, each opponent sacrifices a creature of their choice.
	AddEnterTrigger(this, &CRotTideGargantuaCard::BeforeExploit);
}

bool CRotTideGargantuaCard::BeforeExploit(CAbilityAction* pAction)
{
	if (Exploit(GetGame(), pAction->GetController()))
		EachPlayerSacrificesCreature(GetGame(), pAction->GetController(), TRUE);
	return true;
}

//____________________________________________________________________________
//
CSkulkingKillerCard::CSkulkingKillerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skulking Killer"), CardType::Creature, CREATURE_TYPE2(Vampire, Assassin), nID,
		_T("3") BLACK_MANA_TEXT, Power(4), Life(2))
{
	// When this creature enters, target creature an opponent controls gets -2/-2 until end of turn if that opponent controls no
	// other creatures.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSkulkingKillerCard::BeforeShrink, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CSkulkingKillerCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (CCardFilter::GetFilter(_T("creatures"))->CountIncluded(pCard->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) == 1)
		PumpCreature(pCard, -2, -2);
	return false;
}

//____________________________________________________________________________
//
CToxrilltheCorrosiveCard::CToxrilltheCorrosiveCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Toxrill, the Corrosive"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Slug, Horror), nID,
		_T("5") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(7), Life(7))
	, m_SlugFilter(_T("a Slug"), _T("Slugs"), new AndCardComparer(new AnyCreatureComparer, new CreatureTypeComparer(CREATURE_TYPE(Slug), false)))
{
	// At the beginning of each end step, put a slime counter on each creature you don't control.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CToxrilltheCorrosiveCard::BeforeSlime));
		AddAbility(cpAbility.GetPointer());
	}

	// Creatures you don't control get -1/-1 for each slime counter on them. (one -1/-1 for each number of counters, up to 20)
	for (int n = 1; n <= 20; ++n)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, new SlimeCountersComparer(n)),
				Power(-1), Life(-1), CreatureKeyword::Null));
		cpAbility->SetAffectOpponentCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a creature you don't control with a slime counter on it dies, create a 1/1 black Slug creature token.
	// (the counters are removed before the event: any creature you don't control that dies)
	// Partial: also creatures without slime counters.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CToxrilltheCorrosiveCard::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CToxrilltheCorrosiveCard::BeforeSlug));
		AddAbility(cpAbility.GetPointer());
	}

	// {U}{B}, Sacrifice a Slug: Draw a card.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, BLUE_MANA_TEXT BLACK_MANA_TEXT));

		cpAbility->GetCost().AddSacrificeCardCost(1, &m_SlugFilter);
		cpAbility->SetAbilityText(_T("Draw a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CToxrilltheCorrosiveCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CToxrilltheCorrosiveCard::BeforeSlime(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pController)
			continue;
		const CCountedCardContainer& battlefield = pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
			if (battlefield.GetAt(i)->GetCardType().IsCreature())
				creatures.AddCard(battlefield.GetAt(i), CardPlacement::Top);
	}
	for (int i = 0; i < creatures.GetSize(); ++i)
		CCardCounterModifier(_T("slime counter"), +1).ApplyTo(creatures.GetAt(i));
	return true;
}

bool CToxrilltheCorrosiveCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this && pFromZone && pFromZone->GetPlayer() != GetController();
}

bool CToxrilltheCorrosiveCard::BeforeSlug(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SLUG_A_TOKEN_NAME, SLUG_A_TOKEN_ID, 1);
	return true;
}

bool CToxrilltheCorrosiveCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CUndeadButlerCard::CUndeadButlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Undead Butler"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(2))
{
	// When this creature enters, mill three cards.
	AddEnterTrigger(this, &CUndeadButlerCard::BeforeMill);

	// When this creature dies, you may exile it. When you do, return target creature card from your graveyard to your hand.
	// (an optional trigger whose target is another creature card)
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CUndeadButlerCard::BeforeReturn, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CUndeadButlerCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 3);
	return true;
}

bool CUndeadButlerCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Graveyard)
		return false;
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(this);
	if (GetZoneId() != ZoneId::Exile)
		return false;
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CUnhallowedPhalanxCard::CUnhallowedPhalanxCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Unhallowed Phalanx"), CardType::Creature, CREATURE_TYPE2(Zombie, Soldier), nID,
		_T("4") BLACK_MANA_TEXT, Power(1), Life(13))
{
	// This creature enters tapped.
	SetIntoPlayTapped();
}

//____________________________________________________________________________
//
CVoldarenBloodcasterCard::CVoldarenBloodcasterCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Voldaren Bloodcaster"), CardType::Creature, CREATURE_TYPE2(Vampire, Wizard), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1), Power(3), Life(3), _T("Bloodbat Summoner"))
{
	// Flying (both faces)
	GetCreatureKeyword()->AddFlying(FALSE);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	// Whenever this creature or another nontoken creature you control dies, create a Blood token.
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));

		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVoldarenBloodcasterCard::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVoldarenBloodcasterCard::BeforeBlood));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you create a Blood token, if you control five or more Blood tokens, transform this creature.
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Blood, false));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVoldarenBloodcasterCard::SetBloodContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVoldarenBloodcasterCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}

	// Bloodbat Summoner: At the beginning of combat on your turn, up to one target Blood token you control becomes a 2/2 black Bat
	// creature with flying and haste in addition to its other types. (a permanent IsAlsoA)
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::BeginningOfCombatStep, &CVoldarenBloodcasterCard::SetCombatContext,
		&CVoldarenBloodcasterCard::BeforeBat, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new AndCardComparer(new CardTypeComparer(CardType::Blood, false),
		new NegateCardComparer(new AnyCreatureComparer)));
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CVoldarenBloodcasterCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard == this || !pCard->GetCardType().IsToken();
}

bool CVoldarenBloodcasterCard::BeforeBlood(CAbilityAction* pAction)
{
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CVoldarenBloodcasterCard::SetBloodContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (GetOrientation()->IsSecondFaced() || !pCard->GetCardType().IsToken())
		return false;
	return CCardFilter::GetFilter(_T("Bloods"))->CountIncluded(GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) >= 5;
}

bool CVoldarenBloodcasterCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		CFaceTransformModifier().ApplyTo(this);
	return true;
}

bool CVoldarenBloodcasterCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetOrientation()->IsSecondFaced() == TRUE;
}

bool CVoldarenBloodcasterCard::BeforeBat(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && !pCard->GetCardType().IsCreature())
		CCardIsAlsoAModifier(BLOOD_BAT_TOKEN_NAME, BLOOD_BAT_TOKEN_ID, pAction->GetController()).ApplyTo(pCard);
	return false;
}

CBloodbatSummonerCard::CBloodbatSummonerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Bloodbat Summoner"), CardType::Creature, CREATURE_TYPE2(Vampire, Wizard), nID,
		_T(""), Power(3), Life(3), Power(2), Life(1), _T("Voldaren Bloodcaster"))
{
	AddCardType(CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
}

//____________________________________________________________________________
//
CWeddingSecurityCard::CWeddingSecurityCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wedding Security"), CardType::Creature, CREATURE_TYPE2(Vampire, Soldier), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
{
	// Whenever this creature attacks, you may sacrifice a Blood token. If you do, put a +1/+1 counter on this creature and draw a
	// card.
	AddSelfAttackTrigger(this, &CWeddingSecurityCard::BeforeSacrifice);
}

bool CWeddingSecurityCard::BeforeSacrifice(CAbilityAction* pAction)
{
	if (!SacrificeBlood(GetGame(), pAction->GetController()))
		return true;
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
#define ZOMBIE_Y_TOKEN_NAME		_T("Zombie (Y)")
#define ZOMBIE_Y_TOKEN_ID		55225

//____________________________________________________________________________
//
CBindingGeistCard::CBindingGeistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Binding Geist"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(1))
{
	// Whenever this creature attacks, target creature an opponent controls gets -2/-0 until end of turn.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CBindingGeistCard::BeforeShrink, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// Disturb {1}{U}
	// Not implemented: the engine can't transform a creature into an Aura (Spectral Binding).
}

bool CBindingGeistCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, -2, 0);
	return false;
}

CSpectralBindingCard::CSpectralBindingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Spectral Binding"), CardType::EnchantCreature, nID)
{
	// The back face of Binding Geist (only shown; Disturb isn't implemented)
	AddCardType(CardType::Blue, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CBiolumeEggCard::CBiolumeEggCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Biolume Egg"), CardType::Creature, CREATURE_TYPE2(Serpent, Egg), nID,
		_T("2") BLUE_MANA_TEXT, Power(0), Life(4), Power(4), Life(4), _T("Biolume Serpent"))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CBiolumeEggCard::OnZoneChanged))
	, m_bReturnTransformed(FALSE)
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// When this creature enters, scry 2.
	AddEnterTrigger(this, &CBiolumeEggCard::BeforeScry);

	// When you sacrifice this creature, return it to the battlefield transformed under its owner's control at the beginning of the
	// next end step. (a listener schedules the return, as Long Road Home, and transforms it when it returns)
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// Biolume Serpent: 4/4 Serpent (no defender); Sacrifice two Islands: This creature can't be blocked this turn.
	SetSecondFaceKeywords(this, CreatureKeyword::Null, CreatureKeyword::Defender);
	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Egg);
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));

		cpAbility->GetCost().AddSacrificeCardCost(2, CCardFilter::GetFilter(_T("Islands")));
		cpAbility->SetAbilityText(_T("This creature can't be blocked this turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBiolumeEggCard::BeforeUnblockable));
		AddFaceTrait(cpAbility.GetPointer(), this, SecondFaceCallback(this));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CBiolumeEggCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

void CBiolumeEggCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pCard != this)
		return;

	if (pFromZone->GetZoneId() == ZoneId::Battlefield && pToZone->GetZoneId() == ZoneId::Graveyard && moveType == MoveType::Sacrifice &&
		!GetOrientation()->IsSecondFaced())
	{
		m_bReturnTransformed = TRUE;
		CScheduledCardModifier pModifier = CScheduledCardModifier(GetGame(),
			new CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others),
			TurnNumberDelta(-1), NodeId::EndStep, false, CScheduledCardModifier::Operation::ApplyToLater);
		pModifier.ApplyTo(this);
	}
	else if (pToZone->GetZoneId() == ZoneId::Battlefield && m_bReturnTransformed)
	{
		m_bReturnTransformed = FALSE;
		if (pFromZone->GetZoneId() == ZoneId::Graveyard && !GetOrientation()->IsSecondFaced())
			CFaceTransformModifier().ApplyTo(this);
	}
	else if (pToZone->GetZoneId() != ZoneId::Graveyard)
		m_bReturnTransformed = FALSE;
}

bool CBiolumeEggCard::BeforeUnblockable(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCreatureKeyword()->AddUnblockable(TRUE);
	return true;
}

CBiolumeSerpentCard::CBiolumeSerpentCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Biolume Serpent"), CardType::Creature, CREATURE_TYPE(Serpent), nID,
		_T(""), Power(4), Life(4), Power(0), Life(4), _T("Biolume Egg"))
{
	AddCardType(CardType::Blue, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CCemeteryIlluminatorCard::CCemeteryIlluminatorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Cemetery Illuminator"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CCemeteryIlluminatorCard::OnSelected))
{
	// Whenever this creature enters or attacks, exile a card from a graveyard.
	AddEnterTrigger(this, &CCemeteryIlluminatorCard::BeforeExile);
	AddSelfAttackTrigger(this, &CCemeteryIlluminatorCard::BeforeExile);

	// You may look at the top card of your library any time. Once each turn, you may cast a spell from the top of your library if
	// it shares a card type with a card exiled with this creature.
	// Not implemented: the engine can't cast spells from the library.
}

bool CCemeteryIlluminatorCard::BeforeExile(CAbilityAction* pAction)
{
	AddGraveyardExileRequest(GetGame(), m_Selection, this, pAction->GetController());
	return true;
}

void CCemeteryIlluminatorCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && ((CCard*)it->dwContext)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo((CCard*)it->dwContext);
}

//____________________________________________________________________________
//
CCobbledLancerCard::CCobbledLancerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cobbled Lancer"), CardType::Creature, CREATURE_TYPE2(Zombie, Horse), nID,
		BLUE_MANA_TEXT, Power(3), Life(3))
{
	m_ThisCardFilter.AddComparer(new SpecificCardComparer(this));

	// As an additional cost to cast this spell, exile a creature card from your graveyard.
	GetSpells().GetAt(0)->GetCost().AddExileGraveyardCardCost(1, CCardFilter::GetFilter(_T("creatures")));

	// {3}{U}, Exile this card from your graveyard: Draw a card. (the cost as Scavenge)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") BLUE_MANA_TEXT));

	cpAbility->SetGraveyardOnly();
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_ThisCardFilter);
	cpAbility->SetAbilityText(_T("Draw a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCobbledLancerCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CCobbledLancerCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CCruelWitnessCard::CCruelWitnessCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Cruel Witness"), CardType::Creature, CREATURE_TYPE2(Bird, Horror), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(3))
{
	// Whenever you cast a noncreature spell, surveil 1.
	AddNoncreatureCastTrigger(this, &CCruelWitnessCard::BeforeSurveil);
}

bool CCruelWitnessCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CDiverSkaabCard::CDiverSkaabCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Diver Skaab"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(5))
	, m_CreatureSelection(pGame, CSelectionSupport::SelectionCallback(this, &CDiverSkaabCard::OnCreatureSelected))
	, m_PlaceSelection(pGame, CSelectionSupport::SelectionCallback(this, &CDiverSkaabCard::OnPlaceSelected))
{
	// Exploit. When this creature exploits a creature, target creature's owner puts it on their choice of the top or bottom of their
	// library.
	// Partial: the creature is chosen as the exploit resolves (it isn't a target).
	AddEnterTrigger(this, &CDiverSkaabCard::BeforeExploit);
}

bool CDiverSkaabCard::BeforeExploit(CAbilityAction* pAction)
{
	if (!Exploit(GetGame(), pAction->GetController()))
		return true;

	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		const CCountedCardContainer& battlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
		for (int i = 0; i < battlefield.GetSize(); ++i)
		{
			CCard* pCard = battlefield.GetAt(i);
			if (!pCard->GetCardType().IsCreature())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Put %s into its owner's library"), (LPCTSTR)pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_CreatureSelection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CDiverSkaabCard::OnCreatureSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		std::vector<SelectionEntry> entries;
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText.Format(_T("Put %s on top of your library"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
		entry.dwContext = 0;
		entry.strText.Format(_T("Put %s on the bottom of your library"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
		m_PlaceSelection.AddSelectionRequest(entries, 1, 1, NULL, pCard->GetOwner(), (DWORD)pCard);
	}
}

void CDiverSkaabCard::OnPlaceSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pCard = (CCard*)dwContext1;
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others);
		if (it->dwContext == 0)
			pModifier.SetToTop(FALSE);
		pModifier.ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CDreadlightMonstrosityCard::CDreadlightMonstrosityCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dreadlight Monstrosity"), CardType::Creature, CREATURE_TYPE2(Crab, Horror), nID,
		_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(5))
	, m_Ward(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// {3}{U}{U}: This creature can't be blocked this turn. Activate only if you own a card in exile.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT));

	cpAbility->SetAbilityText(_T("This creature can't be blocked this turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDreadlightMonstrosityCard::BeforeUnblockable));
	AddPlayableIf(this, cpAbility.GetPointer(), &CDreadlightMonstrosityCard::CanActivate);
	AddAbility(cpAbility.GetPointer());
}

bool CDreadlightMonstrosityCard::BeforeUnblockable(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCreatureKeyword()->AddUnblockable(TRUE);
	return true;
}

BOOL CDreadlightMonstrosityCard::CanActivate(BOOL bIncludeTricks)
{
	return GetOwner() && GetOwner()->GetZoneById(ZoneId::Exile)->GetSize() > 0;
}

//____________________________________________________________________________
//
CDreamshackleGeistCard::CDreamshackleGeistCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Dreamshackle Geist"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(1))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CDreamshackleGeistCard::OnSelected))
{
	// At the beginning of combat on your turn, choose up to one - Tap target creature; or target creature doesn't untap during its
	// controller's next untap step.
	// Partial: the target is chosen when it triggers and the mode as it resolves.
	CTargeting* pTargeting = AddStepTargetTrigger<CDreamshackleGeistCard>(this, NodeId::BeginningOfCombatStep, NULL,
		&CDreamshackleGeistCard::BeforeChoose, Characteristic::Negative);
	pTargeting->SetSubjectCount(0, 1);
}

bool CDreamshackleGeistCard::BeforeChoose(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.strText.Format(_T("Tap %s"), (LPCTSTR)pCard->GetCardName(TRUE));
	entries.push_back(entry);
	entry.dwContext = 2;
	entry.strText.Format(_T("%s doesn't untap during its controller's next untap step"), (LPCTSTR)pCard->GetCardName(TRUE));
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 0, 1, this, pAction->GetController(), (DWORD)pCard);
	return false;
}

void CDreamshackleGeistCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pCard = (CCard*)dwContext1;
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
			CCardOrientationModifier(TRUE).ApplyTo(pCard);
		else
			SkipNextUntapStep(pCard);
	}
}

//____________________________________________________________________________
//
CGeralfVisionaryStitcherCard::CGeralfVisionaryStitcherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Geralf, Visionary Stitcher"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(1), Life(4))
	, m_OtherNontokenFilter(_T("another nontoken creature"), _T("other nontoken creatures"),
		new AndCardComparer(new AnyCreatureComparer,
			new AndCardComparer(new NegateCardComparer(new SpecificCardComparer(this)),
				new NegateCardComparer(new CardTypeComparer(CardType::Token, false)))))
{
	// Zombies you control have flying.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new CreatureTypeComparer(CREATURE_TYPE(Zombie), false),
				Power(+0), Life(+0), CreatureKeyword::Flying));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// {U}, {T}, Sacrifice another nontoken creature: Create an X/X blue Zombie creature token, where X is the sacrificed creature's
	// toughness.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, BLUE_MANA_TEXT));

		cpAbility->AddTapCost();
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherNontokenFilter);
		cpAbility->SetAbilityText(_T("Create an X/X blue Zombie creature token. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGeralfVisionaryStitcherCard::BeforeZombie));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CGeralfVisionaryStitcherCard::BeforeZombie(CAbilityAction* pAction)
{
	int nX = 0;
	const CCountedCardContainer* pSacrificed = pAction->GetCostConfigEntry().GetSacrificeCards();
	if (pSacrificed && pSacrificed->GetSize() > 0)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pSacrificed->GetAt(0));
		if (pCreature)
			nX = GET_INTEGER(pCreature->GetLastKnownToughness());
	}
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), ZOMBIE_Y_TOKEN_NAME, ZOMBIE_Y_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		SetBasePowerToughness(tokens.GetAt(i), nX, nX, FALSE);
	return true;
}

//____________________________________________________________________________
//
CGutterSkulkerCard::CGutterSkulkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gutter Skulker"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
{
	// This creature can't be blocked as long as it's attacking alone. (when it attacks alone, it can't be blocked this turn)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingAloneEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGutterSkulkerCard::BeforeUnblockable));
	AddAbility(cpAbility.GetPointer());

	// Disturb {3}{U}
	// Not implemented: the engine can't transform a creature into an Aura (Gutter Shortcut).
}

bool CGutterSkulkerCard::BeforeUnblockable(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCreatureKeyword()->AddUnblockable(TRUE);
	return true;
}

CGutterShortcutCard::CGutterShortcutCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Gutter Shortcut"), CardType::EnchantCreature, nID)
{
	// The back face of Gutter Skulker (only shown; Disturb isn't implemented)
	AddCardType(CardType::Blue, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CHullbreakerHorrorCard::CHullbreakerHorrorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hullbreaker Horror"), CardType::Creature, CREATURE_TYPE2(Kraken, Horror), nID,
		_T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(7), Life(8))
{
	// Flash. This spell can't be countered.
	GetCardKeyword()->AddFlash(FALSE);
	GetCardKeyword()->AddCantBeCountered(FALSE);

	// Whenever you cast a spell, choose up to one - Return target spell you don't control to its owner's hand; or return target
	// nonland permanent to its owner's hand.
	// Partial: only the second mode (spells can't be returned to the hand).
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	cpAbility->GetTargeting().SetSubjectCount(0, 1);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHullbreakerHorrorCard::BeforeBounce));
	AddAbility(cpAbility.GetPointer());
}

bool CHullbreakerHorrorCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CLanternBearerCard::CLanternBearerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Lantern Bearer"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		BLUE_MANA_TEXT, Power(1), Life(1))
{
	// Flying
	// Disturb {2}{U}
	// Not implemented: the engine can't transform a creature into an Aura (Lanterns' Lift).
}

CLanternsLiftCard::CLanternsLiftCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Lanterns' Lift"), CardType::EnchantCreature, nID)
{
	// The back face of Lantern Bearer (only shown; Disturb isn't implemented)
	AddCardType(CardType::Blue, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CMischievousCatgeistCard::CMischievousCatgeistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mischievous Catgeist"), CardType::Creature, CREATURE_TYPE2(Cat, Spirit), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(1))
{
	// Whenever this creature deals combat damage to a player, draw a card.
	AddCombatDamagePlayerTrigger(this, &CMischievousCatgeistCard::BeforeDraw);

	// Disturb {2}{U}
	// Not implemented: the engine can't transform a creature into an Aura (Catlike Curiosity).
}

bool CMischievousCatgeistCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

CCatlikeCuriosityCard::CCatlikeCuriosityCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Catlike Curiosity"), CardType::EnchantCreature, nID)
{
	// The back face of Mischievous Catgeist (only shown; Disturb isn't implemented)
	AddCardType(CardType::Blue, CardType::_ColorMask);
}

//____________________________________________________________________________
//
COverchargedAmalgamCard::COverchargedAmalgamCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Overcharged Amalgam"), CardType::Creature, CREATURE_TYPE2(Zombie, Horror), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &COverchargedAmalgamCard::OnSelected))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Exploit. When this creature exploits a creature, counter target spell, activated ability, or triggered ability.
	// Partial: only spells, chosen as the exploit resolves (not a target).
	AddEnterTrigger(this, &COverchargedAmalgamCard::BeforeExploit);
}

bool COverchargedAmalgamCard::BeforeExploit(CAbilityAction* pAction)
{
	if (!Exploit(GetGame(), pAction->GetController()))
		return true;

	std::vector<SelectionEntry> entries;
	CStack& stack = GetGame()->GetStack();
	for (int i = 0; i < stack.GetStackSize(); ++i)
	{
		const CStackAbilityAction* pStackAction = stack.GetStackAction(i).GetPointer();
		if (!pStackAction || !pStackAction->IsSpell() || !pStackAction->GetAbility())
			continue;
		CCard* pCard = pStackAction->GetAbility()->GetCard();
		if (!pCard || pCard->GetZoneId() != ZoneId::Stack)
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Counter %s"), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pAction->GetController());
	return true;
}

void COverchargedAmalgamCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pSpell = (CCard*)it->dwContext;
		CStack& stack = GetGame()->GetStack();
		if (pSpell->GetZoneId() == ZoneId::Stack &&
			stack.CanCounterSpell(pSelectionPlayer, pSpell, TRUE, ZoneId::Graveyard, CardPlacement::Top))
			stack.CounterSpell(pSelectionPlayer, pSpell, TRUE, ZoneId::Graveyard, CardPlacement::Top);
	}
}

//____________________________________________________________________________
//
CPatchworkCrawlerCard::CPatchworkCrawlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Patchwork Crawler"), CardType::Creature, CREATURE_TYPE2(Zombie, Horror), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(2))
{
	// {2}{U}: Exile target creature card from your graveyard and put a +1/+1 counter on this creature.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") BLUE_MANA_TEXT, new AnyCreatureComparer, FALSE));

	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPatchworkCrawlerCard::BeforeExile));
	AddAbility(cpAbility.GetPointer());

	// This creature has all activated abilities of all creature cards exiled with it.
	// Not implemented: the engine can't grant the activated abilities of other cards.
}

bool CPatchworkCrawlerCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pCard);
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this);
	return false;
}

//____________________________________________________________________________
//
CRepositorySkaabCard::CRepositorySkaabCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Repository Skaab"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
{
	// Exploit. When this creature exploits a creature, return target instant or sorcery card from your graveyard to your hand.
	// Partial: the card is chosen as the exploit resolves (it isn't a target).
	AddEnterTrigger(this, &CRepositorySkaabCard::BeforeExploit);
}

bool CRepositorySkaabCard::BeforeExploit(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (Exploit(GetGame(), pController))
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 1, 1, CCardFilter::GetFilter(_T("instant cards or sorcery cards")),
			ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CScreamingSwarmCard::CScreamingSwarmCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Screaming Swarm"), CardType::Creature, CREATURE_TYPE2(Bird, Horror), nID,
		_T("5") BLUE_MANA_TEXT, Power(4), Life(4))
	, m_nTurn(-1)
{
	// Whenever you attack with one or more creatures, target player mills that many cards. (one trigger per combat; the attackers
	// are counted as it resolves)
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
									 CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
		cpAbility->GetTargeting().SetIncludePlayers(TRUE);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CScreamingSwarmCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CScreamingSwarmCard::BeforeMill));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}{U}: Put this card from your graveyard into your library second from the top. (as Teferi, Hero of Dominaria)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLUE_MANA_TEXT));

		cpAbility->SetGraveyardOnly();
		cpAbility->SetAbilityText(_T("Put this card into your library second from the top. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CScreamingSwarmCard::BeforeLibrary));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CScreamingSwarmCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, AttackSubject attacked) const
{
	if (GetGame()->GetGameTurnNumber() == m_nTurn)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CScreamingSwarmCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;
	CCountedCardContainer attackers;
	GetAttackingCreatures(pAction->GetController(), attackers);
	if (attackers.GetSize() > 0)
		Mill(pPlayer, attackers.GetSize());
	return false;
}

bool CScreamingSwarmCard::BeforeLibrary(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Graveyard)
		return true;
	CZone* pLibrary = GetOwner()->GetZoneById(ZoneId::Library);
	CCountedCardContainer above;	// the card that will be over it
	if (pLibrary->GetSize() > 0)
		above.AddCard(pLibrary->GetAt(pLibrary->GetSize() - 1), CardPlacement::Top);

	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others).ApplyTo(this);
	if (GetZoneId() == ZoneId::Library && above.GetSize() > 0)
		pLibrary->ReorderCards(above, CardPlacement::Top);
	return true;
}

//____________________________________________________________________________
//
CSelhoffEntomberCard::CSelhoffEntomberCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Selhoff Entomber"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// {T}, Discard a creature card: Draw a card.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T(""), 1));

	cpAbility->AddTapCost();
	cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("creatures")));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CSkywarpSkaabCard::CSkywarpSkaabCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Skywarp Skaab"), CardType::Creature, CREATURE_TYPE2(Zombie, Drake), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(5))
{
	// When this creature enters, you may exile two creature cards from your graveyard. If you do, draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSkywarpSkaabCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSkywarpSkaabCard::BeforeExile));
	AddAbility(cpAbility.GetPointer());
}

bool CSkywarpSkaabCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return CountCreatureCardsInGraveyard(GetController()) >= 2;
}

bool CSkywarpSkaabCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nBefore = CountCreatureCardsInGraveyard(pController);
	if (nBefore < 2)
		return true;
	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 2, 2, CCardFilter::GetFilter(_T("creatures")), ZoneId::Exile, MoveType::Others);
	if (nBefore - CountCreatureCardsInGraveyard(pController) >= 2)
		DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CSteelcladSpiritCard::CSteelcladSpiritCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Steelclad Spirit"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("1") BLUE_MANA_TEXT, Power(3), Life(3))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// Whenever an enchantment you control enters, this creature can attack this turn as though it didn't have defender.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSteelcladSpiritCard::BeforeAttack));
	AddAbility(cpAbility.GetPointer());
}

bool CSteelcladSpiritCard::BeforeAttack(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCreatureKeyword()->AddDefenderMayAttack(TRUE);
	return true;
}

//____________________________________________________________________________
//
CStitchedAssistantCard::CStitchedAssistantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stitched Assistant"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(2))
{
	// Exploit. When this creature exploits a creature, scry 1, then draw a card.
	AddEnterTrigger(this, &CStitchedAssistantCard::BeforeExploit);
}

bool CStitchedAssistantCard::BeforeExploit(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (Exploit(GetGame(), pController))
	{
		CScryModifier(GetGame(), 1, this).ApplyTo(pController);
		DrawCards(GetGame(), pController, 1);
	}
	return true;
}

//____________________________________________________________________________
//
CStormchaserDrakeCard::CStormchaserDrakeCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Stormchaser Drake"), CardType::Creature, CREATURE_TYPE(Drake), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// Whenever this creature becomes the target of a spell you control, draw a card. (as the heroic of Theros Beyond Death)
	AddHeroicPumpTrigger(this, &CStormchaserDrakeCard::SetTargetedContext, &CStormchaserDrakeCard::BeforeDraw);
}

bool CStormchaserDrakeCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const
{
	return IsYourSpellOnTop(GetGame(), pPlayer, GetController()) == TRUE;
}

bool CStormchaserDrakeCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CWanderlightSpiritCard::CWanderlightSpiritCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Wanderlight Spirit"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(3))
{
	// Flying. This creature can block only creatures with flying.
	GetCreatureKeyword()->AddCanOnlyBlockFlying(FALSE);
}

//____________________________________________________________________________
//
CWhisperingWizardCard::CWhisperingWizardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Whispering Wizard"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(2))
	, m_nTurn(-1)
{
	// Whenever you cast a noncreature spell, create a 1/1 white Spirit creature token with flying. This ability triggers only once
	// each turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("non-creatures")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWhisperingWizardCard::SetSpellContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWhisperingWizardCard::BeforeSpirit));
	AddAbility(cpAbility.GetPointer());
}

bool CWhisperingWizardCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (GetGame()->GetGameTurnNumber() == m_nTurn)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CWhisperingWizardCard::BeforeSpirit(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SPIRIT_S_TOKEN_NAME, SPIRIT_S_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CWretchedThrongCard::CWretchedThrongCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wretched Throng"), CardType::Creature, CREATURE_TYPE2(Zombie, Horror), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
	, m_ThrongFilter(_T("a card named Wretched Throng"), _T("cards named Wretched Throng"), new CardNameComparer(_T("Wretched Throng")))
{
	// When this creature dies, you may search your library for a card named Wretched Throng, reveal it, put it into your hand, then
	// shuffle.
	AddDiesTrigger(this, &CWretchedThrongCard::BeforeSearch);
}

bool CWretchedThrongCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_ThrongFilter);
	return true;
}

//____________________________________________________________________________
//
#define HUMAN_SOLDIER_B_TOKEN_NAME	_T("Human Soldier (B)")
#define HUMAN_SOLDIER_B_TOKEN_ID	55227

//____________________________________________________________________________
//
CAncientLumberknotCard::CAncientLumberknotCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ancient Lumberknot"), CardType::Creature, CREATURE_TYPE(Treefolk), nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(1), Life(4))
{
	// Each creature you control with toughness greater than its power assigns combat damage equal to its toughness rather than its
	// power. (as Assault Formation)
	// Partial: all the creatures you control assign combat damage equal to their toughness.
	counted_ptr<CPlayerEffectEnchantment> cpAbility(
		::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::ToughnessCombatDamage));
	cpAbility->SetAffectControllerOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CAnjeMaidofDishonorCard::CAnjeMaidofDishonorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Anje, Maid of Dishonor"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Vampire), nID,
		_T("2") BLACK_MANA_TEXT RED_MANA_TEXT, Power(4), Life(5))
	, m_SacrificeFilter(_T("another creature or a Blood token"), _T("other creatures or Blood tokens"),
		new OrCardComparer(new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))),
			new CardTypeComparer(CardType::Blood, false)))
	, m_nTurn(-1)
{
	// Whenever Anje and/or one or more other Vampires you control enter, create a Blood token. This ability triggers only once each
	// turn.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));

		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
			new AndCardComparer(new AnyCreatureComparer, new CreatureTypeComparer(CREATURE_TYPE(Vampire), false)));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAnjeMaidofDishonorCard::SetEnterContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAnjeMaidofDishonorCard::BeforeBlood));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}, Sacrifice another creature or a Blood token: Each opponent loses 2 life and you gain 2 life.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));

		cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
		cpAbility->SetAbilityText(_T("Each opponent loses 2 life and you gain 2 life. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAnjeMaidofDishonorCard::BeforeDrain));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CAnjeMaidofDishonorCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (GetGame()->GetGameTurnNumber() == m_nTurn)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CAnjeMaidofDishonorCard::BeforeBlood(CAbilityAction* pAction)
{
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CAnjeMaidofDishonorCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 2, TRUE);
	return true;
}

//____________________________________________________________________________
//
CBloodServitorCard::CBloodServitorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blood Servitor"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("3"), Power(2), Life(2))
{
	// When this creature enters, create a Blood token.
	AddEnterTrigger(this, &CBloodServitorCard::BeforeBlood);
}

bool CBloodServitorCard::BeforeBlood(CAbilityAction* pAction)
{
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBloodtitheHarvesterCard::CBloodtitheHarvesterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bloodtithe Harvester"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		BLACK_MANA_TEXT RED_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, create a Blood token.
	AddEnterTrigger(this, &CBloodtitheHarvesterCard::BeforeBlood);

	// {T}, Sacrifice this creature: Target creature gets -X/-X until end of turn, where X is twice the number of Blood tokens you
	// control. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new AnyCreatureComparer, FALSE));

	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBloodtitheHarvesterCard::BeforeShrink));
	AddAbility(cpAbility.GetPointer());
}

bool CBloodtitheHarvesterCard::BeforeBlood(CAbilityAction* pAction)
{
	CreateBlood(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CBloodtitheHarvesterCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	int nX = 2 * CCardFilter::GetFilter(_T("Bloods"))->CountIncluded(pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	if (nX > 0)
		PumpCreature(pCard, -nX, -nX);
	return false;
}

//____________________________________________________________________________
//
CBrineComberCard::CBrineComberCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Brine Comber"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(1), Life(1))
{
	// Whenever this creature enters or becomes the target of an Aura spell, create a 1/1 white Spirit creature token with flying.
	AddEnterTrigger(this, &CBrineComberCard::BeforeSpirit);
	AddHeroicPumpTrigger(this, &CBrineComberCard::SetAuraContext, &CBrineComberCard::BeforeSpirit);

	// Disturb {W}{U}
	// Not implemented: the engine can't transform a creature into an Aura (Brinebound Gift).
}

bool CBrineComberCard::SetAuraContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const
{
	// (as Druid of Horns: the spell on top of the stack)
	const CStackAbilityAction* pTop = GetGame()->GetStack().GetTopAction();
	if (!pTop || !pTop->IsSpell() || !pTop->GetAbility() || !pTop->GetAbility()->GetCard())
		return false;
	return (pTop->GetAbility()->GetCard()->GetCardType() & CardType::_Aura).Any();
}

bool CBrineComberCard::BeforeSpirit(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SPIRIT_S_TOKEN_NAME, SPIRIT_S_TOKEN_ID, 1);
	return true;
}

CBrineboundGiftCard::CBrineboundGiftCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Brinebound Gift"), CardType::EnchantCreature, nID)
{
	// The back face of Brine Comber (only shown; Disturb isn't implemented)
	AddCardType(CardType::White | CardType::Blue, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CChildofthePackCard::CChildofthePackCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Child of the Pack"), CardType::Creature, CREATURE_TYPE2(Human, Werewolf), nID,
		_T("2") RED_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(5), Power(5), Life(5), _T("Savage Packmate"))
	, m_DayNight(this)
{
	// {2}{R}{G}: Create a 2/2 green Wolf creature token.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") RED_MANA_TEXT GREEN_MANA_TEXT));

		cpAbility->SetAbilityText(_T("Create a 2/2 green Wolf creature token. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CChildofthePackCard::BeforeWolf));
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		AddAbility(cpAbility.GetPointer());
	}

	// Savage Packmate: Trample. Other creatures you control get +1/+0.
	SetSecondFaceKeywords(this, CreatureKeyword::Trample);
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new NegateCardComparer(new SpecificCardComparer(this)), new BackFaceUpComparer(this)),
				Power(+1), Life(+0), CreatureKeyword::Null));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Daybound (CDayNightSupport)
	SetSecondFaceTypes(this, SingleCreatureType::Null, SingleCreatureType::Human);
}

bool CChildofthePackCard::BeforeWolf(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), WOLF_K_TOKEN_NAME, WOLF_K_TOKEN_ID, 1);
	return true;
}

CSavagePackmateCard::CSavagePackmateCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Savage Packmate"), CardType::Creature, CREATURE_TYPE(Werewolf), nID,
		_T(""), Power(5), Life(5), Power(2), Life(5), _T("Child of the Pack"))
{
	AddCardType(CardType::Red | CardType::Green, CardType::_ColorMask);
	GetCreatureKeyword()->AddTrample(FALSE);
}

//____________________________________________________________________________
//
CDorotheaVengefulVictimCard::CDorotheaVengefulVictimCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Dorothea, Vengeful Victim"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Spirit), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(4))
{
	// When Dorothea attacks or blocks, sacrifice it at end of combat. (as the decayed Zombie (W) tokens)
	AddSelfAttackTrigger(this, &CDorotheaVengefulVictimCard::BeforeSchedule);
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
							   CWhenSelfAttackedBlocked::BlockEventCallback,
							   &CWhenSelfAttackedBlocked::SetBlockingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDorotheaVengefulVictimCard::BeforeSchedule));
		AddAbility(cpAbility.GetPointer());
	}

	// Disturb {1}{W}{U}
	// Not implemented: the engine can't transform a creature into an Aura (Dorothea's Retribution).
}

bool CDorotheaVengefulVictimCard::BeforeSchedule(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	CScheduledCardModifier pModifier = CScheduledCardModifier(GetGame(),
		new CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice),
		TurnNumberDelta(+0), NodeId::EndOfCombatStep, true, CScheduledCardModifier::Operation::ApplyToLater,
		CScheduledCardModifier::DeltaOption::ActivePlayerTurn);
	pModifier.ApplyTo(this);
	return true;
}

CDorotheasRetributionCard::CDorotheasRetributionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Dorothea's Retribution"), CardType::EnchantCreature, nID)
{
	// The back face of Dorothea, Vengeful Victim (only shown; Disturb isn't implemented)
	AddCardType(CardType::White | CardType::Blue, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CEdgarCharmedGroomCard::CEdgarCharmedGroomCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Edgar, Charmed Groom"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Vampire, Noble), nID,
		_T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
{
	// Other Vampires you control get +1/+1.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Vampire), false), new NegateCardComparer(new SpecificCardComparer(this))),
			Power(+1), Life(+1), CreatureKeyword::Null));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());

	// When Edgar dies, return it to the battlefield transformed under its owner's control.
	// Not implemented: the engine can't transform a creature into an artifact (Edgar Markov's Coffin).
}

CEdgarMarkovsCoffinCard::CEdgarMarkovsCoffinCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Edgar Markov's Coffin"), CardType::Artifact | CardType::Legendary, nID)
{
	// The back face of Edgar, Charmed Groom (only shown; it doesn't transform)
	AddCardType(CardType::White | CardType::Black, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CForebodingStatueCard::CForebodingStatueCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Foreboding Statue"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("3"), Power(1), Life(2), Power(5), Life(5), _T("Forsaken Thresher"))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CForebodingStatueCard::OnSelected))
	, m_nTurn(-1)
{
	// {T}: Add one mana of any color. Put an omen counter on this creature. (the counter as Altar of the Pantheon gains life)
	LPCTSTR manas[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, manas[i]));
		cpAbility->AddTapCost();
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CForebodingStatueCard::BeforeOmen));
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, if there are three or more omen counters on this creature, untap it, then transform it.
	AddStepTrigger(this, NodeId::EndStep, false, &CForebodingStatueCard::SetEndContext, &CForebodingStatueCard::BeforeTransform);

	// Forsaken Thresher: At the beginning of your first main phase, add one mana of any color.
	AddStepTrigger(this, NodeId::MainPhaseStep, false, &CForebodingStatueCard::SetMainContext, &CForebodingStatueCard::BeforeMana);
}

bool CForebodingStatueCard::BeforeOmen(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("omen counter"), +1).ApplyTo(this);
	return true;
}

bool CForebodingStatueCard::SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return !GetOrientation()->IsSecondFaced() && CountCounters(this, _T("omen counter")) >= 3;
}

bool CForebodingStatueCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield || GetOrientation()->IsSecondFaced())
		return true;
	CCardOrientationModifier(FALSE).ApplyTo(this);
	CFaceTransformModifier().ApplyTo(this);
	return true;
}

bool CForebodingStatueCard::SetMainContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	// The first main phase of the turn only
	if (!GetOrientation()->IsSecondFaced() || GetGame()->GetGameTurnNumber() == m_nTurn)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CForebodingStatueCard::BeforeMana(CAbilityAction* pAction)
{
	LPCTSTR texts[] = { _T("Add {W}"), _T("Add {U}"), _T("Add {B}"), _T("Add {R}"), _T("Add {G}") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 5; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.strText = texts[i];
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CForebodingStatueCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	LPCTSTR manas[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && it->dwContext < 5)
			CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(manas[it->dwContext])).ApplyTo(pSelectionPlayer);
}

CForsakenThresherCard::CForsakenThresherCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Forsaken Thresher"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T(""), Power(5), Life(5), Power(1), Life(2), _T("Foreboding Statue"))
{
}

//____________________________________________________________________________
//
CHalanaandAlenaPartnersCard::CHalanaandAlenaPartnersCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Halana and Alena, Partners"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Ranger), nID,
		_T("2") RED_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(3))
{
	// Reach, first strike
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// At the beginning of combat on your turn, put X +1/+1 counters on another target creature you control, where X is Halana and
	// Alena's power. That creature gains haste until end of turn.
	CTargeting* pTargeting = AddStepTargetTrigger<CHalanaandAlenaPartnersCard>(this, NodeId::BeginningOfCombatStep, NULL,
		&CHalanaandAlenaPartnersCard::BeforeCounters, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CHalanaandAlenaPartnersCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	int nX = GET_INTEGER(GetPower());
	if (nX > 0)
		AddPlusCounter(pCard, nX);
	PumpCreature(pCard, 0, 0, CreatureKeyword::Haste);
	return false;
}

//____________________________________________________________________________
//
CMarkovPurifierCard::CMarkovPurifierCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Markov Purifier"), CardType::Creature, CREATURE_TYPE2(Vampire, Cleric), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(3))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// At the beginning of your end step, if you gained life this turn, you may pay {2}. If you do, draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));

	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("2"));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMarkovPurifierCard::SetEndContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMarkovPurifierCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CMarkovPurifierCard::SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetController()->GetLifeGainThisTurn() > Life(0);
}

bool CMarkovPurifierCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CMarkovWaltzerCard::CMarkovWaltzerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Markov Waltzer"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("2") RED_MANA_TEXT WHITE_MANA_TEXT, Power(1), Life(3))
{
	// Flying, haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// At the beginning of combat on your turn, up to two target creatures you control each get +1/+0 until end of turn.
	CTargeting* pTargeting = AddStepTargetTrigger<CMarkovWaltzerCard>(this, NodeId::BeginningOfCombatStep, NULL,
		&CMarkovWaltzerCard::BeforePump, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 2);
}

bool CMarkovWaltzerCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			PumpCreature(targets.GetAt(i), +1, 0);
	return false;
}

//____________________________________________________________________________
//
COdricBloodCursedCard::COdricBloodCursedCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Odric, Blood-Cursed"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Vampire, Soldier), nID,
		_T("1") RED_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	// When Odric enters, create X Blood tokens, where X is the number of abilities from among flying, first strike, double strike,
	// deathtouch, haste, hexproof, indestructible, lifelink, menace, reach, trample, and vigilance found among creatures you control.
	AddEnterTrigger(this, &COdricBloodCursedCard::BeforeBlood);
}

bool COdricBloodCursedCard::BeforeBlood(CAbilityAction* pAction)
{
	CreatureKeyword creatureKeywords[] = { CreatureKeyword::Flying, CreatureKeyword::FirstStrike, CreatureKeyword::DoubleStrike,
		CreatureKeyword::Haste, CreatureKeyword::CantBeBlockedBy1, CreatureKeyword::Reach, CreatureKeyword::Trample, CreatureKeyword::Vigilance };
	const int nCreatureKeywords = 8;
	bool bFound[12] = { false };

	const CCountedCardContainer& battlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
	{
		CCard* pCard = battlefield.GetAt(i);
		if (!pCard->GetCardType().IsCreature())
			continue;
		for (int k = 0; k < nCreatureKeywords; ++k)
			if (CreatureKeywordComparer(creatureKeywords[k], false)(pCard))
				bFound[k] = true;
		if (pCard->GetCardKeyword()->HasDeathtouch())
			bFound[8] = true;
		if (pCard->GetCardKeyword()->HasHexproof())
			bFound[9] = true;
		if (pCard->GetCardKeyword()->HasIndestructible())
			bFound[10] = true;
		if (pCard->GetCardKeyword()->HasLifelink())
			bFound[11] = true;
	}
	int nX = 0;
	for (int k = 0; k < 12; ++k)
		if (bFound[k])
			++nX;
	if (nX > 0)
		CreateBlood(GetGame(), pAction->GetController(), nX);
	return true;
}

//____________________________________________________________________________
//
COldRutsteinCard::COldRutsteinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Old Rutstein"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Peasant), nID,
		_T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(1), Life(4))
{
	// When Old Rutstein enters and at the beginning of your upkeep, mill a card. If a land card is milled this way, create a
	// Treasure token. If a creature card is milled this way, create a 1/1 green Insect creature token. If a noncreature, nonland
	// card is milled this way, create a Blood token.
	AddEnterTrigger(this, &COldRutsteinCard::BeforeMill);
	AddStepTrigger<COldRutsteinCard>(this, NodeId::UpkeepStep, false, NULL, &COldRutsteinCard::BeforeMill);
}

bool COldRutsteinCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;
	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);
	Mill(pController, 1);
	if (pTop->GetZoneId() != ZoneId::Graveyard)
		return true;
	if (pTop->GetCardType().IsLand())
		CreateTreasure(GetGame(), pController, 1);
	if (pTop->GetCardType().IsCreature())
		CreateTokens(GetGame(), pController, INSECT_J_TOKEN_NAME, INSECT_J_TOKEN_ID, 1);
	if (!pTop->GetCardType().IsLand() && !pTop->GetCardType().IsCreature())
		CreateBlood(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
COliviaCrimsonBrideCard::COliviaCrimsonBrideCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Olivia, Crimson Bride"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Vampire, Noble), nID,
		_T("4") BLACK_MANA_TEXT RED_MANA_TEXT, Power(3), Life(4))
{
	// Flying, haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever Olivia attacks, return target creature card from your graveyard to the battlefield tapped and attacking. It gains
	// "When you don't control a legendary Vampire, exile this creature."
	// Partial: it returns tapped but not attacking, and without the exile ability.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &COliviaCrimsonBrideCard::BeforeReturn, Characteristic::Positive);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool COliviaCrimsonBrideCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController());
		pModifier.SetTapped(TRUE);
		pModifier.ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CRunoStromkirkCard::CRunoStromkirkCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Runo Stromkirk"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Vampire, Cleric), nID,
		_T("1") BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(1), Life(4), Power(3), Life(5), _T("Krothuss, Lord of the Deep"))
{
	// Flying (both faces)
	GetCreatureKeyword()->AddFlying(FALSE);

	// When Runo enters, put up to one target creature card from your graveyard on top of your library.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CRunoStromkirkCard::BeforeTop, false, Characteristic::Positive);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);

	// At the beginning of your upkeep, look at the top card of your library. You may reveal that card. If a creature card with mana
	// value 6 or greater is revealed this way, transform Runo.
	// Partial: the card is always revealed.
	AddStepTrigger(this, NodeId::UpkeepStep, false, &CRunoStromkirkCard::SetUpkeepContext, &CRunoStromkirkCard::BeforeLook);

	// Krothuss, Lord of the Deep: Whenever Krothuss attacks, create a tapped and attacking token that's a copy of another target
	// attacking creature. If that creature is a Kraken, Leviathan, Octopus, or Serpent, create two of those tokens instead.
	// Partial: the tokens enter untapped and not attacking.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
									 CWhenSelfAttackedBlocked::AttackEventCallback,
									 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRunoStromkirkCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRunoStromkirkCard::BeforeCopy));
		AddAbility(cpAbility.GetPointer());
	}
	SetSecondFaceTypes(this, SingleCreatureType::Kraken, SingleCreatureType::Vampire, SingleCreatureType::Cleric);
	AddCreatureModifier(new CCreatureTypeModifier(SingleCreatureType::Horror, TRUE));
}

bool CRunoStromkirkCard::BeforeTop(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others).ApplyTo(pCard);
	return false;
}

bool CRunoStromkirkCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return !GetOrientation()->IsSecondFaced();
}

bool CRunoStromkirkCard::BeforeLook(CAbilityAction* pAction)
{
	CZone* pLibrary = pAction->GetController()->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;
	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);
	if (pTop->GetCardType().IsCreature() && pTop->GetConvertedManaCost() >= 6 &&
		GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		CFaceTransformModifier().ApplyTo(this);
	return true;
}

bool CRunoStromkirkCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return GetOrientation()->IsSecondFaced() == TRUE;
}

bool CRunoStromkirkCard::BeforeCopy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	BOOL bSea = CreatureTypeComparer(CREATURE_TYPE4(Kraken, Leviathan, Octopus, Serpent), false)(pCard);
	for (int i = 0; i < (bSea ? 2 : 1); ++i)
		CCardCopyModifier(GetGame(), this).ApplyTo(pCard);
	return false;
}

CKrothussLordoftheDeepCard::CKrothussLordoftheDeepCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Krothuss, Lord of the Deep"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Kraken, Horror), nID,
		_T(""), Power(3), Life(5), Power(1), Life(4), _T("Runo Stromkirk"))
{
	AddCardType(CardType::Blue | CardType::Black, CardType::_ColorMask);
	GetCreatureKeyword()->AddFlying(FALSE);
}

//____________________________________________________________________________
//
CSigardianPaladinCard::CSigardianPaladinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sigardian Paladin"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("2") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
	, m_nTurn(-1)
{
	// As long as you've put one or more +1/+1 counters on a creature this turn, this creature has trample and lifelink. (the first
	// time you put them each turn, it gains trample and lifelink until end of turn, as Fathom Mage)
	// Partial: any +1/+1 counter put on a creature you control counts (not the counters you put on other players' creatures).
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().SetOnIncreaseOnly(TRUE);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSigardianPaladinCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// {1}{G}{W}: Target creature you control with a +1/+1 counter on it gains trample and lifelink until end of turn.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1") GREEN_MANA_TEXT WHITE_MANA_TEXT,
				new AndCardComparer(new AnyCreatureComparer, new CardCounterComparer<std::greater_equal<int>>(_T("+1/+1"), 1)), FALSE));

		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSigardianPaladinCard::BeforeKeywords));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSigardianPaladinCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name, int old, int n_value)
{
	// The effect is applied here (without the stack); the ability itself doesn't trigger
	if (!pFromCard || n_value <= old || _tcscmp(name, _T("+1/+1")) != 0 || !pFromCard->GetCardType().IsCreature())
		return false;
	if (GetGame()->GetGameTurnNumber() == m_nTurn || GetZoneId() != ZoneId::Battlefield)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	PumpCreature(this, 0, 0, CreatureKeyword::Trample);
	GainCardKeyword(this, CardKeyword::Lifelink);
	return false;
}

bool CSigardianPaladinCard::BeforeSelfKeywords(CAbilityAction* pAction)
{
	return true;
}

bool CSigardianPaladinCard::BeforeKeywords(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	PumpCreature(pCard, 0, 0, CreatureKeyword::Trample);
	GainCardKeyword(pCard, CardKeyword::Lifelink);
	return false;
}

//____________________________________________________________________________
//
CSkullSkaabCard::CSkullSkaabCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skull Skaab"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Exploit. Whenever a creature you control exploits a nontoken creature, create a 2/2 black Zombie creature token.
	// Partial: only when this creature exploits.
	AddEnterTrigger(this, &CSkullSkaabCard::BeforeExploit);
}

bool CSkullSkaabCard::BeforeExploit(CAbilityAction* pAction)
{
	CCard* pSacrificed = Exploit(GetGame(), pAction->GetController());
	if (pSacrificed && !pSacrificed->GetCardType().IsToken())
		CreateTokens(GetGame(), pAction->GetController(), ZOMBIE_P_TOKEN_NAME, ZOMBIE_P_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CTorensFistoftheAngelsCard::CTorensFistoftheAngelsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Torens, Fist of the Angels"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Cleric), nID,
		_T("1") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Training
	AddTraining(this, &CTorensFistoftheAngelsCard::BeforeTraining);

	// Whenever you cast a creature spell, create a 1/1 green and white Human Soldier creature token with training.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTorensFistoftheAngelsCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool CTorensFistoftheAngelsCard::BeforeTraining(CAbilityAction* pAction)
{
	DoTraining(this);
	return true;
}

bool CTorensFistoftheAngelsCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), HUMAN_SOLDIER_B_TOKEN_NAME, HUMAN_SOLDIER_B_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CVilespawnSpiderCard::CVilespawnSpiderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vilespawn Spider"), CardType::Creature, CREATURE_TYPE(Spider), nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(3))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// At the beginning of your upkeep, mill a card.
	AddStepTrigger<CVilespawnSpiderCard>(this, NodeId::UpkeepStep, false, NULL, &CVilespawnSpiderCard::BeforeMill);

	// {2}{G}{U}, {T}, Sacrifice this creature: Create a 1/1 green Insect creature token for each creature card in your graveyard.
	// Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT));

	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Create a 1/1 green Insect creature token for each creature card in your graveyard. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVilespawnSpiderCard::BeforeInsects));
	AddAbility(cpAbility.GetPointer());
}

bool CVilespawnSpiderCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 1);
	return true;
}

bool CVilespawnSpiderCard::BeforeInsects(CAbilityAction* pAction)
{
	int n = CountCreatureCardsInGraveyard(pAction->GetController());
	if (n > 0)
		CreateTokens(GetGame(), pAction->GetController(), INSECT_J_TOKEN_NAME, INSECT_J_TOKEN_ID, n);
	return true;
}

//____________________________________________________________________________
//
CWanderingMindCard::CWanderingMindCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Wandering Mind"), CardType::Creature, CREATURE_TYPE(Horror), nID,
		_T("1") BLUE_MANA_TEXT RED_MANA_TEXT, Power(2), Life(1))
	, m_NoncreatureNonlandFilter(_T("a noncreature, nonland card"), _T("noncreature, nonland cards"),
		new AndCardComparer(new NegateCardComparer(new CardTypeComparer(CardType::Creature, false)),
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false))))
{
	// When this creature enters, look at the top six cards of your library. You may reveal a noncreature, nonland card from among
	// them and put it into your hand. Put the rest on the bottom of your library in a random order. (partial: in the order you
	// choose)
	AddEnterTrigger(this, &CWanderingMindCard::BeforeLook);
}

bool CWanderingMindCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 6, 0, 1, &m_NoncreatureNonlandFilter);
	return true;
}

//____________________________________________________________________________
//
