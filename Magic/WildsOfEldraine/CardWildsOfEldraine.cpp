#include "stdafx.h"
#include "CardWildsOfEldraine.h"

#define new DEBUG_NEW

#define DEFINE_CARD(C)	\
	if (!_tcslen(strCardName))	\
	{ cardClassNames.push_back(_T(#C)); }	\
	else	\
	if (!_tcsicmp(strCardName, _T(#C))) { cpCard = counted_ptr<CCard>(new C(pGame, uID)); break; }

//____________________________________________________________________________
//
// Helpers (from Ixalan, see no_vale/PATRONES_MOTOR.md)

// Sagas, the Classes of Adventures in the Forgotten Realms and the combat damage trigger
#define SAGA_CHAPTER(n, C, f)	m_Saga.AddChapter(n, CAbility::ResolutionStartedCallback(this, &C::f))
typedef
	TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
					   CWhenSelfDamageDealt::PlayerEventCallback, &CWhenSelfDamageDealt::SetPlayerEventCallback > AfrCombatDamageAbility;


#define CLASS_LEVEL_TRIGGER_ID		60390	// + the level (60392, 60393)
#define CLASS_LEVEL_COUNTER			_T("level counter")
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
#define BOAR_D_TOKEN_NAME		_T("Boar (D)")
#define BOAR_D_TOKEN_ID			55221
#define WOLF_N_TOKEN_NAME				_T("Wolf (N)")
#define WOLF_N_TOKEN_ID					55222
#define DRAGON_ILLUSION_A_TOKEN_NAME	_T("Dragon Illusion (A)")
#define DRAGON_ILLUSION_A_TOKEN_ID		55223
#define SLUG_A_TOKEN_NAME		_T("Slug (A)")
#define SLUG_A_TOKEN_ID			55224
#define BLOOD_BAT_TOKEN_NAME	_T("Blood (Bat)")
#define BLOOD_BAT_TOKEN_ID		64194
#define ZOMBIE_Y_TOKEN_NAME		_T("Zombie (Y)")
#define ZOMBIE_Y_TOKEN_ID		55225
#define HUMAN_SOLDIER_B_TOKEN_NAME	_T("Human Soldier (B)")
#define HUMAN_SOLDIER_B_TOKEN_ID	55227
#define SPIRIT_V_TOKEN_NAME		_T("Spirit (V)")
#define SPIRIT_V_TOKEN_ID		55228
#define NINJA_A_TOKEN_NAME			_T("Ninja (A)")
#define NINJA_A_TOKEN_ID			55229
#define SAMURAI_A_TOKEN_NAME		_T("Samurai (A)")
#define SAMURAI_A_TOKEN_ID			55230
#define TAMIYOS_NOTEBOOK_TOKEN_NAME	_T("Tamiyo's Notebook")
#define TAMIYOS_NOTEBOOK_TOKEN_ID	55231
#define HUMAN_MONK_A_TOKEN_NAME		_T("Human Monk (A)")
#define HUMAN_MONK_A_TOKEN_ID		55232
#define GOBLIN_SHAMAN_A_TOKEN_NAME	_T("Goblin Shaman (A)")
#define GOBLIN_SHAMAN_A_TOKEN_ID	55233
#define SPIRIT_W_TOKEN_NAME			_T("Spirit (W)")
#define SPIRIT_W_TOKEN_ID			55234
#define RAT_ROGUE_A_TOKEN_NAME		_T("Rat Rogue (A)")
#define RAT_ROGUE_A_TOKEN_ID		55235
#define PILOT_A_TOKEN_NAME			_T("Pilot (A)")
#define PILOT_A_TOKEN_ID			55236
#define SPIRIT_AJ_TOKEN_NAME		_T("Spirit (AJ)")
#define SPIRIT_AJ_TOKEN_ID			64196
#define SPIRIT_AK_TOKEN_NAME		_T("Spirit (AK)")
#define SPIRIT_AK_TOKEN_ID			64197
#define SPIRIT_AL_TOKEN_NAME		_T("Spirit (AL)")
#define SPIRIT_AL_TOKEN_ID			64198
#define CONSTRUCT_F_TOKEN_NAME		_T("Construct (F)")
#define CONSTRUCT_F_TOKEN_ID		55237
#define SPIRIT_X_TOKEN_NAME			_T("Spirit (X)")
#define SPIRIT_X_TOKEN_ID			55238
#define SPIRIT_Y_TOKEN_NAME			_T("Spirit (Y)")
#define SPIRIT_Y_TOKEN_ID			55239
#define DRAGON_SPIRIT_A_TOKEN_NAME	_T("Dragon Spirit (A)")
#define DRAGON_SPIRIT_A_TOKEN_ID	55240
#define CONSTRUCT_G_TOKEN_NAME		_T("Construct (G)")
#define CONSTRUCT_G_TOKEN_ID		55241
#define KEIMI_TOKEN_NAME			_T("Keimi")
#define KEIMI_TOKEN_ID				55242
#define ANGEL_K_TOKEN_NAME			_T("Angel (K)")
#define ANGEL_K_TOKEN_ID			55070
#define RHINO_WARRIOR_A_TOKEN_NAME	_T("Rhino Warrior (A)")
#define RHINO_WARRIOR_A_TOKEN_ID	55243
#define CITIZEN_C_TOKEN_NAME		_T("Citizen (C)")
#define CITIZEN_C_TOKEN_ID			55244
#define FISH_A_TOKEN_NAME			_T("Fish (A)")
#define FISH_A_TOKEN_ID				55245
#define SPIRIT_Z_TOKEN_NAME			_T("Spirit (Z)")
#define SPIRIT_Z_TOKEN_ID			55246
#define SOUL_COUNTER_SNC			_T("soul counter")
#define STASH_COUNTER		_T("stash counter")
#define OGRE_WARRIOR_A_TOKEN_NAME		_T("Ogre Warrior (A)")
#define OGRE_WARRIOR_A_TOKEN_ID			55247
#define WIZARD_B_TOKEN_NAME		_T("Wizard (B)")
#define WIZARD_B_TOKEN_ID		55248
#define ROGUE_A_TOKEN_NAME		_T("Rogue (A)")
#define ROGUE_A_TOKEN_ID		55249
#define CAPENNA_EXPRESS_VEHICLE_NAME		_T("Capenna Express (Vehicle)")
#define CAPENNA_EXPRESS_VEHICLE_ID			64199
#define GETAWAY_CAR_VEHICLE_NAME			_T("Getaway Car (Vehicle)")
#define GETAWAY_CAR_VEHICLE_ID				64200
#define HOARD_HAULER_VEHICLE_NAME			_T("Hoard Hauler (Vehicle)")
#define HOARD_HAULER_VEHICLE_ID				64201
#define MYSTERIOUS_LIMOUSINE_VEHICLE_NAME	_T("Mysterious Limousine (Vehicle)")
#define MYSTERIOUS_LIMOUSINE_VEHICLE_ID		64202
#define AJANI_SLEEPER_AGENT_EMBLEM_NAME		_T("Ajani, Sleeper Agent Emblem")
#define AJANI_SLEEPER_AGENT_EMBLEM_ID		61188
#define JAYA_FIERY_NEGOTIATOR_EMBLEM_NAME	_T("Jaya, Fiery Negotiator Emblem")
#define JAYA_FIERY_NEGOTIATOR_EMBLEM_ID		61189
#define KARN_LIVING_LEGACY_EMBLEM_NAME		_T("Karn, Living Legacy Emblem")
#define KARN_LIVING_LEGACY_EMBLEM_ID		61190
#define MONK_B_TOKEN_NAME					_T("Monk (B)")
#define MONK_B_TOKEN_ID						55250
#define DRAGON_A_TOKEN_NAME_DMU		_T("Dragon (A)")
#define DRAGON_A_TOKEN_ID_DMU		2735
#define BIRD_A_TOKEN_NAME_DMU		_T("Bird (A)")
#define BIRD_A_TOKEN_ID_DMU			2770
#define SAPROLING_K_TOKEN_NAME_DMU	_T("Saproling (K)")
#define SAPROLING_K_TOKEN_ID_DMU	62002
#define PHYREXIAN_A_TOKEN_NAME		_T("Phyrexian (A)")
#define PHYREXIAN_A_TOKEN_ID		55251
#define ORNITHOPTER_TOKEN_NAME		_T("Ornithopter")
#define ORNITHOPTER_TOKEN_ID		55252
#define GOLDEN_ARGOSY_VEHICLE_NAME				_T("Golden Argosy (Vehicle)")
#define GOLDEN_ARGOSY_VEHICLE_ID				64203
#define WEATHERLIGHT_COMPLEATED_VEHICLE_NAME	_T("Weatherlight Compleated (Vehicle)")
#define WEATHERLIGHT_COMPLEATED_VEHICLE_ID		64204
#define PHYRESIS_COUNTER						_T("phyresis counter")
#define SOLDIER_A_TOKEN_NAME_DMU	_T("Soldier (A)")
#define SOLDIER_A_TOKEN_ID_DMU		2713
#define BEAST_O_TOKEN_NAME_DMU		_T("Beast (O)")
#define BEAST_O_TOKEN_ID_DMU		55037
#define SOLDIER_A_TOKEN_NAME_DMU_W	_T("Soldier (A)")
#define SOLDIER_A_TOKEN_ID_DMU_W	2713
#define ELEMENTAL_AO_TOKEN_NAME_DMU	_T("Elemental (AO)")
#define ELEMENTAL_AO_TOKEN_ID_DMU	64094
#define GOBLIN_C_TOKEN_NAME_DMU		_T("Goblin (C)")
#define GOBLIN_C_TOKEN_ID_DMU		2702
#define BIRD_O_TOKEN_NAME_DMU		_T("Bird (O)")
#define BIRD_O_TOKEN_ID_DMU			55253
#define ELEMENTAL_ZE_TOKEN_NAME_DMU	_T("Elemental (ZE)")
#define ELEMENTAL_ZE_TOKEN_ID_DMU	55254
#define BEAR_A_TOKEN_NAME_BRO			_T("Bear (A)")
#define BEAR_A_TOKEN_ID_BRO				2830
#define ASSEMBLY_WORKER_AA_NAME_BRO		_T("Assembly-Worker (AA)")
#define ASSEMBLY_WORKER_AA_ID_BRO		64013
#define SAHEELI_FILIGREE_MASTER_EMBLEM_NAME		_T("Saheeli, Filigree Master Emblem")
#define SAHEELI_FILIGREE_MASTER_EMBLEM_ID		61191
#define SPIRIT_AM_TOKEN_NAME_BRO				_T("Spirit (AM)")
#define SPIRIT_AM_TOKEN_ID_BRO					55255
#define GOLEM_G_TOKEN_NAME_BRO			_T("Golem (G)")
#define GOLEM_G_TOKEN_ID_BRO			55256
#define ZOMBIE_Z_TOKEN_NAME_BRO			_T("Zombie (Z)")
#define ZOMBIE_Z_TOKEN_ID_BRO			55257
#define CONSTRUCT_AG_NAME_BRO			_T("Construct (AG)")
#define CONSTRUCT_AG_ID_BRO				64205
#define FOREST_DRYAD_A_TOKEN_NAME_BRO	_T("Forest Dryad (A)")
#define FOREST_DRYAD_A_TOKEN_ID_BRO		55258
#define SOLDIER_AC_TOKEN_NAME_BRO		_T("Soldier (AC)")
#define SOLDIER_AC_TOKEN_ID_BRO			55259
#define CONSTRUCT_H_TOKEN_NAME_BRO		_T("Construct (H)")
#define CONSTRUCT_H_TOKEN_ID_BRO		55260
#define ELEMENTAL_BB_TOKEN_NAME_BRO		_T("Elemental (BB)")
#define ELEMENTAL_BB_TOKEN_ID_BRO		64168
#define OIL_COUNTER						_T("oil counter")
#define REBEL_A_TOKEN_NAME_ONE			_T("Rebel (A)")
#define REBEL_A_TOKEN_ID_ONE			55261
#define PHYREXIAN_MITE_A_TOKEN_NAME_ONE	_T("Phyrexian Mite (A)")
#define PHYREXIAN_MITE_A_TOKEN_ID_ONE	55262
#define PHYREXIAN_BEAST_A_TOKEN_NAME_ONE	_T("Phyrexian Beast (A)")
#define PHYREXIAN_BEAST_A_TOKEN_ID_ONE	55263
#define DRONE_A_TOKEN_NAME_ONE				_T("Drone (A)")
#define DRONE_A_TOKEN_ID_ONE				55264
#define PHYREXIAN_HORROR_A_TOKEN_NAME_ONE	_T("Phyrexian Horror (A)")
#define PHYREXIAN_HORROR_A_TOKEN_ID_ONE		55265
#define SAMURAI_B_TOKEN_NAME_ONE			_T("Samurai (B)")
#define SAMURAI_B_TOKEN_ID_ONE				55266
#define KOTH_FIRE_OF_RESISTANCE_EMBLEM_NAME	_T("Koth, Fire of Resistance Emblem")
#define KOTH_FIRE_OF_RESISTANCE_EMBLEM_ID	61192
#define PHYREXIAN_GOBLIN_A_TOKEN_NAME_ONE	_T("Phyrexian Goblin (A)")
#define PHYREXIAN_GOBLIN_A_TOKEN_ID_ONE		55267
#define PHYREXIAN_GOLEM_A_TOKEN_NAME_ONE	_T("Phyrexian Golem (A)")
#define PHYREXIAN_GOLEM_A_TOKEN_ID_ONE		55268
#define PHYREXIAN_HORROR_B_TOKEN_NAME_ONE	_T("Phyrexian Horror (B)")
#define PHYREXIAN_HORROR_B_TOKEN_ID_ONE		55269
#define MELDWEB_STRIDER_VEHICLE_NAME		_T("Meldweb Strider (Vehicle)")
#define MELDWEB_STRIDER_VEHICLE_ID			64206
#define RIBSKIFF_VEHICLE_NAME				_T("Ribskiff (Vehicle)")
#define RIBSKIFF_VEHICLE_ID					64207
#define PHYREXIAN_EYE_A_TOKEN_NAME_ONE		_T("Phyrexian Eye (A)")
#define PHYREXIAN_EYE_A_TOKEN_ID_ONE		64208
#define CAT_F_TOKEN_NAME_ONE		_T("Cat (F)")
#define CAT_F_TOKEN_ID_ONE			55025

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
	else if (pCard->GetCardType().IsBattle())
		CCardCounterModifier(DEFENSE_COUNTER, -nDamage).ApplyTo(pCard);	// (rule 310.6)
}

// Damage to any target: a player, a creature, a planeswalker or a battle (the planeswalkers lose loyalty and the battles defense)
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

// "Any target" besides the players: a creature, a planeswalker or a battle (rule 115.4)
static CardComparer* NewAnyTargetComparer()
{
	return new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Planeswalker | CardType::Battle, false));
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

//
// Cleave: "You may cast this spell for its cleave cost. If you do, remove the words in square brackets." (a second spell)
static CSpell* SetCleave(CSpell* pSpell)
{
	pSpell->SetAbilityText(_T("Cleave. Casts"));
	pSpell->SetMainSpell(FALSE);
	return pSpell;
}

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

// The number of legendary creatures the controller of pCard controls (the channel abilities of the Kamigawa: Neon Dynasty lands)
static int CountLegendaryCreatures(CCard* pCard)
{
	CPlayer* pController = pCard->GetController();
	if (!pController)
		return 0;
	int n = 0;
	const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	for (int i = 0; i < battlefield.GetSize(); ++i)
		if (battlefield.GetAt(i)->GetCardType().IsCreature() && battlefield.GetAt(i)->GetCardType().IsLegendary())
			++n;
	return n;
}

// "Channel - {nGeneric}{colored}, Discard this card: <effect>. This ability costs {1} less to activate for each legendary creature
// you control." Channel as Saviors of Kamigawa (an ability from the hand with a discard cost); one version for each reduction, as
// the abilities of Seafloor Stalker (CCountReduction). With a target comparer, a target ability (the callback does the effect and
// returns false); without it, a generic one.
template <class T>
static void AddLegendaryChannel(T* pCard, std::list<CCountReduction>& reductions, int nGeneric, LPCTSTR strColored, LPCTSTR strText,
	CardComparer* pTargetComparer, Characteristic characteristic, BOOL bOpponentsOnly, bool (T::*callback)(CAbilityAction*))
{
	for (int nReduction = 0; nReduction <= nGeneric; ++nReduction)
	{
		CString strCost;
		if (nGeneric - nReduction > 0)
			strCost.Format(_T("%d"), nGeneric - nReduction);
		strCost += strColored;

		CAbility* pAbility = NULL;
		if (pTargetComparer)
		{
			counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
				::CreateObject<CActivatedAbility<CTargetSpell>>(pCard, (LPCTSTR)strCost,
					nReduction == nGeneric ? pTargetComparer : pTargetComparer->Clone(), FALSE));
			cpAbility->GetTargeting()->SetDefaultCharacteristic(characteristic);
			if (bOpponentsOnly)
				cpAbility->GetTargeting()->SetIncludeNonControllerCardsOnly();
			cpAbility->SetHandOnly();
			cpAbility->AddDiscardCost();
			cpAbility->SetAbilityText(strText);
			cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
			pCard->AddAbility(cpAbility.GetPointer());
			pAbility = cpAbility.GetPointer();
		}
		else
		{
			counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
				::CreateObject<CActivatedAbility<CGenericSpell>>(pCard, (LPCTSTR)strCost));
			cpAbility->SetHandOnly();
			cpAbility->AddDiscardCost();
			cpAbility->SetAbilityText(strText);
			cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
			pCard->AddAbility(cpAbility.GetPointer());
			pAbility = cpAbility.GetPointer();
		}

		reductions.push_back(CCountReduction(pCard, &CountLegendaryCreatures, nReduction, nReduction == nGeneric));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(pAbility, CPlayableIfTrait::PlayableCallback(&reductions.back(), &CCountReduction::IsPlayable)));
		pAbility->Add(cpTrait.GetPointer());
	}
}

// Chapter III of the Sagas of NEO: "Exile this Saga, then return it to the battlefield transformed under your control." The
// back face is another object (the next entry of the .rc, a CMdfcBackFaceCreatureCard), as M19's ExileAndReturnTransformed:
// while it's on the battlefield the Saga card waits in exile, and when it leaves the battlefield the Saga card goes to that zone.
// Its mana value is that of the front face (rule 712.8e).
static CCard* ExileSagaAndReturnTransformed(CCard* pSaga, LPCTSTR strBackName, CPlayer* pController)
{
	if (pSaga->GetZoneId() != ZoneId::Battlefield)
		return NULL;

	CPlayer* pOwner = pSaga->GetOwner();
	pSaga->Move(pOwner->GetZoneById(ZoneId::Exile), pController, MoveType::Others);
	if (pSaga->GetZoneId() != ZoneId::Exile)
		return NULL;

	counted_ptr<CCard> cpBack(CCardFactory::GetInstance()->CreateCard(pSaga->GetGame(), strBackName, pSaga->GetImageID() + 1));
	CMdfcBackFaceCreatureCard* pBack = dynamic_cast<CMdfcBackFaceCreatureCard*>(cpBack.GetPointer());
	if (!pBack)
		return NULL;

	pBack->SetFrontFace(pSaga);
	pBack->SetManaValue((int)pSaga->GetConvertedManaCost());
	pController->GetZoneById(ZoneId::_Tokens)->AddCard(pBack);
	pBack->Move(pController->GetZoneById(ZoneId::Battlefield), pController, MoveType::Others);
	return pBack;
}

// Channel - [cost], Discard this card: <effect> (as Saviors of Kamigawa)
template <class T>
static CAbility* AddChannelAbility(T* pCard, LPCTSTR strCost, LPCTSTR strText, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(pCard, strCost));
	cpAbility->SetHandOnly();
	cpAbility->AddDiscardCost();
	cpAbility->SetAbilityText(strText);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

// Channel with a target (the callback does the effect and returns false)
template <class T>
static CActivatedAbility<CTargetSpell>* AddTargetChannelAbility(T* pCard, LPCTSTR strCost, CardComparer* pComparer,
	Characteristic characteristic, LPCTSTR strText, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(pCard, strCost, pComparer, FALSE));
	cpAbility->GetTargeting()->SetDefaultCharacteristic(characteristic);
	cpAbility->SetHandOnly();
	cpAbility->AddDiscardCost();
	cpAbility->SetAbilityText(strText);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

// The creatures and/or Vehicles the controller of the Aura controls (Born to Drive)
static int CountCreaturesAndVehicles(const CCard* pAura)
{
	CPlayer* pController = pAura->GetController();
	if (!pController)
		return 0;
	int nCount = 0;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetCardType().IsCreature() || VehicleComparer()(pCard))
			++nCount;
	}
	return nCount;
}

// The artifacts and/or enchantments the player controls
static int CountArtifactsAndEnchantments(CPlayer* pPlayer)
{
	int nCount = 0;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if ((pBattlefield->GetAt(i)->GetCardType() & (CardType::Artifact | CardType::_Enchantment)).Any())
			++nCount;
	return nCount;
}

// The cards in a zone of the player (bNonlandOnly: only the nonland cards)
static void GetZoneCards(CPlayer* pPlayer, ZoneId zoneId, BOOL bNonlandOnly, CCountedCardContainer& cards)
{
	CZone* pZone = pPlayer->GetZoneById(zoneId);
	for (int i = 0; i < pZone->GetSize(); ++i)
	{
		CCard* pCard = pZone->GetAt(i);
		if (!bNonlandOnly || !pCard->GetCardType().IsLand())
			cards.AddCard(pCard, CardPlacement::Top);
	}
}

// The player controls an artifact and an enchantment (NEO)
static BOOL ControlsArtifactAndEnchantment(CPlayer* pPlayer)
{
	BOOL bArtifact = FALSE, bEnchantment = FALSE;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CardType cardType = pBattlefield->GetAt(i)->GetCardType();
		if (cardType.IsArtifact())
			bArtifact = TRUE;
		if (cardType.IsEnchantment())
			bEnchantment = TRUE;
	}
	return bArtifact && bEnchantment;
}

// The permanents on the battlefield of every player that pass the comparer
static void GetAllPermanents(CGame* pGame, const CardComparer& comparer, CCountedCardContainer& cards)
{
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = pGame->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (comparer(pBattlefield->GetAt(i)))
				cards.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	}
}

//
// The modified creatures (rule 700.9) the player controls
static int CountModifiedCreatures(CPlayer* pPlayer)
{
	int nCount = 0;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetCardType().IsCreature() && ModifiedComparer()(pCard))
			++nCount;
	}
	return nCount;
}

// Assassin's Ink: {1} less if you control an artifact and {1} less if you control an enchantment
static int CountInkReduction(CCard* pCard)
{
	CPlayer* pController = pCard->GetController();
	if (!pController)
		return 0;
	BOOL bArtifact = FALSE, bEnchantment = FALSE;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CardType cardType = pBattlefield->GetAt(i)->GetCardType();
		if (cardType.IsArtifact())
			bArtifact = TRUE;
		if (cardType.IsEnchantment())
			bEnchantment = TRUE;
	}
	return (bArtifact ? 1 : 0) + (bEnchantment ? 1 : 0);
}

// An instant on target card in your graveyard (the callback does the effect and returns false)
template <class T>
static CTargetSpell* AddGraveyardInstant(T* pCard, LPCTSTR strCost, CardComparer* pComparer, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(pCard, AbilityType::Instant,
			strCost,
			pComparer, FALSE));

	cpSpell->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// An instant on target player (the callback does the effect and returns false)
template <class T>
static CTargetSpell* AddPlayerInstant(T* pCard, LPCTSTR strCost, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(pCard, AbilityType::Instant,
			strCost,
			FALSE_CARD_COMPARER, TRUE));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// An instant with any target comparer (the callback does the effect and returns false)
template <class T>
static CTargetSpell* AddTargetInstant(T* pCard, LPCTSTR strCost, CardComparer* pComparer, Characteristic characteristic,
	bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(pCard, AbilityType::Instant,
			strCost,
			pComparer, FALSE));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(characteristic);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// "Whenever this creature deals combat damage to a player, <effect on target>" (the callback does the effect and returns false)
template <class T>
static CTargeting* AddCombatDamagePlayerTargetTrigger(T* pCard, bool (T::*callback)(CAbilityAction*), Characteristic characteristic,
	bool bOptional = false)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
								 CWhenSelfDamageDealt::PlayerEventCallback,
								 &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));
	cpAbility->SetOptionalType(bOptional ? TriggeredAbility::OptionalType::Optional : TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return &cpAbility->GetTargeting();
}

// Ninjutsu [cost] (as Betrayers of Kamigawa)
static void AddNinjutsu(CCard* pCard, LPCTSTR strCost)
{
	counted_ptr<CNinjutsuSelfMoveCardAbility> cpAbility(
		::CreateObject<CNinjutsuSelfMoveCardAbility>(pCard, strCost, ZoneId::Battlefield, TRUE, MoveType::Others));
	pCard->AddAbility(cpAbility.GetPointer());
}

//
// The modified creatures the controller of the card controls (for CCountReduction)
static int CountYourModifiedCreatures(CCard* pCard)
{
	return pCard->GetController() ? CountModifiedCreatures(pCard->GetController()) : 0;
}

// Connive (Streets of New Capenna, rule 702.162): draw a card, then discard a card; if a nonland card was discarded, put a +1/+1
// counter on the creature (the discarded card is detected by the nonland cards in hand before and after the discard)
static void Connive(CCard* pCreature, CPlayer* pController)
{
	CGame* pGame = pCreature->GetGame();
	DrawCards(pGame, pController, 1);

	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	CCardFilter nonland(_T("a nonland card"), _T("nonland cards"), new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	int nBefore = nonland.CountIncluded(pHand->GetCardContainer());
	ChooseAndMove(pGame, pController, ZoneId::Hand, 1, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	if (nonland.CountIncluded(pHand->GetCardContainer()) < nBefore && pCreature->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCreature);
}

//
// Casualty N (see the .h)
static LPCTSTR CasualtySingular(int nPower)
{
	switch (nPower)
	{
	case 1: return _T("a creature with power 1 or greater");
	case 2: return _T("a creature with power 2 or greater");
	default: return _T("a creature with power 3 or greater");
	}
}

static LPCTSTR CasualtyPlural(int nPower)
{
	switch (nPower)
	{
	case 1: return _T("creatures with power 1 or greater");
	case 2: return _T("creatures with power 2 or greater");
	default: return _T("creatures with power 3 or greater");
	}
}

//
// Alliance - "Whenever another creature you control enters, <effect>"
template <class T>
static void AddAllianceTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// The Citizens you control (affinity for Citizens)
static int CountYourCitizens(CCard* pCard)
{
	return pCard->GetController() ? CountType(pCard->GetController(), CREATURE_TYPE(Citizen)) : 0;
}

//
// The difference between the starting life total and the life total, if it's lower (Shadow of Mortality)
static int CountLifeBelowStarting(CCard* pCard)
{
	CPlayer* pPlayer = pCard->GetController();
	if (!pPlayer)
		return 0;
	int n = GET_INTEGER(pPlayer->GetStartingLife()) - GET_INTEGER(pPlayer->GetLife());
	return n > 0 ? n : 0;
}

//
// The number of different mana values among the cards in pPlayer's graveyard
static int CountGraveyardManaValues(CPlayer* pPlayer)
{
	if (!pPlayer)
		return 0;
	std::set<int> values;
	CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		values.insert((int)pGraveyard->GetAt(i)->GetConvertedManaCost());
	return (int)values.size();
}

//
// "Whenever you attack" (with a condition on the attackers): a trigger at the end of the attacker declaration
// (NodeId::DeclareAttackersStep2, your turn only), once every attacker is declared. The attacking creatures pPlayer controls:
static void GetYourAttackers(CPlayer* pPlayer, CCountedCardContainer& attackers)
{
	if (!pPlayer)
		return;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pBattlefield->GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature() && pCreature->IsAttacking())
			attackers.AddCard(pCreature, CardPlacement::Top);
	}
}

// The other cards a spell can be cast for, with the other combinations of its hybrid symbols (as the Lockets of GRN)
static void AddCostVariants(CCard* pCard, LPCTSTR* costs, int nCount)
{
	for (int i = 0; i < nCount; ++i)
	{
		counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(pCard, pCard->GetSpells().GetAt(0)->GetAbilityType(), costs[i], TRUE));
		cpSpell->SetMainSpell(FALSE);
		pCard->AddSpell(cpSpell.GetPointer());
	}
}

// "Draw X cards, then discard X cards. Put a +1/+1 counter on that creature for each nonland card discarded this way."
static void ConniveX(CCard* pCreature, CPlayer* pController, int nX)
{
	if (nX <= 0)
		return;
	CGame* pGame = pCreature->GetGame();
	DrawCards(pGame, pController, nX);

	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	CCardFilter nonland(_T("a nonland card"), _T("nonland cards"), new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	int nBefore = nonland.CountIncluded(pHand->GetCardContainer());
	int nDiscard = nX < pHand->GetSize() ? nX : pHand->GetSize();
	if (nDiscard > 0)
		ChooseAndMove(pGame, pController, ZoneId::Hand, nDiscard, nDiscard, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	int nNonland = nBefore - nonland.CountIncluded(pHand->GetCardContainer());
	if (nNonland > 0 && pCreature->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCreature, nNonland);
}

//
// Domain: the number of basic land types among the lands pPlayer controls
static int CountDomain(CPlayer* pPlayer)
{
	if (!pPlayer)
		return 0;
	CardType types[] = { CardType::Plains, CardType::Island, CardType::Swamp, CardType::Mountain, CardType::Forest };
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	int nCount = 0;
	for (int t = 0; t < 5; ++t)
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (CardTypeComparer(types[t], false)(pBattlefield->GetAt(i)))
			{
				++nCount;
				break;
			}
	return nCount;
}

// Domain of the controller of the card (for CCountReduction)
static int CountYourDomain(CCard* pCard)
{
	return CountDomain(pCard->GetController());
}

// A Saga chapter that targets a player (bOpponents: an opponent)
static void SetChapterPlayerTarget(CTargeting* pTargeting, BOOL bOpponents)
{
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	pTargeting->SetIncludePlayers(TRUE);
	if (bOpponents)
		pTargeting->SetIncludeOpponentPlayersOnly();
}

// "When this creature enters, if <condition>, <effect on target>" with the condition in the context function (as Gatekeeper of
// Malakir in Zendikar); the target is a creature (the callback does the effect and returns false)
template <class T>
static CTargeting* AddEnterIfTargetTrigger(T* pCard,
	bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, CZone*, CZone*, CPlayer*, MoveType) const,
	bool (T::*callback)(CAbilityAction*), Characteristic characteristic)
{
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(characteristic);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(pCard, context));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
	return &cpAbility->GetTargeting();
}

// "Any target" (a player, a creature or a planeswalker) for a targeting created with a creature comparer
static void SetAnyTarget(CTargeting* pTargeting)
{
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewAnyTargetComparer());
	pTargeting->SetIncludePlayers(TRUE);
}

// The number of creatures the controller of pCard controls (affinity for creatures)
static int CountYourCreaturesDmu(CCard* pCard)
{
	return CountCreatures(pCard->GetGame(), pCard->GetController());
}

// The creature can be tapped for a cost: it has been under its controller's control since their most recent turn began or it has
// haste (as CBOTControllerTraitTap)
static BOOL HasNoSummoningSickness(CCreatureCard* pCreature)
{
	if (pCreature->GetCreatureKeyword()->HasteTap())
		return TRUE;
	int nTurnInControl = pCreature->GetControllerTurnChanged();
	if (nTurnInControl < 0)
		return FALSE;
	return nTurnInControl < pCreature->GetController()->GetPlayerTurnNumber();
}

// The card types that Braids looks at, as a mask
static int GetBraidsTypes(const CCard* pCard)
{
	CardType cardType = pCard->GetCardType();
	int nMask = 0;
	if (cardType.IsArtifact())
		nMask |= 1;
	if (cardType.IsCreature())
		nMask |= 2;
	if (cardType.IsEnchantment())
		nMask |= 4;
	if (cardType.IsLand())
		nMask |= 8;
	if (cardType.IsPlaneswalker())
		nMask |= 16;
	return nMask;
}

// Create tapped Powerstone tokens (the predefined token of Throne of Eldraine; partial: its mana has no restriction)
static void CreateTappedPowerstones(CGame* pGame, CPlayer* pPlayer, int nCount)
{
	if (!pPlayer || nCount <= 0)
		return;
	CCountedCardContainer tokens;
	CTokenCreationModifier(pGame, POWERSTONE_TOKEN_NAME, POWERSTONE_TOKEN_ID, nCount, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pPlayer);
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (!tokens.GetAt(i)->GetOrientation()->IsTapped())
			CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
}

// An artifact or creature
static CardComparer* NewArtifactOrCreatureComparer()
{
	return new CardTypeComparer(CardType::Artifact | CardType::Creature, false);
}

// The card types of a noncreature spell that Hurkyl, Master Wizard looks at, as a mask
static int GetHurkylTypes(const CCard* pCard)
{
	CardType cardType = pCard->GetCardType();
	int nMask = 0;
	if (cardType.IsArtifact())
		nMask |= 1;
	if (cardType.IsEnchantment())
		nMask |= 2;
	if ((cardType & CardType::Instant).Any())
		nMask |= 4;
	if ((cardType & CardType::Sorcery).Any())
		nMask |= 8;
	if (cardType.IsPlaneswalker())
		nMask |= 16;
	return nMask;
}

//
// "You control creatures named <name 1> and <name 2>" (the Assembly-Workers of BRO)
static BOOL ControlsNamedCreatures(CCard* pCard, LPCTSTR strName1, LPCTSTR strName2)
{
	BOOL bFound1 = FALSE, bFound2 = FALSE;
	CCountedCardContainer creatures;
	GetCreatures(pCard->GetGame(), pCard->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CString strName = creatures.GetAt(i)->GetCardName();
		if (strName == strName1)
			bFound1 = TRUE;
		if (strName == strName2)
			bFound2 = TRUE;
	}
	return bFound1 && bFound2;
}

// Corrupted (Phyrexia: All Will Be One): an opponent of pPlayer has three or more poison counters (for the triggered abilities, in
// their context function, and for the spells and activated abilities, as they resolve)
static BOOL HasCorrupted(CPlayer* pPlayer)
{
	if (!pPlayer)
		return FALSE;
	CGame* pGame = pPlayer->GetGame();
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
		if (pGame->GetPlayer(ip) != pPlayer && pGame->GetPlayer(ip)->GetPoisonCounters() >= 3)
			return TRUE;
	return FALSE;
}

// Corrupted in a static ability (as Threshold): "as long as an opponent has three or more poison counters" (the condition of the core
// on poison counters; the opponents of a two-player game)
static void SetCorrupted(CEnchantment* pAbility)
{
	pAbility->SetConditionWork();
	pAbility->SetConditionCheckPoison();
	pAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckOpponentsOnly);
	pAbility->SetConditionValue(3);
}

// "<creature> gains toxic N until end of turn" (removed in the cleanup step)
static void GainToxicUntilEndOfTurn(CCard* pCard, int nToxic)
{
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield || nToxic <= 0)
		return;
	CScheduledCardModifier* pModifier = new CScheduledCardModifier(pCard->GetGame(),
		new CToxicModifier(nToxic),
		TurnNumberDelta(-1), NodeId::CleanupStep2, true, CScheduledCardModifier::Operation::ApplyToNowRemoveLater);
	pModifier->ApplyTo(pCard);
}

// Create nCount 1/1 colorless Phyrexian Mite artifact creature tokens with toxic 1 and "This token can't block."
static void CreateMites(CGame* pGame, CPlayer* pPlayer, int nCount)
{
	if (pPlayer && nCount > 0)
		CTokenCreationModifier(pGame, PHYREXIAN_MITE_A_TOKEN_NAME_ONE, PHYREXIAN_MITE_A_TOKEN_ID_ONE, nCount).ApplyTo(pPlayer);
}

// Phyrexian mana in a permanent (as New Phyrexia): another version of the spell of the card that pays 2 life for each Phyrexian symbol
// (strCost: the cost without those symbols)
static CSpell* AddPhyrexianVersion(CCard* pCard, LPCTSTR strCost, int nSymbols)
{
	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(pCard, pCard->GetSpells().GetAt(0)->GetAbilityType(), strCost, TRUE));
	cpSpell->AddPayLifeDeltaCost(Life(-2 * nSymbols));
	cpSpell->SetMainSpell(FALSE);
	if (nSymbols == 1)
		cpSpell->SetAbilityText(_T("Casts paying 2 life for the Phyrexian mana"));
	else
		cpSpell->SetAbilityText(_T("Casts paying life for the Phyrexian mana"));
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// "This artifact enters with N oil counters on it."
static void EntersWithOil(CCard* pCard, int nCount)
{
	pCard->GetCounterContainer()->ScheduleCounter(OIL_COUNTER, nCount, true, ZoneId::_AllZones, ZoneId::Battlefield, true);
}

// "Remove N oil counters from this artifact" as a cost
static void AddRemoveOilCost(CAbility* pAbility, CCard* pCard, int nCount)
{
	pAbility->GetCost().AddCounterCost(pCard->GetCounterContainer()->GetCounter(OIL_COUNTER), -nCount);
}

// An Equipment with For Mirrodin!: the equip ability with its bonus, then For Mirrodin!
static CEquipAbility* AddForMirrodinEquip(CCard* pEquipment, COneForMirrodinSupport& forMirrodin, LPCTSTR strCost, int nPower,
	int nToughness, CreatureKeyword keywords)
{
	CEquipAbility* pEquip = AddSimpleEquip(pEquipment, strCost, nPower, nToughness, keywords);
	forMirrodin.AddForMirrodin();
	return pEquip;
}

//
// A spell on a target card (the callback does the effect and returns false)
template <class T>
static CTargetSpell* AddOneTargetSpell(T* pCard, AbilityType abilityType, LPCTSTR strCost, CardComparer* pComparer, BOOL bPlayers,
	Characteristic characteristic, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(pCard, abilityType, strCost, pComparer, bPlayers));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(characteristic);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// A spell with two different targets (the callback does the effect and returns false)
template <class T>
static CDoubleTargetSpell* AddTwoTargetsSpell(T* pCard, AbilityType abilityType, LPCTSTR strCost, CardComparer* pComparer1,
	CardComparer* pComparer2, LPCTSTR strText, bool (T::*callback)(CAbilityAction*))
{
	counted_ptr<CDoubleTargetSpell> cpSpell(::CreateObject<CDoubleTargetSpell>(pCard, abilityType, strCost,
		pComparer1, FALSE, pComparer2, FALSE, strText));
	cpSpell->SetAbilityText(strText);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

// The second target of a CDoubleTargetSpell in any zone
static CCard* GetSecondTarget(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return NULL;
	CCountedCardContainer cards;
	pDoubleAction->GetTargetGroup2().GetCardSubjects(cards);
	return cards.GetSize() > 0 ? cards.GetAt(0) : NULL;
}

//
// A counterspell (the callback, if any, runs as it resolves; returning true counters the spell)
static CCounterSpell* AddCounterInstant(CCard* pCard, LPCTSTR strCost)
{
	counted_ptr<CCounterSpell> cpSpell(::CreateObject<CCounterSpell>(pCard, AbilityType::Instant, strCost, new TrueCardComparer));
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

//
// The number of permanents pPlayer controls with oil counters on them
static int CountOilPermanents(CPlayer* pPlayer)
{
	CCardFilter oil(_T("a permanent with an oil counter"), _T("permanents with an oil counter"),
		new CardCounterComparer<std::greater_equal<int>>(OIL_COUNTER, 1));
	return oil.CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
}

// "Whenever another creature or artifact you control is put into a graveyard from the battlefield" (the context excludes the card)
template <class T>
static void AddArtifactOrCreatureDiesTrigger(T* pCard,
	bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, CCard*, CZone*, CZone*, CPlayer*, MoveType) const,
	bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(NewArtifactOrCreatureComparer());
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(pCard, context));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

//
// Backup N (March of the Machine): "When this creature enters, put N +1/+1 counters on target creature. If that's another creature,
// it gains the following abilities until end of turn." The card adds the enter trigger with AddEnterTargetTrigger (a creature, positive)
// and calls this helper in its callback. Partial: only the keywords are granted (not the triggered or activated abilities).
static void ApplyBackup(CCard* pSource, CAbilityAction* pAction, int nCount, CreatureKeyword creatureKeywords,
	CardKeyword cardKeywords = CardKeyword::Null)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return;
	CCardCounterModifier(_T("+1/+1"), +nCount).ApplyTo(pTarget);
	if (pTarget == pSource)
		return;
	if (creatureKeywords != CreatureKeyword::Null)
		PumpCreature(pTarget, 0, 0, creatureKeywords);
	if (cardKeywords != CardKeyword::Null)
		GainCardKeyword(pTarget, cardKeywords);
}

// "<Type>cycling {cost}" (as Eternal Dragon in Scourge: a predefined filter such as "Plains", "Islands", "basic lands")
static CAbility* AddTypeCycling(CCard* pCard, LPCTSTR strCost, LPCTSTR strFilter)
{
	counted_ptr<CActivatedAbility<CSearchCyclingSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CSearchCyclingSpell>>(pCard, strCost, CCardFilter::GetFilter(strFilter)));
	cpAbility->SetSearchCount(MinimumValue(0), MaximumValue(1));
	cpAbility->SetHandOnly();
	cpAbility->AddDiscardCost();
	pCard->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

// Exiles the card and returns its noncreature back face (a CMdfcBackFacePermanentCard, the next .rc entry) to the battlefield as
// another object (as ExileSagaAndReturnTransformed: Elesh Norn // The Argent Etchings)
static CCard* ExileAndReturnPermanentBackFace(CCard* pCard, LPCTSTR strBackName, CPlayer* pController)
{
	if (pCard->GetZoneId() != ZoneId::Battlefield)
		return NULL;

	pCard->Move(pCard->GetOwner()->GetZoneById(ZoneId::Exile), pController, MoveType::Others);
	if (pCard->GetZoneId() != ZoneId::Exile)
		return NULL;

	counted_ptr<CCard> cpBack(CCardFactory::GetInstance()->CreateCard(pCard->GetGame(), strBackName, pCard->GetImageID() + 1));
	CMdfcBackFacePermanentCard* pBack = dynamic_cast<CMdfcBackFacePermanentCard*>(cpBack.GetPointer());
	if (!pBack)
		return NULL;

	pBack->SetFrontFace(pCard);
	pBack->SetManaValue((int)pCard->GetConvertedManaCost());
	pController->GetZoneById(ZoneId::_Tokens)->AddCard(pBack);
	pBack->Move(pController->GetZoneById(ZoneId::Battlefield), pController, MoveType::Others);
	return pBack;
}

// The Incubator tokens pPlayer controls that can transform (front face up)
static void GetTransformableIncubators(CPlayer* pPlayer, std::vector<SelectionEntry>& entries)
{
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!CIncubateSupport::CanTransform(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Transform %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
}

//
// The damage of a spell or an activated ability with "any target" (or a player or battle): the first card target, or else the
// player targets
static void DealDamageToSpellTargets(CCard* pSource, CAbilityAction* pAction, int nDamage)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
	{
		DealDamageToCreatureOrPlaneswalker(pSource, pTarget, nDamage);
		return;
	}
	CTargetSpellAction* pTargetAction = dynamic_cast<CTargetSpellAction*>(pAction);
	if (!pTargetAction)
		return;
	CPlayerContainer players;
	pTargetAction->GetTargetGroup().GetPlayerSubjects(players);
	for (int i = 0; i < players.GetSize(); ++i)
		DealDamageToPlayer(pSource, players.GetAt(i), nDamage);
}

//
// pPlayer controls a transformed permanent (a double-faced card with its back face up, or a back face that entered as another object:
// the Sagas of the Praetors, the back faces of the Sieges, the planeswalkers of the transformed creatures)
static BOOL MomControlsTransformedPermanent(CPlayer* pPlayer)
{
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetOrientation()->IsSecondFaced() || dynamic_cast<CMdfcBackFacePermanentCard*>(pCard) ||
			dynamic_cast<CMdfcBackFaceCreatureCard*>(pCard) || dynamic_cast<CTransformedPlaneswalkerCard*>(pCard))
			return TRUE;
	}
	return FALSE;
}

//
// The number of transformed permanents pPlayer controls (as MomControlsTransformedPermanent)
static int MomCountTransformedPermanents(CPlayer* pPlayer)
{
	int nCount = 0;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetOrientation()->IsSecondFaced() || dynamic_cast<CMdfcBackFacePermanentCard*>(pCard) ||
			dynamic_cast<CMdfcBackFaceCreatureCard*>(pCard) || dynamic_cast<CTransformedPlaneswalkerCard*>(pCard))
			++nCount;
	}
	return nCount;
}

// pSource's controller controls N or more transformed permanents (Mutagen Connoisseur)
struct MomTransformedAtLeastComparer : public CardComparer
{
	MomTransformedAtLeastComparer(const CCard* pSource, int nCount) : m_pSource(pSource), m_nCount(nCount) {}

	virtual bool operator()(const CCard* pCard) const
	{
		CPlayer* pController = m_pSource->GetController();
		return pController && MomCountTransformedPermanents(pController) >= m_nCount;
	}

	virtual MomTransformedAtLeastComparer* Clone() const
	{
		return new MomTransformedAtLeastComparer(m_pSource, m_nCount);
	}

protected:
	const CCard* m_pSource;
	int m_nCount;
};

// pSource's controller has N or fewer cards in hand (Djeru and Hazoret)
struct MomHandAtMostComparer : public CardComparer
{
	MomHandAtMostComparer(const CCard* pSource, int nCount) : m_pSource(pSource), m_nCount(nCount) {}

	virtual bool operator()(const CCard* pCard) const
	{
		CPlayer* pController = m_pSource->GetController();
		return pController && pController->GetZoneById(ZoneId::Hand)->GetSize() <= m_nCount;
	}

	virtual MomHandAtMostComparer* Clone() const
	{
		return new MomHandAtMostComparer(m_pSource, m_nCount);
	}

protected:
	const CCard* m_pSource;
	int m_nCount;
};

// A spell that has convoke (partial: the cards of March of the Machine with convoke and Stoke the Flames, by name)
struct MomConvokeSpellComparer : public CardComparer
{
	virtual bool operator()(const CCard* pCard) const
	{
		static LPCTSTR names[] = {
			_T("Aerial Boost"), _T("Ancient Imperiosaur"), _T("Artistic Refusal"), _T("Astral Wingspan"), _T("Burning Sun's Fury"),
			_T("City on Fire"), _T("Collective Nightmare"), _T("Complete the Circuit"), _T("Cut Short"), _T("Halo Hopper"),
			_T("Hoarding Broodlord"), _T("Interdisciplinary Mascot"), _T("Knight-Errant of Eos"), _T("Meeting of Minds"), _T("Pile On"),
			_T("Ramosian Greatsword"), _T("Referee Squad"), _T("Shatter the Source"), _T("Shivan Branch-Burner"), _T("Stoke the Flames"),
			_T("Temporal Cleansing"), _T("Thunderhead Squadron"), _T("Transcendent Message"), _T("Wicked Slumber"), _T("Zephyr Singer") };
		CString strName = pCard->GetCardName();
		for (int i = 0; i < sizeof(names) / sizeof(names[0]); ++i)
			if (strName == names[i])
				return true;
		return false;
	}

	virtual MomConvokeSpellComparer* Clone() const
	{
		return new MomConvokeSpellComparer;
	}
};

// Puts the card on its owner's library third from the top (as the God-Eternals of War of the Spark)
static void PutThirdFromTop(CCard* pCard, CPlayer* pByPlayer)
{
	CZone* pLibrary = pCard->GetOwner()->GetZoneById(ZoneId::Library);
	CCountedCardContainer top;
	int nSize = pLibrary->GetSize();
	if (nSize >= 2)
		top.AddCard(pLibrary->GetAt(nSize - 2), CardPlacement::Top);
	if (nSize >= 1)
		top.AddCard(pLibrary->GetAt(nSize - 1), CardPlacement::Top);

	ZoneId fromZone = pCard->GetZoneId();
	CMoveCardModifier(fromZone, ZoneId::Library, TRUE, MoveType::Others, pByPlayer).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Library && top.GetSize() > 0)
		pLibrary->ReorderCards(top, CardPlacement::Top);
}

//
// The card has an activated ability that isn't a mana ability (Tazri, Stalwart Survivor)
static BOOL MatHasNonManaActivatedAbility(CCard* pCard)
{
	for (int i = 0; i < pCard->GetAbilityCount(); ++i)
	{
		CAbility* pAbility = pCard->GetAbility(i);
		if ((pAbility->GetAbilityType() & AbilityType::Activated).Any() && !dynamic_cast<CManaProductionAbility*>(pAbility))
			return TRUE;
	}
	return FALSE;
}

//
// The Equipment the controller of the card controls (affinity for Equipment)
static int MatCountYourEquipment(CCard* pCard)
{
	return CountEquipment(pCard->GetController());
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
	// Tekuthal, Inquiry Dominus (Phyrexia: All Will Be One): "If you would proliferate, proliferate twice instead." (by name)
	int nTimes = 1;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetCardName(FALSE) == _T("Tekuthal, Inquiry Dominus"))
			nTimes *= 2;
	for (int i = 0; i < nTimes; ++i)
		ProliferateOnce(pController);
}

void CProliferateSupport::ProliferateOnce(CPlayer* pController)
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


void CSamuraiAloneSupport::AddTrigger(CAbility::ResolutionStartedCallback callback, BOOL bOptional)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback,
						   &CWhenAttackedBlocked::SetAttackingAloneEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard));
	cpAbility->SetOptionalType(bOptional ? TriggeredAbility::OptionalType::Optional : TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSamuraiAloneSupport::SetAloneContext));
	cpAbility->SetResolutionStartedCallback(callback);
	m_pCard->AddAbility(cpAbility.GetPointer());
}

bool CSamuraiAloneSupport::SetAloneContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	if (!pCreature || !CreatureTypeComparer(CREATURE_TYPE2(Samurai, Warrior), false)(pCreature))
		return false;
	triggerContext.nValue1 = (DWORD)pCreature;
	return true;
}


CNeoAuraBase::CNeoAuraBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, int nPower, int nToughness,
	CreatureKeyword creatureKeyword, Characteristic characteristic)
	: CEnchantCard(pGame, strCardName, CardType::EnchantPermanent, nID, strCost,
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)))
	, m_pBonus(NULL)
{
	// Enchant artifact or creature (as the Runes of Kaldheim: an Aura of "enchant permanent" with the artifacts and creatures)
	m_pEnchantSpell->GetTargeting()->SetDefaultCharacteristic(characteristic);

	// As long as enchanted permanent is a creature, it gets <bonus>.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new AnyCreatureComparer, new EnchantedByComparer(this)),
			Power(nPower), Life(nToughness), creatureKeyword));
	AddAbility(cpAbility.GetPointer());
	m_pBonus = cpAbility.GetPointer();
}


CNeoEmergenceBase::CNeoEmergenceBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, LPCTSTR strToken, UINT uTokenID)
	: CEnchantCard(pGame, strCardName, CardType::EnchantLand, nID, strCost, new CardTypeComparer(CardType::_Land, false))
	, m_strToken(strToken)
	, m_uTokenID(uTokenID)
	, m_pAnimated(NULL)
{
	// Enchant land you control
	m_pEnchantSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	m_pEnchantSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);

	// Enchanted land is a N/N Spirit creature ... It's still a land. (an IsAlsoA token of ATokens, applied as the Aura enters and
	// removed as it leaves the battlefield, as Skilled Animator)
	// Partial: a land that is already a creature doesn't change.
	AddEnterTrigger(this, &CNeoEmergenceBase::BeforeAnimate);
	AddLeaveTrigger(this, &CNeoEmergenceBase::BeforeRemove);

	// If enchanted land would be destroyed, instead sacrifice this Aura and that land gains indestructible until end of turn.
	// Not implemented: there are no replacement effects on destruction.
}

bool CNeoEmergenceBase::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pLand = GetEnchantedOn();
	if (!pLand || pLand->GetZoneId() != ZoneId::Battlefield || GetZoneId() != ZoneId::Battlefield ||
		pLand->GetCardType().IsCreature() || pLand->GetIsAlsoA() || m_apAnimate.get())
		return true;

	m_apAnimate.reset(new CCardIsAlsoAModifier(m_strToken, m_uTokenID, pAction->GetController()));
	m_apAnimate->ApplyTo(pLand);
	m_pAnimated = pLand;
	return true;
}

bool CNeoEmergenceBase::BeforeRemove(CAbilityAction* pAction)
{
	if (m_apAnimate.get() && m_pAnimated && m_pAnimated->GetZoneId() == ZoneId::Battlefield)
		m_apAnimate->RemoveFrom(m_pAnimated);
	m_apAnimate.reset();
	m_pAnimated = NULL;
	return true;
}


CNeoSagaBase::CNeoSagaBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, LPCTSTR strBackName)
	: CInPlaySpellCard(pGame, strCardName, CardType::GlobalEnchantment, nID, strCost, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_strBackName(strBackName)
{
	// III - Exile this Saga, then return it to the battlefield transformed under your control.
	m_Saga.AddChapter(3, CAbility::ResolutionStartedCallback(this, &CNeoSagaBase::BeforeTransform));
}

bool CNeoSagaBase::BeforeTransform(CAbilityAction* pAction)
{
	ExileSagaAndReturnTransformed(this, m_strBackName, pAction->GetController());
	return true;
}


CNeoMarchBase::CNeoMarchBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType color)
	: CCard(pGame, strCardName, CardType::Instant, nID)
	, m_ExileFilter(_T("a card of this color"), _T("cards of this color"),
		new AndCardComparer(new CardTypeComparer(color, false), new NegateCardComparer(new SpecificCardComparer(this))))
{
	for (int i = 0; i < 4; ++i)
		m_pSpells[i] = NULL;
}

void CNeoMarchBase::SetMarchSpell(CSpell* pSpell, int nExiled)
{
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	if (nExiled > 0)
	{
		pSpell->GetCost().AddExileHandCardCost(nExiled, &m_ExileFilter);
		pSpell->SetMainSpell(FALSE);
		CString strText;
		strText.Format(_T("Exile %d card(s) of this color from your hand (X + %d). Casts"), nExiled, 2 * nExiled);
		pSpell->SetAbilityText(strText);
	}
	if (nExiled >= 0 && nExiled < 4)
		m_pSpells[nExiled] = pSpell;
}

int CNeoMarchBase::GetMarchX(CAbilityAction* pAction) const
{
	int nX = GetX(pAction);
	for (int i = 1; i < 4; ++i)
		if (m_pSpells[i] && m_pSpells[i] == pAction->GetAbility())
			nX += 2 * i;
	return nX;
}


CSncDualBase::CSncDualBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2)
	: CNonbasicLandCard(pGame, strCardName, nID)
{
	// This land enters tapped.
	SetIntoPlayTapped();

	// {T}: Add {C1} or {C2}.
	AddTapManaAbility(this, strMana1);
	AddTapManaAbility(this, strMana2);

	// {2}{C1}{C2}, {T}, Sacrifice this land: Draw a card.
	CString strCost;
	strCost.Format(_T("2%s%s"), strMana1, strMana2);
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, (LPCTSTR)strCost, 1));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	AddAbility(cpAbility.GetPointer());
}


CSncFamilyLandBase::CSncFamilyLandBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landTypes)
	: CNonbasicLandCard(pGame, strCardName, nID)
	, m_BasicFilter(_T("a basic land card of those types"), _T("basic land cards of those types"),
		new AndCardComparer(new CardTypeComparer(CardType::BasicLand, false), new CardTypeComparer(landTypes, false)))
{
	// When this land enters, sacrifice it. When you do, search your library for a basic land card of the three types, put it onto
	// the battlefield tapped, then shuffle and you gain 1 life.
	AddEnterTrigger(this, &CSncFamilyLandBase::BeforeSearch);
}

bool CSncFamilyLandBase::BeforeSearch(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	CPlayer* pController = pAction->GetController();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pController).ApplyTo(this);
	if (GetZoneId() == ZoneId::Battlefield)
		return true;

	SearchToBattlefield(GetGame(), pController, 1, &m_BasicFilter, TRUE);
	GainLife(this, pController, 1);
	return true;
}


CSncHideawaySupport::CSncHideawaySupport(CCard* pCard)
	: m_pCard(pCard)
{
	// (as Spinerock Knoll in Lorwyn: the exiled card is marked with the instance of this permanent)
	m_CardFlagModifier1.GetModifier().SetOneTurnOnly(FALSE);
	m_CardFlagModifier1.GetModifier().SetToAdd(CardFlag::AbilityFlag);
	m_CardFlagModifier1.GetModifier().SetAdditionData(pCard->GetInstanceID());

	CardFlagComparer* pComparer = new CardFlagComparer(CardFlag::AbilityFlag, false);
	pComparer->SetData(m_CardFlagModifier1.GetModifier().GetAdditionData());
	m_CardFilter.AddComparer(pComparer);
}

void CSncHideawaySupport::AddHideaway(int nCount)
{
	// Hideaway N (When this permanent enters, look at the top N cards of your library, exile one face down, then put the rest on
	// the bottom in a random order.)
	{
		typedef
			TTriggeredAbility< CTriggeredHideawayAbility, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetTriggerToPlayerOption(TriggerToPlayerOption::TriggerToController);
		cpAbility->SetHideawayCount(nCount);
		m_pCard->AddAbility(cpAbility.GetPointer());
	}

	// (when this permanent leaves the battlefield, the exiled card isn't marked anymore)
	{
		typedef
			TTriggeredAbility< CTriggeredMoveCardAbility, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);

		m_CardFlagModifier2.GetModifier().SetOneTurnOnly(FALSE);
		m_CardFlagModifier2.GetModifier().SetToRemove(CardFlag::AbilityFlag);
		m_CardFlagModifier2.GetModifier().SetRemovalData(m_CardFlagModifier1.GetModifier().GetAdditionData());
		cpAbility->GetMoveCardModifier().LinkCardModifier(&m_CardFlagModifier2);

		cpAbility->SetMoveCardOption(CTriggeredMoveCardAbility::MoveCardOption::MoveMultipleCards);
		CardFlagComparer* pComparer = new CardFlagComparer(CardFlag::AbilityFlag, false);
		pComparer->SetData(m_CardFlagModifier1.GetModifier().GetAdditionData());
		cpAbility->GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetCardFilterHelper().GetCustomFilter().AddComparer(pComparer);
		cpAbility->GetMoveCardModifier().SetFromZone(ZoneId::_ExileFaceDown);
		cpAbility->GetMoveCardModifier().SetToZone(ZoneId::_ExileFaceDown);
		cpAbility->GetMoveCardModifier().SetToOwnersZone(TRUE);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->AddAbilityTag(AbilityTag(ZoneId::_ExileFaceDown, ZoneId::_ExileFaceDown));
		m_pCard->AddAbility(cpAbility.GetPointer());
	}
}

CAbility* CSncHideawaySupport::AddPlayAbility(LPCTSTR strCost)
{
	counted_ptr<CActivatedAbility<CHideawayFreeCastAbility>> cpAbility(
		::CreateObject<CActivatedAbility<CHideawayFreeCastAbility>>(m_pCard, strCost, &m_CardFilter));
	m_pCard->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}


CSncAuraBase::CSncAuraBase(CGame* pGame, LPCTSTR strCardName, UINT nID, LPCTSTR strCost, int nPower, int nToughness,
	CreatureKeyword keyword)
	: CChgPwrTghAttrEnchantCard(pGame, strCardName, nID, strCost, Power(nPower), Life(nToughness), keyword)
{
}

void CSncAuraBase::AddEnchantedDiesTrigger(CAbility::ResolutionStartedCallback callback)
{
	// When enchanted creature dies, <effect> (as Infernal Scarring)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSncAuraBase::SetEnchantedDiesContext));
	cpAbility->SetResolutionStartedCallback(callback);
	AddAbility(cpAbility.GetPointer());
}

void CSncAuraBase::AddEnchantedDamageTrigger(CAbility::ResolutionStartedCallback callback)
{
	// Enchanted creature has "Whenever this creature deals combat damage to a player, <effect>" (the trigger is the Aura's, as Sixth
	// Sense)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback,
						   &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new EnchantedByComparer(this));
	cpAbility->SetResolutionStartedCallback(callback);
	AddAbility(cpAbility.GetPointer());
}

bool CSncAuraBase::SetEnchantedDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard == GetEnchantedOn();
}


CSncCasualtySupport::CSncCasualtySupport(int nPower)
	: m_nPower(nPower)
	, m_pSpell(NULL)
	, m_CreatureFilter(CasualtySingular(nPower), CasualtyPlural(nPower), new AnyCreatureComparer)
{
	m_CreatureFilter.AddComparer(new CreaturePowerComparer<std::greater_equal<int>>(nPower));
}

void CSncCasualtySupport::SetCasualtySpell(CSpell* pSpell)
{
	m_pSpell = pSpell;
	pSpell->GetCost().AddSacrificeCardCost(1, &m_CreatureFilter);
	pSpell->SetMainSpell(FALSE);
	CString strText;
	strText.Format(_T("Casualty %d. Casts"), m_nPower);
	pSpell->SetAbilityText(strText);
}

BOOL CSncCasualtySupport::IsCasualty(CAbilityAction* pAction) const
{
	return m_pSpell && pAction->GetAbility() == m_pSpell;
}


CSncTopOrBottomSupport::CSncTopOrBottomSupport(CCard* pSource)
	: m_pSource(pSource)
	, m_Selection(pSource->GetGame(), CSelectionSupport::SelectionCallback(this, &CSncTopOrBottomSupport::OnSelected))
{
}

void CSncTopOrBottomSupport::Request(CCard* pCard)
{
	if (!pCard || !pCard->GetOwner())
		return;

	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.strText.Format(_T("Put %s on top of your library"), pCard->GetCardName(TRUE));
	entries.push_back(entry);
	entry.dwContext = 2;
	entry.strText.Format(_T("Put %s on the bottom of your library"), pCard->GetCardName(TRUE));
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pCard->GetOwner(), (DWORD)pCard);
}

void CSncTopOrBottomSupport::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pCard = (CCard*)dwContext1;
	if (!pCard || (pCard->GetZoneId() != ZoneId::Battlefield && pCard->GetZoneId() != ZoneId::Graveyard))
		return;

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CMoveCardModifier pModifier = CMoveCardModifier(pCard->GetZoneId(), ZoneId::Library, TRUE, MoveType::Others, pSelectionPlayer);
		if (it->dwContext == 2)
			pModifier.SetToTop(FALSE);
		pModifier.ApplyTo(pCard);
	}
}


CSncBlitzSupport::CSncBlitzSupport(CCreatureCard* pCard)
	: m_pCard(pCard)
	, m_bPending(FALSE)
	, m_bBlitzed(FALSE)
{
}

CSpell* CSncBlitzSupport::AddBlitzSpell(LPCTSTR strCost)
{
	counted_ptr<CGenericSpell> cpSpell(
		::CreateObject<CGenericSpell>(m_pCard, AbilityType::Creature, strCost));
	cpSpell->SetToZoneIfSuccess(ZoneId::Battlefield, TRUE);
	cpSpell->SetAbilityText(_T("Blitz. Casts"));
	cpSpell->SetMainSpell(FALSE);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSncBlitzSupport::OnBlitzCast));
	m_pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

void CSncBlitzSupport::AddBlitz(LPCTSTR strCost)
{
	// The main spell forgets the blitz; the blitz spell remembers it until the creature enters
	m_pCard->GetSpells().GetAt(0)->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSncBlitzSupport::OnNormalCast));
	AddBlitzSpell(strCost);

	// When it enters cast with blitz: haste and the sacrifice at the next end step (without the stack)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSncBlitzSupport::SetEnterContext));
		m_pCard->AddAbility(cpAbility.GetPointer());
	}

	// "When this creature dies, draw a card."
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard));
		cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSncBlitzSupport::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSncBlitzSupport::OnDraw));
		m_pCard->AddAbility(cpAbility.GetPointer());
	}
}

bool CSncBlitzSupport::OnNormalCast(CAbilityAction* pAction)
{
	m_bPending = FALSE;
	return true;
}

bool CSncBlitzSupport::OnBlitzCast(CAbilityAction* pAction)
{
	m_bPending = TRUE;
	return true;
}

bool CSncBlitzSupport::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_bBlitzed = (moveType == MoveType::Cast && m_bPending);
	m_bPending = FALSE;
	if (m_bBlitzed && m_pCard->GetZoneId() == ZoneId::Battlefield && m_pCard->GetController())
	{
		m_pCard->GetCreatureKeyword()->AddHaste(FALSE);
		CCountedCardContainer subjects;
		subjects.AddCard(m_pCard, CardPlacement::Top);
		CContainerEffectModifier(m_pCard->GetGame(), _T("End Step Sacrifice Effect"), 61058, &subjects).ApplyTo(m_pCard->GetController());
	}
	return false;
}

bool CSncBlitzSupport::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return m_bBlitzed == TRUE;
}

bool CSncBlitzSupport::OnDraw(CAbilityAction* pAction)
{
	DrawCards(m_pCard->GetGame(), pAction->GetController(), 1);
	return true;
}


CDmuDualBase::CDmuDualBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landTypes, LPCTSTR strMana1, LPCTSTR strMana2)
	: CDualLandCard(pGame, strCardName, nID, landTypes | CardType::NonbasicLand, strMana1, strMana2)
{
	// This land enters tapped.
	SetIntoPlayTapped();
}


CDmuEnlistSupport::CDmuEnlistSupport(CCreatureCard* pCard)
	: m_pCard(pCard)
	, m_nScry(0)
	, m_Selection(pCard->GetGame(), CSelectionSupport::SelectionCallback(this, &CDmuEnlistSupport::OnSelected))
{
}

void CDmuEnlistSupport::AddEnlist(int nScry)
{
	m_nScry = nScry;

	// Enlist (As this creature attacks, you may tap a nonattacking creature you control without summoning sickness. When you do,
	// add its power to this creature's until end of turn.)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDmuEnlistSupport::BeforeEnlist));
	m_pCard->AddAbility(cpAbility.GetPointer());
}

bool CDmuEnlistSupport::BeforeEnlist(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (m_pCard->GetZoneId() != ZoneId::Battlefield || !m_pCard->IsAttacking())
		return true;

	CCountedCardContainer creatures;
	GetCreatures(m_pCard->GetGame(), pController, TRUE, creatures);

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (!pCreature || pCreature == m_pCard || pCreature->GetOrientation()->IsTapped() || pCreature->IsAttacking() ||
			!HasNoSummoningSickness(pCreature))
			continue;

		SelectionEntry entry;
		entry.dwContext = (DWORD)pCreature;
		entry.cpAssociatedCard = pCreature;
		entry.strText.Format(_T("Enlist %s (+%d/+0)"), pCreature->GetCardName(TRUE), GET_INTEGER(pCreature->GetPower()));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, m_pCard, pController);
	return true;
}

void CDmuEnlistSupport::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCreatureCard* pCreature = (CCreatureCard*)it->dwContext;
		if (pCreature->GetZoneId() != ZoneId::Battlefield || pCreature->GetOrientation()->IsTapped())
			continue;

		CCardOrientationModifier(TRUE).ApplyTo(pCreature);
		if (m_pCard->GetZoneId() == ZoneId::Battlefield)
			PumpCreature(m_pCard, GET_INTEGER(pCreature->GetPower()), 0);

		// "Whenever this creature enlists a creature, scry N."
		if (m_nScry > 0)
			CScryModifier(m_pCard->GetGame(), m_nScry, m_pCard).ApplyTo(pSelectionPlayer);
	}
}


CDmuDomainStatSupport::CDmuDomainStatSupport(CCreatureCard* pCard, int nMultiplier, BOOL bPower, BOOL bToughness)
	: m_pCard(pCard)
	, m_nMultiplier(nMultiplier)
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
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDmuDomainStatSupport::SetMovedContext));
		pCard->AddAbility(cpAbility.GetPointer());
	}
}

void CDmuDomainStatSupport::Update() const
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

	int nValue = m_nMultiplier * CountDomain(m_pCard->GetController());
	if (m_bPower)
	{
		m_PowerModifier.SetPowerDelta(Power(nValue));
		m_PowerModifier.ApplyTo(m_pCard);
	}
	if (m_bToughness)
	{
		m_LifeModifier.SetLifeDelta(Life(nValue));
		m_LifeModifier.ApplyTo(m_pCard);
	}
	m_bApplied = TRUE;
}

bool CDmuDomainStatSupport::SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	Update();
	return false;
}


CDmuGraveyardManaValueSupport::CDmuGraveyardManaValueSupport(CCreatureCard* pCard)
	: m_pCard(pCard)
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

	ZoneId from[] = { ZoneId::_AllZones, ZoneId::Graveyard, ZoneId::_AllZones };
	ZoneId to[] = { ZoneId::Graveyard, ZoneId::_AllZones, ZoneId::Battlefield };
	for (int i = 0; i < 3; ++i)
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, from[i], to[i]));
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDmuGraveyardManaValueSupport::SetMovedContext));
		pCard->AddAbility(cpAbility.GetPointer());
	}
}

void CDmuGraveyardManaValueSupport::Update() const
{
	if (m_pCard->GetZoneId() != ZoneId::Battlefield)
	{
		m_bApplied = FALSE;
		return;
	}

	if (m_bApplied)
	{
		m_PowerModifier.RemoveFrom(m_pCard);
		m_LifeModifier.RemoveFrom(m_pCard);
	}

	int nGreatest = 0;
	CZone* pGraveyard = m_pCard->GetController()->GetZoneById(ZoneId::Graveyard);
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		if (pGraveyard->GetAt(i)->GetConvertedManaCost() > nGreatest)
			nGreatest = pGraveyard->GetAt(i)->GetConvertedManaCost();

	m_PowerModifier.SetPowerDelta(Power(nGreatest));
	m_PowerModifier.ApplyTo(m_pCard);
	m_LifeModifier.SetLifeDelta(Life(nGreatest));
	m_LifeModifier.ApplyTo(m_pCard);
	m_bApplied = TRUE;
}

bool CDmuGraveyardManaValueSupport::SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	Update();
	return false;
}


CBroUnearthSupport::CBroUnearthSupport(CCard* pCard)
	: m_pCard(pCard)
{
}

CAbility* CBroUnearthSupport::AddUnearth(LPCTSTR strCost)
{
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(m_pCard, strCost));
	cpAbility->SetGraveyardOnly();
	cpAbility->SetAbilityText(_T("Unearth"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBroUnearthSupport::BeforeUnearth));
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	m_pCard->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

bool CBroUnearthSupport::BeforeUnearth(CAbilityAction* pAction)
{
	// (as Dregscape Zombie in Shards of Alara)
	CCountedCardContainer subjects;
	if (m_pCard->GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, true, MoveType::Unearth, pAction->GetController()).ApplyTo(m_pCard);
		if (m_pCard->GetZoneId() == ZoneId::Battlefield)
		{
			subjects.AddCard(m_pCard, CardPlacement::Top);

			CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(m_pCard);
			if (pCreature)
				CCreatureKeywordModifier(CreatureKeyword::Haste, TRUE, FALSE).ApplyTo(pCreature);

			CReplacementKeywordModifier exile = CReplacementKeywordModifier();
			exile.GetModifier().SetToAdd(ReplacementKeyword::Unearth);
			exile.GetModifier().SetOneTurnOnly(FALSE);
			exile.ApplyTo(m_pCard);
		}
	}

	CContainerEffectModifier(m_pCard->GetGame(), _T("End Step Exile Effect"), 61061, &subjects).ApplyTo(pAction->GetController());
	return true;
}


COneForMirrodinSupport::COneForMirrodinSupport(CCard* pCard)
	: m_pCard(pCard)
{
}

void COneForMirrodinSupport::AddForMirrodin()
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COneForMirrodinSupport::BeforeRebel));
	m_pCard->AddAbility(cpAbility.GetPointer());
}

bool COneForMirrodinSupport::BeforeRebel(CAbilityAction* pAction)
{
	// (the token is created even if the Equipment left the battlefield; then it isn't attached, as Living weapon)
	CreateTokenAndAttach(m_pCard, pAction->GetController(), REBEL_A_TOKEN_NAME_ONE, REBEL_A_TOKEN_ID_ONE);
	return true;
}


COneCompleatedSupport::COneCompleatedSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_nLifeSymbols(0)
{
}

void COneCompleatedSupport::AddCompleated(LPCTSTR strSecondColorCost, LPCTSTR strLifeCost, LPCTSTR strTwoLifeCost)
{
	m_pCard->GetSpells().GetAt(0)->SetResolutionStartedCallback(
		CAbility::ResolutionStartedCallback(this, &COneCompleatedSupport::BeforeNormalCast));
	if (strSecondColorCost)
	{
		counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(m_pCard, m_pCard->GetSpells().GetAt(0)->GetAbilityType(),
			strSecondColorCost, TRUE));
		cpSpell->SetMainSpell(FALSE);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COneCompleatedSupport::BeforeNormalCast));
		m_pCard->AddSpell(cpSpell.GetPointer());
	}
	AddLifeVersion(strLifeCost, 1);
	if (strTwoLifeCost)
		AddLifeVersion(strTwoLifeCost, 2);
	{
		// (the loyalty counters are removed when it enters, without the stack)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &COneCompleatedSupport::SetEnterContext));
		m_pCard->AddAbility(cpAbility.GetPointer());
	}
}

void COneCompleatedSupport::AddLifeVersion(LPCTSTR strCost, int nSymbols)
{
	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(m_pCard, m_pCard->GetSpells().GetAt(0)->GetAbilityType(), strCost, TRUE));
	cpSpell->AddPayLifeDeltaCost(Life(-2 * nSymbols));
	cpSpell->SetMainSpell(FALSE);
	if (nSymbols == 1)
	{
		cpSpell->SetAbilityText(_T("Casts paying 2 life for the Phyrexian mana (two fewer loyalty counters)"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COneCompleatedSupport::BeforeLifeCast));
	}
	else
	{
		cpSpell->SetAbilityText(_T("Casts paying 4 life for the Phyrexian mana (four fewer loyalty counters)"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COneCompleatedSupport::BeforeTwoLifeCast));
	}
	m_pCard->AddSpell(cpSpell.GetPointer());
}

bool COneCompleatedSupport::BeforeNormalCast(CAbilityAction* pAction)
{
	m_nLifeSymbols = 0;
	return true;
}

bool COneCompleatedSupport::BeforeLifeCast(CAbilityAction* pAction)
{
	m_nLifeSymbols = 1;
	return true;
}

bool COneCompleatedSupport::BeforeTwoLifeCast(CAbilityAction* pAction)
{
	m_nLifeSymbols = 2;
	return true;
}

bool COneCompleatedSupport::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType == MoveType::Cast && m_nLifeSymbols > 0)
		CCardCounterModifier(LOYALTY_COUNTER, -2 * m_nLifeSymbols).ApplyTo(m_pCard);
	m_nLifeSymbols = 0;
	return false;
}


CMomSiegeBase::CMomSiegeBase(CGame* pGame, LPCTSTR strCardName, UINT uID, LPCTSTR strCostText, int nDefense, LPCTSTR strBackName)
	: CBattleCard(pGame, strCardName, uID, strCostText, nDefense)
	, m_strBackName(strBackName)
{
}

void CMomSiegeBase::OnSiegeDefeated()
{
	CPlayer* pController = GetController();
	CPlayer* pOwner = GetOwner();
	Move(pOwner->GetZoneById(ZoneId::Exile), pController, MoveType::Others);
	if (GetZoneId() != ZoneId::Exile)
		return;

	if (HasSorceryBackFace())
	{
		OnBackFaceSorcery(pController);
		return;
	}

	// The back face enters the battlefield as another object (as the Sagas of Kamigawa: Neon Dynasty); its mana value is the front
	// face's (a transforming double-faced card)
	counted_ptr<CCard> cpBack(CCardFactory::GetInstance()->CreateCard(GetGame(), m_strBackName, GetImageID() + 1));
	CCard* pBack = cpBack.GetPointer();
	if (!pBack)
		return;
	int nManaValue = (int)GetConvertedManaCost();
	if (CMdfcBackFaceCreatureCard* pCreature = dynamic_cast<CMdfcBackFaceCreatureCard*>(pBack))
	{
		pCreature->SetFrontFace(this);
		pCreature->SetManaValue(nManaValue);
	}
	else if (CMdfcBackFacePermanentCard* pPermanent = dynamic_cast<CMdfcBackFacePermanentCard*>(pBack))
	{
		pPermanent->SetFrontFace(this);
		pPermanent->SetManaValue(nManaValue);
	}
	else if (CTransformedPlaneswalkerCard* pPlaneswalker = dynamic_cast<CTransformedPlaneswalkerCard*>(pBack))
	{
		pPlaneswalker->SetFrontFace(this);
		pPlaneswalker->SetManaValue(nManaValue);
	}
	else
		return;

	pController->GetZoneById(ZoneId::_Tokens)->AddCard(pBack);
	pBack->Move(pController->GetZoneById(ZoneId::Battlefield), pController, MoveType::Others);
}


CMadnessSupport::CMadnessSupport(CCard* pCard)
	: m_pCard(pCard)
{
}

void CMadnessSupport::SetMadnessSpell(CSpell* pMadnessSpell)
{
	m_pCard->GetCardKeyword()->AddMadness(FALSE);

	pMadnessSpell->SetAbilityName(_T("Madness"));
	pMadnessSpell->SetPlayableFrom(ZoneId::Exile);
	pMadnessSpell->SetMainSpell(FALSE);

	counted_ptr<CPlayableIfTrait> cpTrait(
		::CreateObject<CPlayableIfTrait>(pMadnessSpell,
			CPlayableIfTrait::PlayableCallback(this, &CMadnessSupport::CanCastMadness)));
	pMadnessSpell->Add(cpTrait.GetPointer());

	typedef
		TTriggeredAbility< CTriggeredMadnessAbility, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(m_pCard));

	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetTriggerIndex(666);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(m_pCard));

	m_pCard->AddAbility(cpAbility.GetPointer());
}

BOOL CMadnessSupport::CanCastMadness(BOOL bIncludeTricks)
{
	return m_pCard->GetCardKeyword()->HasFreecast();
}


CMatArtifactManaValueSupport::CMatArtifactManaValueSupport(CCreatureCard* pCard)
	: m_pCard(pCard)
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
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMatArtifactManaValueSupport::SetMovedContext));
		pCard->AddAbility(cpAbility.GetPointer());
	}
}

void CMatArtifactManaValueSupport::Update() const
{
	if (m_pCard->GetZoneId() != ZoneId::Battlefield)
	{
		m_bApplied = FALSE;
		return;
	}

	if (m_bApplied)
	{
		m_PowerModifier.RemoveFrom(m_pCard);
		m_LifeModifier.RemoveFrom(m_pCard);
	}

	int nGreatest = 0;
	CZone* pBattlefield = m_pCard->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetCardType().IsArtifact() && (int)pCard->GetConvertedManaCost() > nGreatest)
			nGreatest = (int)pCard->GetConvertedManaCost();
	}

	m_PowerModifier.SetPowerDelta(Power(nGreatest));
	m_PowerModifier.ApplyTo(m_pCard);
	m_LifeModifier.SetLifeDelta(Life(nGreatest));
	m_LifeModifier.ApplyTo(m_pCard);
	m_bApplied = TRUE;
}

bool CMatArtifactManaValueSupport::SetMovedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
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
		DEFINE_CARD(CEdgewallInnCard);
		DEFINE_CARD(CRestlessBivouacCard);
		DEFINE_CARD(CRestlessCottageCard);
		DEFINE_CARD(CRestlessFortressCard);
		DEFINE_CARD(CRestlessSpireCard);
		DEFINE_CARD(CRestlessVinestalkCard);
		DEFINE_CARD(CAshiokWickedManipulatorCard);
		DEFINE_CARD(CATaleForTheAgesCard);
		DEFINE_CARD(CBestialBloodlineCard);
		DEFINE_CARD(CBitterChillCard);
		DEFINE_CARD(CCoopedUpCard);
		DEFINE_CARD(CFoodComaCard);
		DEFINE_CARD(CFoodFightCard);
		DEFINE_CARD(CGadwicksFirstDuelCard);
		DEFINE_CARD(CHopefulVigilCard);
		DEFINE_CARD(CHopelessNightmareCard);
		DEFINE_CARD(CKorvoldAndTheNobleThiefCard);
		DEFINE_CARD(CLordSkittersBlessingCard);
		DEFINE_CARD(CNightOfTheSweetsRevengeCard);
		DEFINE_CARD(CSolitarySanctuaryCard);
		DEFINE_CARD(CTheApprenticesFollyCard);
		DEFINE_CARD(CTheHuntsmansRedemptionCard);
		DEFINE_CARD(CThePrincessTakesFlightCard);
		DEFINE_CARD(CTheWitchsVanityCard);
		DEFINE_CARD(CThreeBlindMiceCard);
		DEFINE_CARD(CUpTheBeanstalkCard);
		DEFINE_CARD(CVirtueOfCourageCard);
		DEFINE_CARD(CVirtueOfLoyaltyCard);
		DEFINE_CARD(CVirtueOfPersistenceCard);
		DEFINE_CARD(CVirtueOfStrengthCard);
		DEFINE_CARD(CWelcomeToSweettoothCard);
		DEFINE_CARD(CAgathasSoulCauldronCard);
		DEFINE_CARD(CBespokeBattlegarbCard);
		DEFINE_CARD(CCandyTrailCard);
		DEFINE_CARD(CCollectorsVaultCard);
		DEFINE_CARD(CEriettesTemptingAppleCard);
		DEFINE_CARD(CHyldasCrownOfWinterCard);
		DEFINE_CARD(CTheIrencragCard);
		DEFINE_CARD(CThreeBowlsOfPorridgeCard);
		DEFINE_CARD(CAsinineAnticsCard);
		DEFINE_CARD(CBackForSecondsCard);
		DEFINE_CARD(CBecomeBrutesCard);
		DEFINE_CARD(CBeseechTheMirrorCard);
		DEFINE_CARD(CBraveTheWildsCard);
		DEFINE_CARD(CCommuneWithNatureCard);
		DEFINE_CARD(CCurseOfTheWerefoxCard);
		DEFINE_CARD(CCutInCard);
		DEFINE_CARD(CEgoDrainCard);
		DEFINE_CARD(CEriettesWhisperCard);
		DEFINE_CARD(CExpelTheInterlopersCard);
		DEFINE_CARD(CFaerieSlumberPartyCard);
		DEFINE_CARD(CFreezeInPlaceCard);
		DEFINE_CARD(CGracefulTakedownCard);
		DEFINE_CARD(CIntoTheFaeCourtCard);
		DEFINE_CARD(CJohannsStopgapCard);
		DEFINE_CARD(CLichKnightsConquestCard);
		DEFINE_CARD(CRanklesPrankCard);
		DEFINE_CARD(CReturnFromTheWildsCard);
		DEFINE_CARD(CReturnTriumphantCard);
		DEFINE_CARD(CShatterTheOathCard);
		DEFINE_CARD(CSleightOfHandCard);
		DEFINE_CARD(CSongOfTotentanzCard);
		DEFINE_CARD(CSpiderFoodCard);
		DEFINE_CARD(CThunderousDebutCard);
		DEFINE_CARD(CTwistedFealtyCard);
		DEFINE_CARD(CWitchsMarkCard);
		DEFINE_CARD(CArchonsGloryCard);
		DEFINE_CARD(CBreakTheSpellCard);
		DEFINE_CARD(CCandyGrappleCard);
		DEFINE_CARD(CFaerieFencingCard);
		DEFINE_CARD(CFarsightRitualCard);
		DEFINE_CARD(CFeedTheCauldronCard);
		DEFINE_CARD(CFlickACoinCard);
		DEFINE_CARD(CFranticFireboltCard);
		DEFINE_CARD(CGnawingCrescendoCard);
		DEFINE_CARD(CIceOutCard);
		DEFINE_CARD(CKellansLightbladesCard);
		DEFINE_CARD(CKindledHeroismCard);
		DEFINE_CARD(CLeapingAmbushCard);
		DEFINE_CARD(CMisleadingMotesCard);
		DEFINE_CARD(CMomentOfValorCard);
		DEFINE_CARD(CMonstrousRageCard);
		DEFINE_CARD(CNotDeadAfterAllCard);
		DEFINE_CARD(CPlungeIntoWinterCard);
		DEFINE_CARD(CQuickStudyCard);
		DEFINE_CARD(CRatOutCard);
		DEFINE_CARD(CRowansGrimSearchCard);
		DEFINE_CARD(CRowdyResearchCard);
		DEFINE_CARD(CRoyalTreatmentCard);
		DEFINE_CARD(CSpellStutterCard);
		DEFINE_CARD(CStonesplitterBoltCard);
		DEFINE_CARD(CStrokeOfMidnightCard);
		DEFINE_CARD(CSuccumbToTheColdCard);
		DEFINE_CARD(CSugarRushCard);
		DEFINE_CARD(CTakenByNightmaresCard);
		DEFINE_CARD(CTheEndCard);
		DEFINE_CARD(CTorchTheTowerCard);
		DEFINE_CARD(CWaterWingsCard);
		DEFINE_CARD(CWitchstalkerFrenzyCard);
		DEFINE_CARD(CArchonOfTheWildRoseCard);
		DEFINE_CARD(CArmoryMiceCard);
		DEFINE_CARD(CBesottedKnightCard);
		DEFINE_CARD(CCharmedClothierCard);
		DEFINE_CARD(CCheekyHouseMouseCard);
		DEFINE_CARD(CCursedCourtierCard);
		DEFINE_CARD(CDiscerningFinancierCard);
		DEFINE_CARD(CDutifulGriffinCard);
		DEFINE_CARD(CFrostbridgeGuardCard);
		DEFINE_CARD(CGallantPieWielderCard);
		DEFINE_CARD(CHeartflameDuelistCard);
		DEFINE_CARD(CKnightOfDovesCard);
		DEFINE_CARD(CLadyOfLaughterCard);
		DEFINE_CARD(CMoonshakerCavalryCard);
		DEFINE_CARD(CPestsOfHonorCard);
		DEFINE_CARD(CPollenShieldHareCard);
		DEFINE_CARD(CProtectiveParentsCard);
		DEFINE_CARD(CRegalBunnicornCard);
		DEFINE_CARD(CRimefurReindeerCard);
		DEFINE_CARD(CSaviorOfTheSleepingCard);
		DEFINE_CARD(CShroudedShepherdCard);
		DEFINE_CARD(CSlumberingKeepguardCard);
		DEFINE_CARD(CSpellbookVendorCard);
		DEFINE_CARD(CStockpilingCelebrantCard);
		DEFINE_CARD(CTuinvaleGuideCard);
		DEFINE_CARD(CUnassumingSageCard);
		DEFINE_CARD(CWerefoxBodyguardCard);
		DEFINE_CARD(CWoodlandAcolyteCard);
		DEFINE_CARD(CAgathasChampionCard);
		DEFINE_CARD(CBeanstalkWurmCard);
		DEFINE_CARD(CBlossomingTortoiseCard);
		DEFINE_CARD(CBrambleFamiliarCard);
		DEFINE_CARD(CElvishArchivistCard);
		DEFINE_CARD(CFerociousWerefoxCard);
		DEFINE_CARD(CGingerbreadHunterCard);
		DEFINE_CARD(CGruffTripletsCard);
		DEFINE_CARD(CHamletGluttonCard);
		DEFINE_CARD(CHollowScavengerCard);
		DEFINE_CARD(CHowlingGalefangCard);
		DEFINE_CARD(CIntrepidTrufflesnoutCard);
		DEFINE_CARD(CMosswoodDreadknightCard);
		DEFINE_CARD(CProvisionsMerchantCard);
		DEFINE_CARD(CQuestingDruidCard);
		DEFINE_CARD(CRedtoothGenealogistCard);
		DEFINE_CARD(CRedtoothVanguardCard);
		DEFINE_CARD(CRootriderFaunCard);
		DEFINE_CARD(CSentinelOfLostLoreCard);
		DEFINE_CARD(CSkybeastTrackerCard);
		DEFINE_CARD(CStormkeldVanguardCard);
		DEFINE_CARD(CTanglespanLookoutCard);
		DEFINE_CARD(CTempestHartCard);
		DEFINE_CARD(CTerritorialWitchstalkerCard);
		DEFINE_CARD(CToadstoolAdmirerCard);
		DEFINE_CARD(CToughCookieCard);
		DEFINE_CARD(CTroublemakerOupheCard);
		DEFINE_CARD(CVerdantOutriderCard);
		DEFINE_CARD(CWildwoodMentorCard);
		DEFINE_CARD(CBelligerentOfTheBallCard);
		DEFINE_CARD(CBellowingBruiserCard);
		DEFINE_CARD(CBoundaryLandsRangerCard);
		DEFINE_CARD(CChargingHooliganCard);
		DEFINE_CARD(CCharmingScoundrelCard);
		DEFINE_CARD(CDecadentDragonCard);
		DEFINE_CARD(CEdgewallPackCard);
		DEFINE_CARD(CEmberethVeteranCard);
		DEFINE_CARD(CGoddricCloakedRevelerCard);
		DEFINE_CARD(CGrabbyGiantCard);
		DEFINE_CARD(CGrandBallGuestCard);
		DEFINE_CARD(CHarriedSpearguardCard);
		DEFINE_CARD(CHearthElementalCard);
		DEFINE_CARD(CImodanesRecruiterCard);
		DEFINE_CARD(CImodaneThePyrohammerCard);
		DEFINE_CARD(CKellanTheFaeBloodedCard);
		DEFINE_CARD(CMerryBardsCard);
		DEFINE_CARD(CMinecartDaredevilCard);
		DEFINE_CARD(COgreChitterlordCard);
		DEFINE_CARD(CPicnicRuinerCard);
		DEFINE_CARD(CRagingBattleMouseCard);
		DEFINE_CARD(CRatcatcherTraineeCard);
		DEFINE_CARD(CRealmScorcherHellkiteCard);
		DEFINE_CARD(CRedcapGutterDwellerCard);
		DEFINE_CARD(CRedcapThiefCard);
		DEFINE_CARD(CScaldingViperCard);
		DEFINE_CARD(CSkewerSlingerCard);
		DEFINE_CARD(CTatteredRatterCard);
		DEFINE_CARD(CTwoHeadedHunterCard);
		DEFINE_CARD(CUnrulyCatapultCard);
		DEFINE_CARD(CAshioksReaperCard);
		DEFINE_CARD(CBarrowNaughtyCard);
		DEFINE_CARD(CCallousSellSwordCard);
		DEFINE_CARD(CConceitedWitchCard);
		DEFINE_CARD(CCruelSomnophageCard);
		DEFINE_CARD(CDevouringSugarmawCard);
		DEFINE_CARD(CDreamSpoilersCard);
		DEFINE_CARD(CExperimentalConfectionerCard);
		DEFINE_CARD(CFaerieDreamthiefCard);
		DEFINE_CARD(CFellHorsemanCard);
		DEFINE_CARD(CGumdropPoisonerCard);
		DEFINE_CARD(CHighFaeNegotiatorCard);
		DEFINE_CARD(CLordSkittersButcherCard);
		DEFINE_CARD(CLordSkitterSewerKingCard);
		DEFINE_CARD(CMalevolentWitchkiteCard);
		DEFINE_CARD(CMintstrosityCard);
		DEFINE_CARD(COldFlitterfangCard);
		DEFINE_CARD(CScreamPuffCard);
		DEFINE_CARD(CSpecterOfMortalityCard);
		DEFINE_CARD(CSpellscornCovenCard);
		DEFINE_CARD(CSpitefulHexmageCard);
		DEFINE_CARD(CStingbladeAssassinCard);
		DEFINE_CARD(CSweettoothWitchCard);
		DEFINE_CARD(CTangledColonyCard);
		DEFINE_CARD(CTwistedSewerWitchCard);
		DEFINE_CARD(CVoraciousVerminCard);
		DEFINE_CARD(CWarehouseTabbyCard);
		DEFINE_CARD(CWickedVisitorCard);
		DEFINE_CARD(CAquaticAlchemistCard);
		DEFINE_CARD(CArchiveDragonCard);
		DEFINE_CARD(CBelunasGatekeeperCard);
		DEFINE_CARD(CDiminisherWitchCard);
		DEFINE_CARD(CElusiveOtterCard);
		DEFINE_CARD(CFrolickingFamiliarCard);
		DEFINE_CARD(CGalvanicGiantCard);
		DEFINE_CARD(CHornedLochWhaleCard);
		DEFINE_CARD(CIcewroughtSentryCard);
		DEFINE_CARD(CIngeniousProdigyCard);
		DEFINE_CARD(CLivingLecternCard);
		DEFINE_CARD(CMerfolkCoralsmithCard);
		DEFINE_CARD(CMockingSpriteCard);
		DEFINE_CARD(CObyrasAttendantsCard);
		DEFINE_CARD(CPicklockPranksterCard);
		DEFINE_CARD(CSleepCursedFaerieCard);
		DEFINE_CARD(CSnaremasterSpriteCard);
		DEFINE_CARD(CSplashySpellcasterCard);
		DEFINE_CARD(CStormkeldProwlerCard);
		DEFINE_CARD(CStorytellerPixieCard);
		DEFINE_CARD(CTalionsMessengerCard);
		DEFINE_CARD(CTenaciousTomeseekerCard);
		DEFINE_CARD(CThreadbindCliqueCard);
		DEFINE_CARD(CTwiningTwinsCard);
		DEFINE_CARD(CVantressTransmuterCard);
		DEFINE_CARD(CAgathaOfTheVileCauldronCard);
		DEFINE_CARD(CAshPartyCrasherCard);
		DEFINE_CARD(CBelunaGrandsquallCard);
		DEFINE_CARD(CErietteOfTheCharmedAppleCard);
		DEFINE_CARD(CFaunsbaneTrollCard);
		DEFINE_CARD(CGretaSweettoothScourgeCard);
		DEFINE_CARD(CLikenessLooterCard);
		DEFINE_CARD(CNevaStalkedByNightmaresCard);
		DEFINE_CARD(CObyraDreamingDuelistCard);
		DEFINE_CARD(CRowanScionOfWarCard);
		DEFINE_CARD(CRubyDaringTrackerCard);
		DEFINE_CARD(CScarecrowGuideCard);
		DEFINE_CARD(CSharaeOfNumbingDepthsCard);
		DEFINE_CARD(CSyrArmontTheRedeemerCard);
		DEFINE_CARD(CSyrGingerTheMealEnderCard);
		DEFINE_CARD(CTalionTheKindlyLordCard);
		DEFINE_CARD(CTheGooseMotherCard);
		DEFINE_CARD(CTotentanzSwarmPiperCard);
		DEFINE_CARD(CTroyanGutsyExplorerCard);
		DEFINE_CARD(CWillScionOfPeaceCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
// Role tokens (Wilds of Eldraine; Tokens2, rules 111.10j-r)
#define CURSED_ROLE_NAME		_T("Cursed Role")
#define CURSED_ROLE_ID			55280
#define MONSTER_ROLE_NAME		_T("Monster Role")
#define MONSTER_ROLE_ID			55281
#define ROYAL_ROLE_NAME			_T("Royal Role")
#define ROYAL_ROLE_ID			55282
#define SORCERER_ROLE_NAME		_T("Sorcerer Role")
#define SORCERER_ROLE_ID		55283
#define WICKED_ROLE_NAME		_T("Wicked Role")
#define WICKED_ROLE_ID			55284
#define YOUNG_HERO_ROLE_NAME	_T("Young Hero Role")
#define YOUNG_HERO_ROLE_ID		55285

// The Aura ability of an Aura (or Role token)
static CEnchant* GetEnchantAbility(CCard* pAura)
{
	for (int i = 0; i < pAura->GetAbilityCount(); ++i)
	{
		CEnchant* pEnchant = dynamic_cast<CEnchant*>(pAura->GetAbility(i));
		if (pEnchant)
			return pEnchant;
	}
	return NULL;
}

// "Create a <Role> token attached to <creature>": the Role isn't cast and doesn't target the creature. First, the other Roles pController
// controls attached to it are put into their owners' graveyards (rule 303.7a; the new Role has the most recent timestamp). The token is
// created on the battlefield and attached with CEnchant::Enchant (as CAuctionSpell puts an Aura onto the battlefield); if it can't be
// attached, it's exiled (it isn't created). Returns the Role token, or NULL.
static CCard* CreateRole(CGame* pGame, CPlayer* pController, LPCTSTR strRole, UINT uRoleID, CCard* pCreature)
{
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield || !pCreature->GetCardType().IsCreature())
		return NULL;

	// Rule 303.7a: only one Role of each player on a permanent
	std::vector<CCard*> oldRoles;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!(pCard->GetCardType() & CardType::Role).Any())
			continue;
		CEnchant* pEnchant = GetEnchantAbility(pCard);
		if (pEnchant && pEnchant->GetEnchantedOnCard() == pCreature)
			oldRoles.push_back(pCard);
	}
	for (size_t i = 0; i < oldRoles.size(); ++i)
		if (oldRoles[i]->GetZoneId() == ZoneId::Battlefield)
			oldRoles[i]->Move(oldRoles[i]->GetOwner()->GetZoneById(ZoneId::Graveyard), pController, MoveType::Others);

	CCountedCardContainer tokens;
	CTokenCreationModifier(pGame, strRole, uRoleID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
	for (int i = 0; i < tokens.GetSize(); ++i)
	{
		CCard* pRole = tokens.GetAt(i);
		CEnchant* pEnchant = GetEnchantAbility(pRole);
		if (pRole->GetZoneId() == ZoneId::Battlefield && pEnchant && pEnchant->Enchant(pCreature, pController, pEnchant->GetActionValue()))
			return pRole;
		if (pRole->GetZoneId() == ZoneId::Battlefield || pRole->GetZoneId() == ZoneId::_Tokens)
			pRole->Move(pRole->GetOwner()->GetZoneById(ZoneId::Exile), pController, MoveType::Others);
	}
	return NULL;
}

// Celebration: two or more nonland permanents entered the battlefield under pPlayer's control this turn (core, as Revolt)
static BOOL HasCelebration(CPlayer* pPlayer)
{
	return pPlayer && pPlayer->HasCelebration();
}

//____________________________________________________________________________
//
CWoeBargainSupport::CWoeBargainSupport(CCard* pCard)
	: m_pCard(pCard)
	, m_Filter(_T("an artifact, enchantment, or token"), _T("artifacts, enchantments, or tokens"),
		new CardTypeComparer(CardType::Artifact | CardType::_Enchantment | CardType::Token, false))
	, m_bBargained(FALSE)
{
}

void CWoeBargainSupport::SetBargainSpell(CSpell* pSpell)
{
	pSpell->GetCost().AddSacrificeCardCost(1, &m_Filter);
	pSpell->SetMainSpell(FALSE);
	pSpell->SetAbilityText(_T("Casts with bargain"));
	m_BargainSpells.push_back(pSpell);
}

CSpell* CWoeBargainSupport::AddBargainPermanent()
{
	CSpell* pMain = m_pCard->GetSpells().GetAt(0);
	pMain->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWoeBargainSupport::BeforeMainResolution));

	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(m_pCard, pMain->GetAbilityType(), pMain->GetCost().GetManaCost().ToString(), TRUE));
	SetBargainSpell(cpSpell.GetPointer());
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWoeBargainSupport::BeforeBargainResolution));
	m_pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

BOOL CWoeBargainSupport::IsBargained(const CAbilityAction* pAction) const
{
	if (!pAction)
		return FALSE;
	return std::find(m_BargainSpells.begin(), m_BargainSpells.end(), (const CAbility*)pAction->GetAbility()) != m_BargainSpells.end();
}

bool CWoeBargainSupport::BeforeMainResolution(CAbilityAction* pAction)
{
	m_bBargained = FALSE;
	return true;
}

bool CWoeBargainSupport::BeforeBargainResolution(CAbilityAction* pAction)
{
	m_bBargained = TRUE;
	return true;
}

//____________________________________________________________________________
//
CWoeRestlessLandBase::CWoeRestlessLandBase(CGame* pGame, LPCTSTR strName, UINT nID, LPCTSTR strMana1, LPCTSTR strMana2,
	LPCTSTR strAnimateCost, LPCTSTR strToken, UINT uTokenID)
	: CNonbasicLandCard(pGame, strName, nID)
{
	// This land enters tapped. {T}: Add <mana1> or <mana2>.
	SetIntoPlayTapped();
	AddTapManaAbility(this, strMana1);
	AddTapManaAbility(this, strMana2);

	// <cost>: This land becomes a <creature> until end of turn. It's still a land.
	counted_ptr<CIsAlsoAAbility> cpAbility(::CreateObject<CIsAlsoAAbility>(this, strAnimateCost, strToken, uTokenID));
	AddAbility(cpAbility.GetPointer());
}

bool CWoeRestlessLandBase::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	const CCard* pAttacker = pCreature;
	return pAttacker && (pAttacker == static_cast<const CCard*>(this) || pAttacker == GetIsAlsoA());
}

//____________________________________________________________________________
//
CEdgewallInnCard::CEdgewallInnCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Edgewall Inn"), nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CEdgewallInnCard::OnSelected))
	, m_nColor(-1)
{
	// This land enters tapped.
	SetIntoPlayTapped();

	// As this land enters, choose a color. (partial: chosen by a trigger as it enters)
	AddEnterTrigger(this, &CEdgewallInnCard::BeforeChoose);

	// {T}: Add one mana of the chosen color.
	{
		typedef BOOL (CEdgewallInnCard::*Condition)(BOOL);
		Condition conditions[] = { &CEdgewallInnCard::IsWhite, &CEdgewallInnCard::IsBlue, &CEdgewallInnCard::IsBlack,
			&CEdgewallInnCard::IsRed, &CEdgewallInnCard::IsGreen };
		LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
		for (int i = 0; i < 5; ++i)
		{
			counted_ptr<CManaProductionAbility> cpAbility(
				::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
			cpAbility->AddTapCost();
			AddPlayableIf(this, cpAbility.GetPointer(), conditions[i]);
			AddAbility(cpAbility.GetPointer());
		}
	}

	// {3}, {T}, Sacrifice this land: Return target card that has an Adventure from your graveyard to your hand.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("3"), new WoeAdventureCardComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityText(_T("Return target card that has an Adventure from your graveyard to your hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEdgewallInnCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CEdgewallInnCard::BeforeChoose(CAbilityAction* pAction)
{
	static LPCTSTR names[] = { _T("white"), _T("blue"), _T("black"), _T("red"), _T("green") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 5; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = i;
		entry.strText.Format(_T("Choose %s"), names[i]);
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CEdgewallInnCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			m_nColor = (int)it->dwContext;
			return;
		}
}

bool CEdgewallInnCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CRestlessBivouacCard::CRestlessBivouacCard(CGame* pGame, UINT nID)
	: CWoeRestlessLandBase(pGame, _T("Restless Bivouac"), nID, RED_MANA_TEXT, WHITE_MANA_TEXT,
		_T("1") RED_MANA_TEXT WHITE_MANA_TEXT, _T("Ox (Land)"), 64216)
{
	// Whenever this land attacks, put a +1/+1 counter on target creature you control.
	counted_ptr<WoeAttackTargetAbility> cpAbility(::CreateObject<WoeAttackTargetAbility>(this));
	cpAbility->SetOptionalType(WoeAttackTargetAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(WoeAttackTargetAbility::ContextFunction(this, &CRestlessBivouacCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRestlessBivouacCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CRestlessBivouacCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CRestlessCottageCard::CRestlessCottageCard(CGame* pGame, UINT nID)
	: CWoeRestlessLandBase(pGame, _T("Restless Cottage"), nID, BLACK_MANA_TEXT, GREEN_MANA_TEXT,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT, _T("Horror (Land)"), 64217)
{
	// Whenever this land attacks, create a Food token and exile up to one target card from a graveyard.
	counted_ptr<WoeAttackTargetAbility> cpAbility(::CreateObject<WoeAttackTargetAbility>(this));
	cpAbility->SetOptionalType(WoeAttackTargetAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new TrueCardComparer);
	cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting().SetSubjectCount(0, 1);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(WoeAttackTargetAbility::ContextFunction(this, &CRestlessCottageCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRestlessCottageCard::BeforeFood));
	AddAbility(cpAbility.GetPointer());
}

bool CRestlessCottageCard::BeforeFood(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CTokenCreationModifier(GetGame(), FOOD_TOKEN_NAME, FOOD_TOKEN_ID, 1).ApplyTo(pController);
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CRestlessFortressCard::CRestlessFortressCard(CGame* pGame, UINT nID)
	: CWoeRestlessLandBase(pGame, _T("Restless Fortress"), nID, WHITE_MANA_TEXT, BLACK_MANA_TEXT,
		_T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT, _T("Nightmare (Land)"), 64218)
{
	// Whenever this land attacks, defending player loses 2 life and you gain 2 life.
	counted_ptr<WoeAttackAbility> cpAbility(::CreateObject<WoeAttackAbility>(this));
	cpAbility->SetOptionalType(WoeAttackAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(WoeAttackAbility::ContextFunction(this, &CRestlessFortressCard::SetDrainContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRestlessFortressCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CRestlessFortressCard::SetDrainContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	if (!SetAttackContext(triggerContext, pCreature, attacked))
		return false;
	// The defending player: the attacked player, or the controller of the attacked planeswalker (the protector of a battle)
	CPlayer* pDefending = attacked.pPlayer;
	if (!pDefending && attacked.cpPlaneswalker.GetPointer())
		pDefending = attacked.cpPlaneswalker->GetDefendingPlayer();
	triggerContext.nValue1 = (DWORD)pDefending;
	return pDefending != NULL;
}

bool CRestlessFortressCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pDefending = (CPlayer*)GetTriggerValue1(pAction);
	if (pDefending)
		LoseLife(this, pDefending, 2);
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CRestlessSpireCard::CRestlessSpireCard(CGame* pGame, UINT nID)
	: CWoeRestlessLandBase(pGame, _T("Restless Spire"), nID, BLUE_MANA_TEXT, RED_MANA_TEXT,
		BLUE_MANA_TEXT RED_MANA_TEXT, _T("Elemental (Land)"), 64219)
{
	// Whenever this land attacks, scry 1.
	counted_ptr<WoeAttackAbility> cpAbility(::CreateObject<WoeAttackAbility>(this));
	cpAbility->SetOptionalType(WoeAttackAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(WoeAttackAbility::ContextFunction(this, &CRestlessSpireCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRestlessSpireCard::BeforeScry));
	AddAbility(cpAbility.GetPointer());
}

bool CRestlessSpireCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CRestlessVinestalkCard::CRestlessVinestalkCard(CGame* pGame, UINT nID)
	: CWoeRestlessLandBase(pGame, _T("Restless Vinestalk"), nID, GREEN_MANA_TEXT, BLUE_MANA_TEXT,
		_T("3") GREEN_MANA_TEXT BLUE_MANA_TEXT, _T("Plant (Land)"), 64220)
{
	// Whenever this land attacks, up to one other target creature has base power and toughness 3/3 until end of turn.
	counted_ptr<WoeAttackTargetAbility> cpAbility(::CreateObject<WoeAttackTargetAbility>(this));
	cpAbility->SetOptionalType(WoeAttackTargetAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	cpAbility->GetTargeting().SetSubjectCount(0, 1);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(WoeAttackTargetAbility::ContextFunction(this, &CRestlessVinestalkCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRestlessVinestalkCard::BeforeBase));
	AddAbility(cpAbility.GetPointer());
}

bool CRestlessVinestalkCard::BeforeBase(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard != GetIsAlsoA() && pCard->GetZoneId() == ZoneId::Battlefield)
		SetBasePowerToughness(pCard, 3, 3, TRUE);
	return false;
}

//____________________________________________________________________________
//
CAshiokWickedManipulatorCard::CAshiokWickedManipulatorCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Ashiok, Wicked Manipulator"), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, PlaneswalkerType::Ashiok, 5)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CAshiokWickedManipulatorCard::OnSelected))
{
	// Not implemented: If you would pay life while your library has at least that many cards in it, exile that many cards from the top
	// of your library instead. (no replacement effects)

	// +1: Look at the top two cards of your library. Exile one of them and put the other into your hand.
	AddLoyaltyAbility(this, +1, _T("+1: Look at the top two cards of your library. Exile one of them and put the other into your hand."),
		&CAshiokWickedManipulatorCard::BeforeLook);

	// -2: Create two 1/1 black Nightmare creature tokens with "At the beginning of combat on your turn, if a card was put into exile this
	// turn, put a +1/+1 counter on this token."
	AddLoyaltyAbility(this, -2, _T("-2: Create two 1/1 black Nightmare creature tokens with \"At the beginning of combat on your turn, if a card was put into exile this turn, put a +1/+1 counter on this token.\""),
		&CAshiokWickedManipulatorCard::BeforeNightmares);

	// -7: Target player exiles the top X cards of their library, where X is the total mana value of cards you own in exile.
	AddPlayerLoyaltyAbility(this, -7, &CAshiokWickedManipulatorCard::BeforeExile);
}

bool CAshiokWickedManipulatorCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	int nSize = pLibrary->GetSize();
	if (nSize == 0)
		return true;
	if (nSize == 1)
	{
		CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pLibrary->GetAt(0));
		return true;
	}

	CCard* pTop = pLibrary->GetAt(nSize - 1);
	CCard* pSecond = pLibrary->GetAt(nSize - 2);
	std::vector<SelectionEntry> entries;
	CCard* cards[] = { pTop, pSecond };
	for (int i = 0; i < 2; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)cards[i];
		entry.cpAssociatedCard = cards[i];
		entry.strText.Format(_T("Exile %s and put the other card into your hand"), cards[i]->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController, (DWORD)pTop, (DWORD)pSecond);
	return true;
}

void CAshiokWickedManipulatorCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pExiled = (CCard*)it->dwContext;
			CCard* pOther = (pExiled == (CCard*)dwContext1) ? (CCard*)dwContext2 : (CCard*)dwContext1;
			if (pExiled && pExiled->GetZoneId() == ZoneId::Library)
				CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pExiled);
			if (pOther && pOther->GetZoneId() == ZoneId::Library)
				CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pOther);
			return;
		}
}

bool CAshiokWickedManipulatorCard::BeforeNightmares(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Nightmare (B)"), 55286, 2).ApplyTo(pAction->GetController());
	return true;
}

bool CAshiokWickedManipulatorCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;

	// X: the total mana value of the cards you own in exile
	int nX = 0;
	CZone* pExile = pAction->GetController()->GetZoneById(ZoneId::Exile);
	for (int i = 0; i < pExile->GetSize(); ++i)
		if (pExile->GetAt(i)->GetOwner() == pAction->GetController())
			nX += (int)pExile->GetAt(i)->GetConvertedManaCost();

	CZone* pLibrary = pPlayer->GetZoneById(ZoneId::Library);
	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController());
	for (int i = 0; i < nX && pLibrary->GetSize() > 0; ++i)
		pModifier.ApplyTo(pLibrary->GetAt(pLibrary->GetSize() - 1));
	return false;
}

//____________________________________________________________________________
//
CATaleForTheAgesCard::CATaleForTheAgesCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("A Tale for the Ages"), CardType::GlobalEnchantment, nID,
		_T("1") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// Enchanted creatures you control get +2/+2.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this, new WoeEnchantedCreatureComparer, Power(+2), Life(+2)));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CBestialBloodlineCard::CBestialBloodlineCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Bestial Bloodline"), nID, _T("1") GREEN_MANA_TEXT, Power(+2), Life(+2))
{
	// {4}{G}: Return this card from your graveyard to your hand.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4") GREEN_MANA_TEXT));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetAbilityText(_T("Return this card from your graveyard to your hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBestialBloodlineCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CBestialBloodlineCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CBitterChillCard::CBitterChillCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Bitter Chill"), nID, _T("1") BLUE_MANA_TEXT, Power(+0), Life(+0))
{
	// Enchanted creature doesn't untap during its controller's untap step.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::NoUntapInUntapPhase);
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);

	// When this Aura enters, tap enchanted creature.
	AddEnterTrigger(this, &CBitterChillCard::BeforeTap);

	// When this Aura is put into a graveyard from the battlefield, you may pay {1}. If you do, scry 1, then draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1"));
	cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBitterChillCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CBitterChillCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCreature = m_pChgPwrTghAttrEnchant->GetEnchantedOnCard();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCreature);
	return true;
}

bool CBitterChillCard::BeforeDraw(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CCoopedUpCard::CCoopedUpCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Cooped Up"), nID, _T("1") WHITE_MANA_TEXT, Power(+0), Life(+0),
		CreatureKeyword::CantAttack | CreatureKeyword::CantBlock)
{
	// Enchanted creature can't attack or block.
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

	// {2}{W}: Exile enchanted creature.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") WHITE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Exile enchanted creature. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCoopedUpCard::BeforeExile));
	AddAbility(cpAbility.GetPointer());
}

bool CCoopedUpCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCreature = m_pChgPwrTghAttrEnchant->GetEnchantedOnCard();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCreature);
	return true;
}

//____________________________________________________________________________
//
CFoodComaCard::CFoodComaCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Food Coma"), CardType::GlobalEnchantment, nID,
		_T("3") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, exile target creature an opponent controls until this enchantment leaves the battlefield. Create a
	// Food token.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CFoodComaCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
	AddLeaveTrigger(this, &CFoodComaCard::BeforeReturn);
}

bool CFoodComaCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pTarget, pAction->GetController());
	CreateFood(this, pAction->GetController());
	return false;
}

bool CFoodComaCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CFoodFightCard::CFoodFightCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Food Fight"), CardType::GlobalEnchantment, nID,
		_T("1") RED_MANA_TEXT, AbilityType::Enchantment)
{
	// Artifacts you control have "{2}, Sacrifice this artifact: It deals damage to any target equal to 1 plus the number of permanents
	// named Food Fight you control." (the ability is given as Wrenn and Realmbreaker gives a mana ability to lands)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this, new CardTypeComparer(CardType::Artifact, false), Power(+0), Life(+0), CreatureKeyword::Null));
	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
		CCardAbilityModifier::CreateAbilityCallback(this, &CFoodFightCard::CreateAbility)));
	AddAbility(cpAbility.GetPointer());
}

counted_ptr<CAbility> CFoodFightCard::CreateAbility(CCard* pCard)
{
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(pCard, _T("2"), new AnyCreatureComparer, TRUE));
	SetAnyTarget(cpAbility->GetTargeting());
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("It deals damage to any target equal to 1 plus the number of Food Fights you control. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFoodFightCard::BeforeDamage));
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

bool CFoodFightCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nFoodFights = 0;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (!_tcscmp(pBattlefield->GetAt(i)->GetCardName(), _T("Food Fight")))
			++nFoodFights;
	CCard* pSource = pAction->GetAbility()->GetCard();	// the sacrificed artifact
	DealDamageToAnyTarget(pSource, pAction, 1 + nFoodFights);
	return false;
}

//____________________________________________________________________________
//
CGadwicksFirstDuelCard::CGadwicksFirstDuelCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Gadwick's First Duel"), CardType::GlobalEnchantment, nID,
		_T("1") BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I - Create a Cursed Role token attached to up to one target creature.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(1, CAbility::ResolutionStartedCallback(this, &CGadwicksFirstDuelCard::BeforeChapter1),
		Characteristic::Negative);
	pTargeting->SetSubjectCount(0, 1);

	// II - Scry 2.
	SAGA_CHAPTER(2, CGadwicksFirstDuelCard, BeforeChapter2);

	// III - When you next cast an instant or sorcery spell with mana value 3 or less this turn, copy that spell. You may choose new
	// targets for the copy. (Not implemented: copying spells; the chapter does nothing)
	SAGA_CHAPTER(3, CGadwicksFirstDuelCard, BeforeChapter3);
}

bool CGadwicksFirstDuelCard::BeforeChapter1(CAbilityAction* pAction)
{
	CreateRole(GetGame(), pAction->GetController(), CURSED_ROLE_NAME, CURSED_ROLE_ID, pAction->GetAssociatedCard());
	return false;
}

bool CGadwicksFirstDuelCard::BeforeChapter2(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

bool CGadwicksFirstDuelCard::BeforeChapter3(CAbilityAction* pAction)
{
	return true;
}

//____________________________________________________________________________
//
CHopefulVigilCard::CHopefulVigilCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Hopeful Vigil"), CardType::GlobalEnchantment, nID,
		_T("1") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, create a 2/2 white Knight creature token with vigilance.
	AddEnterTrigger(this, &CHopefulVigilCard::BeforeKnight);

	// When this enchantment is put into a graveyard from the battlefield, scry 2.
	AddDiesTrigger(this, &CHopefulVigilCard::BeforeScry);

	// {2}{W}: Sacrifice this enchantment.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") WHITE_MANA_TEXT));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Sacrifice this enchantment. Activates"));
	AddAbility(cpAbility.GetPointer());
}

bool CHopefulVigilCard::BeforeKnight(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Knight (E)"), 55046, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CHopefulVigilCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CHopelessNightmareCard::CHopelessNightmareCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Hopeless Nightmare"), CardType::GlobalEnchantment, nID,
		BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, each opponent discards a card and loses 2 life.
	AddEnterTrigger(this, &CHopelessNightmareCard::BeforeDiscard);

	// When this enchantment is put into a graveyard from the battlefield, scry 2.
	AddDiesTrigger(this, &CHopelessNightmareCard::BeforeScry);

	// {2}{B}: Sacrifice this enchantment.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLACK_MANA_TEXT));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Sacrifice this enchantment. Activates"));
	AddAbility(cpAbility.GetPointer());
}

bool CHopelessNightmareCard::BeforeDiscard(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pAction->GetController())
			continue;
		DiscardCards(GetGame(), pPlayer, 1);
		LoseLife(this, pPlayer, 2);
	}
	return true;
}

bool CHopelessNightmareCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CKorvoldAndTheNobleThiefCard::CKorvoldAndTheNobleThiefCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Korvold and the Noble Thief"), CardType::GlobalEnchantment, nID,
		_T("3") RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I, II - Create a Treasure token.
	SAGA_CHAPTER(1, CKorvoldAndTheNobleThiefCard, BeforeTreasure);
	SAGA_CHAPTER(2, CKorvoldAndTheNobleThiefCard, BeforeTreasure);

	// III - Exile the top three cards of target opponent's library. You may play those cards this turn. (partial: the cards are exiled
	// but can't be played, since cards can't be played from exile)
	CTargeting* pTargeting = m_Saga.AddChapterTarget(3, CAbility::ResolutionStartedCallback(this, &CKorvoldAndTheNobleThiefCard::BeforeChapter3),
		Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	pTargeting->SetIncludePlayers(TRUE);
	pTargeting->SetIncludeOpponentPlayersOnly();
}

bool CKorvoldAndTheNobleThiefCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CKorvoldAndTheNobleThiefCard::BeforeChapter3(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (!pOpponent)
		return false;
	CZone* pLibrary = pOpponent->GetZoneById(ZoneId::Library);
	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController());
	for (int i = 0; i < 3 && pLibrary->GetSize() > 0; ++i)
		pModifier.ApplyTo(pLibrary->GetAt(pLibrary->GetSize() - 1));
	return false;
}

//____________________________________________________________________________
//
CLordSkittersBlessingCard::CLordSkittersBlessingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Lord Skitter's Blessing"), CardType::GlobalEnchantment, nID,
		_T("1") BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, create a Wicked Role token attached to target creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CLordSkittersBlessingCard::BeforeRole, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	// At the beginning of your draw step, if you control an enchanted creature, you lose 1 life and you draw an additional card.
	AddStepTrigger(this, NodeId::DrawStep2, false, &CLordSkittersBlessingCard::SetDrawContext, &CLordSkittersBlessingCard::BeforeDraw);
}

bool CLordSkittersBlessingCard::BeforeRole(CAbilityAction* pAction)
{
	CreateRole(GetGame(), pAction->GetController(), WICKED_ROLE_NAME, WICKED_ROLE_ID, pAction->GetAssociatedCard());
	return false;
}

bool CLordSkittersBlessingCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	WoeEnchantedCreatureComparer enchanted;
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (enchanted(pBattlefield->GetAt(i)))
			return true;
	return false;
}

bool CLordSkittersBlessingCard::BeforeDraw(CAbilityAction* pAction)
{
	LoseLife(this, pAction->GetController(), 1);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CNightOfTheSweetsRevengeCard::CNightOfTheSweetsRevengeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Night of the Sweets' Revenge"), CardType::GlobalEnchantment, nID,
		_T("3") GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, create a Food token.
	AddEnterTrigger(this, &CNightOfTheSweetsRevengeCard::BeforeFood);

	// Foods you control have "{T}: Add {G}." (as Wrenn and Realmbreaker)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new CardTypeComparer(CardType::Food, false), Power(+0), Life(+0), CreatureKeyword::Null));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CNightOfTheSweetsRevengeCard::CreateAbility)));
		AddAbility(cpAbility.GetPointer());
	}

	// {5}{G}{G}, Sacrifice this enchantment: Creatures you control get +X/+X until end of turn, where X is the number of Foods you
	// control. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Creatures you control get +X/+X until end of turn, where X is the number of Foods you control. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNightOfTheSweetsRevengeCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CNightOfTheSweetsRevengeCard::BeforeFood(CAbilityAction* pAction)
{
	CreateFood(this, pAction->GetController());
	return true;
}

counted_ptr<CAbility> CNightOfTheSweetsRevengeCard::CreateAbility(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, GREEN_MANA_TEXT);
}

bool CNightOfTheSweetsRevengeCard::BeforePump(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nFoods = CCardFilter::GetFilter(_T("Foods"))->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	if (nFoods > 0)
		PumpCreatures(GetGame(), pController, nFoods, nFoods);
	return true;
}

//____________________________________________________________________________
//
CSolitarySanctuaryCard::CSolitarySanctuaryCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Solitary Sanctuary"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, tap target creature an opponent controls and put a stun counter on it.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSolitarySanctuaryCard::BeforeTap, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// Not implemented: Whenever you tap an untapped creature an opponent controls, put a +1/+1 counter on target creature you control.
	// (the engine doesn't know which player tapped a permanent)
}

bool CSolitarySanctuaryCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	CCardOrientationModifier(TRUE).ApplyTo(pTarget);
	CCardCounterModifier(STUN_COUNTER, +1).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CTheApprenticesFollyCard::CTheApprenticesFollyCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Apprentice's Folly"), CardType::GlobalEnchantment, nID,
		_T("2") BLUE_MANA_TEXT RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I, II - Choose target nontoken creature you control that doesn't have the same name as a token you control. Create a token that's
	// a copy of it, except it isn't legendary, is a Reflection in addition to its other types, and has haste. (partial: the name isn't
	// checked, and the Reflections are the tokens created by this Saga, since the engine has no Reflection type)
	for (int n = 1; n <= 2; ++n)
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(n, CAbility::ResolutionStartedCallback(this, &CTheApprenticesFollyCard::BeforeCopy),
			Characteristic::Positive);
		pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::Token, false)));
		pTargeting->SetIncludeControllerCardsOnly();
	}

	// III - Sacrifice all Reflections you control.
	SAGA_CHAPTER(3, CTheApprenticesFollyCard, BeforeChapter3);
}

bool CTheApprenticesFollyCard::BeforeCopy(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	CCountedCardContainer tokens;
	CCardCopyModifier(GetGame(), this, NULL, NULL, &tokens).ApplyTo(pTarget);
	for (int i = 0; i < tokens.GetSize(); ++i)
	{
		CCreatureCard* pToken = dynamic_cast<CCreatureCard*>(tokens.GetAt(i));
		if (!pToken || pToken->GetZoneId() != ZoneId::Battlefield)
			continue;
		CCardTypeModifier(CardType::Token, FALSE, CardType::Legendary).ApplyTo(pToken);
		pToken->GetCreatureKeyword()->AddHaste(FALSE);
		m_Reflections.AddCard(pToken, CardPlacement::Top);
	}
	return false;
}

bool CTheApprenticesFollyCard::BeforeChapter3(CAbilityAction* pAction)
{
	while (m_Reflections.GetSize() > 0)
	{
		CCard* pToken = m_Reflections.GetAt(0);
		m_Reflections.RemoveCard(pToken);
		if (pToken->GetZoneId() == ZoneId::Battlefield && pToken->GetController() == pAction->GetController())
			pToken->Move(pToken->GetOwner()->GetZoneById(ZoneId::Graveyard), pAction->GetController(), MoveType::Sacrifice);
	}
	return true;
}

//____________________________________________________________________________
//
CTheHuntsmansRedemptionCard::CTheHuntsmansRedemptionCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Huntsman's Redemption"), CardType::GlobalEnchantment, nID,
		_T("2") GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTheHuntsmansRedemptionCard::OnSelected))
	, m_SearchFilter(_T("a creature or basic land card"), _T("creature or basic land cards"),
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::BasicLand, false)))
{
	// I - Create a 3/3 green Beast creature token.
	SAGA_CHAPTER(1, CTheHuntsmansRedemptionCard, BeforeChapter1);

	// II - You may sacrifice a creature. If you do, search your library for a creature or basic land card, reveal it, put it into your
	// hand, then shuffle.
	SAGA_CHAPTER(2, CTheHuntsmansRedemptionCard, BeforeChapter2);

	// III - Up to two target creatures each get +2/+2 and gain trample until end of turn.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(3, CAbility::ResolutionStartedCallback(this, &CTheHuntsmansRedemptionCard::BeforeChapter3),
		Characteristic::Positive);
	pTargeting->SetSubjectCount(0, 2);
}

bool CTheHuntsmansRedemptionCard::BeforeChapter1(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Beast (O)"), 55037, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CTheHuntsmansRedemptionCard::BeforeChapter2(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!pCard->GetCardType().IsCreature())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Sacrifice %s and search for a creature or basic land card"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return true;
}

void CTheHuntsmansRedemptionCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
				return;
			pCard->Move(pCard->GetOwner()->GetZoneById(ZoneId::Graveyard), pSelectionPlayer, MoveType::Sacrifice);
			SearchToHand(GetGame(), pSelectionPlayer, 1, &m_SearchFilter);
			pSelectionPlayer->GetZoneById(ZoneId::Library)->Shuffle();
			return;
		}
}

bool CTheHuntsmansRedemptionCard::BeforeChapter3(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		PumpCreature(targets.GetAt(i), 2, 2, CreatureKeyword::Trample);
	return false;
}

//____________________________________________________________________________
//
CThePrincessTakesFlightCard::CThePrincessTakesFlightCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Princess Takes Flight"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I - Exile up to one target creature.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(1, CAbility::ResolutionStartedCallback(this, &CThePrincessTakesFlightCard::BeforeChapter1),
		Characteristic::Negative);
	pTargeting->SetSubjectCount(0, 1);

	// II - Target creature you control gets +2/+2 and gains flying until end of turn.
	pTargeting = m_Saga.AddChapterTarget(2, CAbility::ResolutionStartedCallback(this, &CThePrincessTakesFlightCard::BeforeChapter2),
		Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	// III - Return the exiled card to the battlefield under its owner's control.
	SAGA_CHAPTER(3, CThePrincessTakesFlightCard, BeforeChapter3);
}

bool CThePrincessTakesFlightCard::BeforeChapter1(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget)
		ExileUntilLeaves(m_Exiled, pTarget, pAction->GetController());
	return false;
}

bool CThePrincessTakesFlightCard::BeforeChapter2(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 2, 2, CreatureKeyword::Flying);
	return false;
}

bool CThePrincessTakesFlightCard::BeforeChapter3(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTheWitchsVanityCard::CTheWitchsVanityCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Witch's Vanity"), CardType::GlobalEnchantment, nID,
		_T("1") BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I - Destroy target creature an opponent controls with mana value 2 or less.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(1, CAbility::ResolutionStartedCallback(this, &CTheWitchsVanityCard::BeforeChapter1),
		Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new ConvertedManaCostComparer<std::less_equal<int>>(2));
	pTargeting->SetIncludeNonControllerCardsOnly();

	// II - Create a Food token.
	SAGA_CHAPTER(2, CTheWitchsVanityCard, BeforeChapter2);

	// III - Create a Wicked Role token attached to target creature you control.
	pTargeting = m_Saga.AddChapterTarget(3, CAbility::ResolutionStartedCallback(this, &CTheWitchsVanityCard::BeforeChapter3),
		Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CTheWitchsVanityCard::BeforeChapter1(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pTarget, pAction->GetController());
	return false;
}

bool CTheWitchsVanityCard::BeforeChapter2(CAbilityAction* pAction)
{
	CreateFood(this, pAction->GetController());
	return true;
}

bool CTheWitchsVanityCard::BeforeChapter3(CAbilityAction* pAction)
{
	CreateRole(GetGame(), pAction->GetController(), WICKED_ROLE_NAME, WICKED_ROLE_ID, pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
//
CThreeBlindMiceCard::CThreeBlindMiceCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Three Blind Mice"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 4)
{
	// I - Create a 1/1 white Mouse creature token.
	SAGA_CHAPTER(1, CThreeBlindMiceCard, BeforeChapter1);

	// II, III - Create a token that's a copy of target token you control.
	for (int n = 2; n <= 3; ++n)
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(n, CAbility::ResolutionStartedCallback(this, &CThreeBlindMiceCard::BeforeCopy),
			Characteristic::Positive);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Token, false));
		pTargeting->SetIncludeControllerCardsOnly();
	}

	// IV - Creatures you control get +1/+1 and gain vigilance until end of turn.
	SAGA_CHAPTER(4, CThreeBlindMiceCard, BeforeChapter4);
}

bool CThreeBlindMiceCard::BeforeChapter1(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Mouse (A)"), 55154, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CThreeBlindMiceCard::BeforeCopy(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardCopyModifier(GetGame(), this).ApplyTo(pTarget);
	return false;
}

bool CThreeBlindMiceCard::BeforeChapter4(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 1, CreatureKeyword::Vigilance);
	return true;
}

//____________________________________________________________________________
//
CUpTheBeanstalkCard::CUpTheBeanstalkCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Up the Beanstalk"), CardType::GlobalEnchantment, nID,
		_T("1") GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters and whenever you cast a spell with mana value 5 or greater, draw a card.
	AddEnterTrigger(this, &CUpTheBeanstalkCard::BeforeDraw);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CUpTheBeanstalkCard::SetSpellContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUpTheBeanstalkCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CUpTheBeanstalkCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return pCard && (int)pCard->GetConvertedManaCost() >= 5;
}

bool CUpTheBeanstalkCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CVirtueOfCourageCard::CVirtueOfCourageCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Virtue of Courage"), CardType::GlobalEnchantment, nID,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Adventure(this)
{
	// Not implemented: Whenever a source you control deals noncombat damage to an opponent, you may exile that many cards from the top
	// of your library. You may play those cards this turn. (cards can't be played from exile)

	// Embereth Blaze {1}{R}, Instant - Adventure: Embereth Blaze deals 2 damage to any target.
	counted_ptr<CTargetSpell> cpBlaze(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") RED_MANA_TEXT, new AnyCreatureComparer, TRUE));
	SetAnyTarget(cpBlaze->GetTargeting());
	cpBlaze->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpBlaze->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVirtueOfCourageCard::BeforeBlaze));
	m_Adventure.SetAdventureSpell(cpBlaze.GetPointer(), _T("Embereth Blaze"));
	AddSpell(cpBlaze.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("3") RED_MANA_TEXT RED_MANA_TEXT);
}

bool CVirtueOfCourageCard::BeforeBlaze(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 2);
	return true;
}

//____________________________________________________________________________
//
CVirtueOfLoyaltyCard::CVirtueOfLoyaltyCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Virtue of Loyalty"), CardType::GlobalEnchantment, nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Adventure(this)
{
	// At the beginning of your end step, put a +1/+1 counter on each creature you control. Untap those creatures.
	AddStepTrigger<CVirtueOfLoyaltyCard>(this, NodeId::EndStep, false, NULL, &CVirtueOfLoyaltyCard::BeforeCounters);

	// Ardenvale Fealty {1}{W}, Instant - Adventure: Create a 2/2 white Knight creature token with vigilance.
	counted_ptr<CGenericSpell> cpFealty(::CreateObject<CGenericSpell>(this, AbilityType::Instant, _T("1") WHITE_MANA_TEXT));
	cpFealty->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVirtueOfLoyaltyCard::BeforeKnight));
	m_Adventure.SetAdventureSpell(cpFealty.GetPointer(), _T("Ardenvale Fealty"));
	AddSpell(cpFealty.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT);
}

bool CVirtueOfLoyaltyCard::BeforeCounters(CAbilityAction* pAction)
{
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!pCard->GetCardType().IsCreature())
			continue;
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
		CCardOrientationModifier(FALSE).ApplyTo(pCard);
	}
	return true;
}

bool CVirtueOfLoyaltyCard::BeforeKnight(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Knight (E)"), 55046, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CVirtueOfPersistenceCard::CVirtueOfPersistenceCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Virtue of Persistence"), CardType::GlobalEnchantment, nID,
		_T("5") BLACK_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_Adventure(this)
{
	// At the beginning of your upkeep, put target creature card from a graveyard onto the battlefield under your control.
	CTargeting* pTargeting = AddStepTargetTrigger<CVirtueOfPersistenceCard>(this, NodeId::UpkeepStep, NULL,
		&CVirtueOfPersistenceCard::BeforeReturn, Characteristic::Positive);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);

	// Locthwain Scorn {1}{B}, Sorcery - Adventure: Target creature gets -3/-3 until end of turn. You gain 2 life.
	counted_ptr<CTargetSpell> cpScorn(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") BLACK_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpScorn->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpScorn->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVirtueOfPersistenceCard::BeforeScorn));
	m_Adventure.SetAdventureSpell(cpScorn.GetPointer(), _T("Locthwain Scorn"));
	AddSpell(cpScorn.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("5") BLACK_MANA_TEXT BLACK_MANA_TEXT);
}

bool CVirtueOfPersistenceCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController());
		pModifier.SetToPlayer(pAction->GetController());
		pModifier.ApplyTo(pCard);
	}
	return false;
}

bool CVirtueOfPersistenceCard::BeforeScorn(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pTarget, -3, -3);
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CVirtueOfStrengthCard::CVirtueOfStrengthCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Virtue of Strength"), CardType::GlobalEnchantment, nID,
		_T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_pManaAbility1(NULL)
	, m_pManaAbility2(NULL)
	, m_Adventure(this)
{
	// If you tap a basic land for mana, it produces three times as much of that mana instead. (two triggers as Heartbeat of Spring, as
	// Nyxbloom Ancient)
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<ManaTriggeredAbility> cpAbility(::CreateObject<ManaTriggeredAbility>(this));
		cpAbility->SetOptionalType(ManaTriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::BasicLand, false));
		cpAbility->SetTriggerToPlayerOption(TriggerToPlayerOption::TriggerToParameter1);
		cpAbility->SetSkipStack(TRUE);
		if (i == 0)
		{
			cpAbility->SetContextFunction(ManaTriggeredAbility::ContextFunction(this, &CVirtueOfStrengthCard::SetManaContext1));
			m_pManaAbility1 = cpAbility.GetPointer();
		}
		else
		{
			cpAbility->SetContextFunction(ManaTriggeredAbility::ContextFunction(this, &CVirtueOfStrengthCard::SetManaContext2));
			m_pManaAbility2 = cpAbility.GetPointer();
		}
		AddAbility(cpAbility.GetPointer());
	}

	// Garenbrig Growth {G}, Sorcery - Adventure: Return target creature or land card from your graveyard to your hand.
	counted_ptr<CTargetSpell> cpGrowth(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, GREEN_MANA_TEXT,
		new CardTypeComparer(CardType::Creature | CardType::_Land, false), FALSE));
	cpGrowth->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpGrowth->GetTargeting()->SetIncludeControllerCardsOnly();
	cpGrowth->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpGrowth->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVirtueOfStrengthCard::BeforeGrowth));
	m_Adventure.SetAdventureSpell(cpGrowth.GetPointer(), _T("Garenbrig Growth"));
	AddSpell(cpGrowth.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT);
}

bool CVirtueOfStrengthCard::SetManaContext1(CTriggeredSpecialProdManaAbility::TriggerContextType& triggerContext,
	const CManaProductionAbilityAction* pManaAction) const
{
	return SetProduceAsTapped(m_pManaAbility1, pManaAction);
}

bool CVirtueOfStrengthCard::SetManaContext2(CTriggeredSpecialProdManaAbility::TriggerContextType& triggerContext,
	const CManaProductionAbilityAction* pManaAction) const
{
	return SetProduceAsTapped(m_pManaAbility2, pManaAction);
}

bool CVirtueOfStrengthCard::BeforeGrowth(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
CWelcomeToSweettoothCard::CWelcomeToSweettoothCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Welcome to Sweettooth"), CardType::GlobalEnchantment, nID,
		_T("1") GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// I - Create a 1/1 white Human creature token.
	SAGA_CHAPTER(1, CWelcomeToSweettoothCard, BeforeChapter1);

	// II - Create a Food token.
	SAGA_CHAPTER(2, CWelcomeToSweettoothCard, BeforeChapter2);

	// III - Put X +1/+1 counters on target creature you control, where X is one plus the number of Foods you control.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(3, CAbility::ResolutionStartedCallback(this, &CWelcomeToSweettoothCard::BeforeChapter3),
		Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CWelcomeToSweettoothCard::BeforeChapter1(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Human (A)"), 2948, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CWelcomeToSweettoothCard::BeforeChapter2(CAbilityAction* pAction)
{
	CreateFood(this, pAction->GetController());
	return true;
}

bool CWelcomeToSweettoothCard::BeforeChapter3(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	int nFoods = CCardFilter::GetFilter(_T("Foods"))->CountIncluded(pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	CCardCounterModifier(_T("+1/+1"), 1 + nFoods).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CAgathasSoulCauldronCard::CAgathasSoulCauldronCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Agatha's Soul Cauldron"), CardType::Artifact | CardType::Legendary, nID,
		_T("2"), AbilityType::Artifact)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CAgathasSoulCauldronCard::OnSelected))
{
	// Not implemented: You may spend mana as though it were mana of any color to activate abilities of creatures you control. Creatures
	// you control with +1/+1 counters on them have all activated abilities of all creature cards exiled with Agatha's Soul Cauldron.
	// (abilities can't be copied from other cards)

	// {T}: Exile target card from a graveyard. When a creature card is exiled this way, put a +1/+1 counter on target creature you
	// control. (the creature is chosen as the ability resolves)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new TrueCardComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("Exile target card from a graveyard. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAgathasSoulCauldronCard::BeforeExile));
	AddAbility(cpAbility.GetPointer());
}

bool CAgathasSoulCauldronCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	BOOL bCreature = pCard->GetCardType().IsCreature();
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	if (!bCreature || pCard->GetZoneId() != ZoneId::Exile)
		return false;

	std::vector<SelectionEntry> entries;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCreature = pBattlefield->GetAt(i);
		if (!pCreature->GetCardType().IsCreature())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCreature;
		entry.cpAssociatedCard = pCreature;
		entry.strText.Format(_T("Put a +1/+1 counter on %s"), pCreature->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return false;
}

void CAgathasSoulCauldronCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
				CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
			return;
		}
}

//____________________________________________________________________________
//
CBespokeBattlegarbCard::CBespokeBattlegarbCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Bespoke Battlegarb"), CardType::Artifact | CardType::Equipment, nID,
		_T("1") RED_MANA_TEXT, AbilityType::Artifact)
{
	// Equipped creature gets +2/+0. Equip {2}
	AddSimpleEquip(this, _T("2"), 2, 0, CreatureKeyword::Null);

	// Celebration - At the beginning of combat on your turn, if two or more nonland permanents entered the battlefield under your control
	// this turn, attach this Equipment to up to one target creature you control.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::BeginningOfCombatStep, &CBespokeBattlegarbCard::SetCombatContext,
		&CBespokeBattlegarbCard::BeforeAttach, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CBespokeBattlegarbCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return HasCelebration(GetController()) == TRUE;
}

bool CBespokeBattlegarbCard::BeforeAttach(CAbilityAction* pAction)
{
	CCard* pCreature = pAction->GetAssociatedCard();
	if (pCreature)
		AttachEquipment(this, pCreature);
	return false;
}

//____________________________________________________________________________
//
CCandyTrailCard::CCandyTrailCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Candy Trail"), CardType::Artifact | CardType::Food | CardType::Clue, nID,
		_T("1"), AbilityType::Artifact)
{
	// When this artifact enters, scry 2.
	AddEnterTrigger(this, &CCandyTrailCard::BeforeScry);

	// {2}, {T}, Sacrifice this artifact: You gain 3 life and draw a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("You gain 3 life and draw a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCandyTrailCard::BeforeSacrifice));
	AddAbility(cpAbility.GetPointer());
}

bool CCandyTrailCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

bool CCandyTrailCard::BeforeSacrifice(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CCollectorsVaultCard::CCollectorsVaultCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Collector's Vault"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
{
	// {2}, {T}: Draw a card, then discard a card. Create a Treasure token.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Draw a card, then discard a card. Create a Treasure token. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCollectorsVaultCard::BeforeLoot));
	AddAbility(cpAbility.GetPointer());
}

bool CCollectorsVaultCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CEriettesTemptingAppleCard::CEriettesTemptingAppleCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Eriette's Tempting Apple"), CardType::Artifact | CardType::Food | CardType::Legendary, nID,
		_T("4"), AbilityType::Artifact)
{
	// When Eriette's Tempting Apple enters, gain control of target creature until end of turn. Untap that creature. It gains haste until
	// end of turn.
	AddEnterTargetTrigger(this, &CEriettesTemptingAppleCard::BeforeControl, false, Characteristic::Negative);

	// {2}, {T}, Sacrifice Eriette's Tempting Apple: You gain 3 life.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		cpAbility->SetAbilityText(_T("You gain 3 life. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEriettesTemptingAppleCard::BeforeGain));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}, {T}, Sacrifice Eriette's Tempting Apple: Target opponent loses 3 life.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), FALSE_CARD_COMPARER, TRUE));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		cpAbility->GetTargeting()->SetIncludeOpponentPlayersOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetAbilityText(_T("Target opponent loses 3 life. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEriettesTemptingAppleCard::BeforeLose));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CEriettesTemptingAppleCard::BeforeControl(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	GainControlUntilEndOfTurn(this, pTarget);
	CCardOrientationModifier(FALSE).ApplyTo(pTarget);
	PumpCreature(pTarget, 0, 0, CreatureKeyword::Haste);
	return false;
}

bool CEriettesTemptingAppleCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	return true;
}

bool CEriettesTemptingAppleCard::BeforeLose(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (pOpponent)
		LoseLife(this, pOpponent, 3);
	return false;
}

//____________________________________________________________________________
//
CHyldasCrownOfWinterCard::CHyldasCrownOfWinterCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Hylda's Crown of Winter"), CardType::Artifact | CardType::Legendary, nID,
		_T("3"), AbilityType::Artifact)
{
	// {1}, {T}: Tap target creature. This ability costs {1} less to activate during your turn. (one ability for each cost)
	LPCTSTR costs[] = { _T("1"), _T("") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, costs[i], new AnyCreatureComparer, FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetAbilityText(_T("Tap target creature. Activates"));
		AddPlayableIf(this, cpAbility.GetPointer(), i == 0 ? &CHyldasCrownOfWinterCard::IsNotYourTurn : &CHyldasCrownOfWinterCard::IsYourTurn);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHyldasCrownOfWinterCard::BeforeTap));
		AddAbility(cpAbility.GetPointer());
	}

	// {3}, Sacrifice Hylda's Crown of Winter: Draw a card for each tapped creature your opponents control.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3")));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Draw a card for each tapped creature your opponents control. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHyldasCrownOfWinterCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

BOOL CHyldasCrownOfWinterCard::IsYourTurn(BOOL bIncludeTricks)
{
	return GetGame()->GetActivePlayer() == GetController() ? TRUE : FALSE;
}

BOOL CHyldasCrownOfWinterCard::IsNotYourTurn(BOOL bIncludeTricks)
{
	return GetGame()->GetActivePlayer() != GetController() ? TRUE : FALSE;
}

bool CHyldasCrownOfWinterCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
	return false;
}

bool CHyldasCrownOfWinterCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nTapped = 0;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pController)
			continue;
		CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (pBattlefield->GetAt(i)->GetCardType().IsCreature() && pBattlefield->GetAt(i)->GetOrientation()->IsTapped())
				++nTapped;
	}
	if (nTapped > 0)
		DrawCards(GetGame(), pController, nTapped);
	return true;
}

//____________________________________________________________________________
//
CTheIrencragCard::CTheIrencragCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Irencrag"), CardType::Artifact | CardType::Legendary, nID,
		_T("2"), AbilityType::Artifact)
	, m_bEverflame(FALSE)
{
	// (as it enters, it's The Irencrag again: without the stack)
	AddEnterIfTrigger(this, &CTheIrencragCard::SetEnterContext, &CTheIrencragCard::BeforeNothing);

	// {T}: Add {C}. (The Irencrag only)
	{
		counted_ptr<CManaProductionAbility> cpAbility(::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, _T("1")));
		cpAbility->AddTapCost();
		AddPlayableIf(this, cpAbility.GetPointer(), &CTheIrencragCard::IsIrencrag);
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a legendary creature you control enters, you may have The Irencrag become a legendary Equipment artifact named
	// Everflame, Heroes' Legacy. If you do, it gains equip {3} and "Equipped creature gets +3/+3" and loses all other abilities.
	// (partial: it keeps its name; the equip ability exists from the start but can only be activated as Everflame)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
			new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Legendary, false)));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTheIrencragCard::SetLegendContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheIrencragCard::BeforeEverflame));
		AddAbility(cpAbility.GetPointer());
	}

	// (Everflame) Equipped creature gets +3/+3. Equip {3}
	CEquipAbility* pEquip = AddSimpleEquip(this, _T("3"), 3, 3, CreatureKeyword::Null);
	AddPlayableIf(this, pEquip, &CTheIrencragCard::IsEverflame);
}

bool CTheIrencragCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (m_bEverflame)
	{
		m_bEverflame = FALSE;
		CCardTypeModifier(CardType::Artifact, FALSE, CardType::Equipment).ApplyTo(const_cast<CTheIrencragCard*>(this));
	}
	return false;
}

bool CTheIrencragCard::BeforeNothing(CAbilityAction* pAction)
{
	return true;
}

bool CTheIrencragCard::SetLegendContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !m_bEverflame;
}

bool CTheIrencragCard::BeforeEverflame(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield || m_bEverflame)
		return true;
	m_bEverflame = TRUE;
	CCardTypeModifier(CardType::Equipment).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CThreeBowlsOfPorridgeCard::CThreeBowlsOfPorridgeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Three Bowls of Porridge"), CardType::Artifact | CardType::Food, nID,
		_T("2"), AbilityType::Artifact)
{
	m_bChosen[0] = m_bChosen[1] = m_bChosen[2] = FALSE;

	// (the modes chosen before are forgotten as it enters, without the stack)
	AddEnterIfTrigger(this, &CThreeBowlsOfPorridgeCard::SetEnterContext, &CThreeBowlsOfPorridgeCard::BeforeNothing);

	// {2}, {T}: Choose one that hasn't been chosen - (one ability for each mode)
	// - This artifact deals 2 damage to target creature.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), new AnyCreatureComparer, FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetAbilityText(_T("This artifact deals 2 damage to target creature. Activates"));
		AddPlayableIf(this, cpAbility.GetPointer(), &CThreeBowlsOfPorridgeCard::CanMode1);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThreeBowlsOfPorridgeCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}
	// - Tap target creature.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), new AnyCreatureComparer, FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetAbilityText(_T("Tap target creature. Activates"));
		AddPlayableIf(this, cpAbility.GetPointer(), &CThreeBowlsOfPorridgeCard::CanMode2);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThreeBowlsOfPorridgeCard::BeforeTap));
		AddAbility(cpAbility.GetPointer());
	}
	// - Sacrifice this artifact. You gain 3 life.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Sacrifice this artifact. You gain 3 life. Activates"));
		AddPlayableIf(this, cpAbility.GetPointer(), &CThreeBowlsOfPorridgeCard::CanMode3);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThreeBowlsOfPorridgeCard::BeforeLife));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CThreeBowlsOfPorridgeCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_bChosen[0] = m_bChosen[1] = m_bChosen[2] = FALSE;
	return false;
}

bool CThreeBowlsOfPorridgeCard::BeforeNothing(CAbilityAction* pAction)
{
	return true;
}

bool CThreeBowlsOfPorridgeCard::BeforeDamage(CAbilityAction* pAction)
{
	m_bChosen[0] = TRUE;
	DealDamageToCreature(this, pAction->GetAssociatedCard(), 2);
	return false;
}

bool CThreeBowlsOfPorridgeCard::BeforeTap(CAbilityAction* pAction)
{
	m_bChosen[1] = TRUE;
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
	return false;
}

bool CThreeBowlsOfPorridgeCard::BeforeLife(CAbilityAction* pAction)
{
	m_bChosen[2] = TRUE;
	if (GetZoneId() == ZoneId::Battlefield)
		Move(GetOwner()->GetZoneById(ZoneId::Graveyard), pAction->GetController(), MoveType::Sacrifice);
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
// The target groups of a spell with two kinds of targets (CDoubleTargetSpell)
static const CSubjectGroup* WoeTargetGroup(CAbilityAction* pAction, int nGroup)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return NULL;
	return nGroup == 1 ? &pDoubleAction->GetTargetGroup1() : &pDoubleAction->GetTargetGroup2();
}

static CCard* WoeTargetCard(CAbilityAction* pAction, int nGroup)
{
	const CSubjectGroup* pGroup = WoeTargetGroup(pAction, nGroup);
	return pGroup ? GetGroupCard(*pGroup) : NULL;
}

// A spell with two kinds of targets: the first one and "up to one target creature you control" (a Role)
static CDoubleTargetSpell* AddRoleTargetSpell(CCard* pCard, AbilityType abilityType, LPCTSTR strCost, CardComparer* pComparer1,
	BOOL bPlayers1, Characteristic characteristic1, CAbility::ResolutionStartedCallback callback, BOOL bYourCreature = TRUE)
{
	counted_ptr<CDoubleTargetSpell> cpSpell(::CreateObject<CDoubleTargetSpell>(pCard, abilityType, strCost,
		pComparer1, bPlayers1, new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(characteristic1);
	if (bYourCreature)
		cpSpell->GetTargeting2()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting2()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(callback);
	pCard->AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

//____________________________________________________________________________
//
CAsinineAnticsCard::CAsinineAnticsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Asinine Antics"), CardType::Sorcery, nID)
{
	// For each creature your opponents control, create a Cursed Role token attached to that creature.
	AddSorcery(this, _T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CAsinineAnticsCard::BeforeRoles);

	// You may cast this spell as though it had flash if you pay {2} more to cast it.
	counted_ptr<CGenericSpell> cpFlash(::CreateObject<CGenericSpell>(this, AbilityType::Instant, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT));
	cpFlash->SetMainSpell(FALSE);
	cpFlash->SetAbilityText(_T("Casts with flash"));
	cpFlash->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAsinineAnticsCard::BeforeRoles));
	AddSpell(cpFlash.GetPointer());
}

bool CAsinineAnticsCard::BeforeRoles(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	std::vector<CCard*> creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pController)
			continue;
		CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (pBattlefield->GetAt(i)->GetCardType().IsCreature())
				creatures.push_back(pBattlefield->GetAt(i));
	}
	for (size_t i = 0; i < creatures.size(); ++i)
		CreateRole(GetGame(), pController, CURSED_ROLE_NAME, CURSED_ROLE_ID, creatures[i]);
	return true;
}

//____________________________________________________________________________
//
CBackForSecondsCard::CBackForSecondsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Back for Seconds"), CardType::Sorcery, nID)
	, m_Bargain(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CBackForSecondsCard::OnSelected))
{
	// Bargain. Return up to two target creature cards from your graveyard to your hand. If this spell was bargained, you may put one of
	// those cards with mana value 4 or less onto the battlefield instead of putting it into your hand.
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("2") BLACK_MANA_TEXT,
			new AnyCreatureComparer, FALSE));
		cpSpell->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
		cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting()->SetSubjectCount(0, 2);
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBackForSecondsCard::BeforeReturn));
		if (i == 1)
			m_Bargain.SetBargainSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

bool CBackForSecondsCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	std::vector<CCard*> cards;
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			cards.push_back(targets.GetAt(i));
	if (cards.empty())
		return false;

	std::vector<SelectionEntry> entries;
	if (m_Bargain.IsBargained(pAction))
		for (size_t i = 0; i < cards.size(); ++i)
			if ((int)cards[i]->GetConvertedManaCost() <= 4)
			{
				SelectionEntry entry;
				entry.dwContext = (DWORD)cards[i];
				entry.cpAssociatedCard = cards[i];
				entry.strText.Format(_T("Put %s onto the battlefield"), cards[i]->GetCardName(TRUE));
				entries.push_back(entry);
			}

	DWORD dwCard1 = (DWORD)cards[0];
	DWORD dwCard2 = cards.size() > 1 ? (DWORD)cards[1] : 0;
	if (!entries.empty())
	{
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController, dwCard1, dwCard2);
		return false;
	}
	for (size_t i = 0; i < cards.size(); ++i)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(cards[i]);
	return false;
}

void CBackForSecondsCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pToBattlefield = NULL;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			pToBattlefield = (CCard*)it->dwContext;

	CCard* cards[] = { (CCard*)dwContext1, (CCard*)dwContext2 };
	for (int i = 0; i < 2; ++i)
	{
		CCard* pCard = cards[i];
		if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		CMoveCardModifier(ZoneId::Graveyard, pCard == pToBattlefield ? ZoneId::Battlefield : ZoneId::Hand, TRUE, MoveType::Others,
			pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CBecomeBrutesCard::CBecomeBrutesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Become Brutes"), CardType::Sorcery, nID)
{
	// One or two target creatures each gain haste until end of turn. For each of those creatures, create a Monster Role token attached
	// to it.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") RED_MANA_TEXT,
		new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetSubjectCount(1, 2);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBecomeBrutesCard::BeforeRoles));
	AddSpell(cpSpell.GetPointer());
}

bool CBecomeBrutesCard::BeforeRoles(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCard* pCreature = targets.GetAt(i);
		if (pCreature->GetZoneId() != ZoneId::Battlefield)
			continue;
		PumpCreature(pCreature, 0, 0, CreatureKeyword::Haste);
		CreateRole(GetGame(), pAction->GetController(), MONSTER_ROLE_NAME, MONSTER_ROLE_ID, pCreature);
	}
	return false;
}

//____________________________________________________________________________
//
CBeseechTheMirrorCard::CBeseechTheMirrorCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Beseech the Mirror"), CardType::Sorcery, nID)
	, m_Bargain(this)
{
	// Bargain. Search your library for a card, exile it face down, then shuffle. If this spell was bargained, you may cast the exiled card
	// without paying its mana cost if that spell's mana value is 4 or less. Put the exiled card into your hand if it wasn't cast this way.
	// (partial: the card is always put into your hand, since cards can't be cast without paying their costs)
	AddSorcery(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT, &CBeseechTheMirrorCard::BeforeSearch);
	counted_ptr<CGenericSpell> cpBargain(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery,
		_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT));
	cpBargain->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBeseechTheMirrorCard::BeforeSearch));
	m_Bargain.SetBargainSpell(cpBargain.GetPointer());
	AddSpell(cpBargain.GetPointer());
}

bool CBeseechTheMirrorCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("cards")));
	pAction->GetController()->GetZoneById(ZoneId::Library)->Shuffle();
	return true;
}

//____________________________________________________________________________
//
CBraveTheWildsCard::CBraveTheWildsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Brave the Wilds"), CardType::Sorcery, nID)
	, m_Bargain(this)
{
	// Search your library for a basic land card, reveal it, put it into your hand, then shuffle.
	AddSorcery(this, GREEN_MANA_TEXT, &CBraveTheWildsCard::BeforeSearch);

	// Bargain. If this spell was bargained, target land you control becomes a 3/3 Elemental creature with haste that's still a land.
	// (the bargained version has the target; the land is also the 3/3 Elemental (AO) of ATokens, permanently)
	counted_ptr<CTargetSpell> cpBargain(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, GREEN_MANA_TEXT,
		new CardTypeComparer(CardType::_Land, false), FALSE));
	cpBargain->GetTargeting()->SetIncludeControllerCardsOnly();
	cpBargain->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpBargain->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBraveTheWildsCard::BeforeAnimate));
	m_Bargain.SetBargainSpell(cpBargain.GetPointer());
	AddSpell(cpBargain.GetPointer());
}

bool CBraveTheWildsCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")));
	pAction->GetController()->GetZoneById(ZoneId::Library)->Shuffle();
	return true;
}

bool CBraveTheWildsCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pLand = pAction->GetAssociatedCard();
	if (pLand && pLand->GetZoneId() == ZoneId::Battlefield && !pLand->GetCardType().IsCreature() && !pLand->GetIsAlsoA())
		CCardIsAlsoAModifier(_T("Elemental (AO)"), 64094, pAction->GetController()).ApplyTo(pLand);
	BeforeSearch(pAction);
	return true;
}

//____________________________________________________________________________
//
CCommuneWithNatureCard::CCommuneWithNatureCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Commune with Nature"), CardType::Sorcery, nID)
{
	// Look at the top five cards of your library. You may reveal a creature card from among them and put it into your hand. Put the rest
	// on the bottom of your library in any order.
	AddSorcery(this, GREEN_MANA_TEXT, &CCommuneWithNatureCard::BeforeLook);
}

bool CCommuneWithNatureCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 5, 0, 1, CCardFilter::GetFilter(_T("creatures")));
	return true;
}

//____________________________________________________________________________
//
CCurseOfTheWerefoxCard::CCurseOfTheWerefoxCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Curse of the Werefox"), CardType::Sorcery, nID)
{
	// Create a Monster Role token attached to target creature you control. When you do, that creature fights up to one target creature
	// you don't control. (both targets are chosen as the spell is cast)
	counted_ptr<CDoubleTargetSpell> cpSpell(::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery, _T("2") GREEN_MANA_TEXT,
		new AnyCreatureComparer, FALSE, new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCurseOfTheWerefoxCard::BeforeFight));
	AddSpell(cpSpell.GetPointer());
}

bool CCurseOfTheWerefoxCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pCreature = WoeTargetCard(pAction, 1);
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (!CreateRole(GetGame(), pAction->GetController(), MONSTER_ROLE_NAME, MONSTER_ROLE_ID, pCreature))
		return false;
	CCard* pOther = WoeTargetCard(pAction, 2);
	if (pOther && pOther->GetZoneId() == ZoneId::Battlefield)
		Fight(pCreature, pOther);
	return false;
}

//____________________________________________________________________________
//
CCutInCard::CCutInCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cut In"), CardType::Sorcery, nID)
{
	// Cut In deals 4 damage to target creature. Create a Young Hero Role token attached to up to one target creature you control.
	AddRoleTargetSpell(this, AbilityType::Sorcery, _T("3") RED_MANA_TEXT, new AnyCreatureComparer, FALSE,
		Characteristic::Negative, CAbility::ResolutionStartedCallback(this, &CCutInCard::BeforeDamage));
}

bool CCutInCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = WoeTargetCard(pAction, 1);
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreature(this, pTarget, 4);
	CreateRole(GetGame(), pAction->GetController(), YOUNG_HERO_ROLE_NAME, YOUNG_HERO_ROLE_ID, WoeTargetCard(pAction, 2));
	return false;
}

//____________________________________________________________________________
//
CEgoDrainCard::CEgoDrainCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ego Drain"), CardType::Sorcery, nID)
	, m_NonlandFilter(_T("a nonland card"), _T("nonland cards"), new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)))
{
	// Target opponent reveals their hand. You choose a nonland card from it. That player discards that card. If you don't control a
	// Faerie, exile a card from your hand. (the card is exiled first, as the spell resolves)
	counted_ptr<CTargetPlayerDiscardCardSpell> cpSpell(::CreateObject<CTargetPlayerDiscardCardSpell>(this, AbilityType::Sorcery,
		BLACK_MANA_TEXT, 1, MoveType::Discard, ZoneId::Graveyard, TRUE, FALSE, &m_NonlandFilter));
	cpSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEgoDrainCard::BeforeDiscard));
	AddSpell(cpSpell.GetPointer());
}

bool CEgoDrainCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	BOOL bFaerie = FALSE;
	for (int i = 0; i < pBattlefield->GetSize() && !bFaerie; ++i)
		if (CreatureTypeComparer(CREATURE_TYPE(Faerie), false)(pBattlefield->GetAt(i)))
			bFaerie = TRUE;
	if (!bFaerie)
		ChooseAndMove(GetGame(), pController, ZoneId::Hand, 1, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Exile, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CEriettesWhisperCard::CEriettesWhisperCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Eriette's Whisper"), CardType::Sorcery, nID)
{
	// Target opponent discards two cards. Create a Wicked Role token attached to up to one target creature you control.
	CDoubleTargetSpell* pSpell = AddRoleTargetSpell(this, AbilityType::Sorcery, _T("3") BLACK_MANA_TEXT, new FalseCardComparer, TRUE,
		Characteristic::Negative, CAbility::ResolutionStartedCallback(this, &CEriettesWhisperCard::BeforeDiscard));
	pSpell->GetTargeting1()->SetIncludeOpponentPlayersOnly();
}

bool CEriettesWhisperCard::BeforeDiscard(CAbilityAction* pAction)
{
	const CSubjectGroup* pGroup = WoeTargetGroup(pAction, 1);
	CPlayer* pOpponent = pGroup ? GetGroupPlayer(*pGroup) : NULL;
	if (pOpponent)
		DiscardCards(GetGame(), pOpponent, 2);
	CreateRole(GetGame(), pAction->GetController(), WICKED_ROLE_NAME, WICKED_ROLE_ID, WoeTargetCard(pAction, 2));
	return false;
}

//____________________________________________________________________________
//
CExpelTheInterlopersCard::CExpelTheInterlopersCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Expel the Interlopers"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CExpelTheInterlopersCard::OnSelected))
{
	// Choose a number between 0 and 10. Destroy all creatures with power greater than or equal to the chosen number.
	AddSorcery(this, _T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, &CExpelTheInterlopersCard::BeforeChoose);
}

bool CExpelTheInterlopersCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	for (int n = 0; n <= 10; ++n)
	{
		SelectionEntry entry;
		entry.dwContext = n;
		entry.strText.Format(_T("Destroy all creatures with power %d or greater"), n);
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CExpelTheInterlopersCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			int nPower = (int)it->dwContext;
			std::vector<CCard*> creatures;
			for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
			{
				CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
				for (int i = 0; i < pBattlefield->GetSize(); ++i)
				{
					CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pBattlefield->GetAt(i));
					if (pCreature && pCreature->GetCardType().IsCreature() && GET_INTEGER(pCreature->GetPower()) >= nPower)
						creatures.push_back(pCreature);
				}
			}
			for (size_t i = 0; i < creatures.size(); ++i)
				if (creatures[i]->GetZoneId() == ZoneId::Battlefield)
					DestroyPermanent(creatures[i], pSelectionPlayer);
			return;
		}
}

//____________________________________________________________________________
//
CFaerieSlumberPartyCard::CFaerieSlumberPartyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Faerie Slumber Party"), CardType::Sorcery, nID)
{
	// Return all creatures to their owners' hands. For each opponent who controlled a creature returned this way, you create two 1/1 blue
	// Faerie creature tokens with flying and "This token can block only creatures with flying."
	AddSorcery(this, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CFaerieSlumberPartyCard::BeforeReturn);
}

bool CFaerieSlumberPartyCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nOpponents = 0;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
		std::vector<CCard*> creatures;
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (pBattlefield->GetAt(i)->GetCardType().IsCreature())
				creatures.push_back(pBattlefield->GetAt(i));
		BOOL bReturned = FALSE;
		for (size_t i = 0; i < creatures.size(); ++i)
			if (creatures[i]->GetZoneId() == ZoneId::Battlefield)
			{
				CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(creatures[i]);
				bReturned = TRUE;
			}
		if (bReturned && pPlayer != pController)
			++nOpponents;
	}
	if (nOpponents > 0)
		CTokenCreationModifier(GetGame(), _T("Faerie (B)"), 55287, 2 * nOpponents).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CFreezeInPlaceCard::CFreezeInPlaceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Freeze in Place"), CardType::Sorcery, nID)
{
	// Tap target creature an opponent controls and put three stun counters on it. Scry 2.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") BLUE_MANA_TEXT,
		new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFreezeInPlaceCard::BeforeFreeze));
	AddSpell(cpSpell.GetPointer());
}

bool CFreezeInPlaceCard::BeforeFreeze(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
	{
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
		CCardCounterModifier(STUN_COUNTER, +3).ApplyTo(pTarget);
	}
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CGracefulTakedownCard::CGracefulTakedownCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Graceful Takedown"), CardType::Sorcery, nID)
{
	// Any number of target enchanted creatures you control and up to one other target creature you control each deal damage equal to
	// their power to target creature you don't control. (partial: any number of creatures you control are chosen; all the enchanted ones
	// and the first of the others deal damage)
	counted_ptr<CDoubleTargetSpell> cpSpell(::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery, _T("1") GREEN_MANA_TEXT,
		new AnyCreatureComparer, FALSE, new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetSubjectCount(0, 10);
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGracefulTakedownCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CGracefulTakedownCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = WoeTargetCard(pAction, 2);
	const CSubjectGroup* pGroup = WoeTargetGroup(pAction, 1);
	if (!pTarget || !pGroup)
		return false;
	CCountedCardContainer creatures;
	pGroup->GetCardSubjects(creatures);
	BOOL bOtherUsed = FALSE;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield || pTarget->GetZoneId() != ZoneId::Battlefield)
			continue;
		if (pCreature->GetEnchantCount() == 0)
		{
			if (bOtherUsed)
				continue;
			bOtherUsed = TRUE;
		}
		DealDamageToCreature(pCreature, pTarget, GET_INTEGER(pCreature->GetPower()));
	}
	return false;
}

//____________________________________________________________________________
//
CIntoTheFaeCourtCard::CIntoTheFaeCourtCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Into the Fae Court"), CardType::Sorcery, nID)
{
	// Draw three cards. Create a 1/1 blue Faerie creature token with flying and "This token can block only creatures with flying."
	AddSorcery(this, _T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CIntoTheFaeCourtCard::BeforeDraw);
}

bool CIntoTheFaeCourtCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 3);
	CTokenCreationModifier(GetGame(), _T("Faerie (B)"), 55287, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CJohannsStopgapCard::CJohannsStopgapCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Johann's Stopgap"), CardType::Sorcery, nID)
	, m_Bargain(this)
{
	// Bargain. This spell costs {2} less to cast if it's bargained. Return target nonland permanent to its owner's hand. Draw a card.
	LPCTSTR costs[] = { _T("3") BLUE_MANA_TEXT, _T("1") BLUE_MANA_TEXT };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, costs[i],
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJohannsStopgapCard::BeforeReturn));
		if (i == 1)
			m_Bargain.SetBargainSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

bool CJohannsStopgapCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CLichKnightsConquestCard::CLichKnightsConquestCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Lich-Knights' Conquest"), CardType::Sorcery, nID)
	, m_SacrificeFilter(_T("an artifact, enchantment, or token"), _T("artifacts, enchantments, or tokens"),
		new CardTypeComparer(CardType::Artifact | CardType::_Enchantment | CardType::Token, false))
{
	// Sacrifice any number of artifacts, enchantments, and/or tokens. Return that many creature cards from your graveyard to the
	// battlefield.
	AddSorcery(this, _T("4") BLACK_MANA_TEXT, &CLichKnightsConquestCard::BeforeSacrifice);
}

bool CLichKnightsConquestCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = m_SacrificeFilter.CountIncluded(pBattlefield->GetCardContainer());
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 0, nBefore, &m_SacrificeFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	int nSacrificed = nBefore - m_SacrificeFilter.CountIncluded(pBattlefield->GetCardContainer());
	if (nSacrificed > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, nSacrificed, nSacrificed, CCardFilter::GetFilter(_T("creatures")),
			ZoneId::Battlefield, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CRanklesPrankCard::CRanklesPrankCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rankle's Prank"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CRanklesPrankCard::OnSelected))
{
	// Choose one or more - Each player discards two cards. / Each player loses 4 life. / Each player sacrifices two creatures of their
	// choice. (the modes are chosen as the spell resolves)
	AddSorcery(this, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CRanklesPrankCard::BeforeChoose);
}

bool CRanklesPrankCard::BeforeChoose(CAbilityAction* pAction)
{
	static LPCTSTR texts[] = { _T("Each player discards two cards"), _T("Each player loses 4 life"),
		_T("Each player sacrifices two creatures") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 3; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = i;
		entry.strText = texts[i];
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 3, this, pAction->GetController());
	return true;
}

void CRanklesPrankCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	BOOL modes[3] = { FALSE, FALSE, FALSE };
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && it->dwContext < 3)
			modes[it->dwContext] = TRUE;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (modes[0])
			DiscardCards(GetGame(), pPlayer, 2);
		if (modes[1])
			LoseLife(this, pPlayer, 4);
		if (modes[2])
			ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, 2, 2, CCardFilter::GetFilter(_T("creatures")), ZoneId::Graveyard,
				MoveType::Sacrifice);
	}
}

//____________________________________________________________________________
//
CReturnFromTheWildsCard::CReturnFromTheWildsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Return from the Wilds"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CReturnFromTheWildsCard::OnSelected))
{
	// Choose two - Search your library for a basic land card, put it onto the battlefield tapped, then shuffle. / Create a 1/1 white
	// Human creature token. / Create a Food token. (the modes are chosen as the spell resolves)
	AddSorcery(this, _T("2") GREEN_MANA_TEXT, &CReturnFromTheWildsCard::BeforeChoose);
}

bool CReturnFromTheWildsCard::BeforeChoose(CAbilityAction* pAction)
{
	static LPCTSTR texts[] = { _T("Search your library for a basic land card and put it onto the battlefield tapped"),
		_T("Create a 1/1 white Human creature token"), _T("Create a Food token") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 3; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = i;
		entry.strText = texts[i];
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 2, 2, this, pAction->GetController());
	return true;
}

void CReturnFromTheWildsCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 0)
		{
			SearchToBattlefield(GetGame(), pSelectionPlayer, 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);
			pSelectionPlayer->GetZoneById(ZoneId::Library)->Shuffle();
		}
		else if (it->dwContext == 1)
			CTokenCreationModifier(GetGame(), _T("Human (A)"), 2948, 1).ApplyTo(pSelectionPlayer);
		else
			CreateFood(this, pSelectionPlayer);
	}
}

//____________________________________________________________________________
//
CReturnTriumphantCard::CReturnTriumphantCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Return Triumphant"), CardType::Sorcery, nID)
{
	// Return target creature card with mana value 3 or less from your graveyard to the battlefield. Create a Young Hero Role token
	// attached to it.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") WHITE_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new ConvertedManaCostComparer<std::less_equal<int>>(3)), FALSE));
	cpSpell->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CReturnTriumphantCard::BeforeReturn));
	AddSpell(cpSpell.GetPointer());
}

bool CReturnTriumphantCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	CreateRole(GetGame(), pAction->GetController(), YOUNG_HERO_ROLE_NAME, YOUNG_HERO_ROLE_ID, pCard);
	return false;
}

//____________________________________________________________________________
//
CShatterTheOathCard::CShatterTheOathCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Shatter the Oath"), CardType::Sorcery, nID)
{
	// Destroy target creature or enchantment. Create a Wicked Role token attached to up to one target creature you control.
	AddRoleTargetSpell(this, AbilityType::Sorcery, _T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT,
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::_Enchantment, false)), FALSE,
		Characteristic::Negative, CAbility::ResolutionStartedCallback(this, &CShatterTheOathCard::BeforeDestroy));
}

bool CShatterTheOathCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pTarget = WoeTargetCard(pAction, 1);
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pTarget, pAction->GetController());
	CreateRole(GetGame(), pAction->GetController(), WICKED_ROLE_NAME, WICKED_ROLE_ID, WoeTargetCard(pAction, 2));
	return false;
}

//____________________________________________________________________________
//
CSleightOfHandCard::CSleightOfHandCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sleight of Hand"), CardType::Sorcery, nID)
{
	// Look at the top two cards of your library. Put one of them into your hand and the other on the bottom of your library.
	AddSorcery(this, BLUE_MANA_TEXT, &CSleightOfHandCard::BeforeLook);
}

bool CSleightOfHandCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 2, 1, 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CSongOfTotentanzCard::CSongOfTotentanzCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Song of Totentanz"), CardType::Sorcery, nID)
{
	// Create X 1/1 black Rat creature tokens with "This token can't block." Creatures you control gain haste until end of turn.
	CGenericSpell* pSpell = AddSorcery(this, RED_MANA_TEXT, &CSongOfTotentanzCard::BeforeRats);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
}

bool CSongOfTotentanzCard::BeforeRats(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (nX > 0)
		CTokenCreationModifier(GetGame(), _T("Rat (E)"), 55288, nX).ApplyTo(pAction->GetController());
	PumpCreatures(GetGame(), pAction->GetController(), 0, 0, CreatureKeyword::Haste);
	return true;
}

//____________________________________________________________________________
//
CSpiderFoodCard::CSpiderFoodCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Spider Food"), CardType::Sorcery, nID)
{
	// Destroy up to one target artifact, enchantment, or creature with flying. Create a Food token.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("2") GREEN_MANA_TEXT,
		new OrCardComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false),
			new AndCardComparer(new AnyCreatureComparer, new CreatureKeywordComparer(CreatureKeyword::Flying, false))), FALSE));
	cpSpell->GetTargeting()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSpiderFoodCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());
}

bool CSpiderFoodCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			DestroyPermanent(targets.GetAt(i), pAction->GetController());
	CreateFood(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CThunderousDebutCard::CThunderousDebutCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Thunderous Debut"), CardType::Sorcery, nID)
	, m_Bargain(this)
{
	// Bargain. Look at the top twenty cards of your library. You may reveal up to two creature cards from among them. If this spell was
	// bargained, put the revealed cards onto the battlefield. Otherwise, put the revealed cards into your hand. Then shuffle.
	AddSorcery(this, _T("6") GREEN_MANA_TEXT GREEN_MANA_TEXT, &CThunderousDebutCard::BeforeLook);
	counted_ptr<CGenericSpell> cpBargain(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, _T("6") GREEN_MANA_TEXT GREEN_MANA_TEXT));
	cpBargain->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThunderousDebutCard::BeforeLook));
	m_Bargain.SetBargainSpell(cpBargain.GetPointer());
	AddSpell(cpBargain.GetPointer());
}

bool CThunderousDebutCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 20,
		CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Bottom, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(2),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::AllPlayers, CCardFilter::GetFilter(_T("creatures")),
		m_Bargain.IsBargained(pAction) ? ZoneId::Battlefield : ZoneId::Hand, CZoneModifier::RoleType::PrimaryPlayer,
		CardPlacement::Top, MoveType::Others, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pController);
	pController->GetZoneById(ZoneId::Library)->Shuffle();
	return true;
}

//____________________________________________________________________________
//
CTwistedFealtyCard::CTwistedFealtyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Twisted Fealty"), CardType::Sorcery, nID)
{
	// Gain control of target creature until end of turn. Untap that creature. It gains haste until end of turn. Create a Wicked Role
	// token attached to up to one target creature.
	AddRoleTargetSpell(this, AbilityType::Sorcery, _T("2") RED_MANA_TEXT, new AnyCreatureComparer, FALSE,
		Characteristic::Negative, CAbility::ResolutionStartedCallback(this, &CTwistedFealtyCard::BeforeControl), FALSE);
}

bool CTwistedFealtyCard::BeforeControl(CAbilityAction* pAction)
{
	CCard* pTarget = WoeTargetCard(pAction, 1);
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
	{
		GainControlUntilEndOfTurn(this, pTarget);
		CCardOrientationModifier(FALSE).ApplyTo(pTarget);
		PumpCreature(pTarget, 0, 0, CreatureKeyword::Haste);
	}
	CreateRole(GetGame(), pAction->GetController(), WICKED_ROLE_NAME, WICKED_ROLE_ID, WoeTargetCard(pAction, 2));
	return false;
}

//____________________________________________________________________________
//
CWitchsMarkCard::CWitchsMarkCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Witch's Mark"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CWitchsMarkCard::OnSelected))
{
	// You may discard a card. If you do, draw two cards. Create a Wicked Role token attached to up to one target creature you control.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") RED_MANA_TEXT,
		new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWitchsMarkCard::BeforeChoose));
	AddSpell(cpSpell.GetPointer());
}

bool CWitchsMarkCard::BeforeChoose(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	if (targets.GetSize() > 0)
		CreateRole(GetGame(), pController, WICKED_ROLE_NAME, WICKED_ROLE_ID, targets.GetAt(0));

	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Discard %s and draw two cards"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return false;
}

void CWitchsMarkCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (!pCard || pCard->GetZoneId() != ZoneId::Hand)
				return;
			CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pSelectionPlayer).ApplyTo(pCard);
			DrawCards(GetGame(), pSelectionPlayer, 2);
			return;
		}
}

//____________________________________________________________________________
//
// The creatures that attacked this turn (the ones still on the battlefield; Rowdy Research, Witchstalker Frenzy)
static int WoeCountAttackedThisTurn(CCard* pCard)
{
	int nCount = 0;
	CGame* pGame = pCard->GetGame();
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = pGame->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pBattlefield->GetAt(i));
			if (pCreature && pCreature->GetCardType().IsCreature() && pCreature->AttackedThisTurn())
				++nCount;
		}
	}
	return nCount;
}

// "This spell costs {1} less to cast for each <count>": one version of the spell for each reduction (as AddPartyReductionSpells);
// create builds and adds the spell with the given cost
template <class T>
static void WoeAddReductionSpells(T* pCard, std::list<CCountReduction>& reductions, int nGeneric, LPCTSTR strColored,
	CCountReduction::CountFunction count, CSpell* (T::*create)(LPCTSTR))
{
	for (int k = 0; k <= nGeneric; ++k)
	{
		CString strCost = MakeCost(nGeneric - k, strColored);
		CSpell* pSpell = (pCard->*create)((LPCTSTR)strCost);
		if (k > 0)
			pSpell->SetMainSpell(FALSE);

		reductions.push_back(CCountReduction(pCard, count, k, k == nGeneric));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(pSpell,
				CPlayableIfTrait::PlayableCallback(&reductions.back(), &CCountReduction::IsPlayable)));
		pSpell->Add(cpTrait.GetPointer());
	}
}

//____________________________________________________________________________
//
CArchonsGloryCard::CArchonsGloryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Archon's Glory"), CardType::Instant, nID)
	, m_Bargain(this)
{
	// Bargain. Target creature gets +2/+2 until end of turn. If this spell was bargained, that creature also gains flying and lifelink
	// until end of turn.
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, WHITE_MANA_TEXT, new AnyCreatureComparer, FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CArchonsGloryCard::BeforePump));
		if (i == 1)
			m_Bargain.SetBargainSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

bool CArchonsGloryCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	PumpCreature(pTarget, 2, 2);
	if (m_Bargain.IsBargained(pAction))
	{
		PumpCreature(pTarget, 0, 0, CreatureKeyword::Flying);
		pTarget->GetCardKeyword()->AddLifelink(TRUE);
	}
	return false;
}

//____________________________________________________________________________
//
CBreakTheSpellCard::CBreakTheSpellCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Break the Spell"), CardType::Instant, nID)
{
	// Destroy target enchantment. If a permanent you controlled or a token was destroyed this way, draw a card.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, WHITE_MANA_TEXT,
		new CardTypeComparer(CardType::_Enchantment, false), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBreakTheSpellCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());
}

bool CBreakTheSpellCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	BOOL bDraw = pTarget->GetController() == pAction->GetController() || pTarget->GetCardType().IsToken();
	DestroyPermanent(pTarget, pAction->GetController());
	if (bDraw && pTarget->GetZoneId() != ZoneId::Battlefield)
		DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CCandyGrappleCard::CCandyGrappleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Candy Grapple"), CardType::Instant, nID)
	, m_Bargain(this)
{
	// Bargain. Target creature gets -3/-3 until end of turn. If this spell was bargained, that creature gets -5/-5 until end of turn
	// instead.
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") BLACK_MANA_TEXT,
			new AnyCreatureComparer, FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCandyGrappleCard::BeforeShrink));
		if (i == 1)
			m_Bargain.SetBargainSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

bool CCandyGrappleCard::BeforeShrink(CAbilityAction* pAction)
{
	int n = m_Bargain.IsBargained(pAction) ? 5 : 3;
	PumpCreature(pAction->GetAssociatedCard(), -n, -n);
	return false;
}

//____________________________________________________________________________
//
CFaerieFencingCard::CFaerieFencingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Faerie Fencing"), CardType::Instant, nID)
{
	// Target creature gets -X/-X until end of turn. That creature gets an additional -3/-3 until end of turn if you controlled a Faerie as
	// you cast this spell. (partial: the Faerie is checked as the spell resolves)
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, BLACK_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFaerieFencingCard::BeforeShrink));
	AddSpell(cpSpell.GetPointer());
}

bool CFaerieFencingCard::BeforeShrink(CAbilityAction* pAction)
{
	int n = GetX(pAction);
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (CreatureTypeComparer(CREATURE_TYPE(Faerie), false)(pBattlefield->GetAt(i)))
		{
			n += 3;
			break;
		}
	if (n > 0)
		PumpCreature(pAction->GetAssociatedCard(), -n, -n);
	return false;
}

//____________________________________________________________________________
//
CFarsightRitualCard::CFarsightRitualCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Farsight Ritual"), CardType::Instant, nID)
	, m_Bargain(this)
{
	// Bargain. Look at the top four cards of your library. If this spell was bargained, look at the top eight cards of your library
	// instead. Put two of them into your hand and the rest on the bottom of your library in a random order. (partial: in the order chosen
	// by the engine)
	AddInstant(this, _T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CFarsightRitualCard::BeforeLook);
	counted_ptr<CGenericSpell> cpBargain(::CreateObject<CGenericSpell>(this, AbilityType::Instant, _T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT));
	cpBargain->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFarsightRitualCard::BeforeLook));
	m_Bargain.SetBargainSpell(cpBargain.GetPointer());
	AddSpell(cpBargain.GetPointer());
}

bool CFarsightRitualCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), m_Bargain.IsBargained(pAction) ? 8 : 4, 2, 2,
		CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CFeedTheCauldronCard::CFeedTheCauldronCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Feed the Cauldron"), CardType::Instant, nID)
{
	// Destroy target creature with mana value 3 or less. If it's your turn, create a Food token.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") BLACK_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new ConvertedManaCostComparer<std::less_equal<int>>(3)), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFeedTheCauldronCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());
}

bool CFeedTheCauldronCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pTarget, pAction->GetController());
	if (GetGame()->GetActivePlayer() == pAction->GetController())
		CreateFood(this, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CFlickACoinCard::CFlickACoinCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Flick a Coin"), CardType::Instant, nID)
{
	// Flick a Coin deals 1 damage to any target. You create a Treasure token. Draw a card.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") RED_MANA_TEXT, new AnyCreatureComparer, TRUE));
	SetAnyTarget(cpSpell->GetTargeting());
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFlickACoinCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CFlickACoinCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 1);
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CFranticFireboltCard::CFranticFireboltCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Frantic Firebolt"), CardType::Instant, nID)
{
	// Frantic Firebolt deals X damage to target creature, where X is 2 plus the number of cards in your graveyard that are instant cards,
	// sorcery cards, and/or have an Adventure.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") RED_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFranticFireboltCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CFranticFireboltCard::BeforeDamage(CAbilityAction* pAction)
{
	int nX = 2;
	CZone* pGraveyard = pAction->GetController()->GetZoneById(ZoneId::Graveyard);
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCard* pCard = pGraveyard->GetAt(i);
		if ((pCard->GetCardType() & (CardType::Instant | CardType::Sorcery)).Any() || CAdventureSupport::Find(pCard))
			++nX;
	}
	DealDamageToCreature(this, pAction->GetAssociatedCard(), nX);
	return false;
}

//____________________________________________________________________________
//
CGnawingCrescendoCard::CGnawingCrescendoCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Gnawing Crescendo"), CardType::Instant, nID)
	, m_nTurn(-1)
{
	// Creatures you control get +2/+0 until end of turn.
	AddInstant(this, _T("2") RED_MANA_TEXT, &CGnawingCrescendoCard::BeforePump);

	// Whenever a nontoken creature you control dies this turn, create a 1/1 black Rat creature token with "This token can't block." (a
	// trigger of the card in the graveyard during the turn it resolved, as Abnormal Endurance)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new CardTypeComparer(CardType::Token, false))));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGnawingCrescendoCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGnawingCrescendoCard::BeforeRat));
	AddAbility(cpAbility.GetPointer());
}

bool CGnawingCrescendoCard::BeforePump(CAbilityAction* pAction)
{
	m_nTurn = GetGame()->GetGameTurnNumber();
	PumpCreatures(GetGame(), pAction->GetController(), 2, 0);
	return true;
}

bool CGnawingCrescendoCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return m_nTurn == GetGame()->GetGameTurnNumber() && GetZoneId() == ZoneId::Graveyard && pFromZone &&
		pFromZone->GetPlayer() == GetOwner();
}

bool CGnawingCrescendoCard::BeforeRat(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Rat (E)"), 55288, 1).ApplyTo(GetOwner());
	return true;
}

//____________________________________________________________________________
//
CIceOutCard::CIceOutCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ice Out"), CardType::Instant, nID)
	, m_Bargain(this)
{
	// Bargain. This spell costs {1} less to cast if it's bargained. Counter target spell.
	AddCounterInstant(this, _T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT);
	CCounterSpell* pBargain = AddCounterInstant(this, BLUE_MANA_TEXT BLUE_MANA_TEXT);
	m_Bargain.SetBargainSpell(pBargain);
}

//____________________________________________________________________________
//
CKellansLightbladesCard::CKellansLightbladesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Kellan's Lightblades"), CardType::Instant, nID)
	, m_Bargain(this)
{
	// Bargain. Kellan's Lightblades deals 3 damage to target attacking or blocking creature. If this spell was bargained, destroy that
	// creature instead.
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") WHITE_MANA_TEXT,
			new AttackingBlockingCreatureComparer, FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKellansLightbladesCard::BeforeDamage));
		if (i == 1)
			m_Bargain.SetBargainSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

bool CKellansLightbladesCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (m_Bargain.IsBargained(pAction))
		DestroyPermanent(pTarget, pAction->GetController());
	else
		DealDamageToCreature(this, pTarget, 3);
	return false;
}

//____________________________________________________________________________
//
CKindledHeroismCard::CKindledHeroismCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Kindled Heroism"), CardType::Instant, nID)
{
	// Target creature gets +1/+0 and gains first strike until end of turn. Scry 1.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, RED_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKindledHeroismCard::BeforePump));
	AddSpell(cpSpell.GetPointer());
}

bool CKindledHeroismCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 1, 0, CreatureKeyword::FirstStrike);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CLeapingAmbushCard::CLeapingAmbushCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Leaping Ambush"), CardType::Instant, nID)
{
	// Target creature gets +1/+3 and gains reach until end of turn. Untap it.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLeapingAmbushCard::BeforePump));
	AddSpell(cpSpell.GetPointer());
}

bool CLeapingAmbushCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	PumpCreature(pTarget, 1, 3, CreatureKeyword::Reach);
	CCardOrientationModifier(FALSE).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CMisleadingMotesCard::CMisleadingMotesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Misleading Motes"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CMisleadingMotesCard::OnSelected))
{
	// Target creature's owner puts it on their choice of the top or bottom of their library.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("3") BLUE_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMisleadingMotesCard::BeforeLibrary));
	AddSpell(cpSpell.GetPointer());
}

bool CMisleadingMotesCard::BeforeLibrary(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText.Format(_T("Put %s on top of your library"), pTarget->GetCardName(TRUE));
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 0;
		entry.strText.Format(_T("Put %s on the bottom of your library"), pTarget->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pTarget->GetOwner(), (DWORD)pTarget);
	return false;
}

void CMisleadingMotesCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pTarget = (CCard*)dwContext1;
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others, pSelectionPlayer);
			pModifier.SetToTop(it->dwContext == 1);
			pModifier.ApplyTo(pTarget);
			return;
		}
}

//____________________________________________________________________________
//
CMomentOfValorCard::CMomentOfValorCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Moment of Valor"), CardType::Instant, nID)
{
	// Choose one - Untap target creature. It gets +1/+0 and gains indestructible until end of turn.
	{
		counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") WHITE_MANA_TEXT, new AnyCreatureComparer, FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->SetAbilityText(_T("Untap target creature. It gets +1/+0 and gains indestructible until end of turn. Casts"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMomentOfValorCard::BeforeUntap));
		AddSpell(cpSpell.GetPointer());
	}
	// - Destroy target creature with power 4 or greater.
	{
		counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") WHITE_MANA_TEXT,
			new AndCardComparer(new AnyCreatureComparer, new CreaturePowerComparer<std::greater_equal<int>>(4)), FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetAbilityText(_T("Destroy target creature with power 4 or greater. Casts"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMomentOfValorCard::BeforeDestroy));
		AddSpell(cpSpell.GetPointer());
	}
}

bool CMomentOfValorCard::BeforeUntap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	CCardOrientationModifier(FALSE).ApplyTo(pTarget);
	PumpCreature(pTarget, 1, 0);
	pTarget->GetCardKeyword()->AddIndestructible(TRUE);
	return false;
}

bool CMomentOfValorCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pTarget, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CMonstrousRageCard::CMonstrousRageCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Monstrous Rage"), CardType::Instant, nID)
{
	// Target creature gets +2/+0 until end of turn. Create a Monster Role token attached to it.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, RED_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMonstrousRageCard::BeforePump));
	AddSpell(cpSpell.GetPointer());
}

bool CMonstrousRageCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	PumpCreature(pTarget, 2, 0);
	CreateRole(GetGame(), pAction->GetController(), MONSTER_ROLE_NAME, MONSTER_ROLE_ID, pTarget);
	return false;
}

//____________________________________________________________________________
//
CNotDeadAfterAllCard::CNotDeadAfterAllCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Not Dead After All"), CardType::Instant, nID)
	, m_pCreature(NULL)
	, m_nTurn(-1)
{
	// Until end of turn, target creature you control gains "When this creature dies, return it to the battlefield tapped under its
	// owner's control, then create a Wicked Role token attached to it." (a trigger of the card in the graveyard during the turn it
	// resolved, as Abnormal Endurance)
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, BLACK_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNotDeadAfterAllCard::BeforeMark));
	AddSpell(cpSpell.GetPointer());

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CNotDeadAfterAllCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNotDeadAfterAllCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CNotDeadAfterAllCard::BeforeMark(CAbilityAction* pAction)
{
	m_pCreature = pAction->GetAssociatedCard();
	m_nTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CNotDeadAfterAllCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!m_pCreature || pCard != m_pCreature || m_nTurn != GetGame()->GetGameTurnNumber() || GetZoneId() != ZoneId::Graveyard)
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CNotDeadAfterAllCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCreature = (CCard*)GetTriggerValue1(pAction);
	m_pCreature = NULL;
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Graveyard)
		return true;
	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController());
	pModifier.SetTapped(TRUE);
	pModifier.ApplyTo(pCreature);
	if (pCreature->GetZoneId() == ZoneId::Battlefield)
		CreateRole(GetGame(), pAction->GetController(), WICKED_ROLE_NAME, WICKED_ROLE_ID, pCreature);
	return true;
}

//____________________________________________________________________________
//
CPlungeIntoWinterCard::CPlungeIntoWinterCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Plunge into Winter"), CardType::Instant, nID)
{
	// Tap up to one target creature. Scry 1, then draw a card.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") WHITE_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPlungeIntoWinterCard::BeforeTap));
	AddSpell(cpSpell.GetPointer());
}

bool CPlungeIntoWinterCard::BeforeTap(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(TRUE).ApplyTo(targets.GetAt(i));
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CQuickStudyCard::CQuickStudyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Quick Study"), CardType::Instant, nID)
{
	// Draw two cards.
	AddInstant(this, _T("2") BLUE_MANA_TEXT, &CQuickStudyCard::BeforeDraw);
}

bool CQuickStudyCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CRatOutCard::CRatOutCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rat Out"), CardType::Instant, nID)
{
	// Up to one target creature gets -1/-1 until end of turn. You create a 1/1 black Rat creature token with "This token can't block."
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, BLACK_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRatOutCard::BeforeRat));
	AddSpell(cpSpell.GetPointer());
}

bool CRatOutCard::BeforeRat(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		PumpCreature(targets.GetAt(i), -1, -1);
	CTokenCreationModifier(GetGame(), _T("Rat (E)"), 55288, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CRowansGrimSearchCard::CRowansGrimSearchCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rowan's Grim Search"), CardType::Instant, nID)
	, m_Bargain(this)
{
	// Bargain. If this spell was bargained, look at the top four cards of your library, then put up to two of them back on top of your
	// library in any order and the rest into your graveyard. You draw two cards and you lose 2 life.
	AddInstant(this, _T("2") BLACK_MANA_TEXT, &CRowansGrimSearchCard::BeforeDraw);
	counted_ptr<CGenericSpell> cpBargain(::CreateObject<CGenericSpell>(this, AbilityType::Instant, _T("2") BLACK_MANA_TEXT));
	cpBargain->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRowansGrimSearchCard::BeforeDraw));
	m_Bargain.SetBargainSpell(cpBargain.GetPointer());
	AddSpell(cpBargain.GetPointer());
}

bool CRowansGrimSearchCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (m_Bargain.IsBargained(pAction))
	{
		CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 4,
			CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer);
		pModifier.SetReorderInformation(true, ZoneId::Graveyard, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
		pModifier.AddSelection(MinimumValue(0), MaximumValue(2),
			CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::PrimaryPlayer, CCardFilter::GetFilter(_T("cards")),
			ZoneId::Library, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
			CZoneModifier::RoleType::PrimaryPlayer);
		pModifier.ApplyTo(pController);
	}
	DrawCards(GetGame(), pController, 2);
	LoseLife(this, pController, 2);
	return true;
}

//____________________________________________________________________________
//
CRowdyResearchCard::CRowdyResearchCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rowdy Research"), CardType::Instant, nID)
{
	// This spell costs {1} less to cast for each creature that attacked this turn. Draw three cards. (one version of the spell for each
	// reduction; partial: only the attackers still on the battlefield count)
	WoeAddReductionSpells(this, m_Reductions, 6, BLUE_MANA_TEXT, &WoeCountAttackedThisTurn, &CRowdyResearchCard::CreateSpell);
}

CSpell* CRowdyResearchCard::CreateSpell(LPCTSTR strCost)
{
	return AddInstant(this, strCost, &CRowdyResearchCard::BeforeDraw);
}

bool CRowdyResearchCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CRoyalTreatmentCard::CRoyalTreatmentCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Royal Treatment"), CardType::Instant, nID)
{
	// Target creature you control gains hexproof until end of turn. Create a Royal Role token attached to that creature.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRoyalTreatmentCard::BeforeRole));
	AddSpell(cpSpell.GetPointer());
}

bool CRoyalTreatmentCard::BeforeRole(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	pTarget->GetCardKeyword()->AddHexproof(TRUE);
	CreateRole(GetGame(), pAction->GetController(), ROYAL_ROLE_NAME, ROYAL_ROLE_ID, pTarget);
	return false;
}

//____________________________________________________________________________
//
CSpellStutterCard::CSpellStutterCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Spell Stutter"), CardType::Instant, nID)
{
	// Counter target spell unless its controller pays {2} plus an additional {1} for each Faerie you control. (as Mana Leak; partial:
	// the cost is {2}, without the Faeries)
	counted_ptr<CCounterSpell> cpSpell(::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT, new TrueCardComparer));
	cpSpell->SetCanBeDenied();
	cpSpell->GetDenialCost().SetManaCost(_T("2"));
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CStonesplitterBoltCard::CStonesplitterBoltCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Stonesplitter Bolt"), CardType::Instant, nID)
	, m_Bargain(this)
{
	// Bargain. Stonesplitter Bolt deals X damage to target creature or planeswalker. If this spell was bargained, it deals twice X damage
	// to that permanent instead.
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, RED_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), FALSE));
		cpSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStonesplitterBoltCard::BeforeDamage));
		if (i == 1)
			m_Bargain.SetBargainSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

bool CStonesplitterBoltCard::BeforeDamage(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (m_Bargain.IsBargained(pAction))
		nX *= 2;
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), nX);
	return false;
}

//____________________________________________________________________________
//
CStrokeOfMidnightCard::CStrokeOfMidnightCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Stroke of Midnight"), CardType::Instant, nID)
{
	// Destroy target nonland permanent. Its controller creates a 1/1 white Human creature token.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") WHITE_MANA_TEXT,
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStrokeOfMidnightCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());
}

bool CStrokeOfMidnightCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	CPlayer* pController = pTarget->GetController();
	DestroyPermanent(pTarget, pAction->GetController());
	CTokenCreationModifier(GetGame(), _T("Human (A)"), 2948, 1).ApplyTo(pController);
	return false;
}

//____________________________________________________________________________
//
CSuccumbToTheColdCard::CSuccumbToTheColdCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Succumb to the Cold"), CardType::Instant, nID)
{
	// Tap one or two target creatures an opponent controls. Put a stun counter on each of them.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") BLUE_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting()->SetSubjectCount(1, 2);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSuccumbToTheColdCard::BeforeTap));
	AddSpell(cpSpell.GetPointer());
}

bool CSuccumbToTheColdCard::BeforeTap(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
		{
			CCardOrientationModifier(TRUE).ApplyTo(targets.GetAt(i));
			CCardCounterModifier(STUN_COUNTER, +1).ApplyTo(targets.GetAt(i));
		}
	return false;
}

//____________________________________________________________________________
//
CSugarRushCard::CSugarRushCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sugar Rush"), CardType::Instant, nID)
{
	// Target creature gets +3/+0 until end of turn. Draw a card.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") BLACK_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSugarRushCard::BeforePump));
	AddSpell(cpSpell.GetPointer());
}

bool CSugarRushCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 3, 0);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CTakenByNightmaresCard::CTakenByNightmaresCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Taken by Nightmares"), CardType::Instant, nID)
{
	// Exile target creature. If you control an enchantment, scry 2.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT,
		new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTakenByNightmaresCard::BeforeExile));
	AddSpell(cpSpell.GetPointer());
}

bool CTakenByNightmaresCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	if (CountYourEnchantments(this) > 0)
		CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CTheEndCard::CTheEndCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("The End"), CardType::Instant, nID)
{
	// This spell costs {2} less to cast if your life total is 5 or less. Exile target creature or planeswalker. Search its controller's
	// graveyard, hand, and library for any number of cards with the same name as that permanent and exile them. That player shuffles,
	// then draws a card for each card exiled from their hand this way.
	LPCTSTR costs[] = { _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, BLACK_MANA_TEXT BLACK_MANA_TEXT };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, costs[i],
			NewCreatureOrPlaneswalkerComparer(), FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheEndCard::BeforeExile));
		if (i == 1)
		{
			cpSpell->SetMainSpell(FALSE);
			AddPlayableIf(this, cpSpell.GetPointer(), &CTheEndCard::IsLowLife);
		}
		AddSpell(cpSpell.GetPointer());
	}
}

BOOL CTheEndCard::IsLowLife(BOOL bIncludeTricks)
{
	return GetController()->GetLife() <= Life(5) ? TRUE : FALSE;
}

bool CTheEndCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	CPlayer* pPlayer = pTarget->GetController();
	CString strName = pTarget->GetCardName();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);

	// (all the cards with that name are exiled)
	int nFromHand = 0;
	ZoneId zones[] = { ZoneId::Graveyard, ZoneId::Hand, ZoneId::Library };
	for (int z = 0; z < 3; ++z)
	{
		CZone* pZone = pPlayer->GetZoneById(zones[z]);
		std::vector<CCard*> cards;
		for (int i = 0; i < pZone->GetSize(); ++i)
			if (pZone->GetAt(i)->GetCardName() == strName)
				cards.push_back(pZone->GetAt(i));
		for (size_t i = 0; i < cards.size(); ++i)
		{
			CMoveCardModifier(zones[z], ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards[i]);
			if (zones[z] == ZoneId::Hand && cards[i]->GetZoneId() == ZoneId::Exile)
				++nFromHand;
		}
	}
	pPlayer->GetZoneById(ZoneId::Library)->Shuffle();
	if (nFromHand > 0)
		DrawCards(GetGame(), pPlayer, nFromHand);
	return false;
}

//____________________________________________________________________________
//
CTorchTheTowerCard::CTorchTheTowerCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Torch the Tower"), CardType::Instant, nID)
	, m_Bargain(this)
{
	// Bargain. Torch the Tower deals 2 damage to target creature or planeswalker. If this spell was bargained, instead it deals 3 damage to
	// that permanent and you scry 1. If a permanent dealt damage by Torch the Tower would die this turn, exile it instead.
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, RED_MANA_TEXT,
			NewCreatureOrPlaneswalkerComparer(), FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTorchTheTowerCard::BeforeDamage));
		if (i == 1)
			m_Bargain.SetBargainSpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

bool CTorchTheTowerCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	BOOL bBargained = m_Bargain.IsBargained(pAction);
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
	{
		// (as Lava Coil)
		CReplacementKeywordModifier pModifier;
		pModifier.GetModifier().SetOneTurnOnly(TRUE);
		pModifier.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
		pModifier.ApplyTo(pTarget);
		DealDamageToCreatureOrPlaneswalker(this, pTarget, bBargained ? 3 : 2);
	}
	if (bBargained)
		CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CWaterWingsCard::CWaterWingsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Water Wings"), CardType::Instant, nID)
{
	// Until end of turn, target creature you control has base power and toughness 4/4 and gains flying and hexproof.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWaterWingsCard::BeforeWings));
	AddSpell(cpSpell.GetPointer());
}

bool CWaterWingsCard::BeforeWings(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	SetBasePowerToughness(pTarget, 4, 4, TRUE);
	PumpCreature(pTarget, 0, 0, CreatureKeyword::Flying);
	pTarget->GetCardKeyword()->AddHexproof(TRUE);
	return false;
}

//____________________________________________________________________________
//
CWitchstalkerFrenzyCard::CWitchstalkerFrenzyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Witchstalker Frenzy"), CardType::Instant, nID)
{
	// This spell costs {1} less to cast for each creature that attacked this turn. Witchstalker Frenzy deals 5 damage to target creature.
	// (one version of the spell for each reduction; partial: only the attackers still on the battlefield count)
	WoeAddReductionSpells(this, m_Reductions, 3, RED_MANA_TEXT, &WoeCountAttackedThisTurn, &CWitchstalkerFrenzyCard::CreateSpell);
}

CSpell* CWitchstalkerFrenzyCard::CreateSpell(LPCTSTR strCost)
{
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, strCost, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWitchstalkerFrenzyCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
	return cpSpell.GetPointer();
}

bool CWitchstalkerFrenzyCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreature(this, pAction->GetAssociatedCard(), 5);
	return false;
}

//____________________________________________________________________________
//
// "Whenever an enchantment you control is put into a graveyard from the battlefield, <effect>" (Knight of Doves, Savior of the Sleeping)
template <class T>
static void WoeAddEnchantmentDiesTrigger(T* pCard, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// A static bonus of the card itself while Celebration (Armory Mice, Gallant Pie-Wielder, Tuinvale Guide)
static CPwrTghAttrEnchantment* WoeAddCelebrationBonus(CCard* pCard, int nPower, int nToughness, CreatureKeyword keyword)
{
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(pCard,
			new AndCardComparer(new SpecificCardComparer(pCard), new WoeCelebrationComparer(pCard)),
			Power(nPower), Life(nToughness), keyword));
	pCard->AddAbility(cpAbility.GetPointer());
	return cpAbility.GetPointer();
}

//____________________________________________________________________________
//
CArchonOfTheWildRoseCard::CArchonOfTheWildRoseCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Archon of the Wild Rose"), CardType::Creature, CREATURE_TYPE(Archon), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
{
	// Other creatures you control that are enchanted by Auras you control have base power and toughness 4/4 and have flying. (partial:
	// the enchanted creatures you control gain flying, without the base power and toughness, whoever controls the Aura)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this, new WoeEnchantedCreatureComparer, Power(+0), Life(+0), CreatureKeyword::Flying));
	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CArmoryMiceCard::CArmoryMiceCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Armory Mice"), CardType::Creature, CREATURE_TYPE(Mouse), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(1))
{
	// Celebration - This creature gets +0/+2 as long as two or more nonland permanents entered the battlefield under your control this
	// turn.
	WoeAddCelebrationBonus(this, 0, 2, CreatureKeyword::Null);
}

//____________________________________________________________________________
//
CBesottedKnightCard::CBesottedKnightCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Besotted Knight"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(3))
	, m_Adventure(this)
{
	// Betroth the Beast {W}, Sorcery - Adventure: Create a Royal Role token attached to target creature you control.
	counted_ptr<CTargetSpell> cpBetroth(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, WHITE_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpBetroth->GetTargeting()->SetIncludeControllerCardsOnly();
	cpBetroth->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpBetroth->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBesottedKnightCard::BeforeBetroth));
	m_Adventure.SetAdventureSpell(cpBetroth.GetPointer(), _T("Betroth the Beast"));
	AddSpell(cpBetroth.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("3") WHITE_MANA_TEXT);
}

bool CBesottedKnightCard::BeforeBetroth(CAbilityAction* pAction)
{
	CreateRole(GetGame(), pAction->GetController(), ROYAL_ROLE_NAME, ROYAL_ROLE_ID, pAction->GetAssociatedCard());
	return true;
}

//____________________________________________________________________________
//
CCharmedClothierCard::CCharmedClothierCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Charmed Clothier"), CardType::Creature, CREATURE_TYPE2(Faerie, Advisor), nID,
		_T("4") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, create a Royal Role token attached to another target creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CCharmedClothierCard::BeforeRole, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CCharmedClothierCard::BeforeRole(CAbilityAction* pAction)
{
	CreateRole(GetGame(), pAction->GetController(), ROYAL_ROLE_NAME, ROYAL_ROLE_ID, pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
//
CCheekyHouseMouseCard::CCheekyHouseMouseCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cheeky House-Mouse"), CardType::Creature, CREATURE_TYPE(Mouse), nID,
		WHITE_MANA_TEXT, Power(2), Life(1))
	, m_Adventure(this)
	, m_BlockerFilter(_T("a creature with power 2 or less"), _T("creatures with power 2 or less"),
		new CreaturePowerComparer<std::less_equal<int>>(2))
{
	// Squeak By {W}, Sorcery - Adventure: Target creature you control gets +1/+1 until end of turn. It can't be blocked by creatures with
	// power 3 or greater this turn.
	counted_ptr<CTargetSpell> cpSqueak(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, WHITE_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpSqueak->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSqueak->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSqueak->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCheekyHouseMouseCard::BeforeSqueak));
	m_Adventure.SetAdventureSpell(cpSqueak.GetPointer(), _T("Squeak By"));
	AddSpell(cpSqueak.GetPointer());
	m_Adventure.AddCastFromExileSpell(WHITE_MANA_TEXT);
}

bool CCheekyHouseMouseCard::BeforeSqueak(CAbilityAction* pAction)
{
	CCreatureCard* pTarget = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return true;
	PumpCreature(pTarget, 1, 1);
	pTarget->GetCreatureKeyword()->AddUnblockable(TRUE, &m_BlockerFilter);
	return true;
}

//____________________________________________________________________________
//
CCursedCourtierCard::CCursedCourtierCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cursed Courtier"), CardType::Creature, CREATURE_TYPE2(Human, Noble), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// When this creature enters, create a Cursed Role token attached to it.
	AddEnterTrigger(this, &CCursedCourtierCard::BeforeRole);
}

bool CCursedCourtierCard::BeforeRole(CAbilityAction* pAction)
{
	CreateRole(GetGame(), pAction->GetController(), CURSED_ROLE_NAME, CURSED_ROLE_ID, this);
	return true;
}

//____________________________________________________________________________
//
CDiscerningFinancierCard::CDiscerningFinancierCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Discerning Financier"), CardType::Creature, CREATURE_TYPE2(Human, Noble), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// At the beginning of your upkeep, if an opponent controls more lands than you, create a Treasure token.
	AddStepTrigger(this, NodeId::UpkeepStep, false, &CDiscerningFinancierCard::SetUpkeepContext, &CDiscerningFinancierCard::BeforeTreasure);

	// {2}{W}: Choose another player. That player gains control of target Treasure you control. You draw a card. (the other player is the
	// next player, as in a two-player game)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") WHITE_MANA_TEXT, new CardTypeComparer(CardType::Treasure, false), FALSE));
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("Another player gains control of target Treasure you control. You draw a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDiscerningFinancierCard::BeforeGive));
	AddAbility(cpAbility.GetPointer());
}

bool CDiscerningFinancierCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CPlayer* pController = GetController();
	const CCardFilter* pLands = CCardFilter::GetFilter(_T("lands"));
	int nMine = pLands->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer != pController && pLands->CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) > nMine)
			return true;
	}
	return false;
}

bool CDiscerningFinancierCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CDiscerningFinancierCard::BeforeGive(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pTreasure = pAction->GetAssociatedCard();
	CPlayer* pOther = GetGame()->GetNextPlayer(pController);
	if (pTreasure && pTreasure->GetZoneId() == ZoneId::Battlefield && pOther && pOther != pController)
		CTransferControlModifier(GetGame(), pTreasure, pTreasure).ApplyTo(pOther);
	DrawCards(GetGame(), pController, 1);
	return false;
}

//____________________________________________________________________________
//
CDutifulGriffinCard::CDutifulGriffinCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Dutiful Griffin"), CardType::Creature, CREATURE_TYPE(Griffin), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
	, m_EnchantmentFilter(_T("an enchantment"), _T("enchantments"), new CardTypeComparer(CardType::_Enchantment, false))
{
	// {2}{W}, Sacrifice two enchantments: Return this card from your graveyard to your hand.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") WHITE_MANA_TEXT));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->GetCost().AddSacrificeCardCost(2, &m_EnchantmentFilter);
	cpAbility->SetAbilityText(_T("Return this card from your graveyard to your hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDutifulGriffinCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CDutifulGriffinCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CFrostbridgeGuardCard::CFrostbridgeGuardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Frostbridge Guard"), CardType::Creature, CREATURE_TYPE2(Elemental, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// {2}{W}, {T}: Tap target creature.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") WHITE_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("Tap target creature. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFrostbridgeGuardCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

bool CFrostbridgeGuardCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CGallantPieWielderCard::CGallantPieWielderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gallant Pie-Wielder"), CardType::Creature, CREATURE_TYPE2(Dwarf, Knight), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// First strike
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// Celebration - This creature has double strike as long as two or more nonland permanents entered the battlefield under your control
	// this turn.
	WoeAddCelebrationBonus(this, 0, 0, CreatureKeyword::DoubleStrike);
}

//____________________________________________________________________________
//
CHeartflameDuelistCard::CHeartflameDuelistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Heartflame Duelist"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(1))
	, m_Adventure(this)
{
	// Not implemented: Instant and sorcery spells you control have lifelink. (spells can't be given lifelink)

	// Heartflame Slash {2}{R}, Instant - Adventure: Heartflame Slash deals 3 damage to any target.
	counted_ptr<CTargetSpell> cpSlash(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") RED_MANA_TEXT, new AnyCreatureComparer, TRUE));
	SetAnyTarget(cpSlash->GetTargeting());
	cpSlash->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSlash->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHeartflameDuelistCard::BeforeSlash));
	m_Adventure.SetAdventureSpell(cpSlash.GetPointer(), _T("Heartflame Slash"));
	AddSpell(cpSlash.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("1") WHITE_MANA_TEXT);
}

bool CHeartflameDuelistCard::BeforeSlash(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 3);
	return true;
}

//____________________________________________________________________________
//
CKnightOfDovesCard::CKnightOfDovesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Knight of Doves"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("2") WHITE_MANA_TEXT, Power(1), Life(3))
{
	// Whenever an enchantment you control is put into a graveyard from the battlefield, create a 1/1 white Bird creature token with
	// flying.
	WoeAddEnchantmentDiesTrigger(this, &CKnightOfDovesCard::BeforeBird);
}

bool CKnightOfDovesCard::BeforeBird(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Bird (A)"), 2770, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CLadyOfLaughterCard::CLadyOfLaughterCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Lady of Laughter"), CardType::Creature, CREATURE_TYPE2(Faerie, Noble), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(5))
{
	// Celebration - At the beginning of your end step, if two or more nonland permanents entered the battlefield under your control this
	// turn, draw a card.
	AddStepTrigger(this, NodeId::EndStep, false, &CLadyOfLaughterCard::SetEndContext, &CLadyOfLaughterCard::BeforeDraw);
}

bool CLadyOfLaughterCard::SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return HasCelebration(GetController()) == TRUE;
}

bool CLadyOfLaughterCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CMoonshakerCavalryCard::CMoonshakerCavalryCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Moonshaker Cavalry"), CardType::Creature, CREATURE_TYPE2(Spirit, Knight), nID,
		_T("5") WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(6), Life(6))
{
	// When this creature enters, creatures you control gain flying and get +X/+X until end of turn, where X is the number of creatures
	// you control.
	AddEnterTrigger(this, &CMoonshakerCavalryCard::BeforePump);
}

bool CMoonshakerCavalryCard::BeforePump(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nX = CCardFilter::GetFilter(_T("creatures"))->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	PumpCreatures(GetGame(), pController, nX, nX, CreatureKeyword::Flying);
	return true;
}

//____________________________________________________________________________
//
CPestsOfHonorCard::CPestsOfHonorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pests of Honor"), CardType::Creature, CREATURE_TYPE(Mouse), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Celebration - At the beginning of combat on your turn, if two or more nonland permanents entered the battlefield under your control
	// this turn, put a +1/+1 counter on this creature.
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CPestsOfHonorCard::SetCombatContext, &CPestsOfHonorCard::BeforeCounter);
}

bool CPestsOfHonorCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return HasCelebration(GetController()) == TRUE;
}

bool CPestsOfHonorCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CPollenShieldHareCard::CPollenShieldHareCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pollen-Shield Hare"), CardType::Creature, CREATURE_TYPE(Rabbit), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Adventure(this)
{
	// Creature tokens you control get +1/+1.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Token, false)), Power(+1), Life(+1)));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Hare Raising {G}, Sorcery - Adventure: Target creature you control gains vigilance and gets +X/+X until end of turn, where X is the
	// number of creatures you control.
	counted_ptr<CTargetSpell> cpRaising(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpRaising->GetTargeting()->SetIncludeControllerCardsOnly();
	cpRaising->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpRaising->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPollenShieldHareCard::BeforeRaising));
	m_Adventure.SetAdventureSpell(cpRaising.GetPointer(), _T("Hare Raising"));
	AddSpell(cpRaising.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("1") WHITE_MANA_TEXT);
}

bool CPollenShieldHareCard::BeforeRaising(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return true;
	int nX = CCardFilter::GetFilter(_T("creatures"))->CountIncluded(pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	PumpCreature(pTarget, nX, nX, CreatureKeyword::Vigilance);
	return true;
}

//____________________________________________________________________________
//
CProtectiveParentsCard::CProtectiveParentsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Protective Parents"), CardType::Creature, CREATURE_TYPE2(Human, Peasant), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(2))
{
	// When this creature dies, create a Young Hero Role token attached to up to one target creature you control.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CProtectiveParentsCard::BeforeRole, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CProtectiveParentsCard::BeforeRole(CAbilityAction* pAction)
{
	CreateRole(GetGame(), pAction->GetController(), YOUNG_HERO_ROLE_NAME, YOUNG_HERO_ROLE_ID, pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
//
CRegalBunnicornCard::CRegalBunnicornCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Regal Bunnicorn"), CardType::Creature, CREATURE_TYPE2(Rabbit, Unicorn), nID,
		_T("1") WHITE_MANA_TEXT, Power(0), Life(0))
{
	// Regal Bunnicorn's power and toughness are each equal to the number of nonland permanents you control. (as Maro)
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Battlefield,
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false))));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CRimefurReindeerCard::CRimefurReindeerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rimefur Reindeer"), CardType::Creature, CREATURE_TYPE(Elk), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(4))
{
	// Whenever an enchantment you control enters, tap target creature an opponent controls.
	CTargeting* pTargeting = AddConstellationTargetTrigger(this, &CRimefurReindeerCard::BeforeTap, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CRimefurReindeerCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CSaviorOfTheSleepingCard::CSaviorOfTheSleepingCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Savior of the Sleeping"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever an enchantment you control is put into a graveyard from the battlefield, put a +1/+1 counter on this creature.
	WoeAddEnchantmentDiesTrigger(this, &CSaviorOfTheSleepingCard::BeforeCounter);
}

bool CSaviorOfTheSleepingCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CShroudedShepherdCard::CShroudedShepherdCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shrouded Shepherd"), CardType::Creature, CREATURE_TYPE2(Spirit, Warrior), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Adventure(this)
{
	// When this creature enters, target creature you control gets +2/+2 until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CShroudedShepherdCard::BeforePump, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	// Cleave Shadows {1}{B}, Sorcery - Adventure: Creatures your opponents control get -1/-1 until end of turn.
	counted_ptr<CGenericSpell> cpCleave(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, _T("1") BLACK_MANA_TEXT));
	cpCleave->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CShroudedShepherdCard::BeforeCleave));
	m_Adventure.SetAdventureSpell(cpCleave.GetPointer(), _T("Cleave Shadows"));
	AddSpell(cpCleave.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("1") WHITE_MANA_TEXT);
}

bool CShroudedShepherdCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 2, 2);
	return false;
}

bool CShroudedShepherdCard::BeforeCleave(CAbilityAction* pAction)
{
	PumpOpponentsCreatures(GetGame(), pAction->GetController(), -1, -1);
	return true;
}

//____________________________________________________________________________
//
CSlumberingKeepguardCard::CSlumberingKeepguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Slumbering Keepguard"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Whenever an enchantment you control enters, scry 1.
	AddConstellationTrigger(this, &CSlumberingKeepguardCard::BeforeScry);

	// {2}{W}: This creature gets +1/+1 until end of turn for each enchantment you control.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") WHITE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("This creature gets +1/+1 until end of turn for each enchantment you control. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSlumberingKeepguardCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CSlumberingKeepguardCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

bool CSlumberingKeepguardCard::BeforePump(CAbilityAction* pAction)
{
	int n = CountYourEnchantments(this);
	if (n > 0)
		PumpCreature(this, n, n);
	return true;
}

//____________________________________________________________________________
//
CSpellbookVendorCard::CSpellbookVendorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spellbook Vendor"), CardType::Creature, CREATURE_TYPE2(Human, Peasant), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// At the beginning of combat on your turn, you may pay {1}. When you do, create a Sorcerer Role token attached to target creature you
	// control. (the target is chosen when it triggers)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::BeginningOfCombatStep));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1"));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSpellbookVendorCard::BeforeRole));
	AddAbility(cpAbility.GetPointer());
}

bool CSpellbookVendorCard::BeforeRole(CAbilityAction* pAction)
{
	CreateRole(GetGame(), pAction->GetController(), SORCERER_ROLE_NAME, SORCERER_ROLE_ID, pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
//
CStockpilingCelebrantCard::CStockpilingCelebrantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stockpiling Celebrant"), CardType::Creature, CREATURE_TYPE2(Dwarf, Knight), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, you may return another target nonland permanent you control to its owner's hand. If you do, scry 2.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CStockpilingCelebrantCard::BeforeReturn, true, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CStockpilingCelebrantCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	if (pTarget->GetZoneId() != ZoneId::Battlefield)
		CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CTuinvaleGuideCard::CTuinvaleGuideCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Tuinvale Guide"), CardType::Creature, CREATURE_TYPE2(Faerie, Scout), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// Celebration - This creature gets +1/+0 and has lifelink as long as two or more nonland permanents entered the battlefield under your
	// control this turn.
	CPwrTghAttrEnchantment* pAbility = WoeAddCelebrationBonus(this, 1, 0, CreatureKeyword::Null);
	pAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Lifelink);
}

//____________________________________________________________________________
//
CUnassumingSageCard::CUnassumingSageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Unassuming Sage"), CardType::Creature, CREATURE_TYPE3(Human, Peasant, Wizard), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, you may pay {2}. If you do, create a Sorcerer Role token attached to it.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("2"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUnassumingSageCard::BeforeRole));
	AddAbility(cpAbility.GetPointer());
}

bool CUnassumingSageCard::BeforeRole(CAbilityAction* pAction)
{
	CreateRole(GetGame(), pAction->GetController(), SORCERER_ROLE_NAME, SORCERER_ROLE_ID, this);
	return true;
}

//____________________________________________________________________________
//
CWerefoxBodyguardCard::CWerefoxBodyguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Werefox Bodyguard"), CardType::Creature, CREATURE_TYPE3(Elf, Fox, Knight), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, exile up to one other target non-Fox creature until this creature leaves the battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CWerefoxBodyguardCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Fox), false)));
	pTargeting->SetSubjectCount(0, 1);
	AddLeaveTrigger(this, &CWerefoxBodyguardCard::BeforeReturn);

	// {1}{W}, Sacrifice this creature: You gain 2 life.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") WHITE_MANA_TEXT));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("You gain 2 life. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWerefoxBodyguardCard::BeforeGain));
	AddAbility(cpAbility.GetPointer());
}

bool CWerefoxBodyguardCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pTarget, pAction->GetController());
	return false;
}

bool CWerefoxBodyguardCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

bool CWerefoxBodyguardCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CWoodlandAcolyteCard::CWoodlandAcolyteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Woodland Acolyte"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Adventure(this)
{
	// When this creature enters, draw a card.
	AddEnterTrigger(this, &CWoodlandAcolyteCard::BeforeDraw);

	// Mend the Wilds {G}, Instant - Adventure: Put target permanent card from your graveyard on top of your library.
	counted_ptr<CTargetSpell> cpMend(::CreateObject<CTargetSpell>(this, AbilityType::Instant, GREEN_MANA_TEXT,
		new CardTypeComparer(CardType::_Permanent, false), FALSE));
	cpMend->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpMend->GetTargeting()->SetIncludeControllerCardsOnly();
	cpMend->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpMend->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWoodlandAcolyteCard::BeforeMend));
	m_Adventure.SetAdventureSpell(cpMend.GetPointer(), _T("Mend the Wilds"));
	AddSpell(cpMend.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("2") WHITE_MANA_TEXT);
}

bool CWoodlandAcolyteCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CWoodlandAcolyteCard::BeforeMend(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
// "Whenever a <card type> you control enters, <effect>" (Tanglespan Lookout, Wildwood Mentor)
template <class T>
static void WoeAddYourCardEntersTrigger(T* pCard, CardComparer* pComparer, bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(pComparer);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

// "Whenever you cast a spell with mana value 5 or greater" (Skybeast Tracker, Tempest Hart)
template <class T>
static void WoeAddBigSpellTrigger(T* pCard, bool (T::*context)(CTriggeredAbility<>::TriggerContextType&, CCard*) const,
	bool (T::*callback)(CAbilityAction*))
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pCard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(pCard, context));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(pCard, callback));
	pCard->AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CAgathasChampionCard::CAgathasChampionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Agatha's Champion"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("4") GREEN_MANA_TEXT, Power(4), Life(4))
	, m_Bargain(this)
{
	// Bargain. Trample
	m_Bargain.AddBargainPermanent();
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, if it was bargained, it fights up to one target creature you don't control.
	CTargeting* pTargeting = AddEnterIfTargetTrigger(this, &CAgathasChampionCard::SetBargainContext, &CAgathasChampionCard::BeforeFight,
		Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CAgathasChampionCard::SetBargainContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && m_Bargain.WasBargained();
}

bool CAgathasChampionCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield && GetZoneId() == ZoneId::Battlefield)
		Fight(this, pTarget);
	return false;
}

//____________________________________________________________________________
//
CBeanstalkWurmCard::CBeanstalkWurmCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Beanstalk Wurm"), CardType::Creature, CREATURE_TYPE2(Plant, Wurm), nID,
		_T("4") GREEN_MANA_TEXT, Power(5), Life(4))
	, m_Adventure(this)
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Plant Beans {1}{G}, Sorcery - Adventure: You may play an additional land this turn.
	counted_ptr<CGenericSpell> cpBeans(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, _T("1") GREEN_MANA_TEXT));
	cpBeans->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBeanstalkWurmCard::BeforeBeans));
	m_Adventure.SetAdventureSpell(cpBeans.GetPointer(), _T("Plant Beans"));
	AddSpell(cpBeans.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("4") GREEN_MANA_TEXT);
}

bool CBeanstalkWurmCard::BeforeBeans(CAbilityAction* pAction)
{
	PlayExtraLandsThisTurn(pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBlossomingTortoiseCard::CBlossomingTortoiseCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blossoming Tortoise"), CardType::Creature, CREATURE_TYPE(Turtle), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Whenever this creature enters or attacks, mill three cards, then return a land card from your graveyard to the battlefield tapped.
	AddEnterTrigger(this, &CBlossomingTortoiseCard::BeforeMill);
	AddSelfAttackTrigger(this, &CBlossomingTortoiseCard::BeforeMill);

	// Not implemented: Activated abilities of lands you control cost {1} less to activate. (no cost reduction for abilities)

	// Land creatures you control get +1/+1.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::_Land, false)), Power(+1), Life(+1)));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

bool CBlossomingTortoiseCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	Mill(pController, 3);

	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	std::vector<CCard*> before;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		before.push_back(pBattlefield->GetAt(i));
	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 1, 1, CCardFilter::GetFilter(_T("lands")), ZoneId::Battlefield, MoveType::Others);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (std::find(before.begin(), before.end(), pBattlefield->GetAt(i)) == before.end())
			CCardOrientationModifier(TRUE).ApplyTo(pBattlefield->GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CBrambleFamiliarCard::CBrambleFamiliarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bramble Familiar"), CardType::Creature, CREATURE_TYPE2(Elemental, Raccoon), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_Adventure(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CBrambleFamiliarCard::OnSelected))
{
	// {T}: Add {G}.
	AddTapManaAbility(this, GREEN_MANA_TEXT);

	// {1}{G}, {T}, Discard a card: Return this creature to its owner's hand.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") GREEN_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	cpAbility->SetAbilityText(_T("Return this creature to its owner's hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBrambleFamiliarCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());

	// Fetch Quest {5}{G}{G}, Sorcery - Adventure: Mill seven cards. Then put a creature, enchantment, or land card from among the milled
	// cards onto the battlefield.
	counted_ptr<CGenericSpell> cpFetch(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, _T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT));
	cpFetch->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBrambleFamiliarCard::BeforeFetch));
	m_Adventure.SetAdventureSpell(cpFetch.GetPointer(), _T("Fetch Quest"));
	AddSpell(cpFetch.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("1") GREEN_MANA_TEXT);
}

bool CBrambleFamiliarCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

bool CBrambleFamiliarCard::BeforeFetch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	std::vector<CCard*> milled;
	for (int i = pLibrary->GetSize() - 1; i >= 0 && milled.size() < 7; --i)
		milled.push_back(pLibrary->GetAt(i));
	Mill(pController, 7);

	std::vector<SelectionEntry> entries;
	for (size_t i = 0; i < milled.size(); ++i)
	{
		CCard* pCard = milled[i];
		if (pCard->GetZoneId() != ZoneId::Graveyard ||
			!(pCard->GetCardType() & (CardType::Creature | CardType::_Enchantment | CardType::_Land)).Any())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s onto the battlefield"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CBrambleFamiliarCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
				CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
			return;
		}
}

//____________________________________________________________________________
//
CElvishArchivistCard::CElvishArchivistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Elvish Archivist"), CardType::Creature, CREATURE_TYPE2(Elf, Artificer), nID,
		_T("1") GREEN_MANA_TEXT, Power(0), Life(1))
	, m_nArtifactTurn(-1)
	, m_nEnchantmentTurn(-1)
{
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	// Whenever one or more artifacts you control enter, put two +1/+1 counters on this creature. This ability triggers only once each turn.
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CElvishArchivistCard::SetArtifactContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CElvishArchivistCard::BeforeCounters));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever one or more enchantments you control enter, draw a card. This ability triggers only once each turn.
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CElvishArchivistCard::SetEnchantmentContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CElvishArchivistCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CElvishArchivistCard::SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (m_nArtifactTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nArtifactTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CElvishArchivistCard::SetEnchantmentContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (m_nEnchantmentTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nEnchantmentTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CElvishArchivistCard::BeforeCounters(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(this);
	return true;
}

bool CElvishArchivistCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CFerociousWerefoxCard::CFerociousWerefoxCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ferocious Werefox"), CardType::Creature, CREATURE_TYPE3(Elf, Fox, Warrior), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(3))
	, m_Adventure(this)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Guard Change {1}{G}, Instant - Adventure: Create a Monster Role token attached to target creature you control.
	counted_ptr<CTargetSpell> cpGuard(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpGuard->GetTargeting()->SetIncludeControllerCardsOnly();
	cpGuard->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpGuard->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFerociousWerefoxCard::BeforeGuard));
	m_Adventure.SetAdventureSpell(cpGuard.GetPointer(), _T("Guard Change"));
	AddSpell(cpGuard.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("3") GREEN_MANA_TEXT);
}

bool CFerociousWerefoxCard::BeforeGuard(CAbilityAction* pAction)
{
	CreateRole(GetGame(), pAction->GetController(), MONSTER_ROLE_NAME, MONSTER_ROLE_ID, pAction->GetAssociatedCard());
	return true;
}

//____________________________________________________________________________
//
CGingerbreadHunterCard::CGingerbreadHunterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gingerbread Hunter"), CardType::Creature, CREATURE_TYPE(Giant), nID,
		_T("4") GREEN_MANA_TEXT, Power(5), Life(5))
	, m_Adventure(this)
{
	// When this creature enters, create a Food token.
	AddEnterTrigger(this, &CGingerbreadHunterCard::BeforeFood);

	// Puny Snack {2}{B}, Instant - Adventure: Target creature gets -2/-2 until end of turn.
	counted_ptr<CTargetSpell> cpSnack(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") BLACK_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpSnack->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSnack->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGingerbreadHunterCard::BeforeSnack));
	m_Adventure.SetAdventureSpell(cpSnack.GetPointer(), _T("Puny Snack"));
	AddSpell(cpSnack.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("4") GREEN_MANA_TEXT);
}

bool CGingerbreadHunterCard::BeforeFood(CAbilityAction* pAction)
{
	CreateFood(this, pAction->GetController());
	return true;
}

bool CGingerbreadHunterCard::BeforeSnack(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), -2, -2);
	return true;
}

//____________________________________________________________________________
//
CGruffTripletsCard::CGruffTripletsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gruff Triplets"), CardType::Creature, CREATURE_TYPE2(Satyr, Warrior), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, if it isn't a token, create two tokens that are copies of it.
	AddEnterIfTrigger(this, &CGruffTripletsCard::SetNotTokenContext, &CGruffTripletsCard::BeforeCopies);

	// When this creature dies, put a number of +1/+1 counters equal to its power on each creature you control named Gruff Triplets.
	AddDiesTrigger(this, &CGruffTripletsCard::BeforeCounters);
}

bool CGruffTripletsCard::SetNotTokenContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return !GetCardType().IsToken();
}

bool CGruffTripletsCard::BeforeCopies(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	for (int i = 0; i < 2; ++i)
		CCardCopyModifier(GetGame(), this).ApplyTo(this);
	return true;
}

bool CGruffTripletsCard::BeforeCounters(CAbilityAction* pAction)
{
	int nPower = GET_INTEGER(GetLastKnownPower());
	if (nPower <= 0)
		return true;
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetCardType().IsCreature() && !_tcscmp(pCard->GetCardName(), _T("Gruff Triplets")))
			CCardCounterModifier(_T("+1/+1"), nPower).ApplyTo(pCard);
	}
	return true;
}

//____________________________________________________________________________
//
CHamletGluttonCard::CHamletGluttonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hamlet Glutton"), CardType::Creature, CREATURE_TYPE(Giant), nID,
		_T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(6))
	, m_Bargain(this)
{
	// Bargain. This spell costs {2} less to cast if it's bargained.
	counted_ptr<CSpell> cpBargain(::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(),
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, TRUE));
	m_Bargain.SetBargainSpell(cpBargain.GetPointer());
	AddSpell(cpBargain.GetPointer());

	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, you gain 3 life.
	AddEnterTrigger(this, &CHamletGluttonCard::BeforeGain);
}

bool CHamletGluttonCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CHollowScavengerCard::CHollowScavengerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hollow Scavenger"), CardType::Creature, CREATURE_TYPE(Wolf), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(2))
	, m_Adventure(this)
{
	// {1}, Sacrifice a Food: This creature gets +2/+2 until end of turn. Activate only once each turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("Foods")));
	cpAbility->SetMaxTurnUsageCount(1);
	cpAbility->SetAbilityText(_T("This creature gets +2/+2 until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHollowScavengerCard::BeforePump));
	AddAbility(cpAbility.GetPointer());

	// Bakery Raid {G}, Sorcery - Adventure: Create a Food token.
	counted_ptr<CGenericSpell> cpRaid(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, GREEN_MANA_TEXT));
	cpRaid->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHollowScavengerCard::BeforeRaid));
	m_Adventure.SetAdventureSpell(cpRaid.GetPointer(), _T("Bakery Raid"));
	AddSpell(cpRaid.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("2") GREEN_MANA_TEXT);
}

bool CHollowScavengerCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 2, 2);
	return true;
}

bool CHollowScavengerCard::BeforeRaid(CAbilityAction* pAction)
{
	CreateFood(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CHowlingGalefangCard::CHowlingGalefangCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Howling Galefang"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// This creature has haste as long as you own a card in exile that has an Adventure.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new WoeAdventureInExileComparer(this)),
			Power(+0), Life(+0), CreatureKeyword::Haste));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CIntrepidTrufflesnoutCard::CIntrepidTrufflesnoutCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Intrepid Trufflesnout"), CardType::Creature, CREATURE_TYPE(Boar), nID,
		_T("1") GREEN_MANA_TEXT, Power(3), Life(1))
	, m_Adventure(this)
{
	// Whenever this creature attacks alone, create a Food token.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
							   CWhenSelfAttackedBlocked::AttackEventCallback, &CWhenSelfAttackedBlocked::SetAttackingAloneEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIntrepidTrufflesnoutCard::BeforeFood));
		AddAbility(cpAbility.GetPointer());
	}

	// Go Hog Wild {1}{G}, Instant - Adventure: Target creature gets +2/+2 until end of turn.
	counted_ptr<CTargetSpell> cpHog(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpHog->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpHog->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIntrepidTrufflesnoutCard::BeforeHogWild));
	m_Adventure.SetAdventureSpell(cpHog.GetPointer(), _T("Go Hog Wild"));
	AddSpell(cpHog.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("1") GREEN_MANA_TEXT);
}

bool CIntrepidTrufflesnoutCard::BeforeFood(CAbilityAction* pAction)
{
	CreateFood(this, pAction->GetController());
	return true;
}

bool CIntrepidTrufflesnoutCard::BeforeHogWild(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 2, 2);
	return true;
}

//____________________________________________________________________________
//
CMosswoodDreadknightCard::CMosswoodDreadknightCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mosswood Dreadknight"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("1") GREEN_MANA_TEXT, Power(3), Life(2))
	, m_Adventure(this)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Not implemented: When this creature dies, you may cast it from your graveyard as an Adventure until the end of your next turn.

	// Dread Whispers {1}{B}, Sorcery - Adventure: You draw a card and you lose 1 life.
	counted_ptr<CGenericSpell> cpWhispers(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, _T("1") BLACK_MANA_TEXT));
	cpWhispers->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMosswoodDreadknightCard::BeforeWhispers));
	m_Adventure.SetAdventureSpell(cpWhispers.GetPointer(), _T("Dread Whispers"));
	AddSpell(cpWhispers.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("1") GREEN_MANA_TEXT);
}

bool CMosswoodDreadknightCard::BeforeWhispers(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	LoseLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CProvisionsMerchantCard::CProvisionsMerchantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Provisions Merchant"), CardType::Creature, CREATURE_TYPE2(Beast, Peasant), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, create a Food token.
	AddEnterTrigger(this, &CProvisionsMerchantCard::BeforeFood);

	// Whenever this creature attacks, you may sacrifice a Food. If you do, attacking creatures get +1/+1 and gain trample until end of turn.
	AddSelfAttackTrigger(this, &CProvisionsMerchantCard::BeforeSacrifice, true);
}

bool CProvisionsMerchantCard::BeforeFood(CAbilityAction* pAction)
{
	CreateFood(this, pAction->GetController());
	return true;
}

bool CProvisionsMerchantCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCardFilter* pFoods = CCardFilter::GetFilter(_T("Foods"));
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = pFoods->CountIncluded(pBattlefield->GetCardContainer());
	if (nBefore == 0)
		return true;
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, pFoods, ZoneId::Graveyard, MoveType::Sacrifice);
	if (pFoods->CountIncluded(pBattlefield->GetCardContainer()) >= nBefore)
		return true;

	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CCountedCardContainer attackers;
		GetYourAttackers(GetGame()->GetPlayer(ip), attackers);
		for (int i = 0; i < attackers.GetSize(); ++i)
			PumpCreature(attackers.GetAt(i), 1, 1, CreatureKeyword::Trample);
	}
	return true;
}

//____________________________________________________________________________
//
CQuestingDruidCard::CQuestingDruidCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Questing Druid"), CardType::Creature, CREATURE_TYPE2(Human, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// Whenever you cast a spell that's white, blue, black, or red, put a +1/+1 counter on this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
		new CardTypeComparer(CardType::White | CardType::Blue | CardType::Black | CardType::Red, false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CQuestingDruidCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());

	// Not implemented: Seek the Beast {1}{R}, Instant - Adventure: Exile the top two cards of your library. Until your next end step, you
	// may play those cards. (cards can't be played from exile)
}

bool CQuestingDruidCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CRedtoothGenealogistCard::CRedtoothGenealogistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Redtooth Genealogist"), CardType::Creature, CREATURE_TYPE2(Elf, Advisor), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
{
	// When this creature enters, create a Royal Role token attached to another target creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CRedtoothGenealogistCard::BeforeRole, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CRedtoothGenealogistCard::BeforeRole(CAbilityAction* pAction)
{
	CreateRole(GetGame(), pAction->GetController(), ROYAL_ROLE_NAME, ROYAL_ROLE_ID, pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
//
CRedtoothVanguardCard::CRedtoothVanguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Redtooth Vanguard"), CardType::Creature, CREATURE_TYPE2(Elf, Warrior), nID,
		_T("1") GREEN_MANA_TEXT, Power(3), Life(1))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever an enchantment you control enters, you may pay {2}. If you do, return this card from your graveyard to your hand. (a trigger
	// from the graveyard, as Lingering Phantom)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield, FALSE, TRUE, FALSE));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("2"));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRedtoothVanguardCard::SetGraveyardContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRedtoothVanguardCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CRedtoothVanguardCard::SetGraveyardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetZoneId() == ZoneId::Graveyard;
}

bool CRedtoothVanguardCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CRootriderFaunCard::CRootriderFaunCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rootrider Faun"), CardType::Creature, CREATURE_TYPE2(Satyr, Scout), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(3))
{
	// {T}: Add {G}.
	AddTapManaAbility(this, GREEN_MANA_TEXT);

	// {1}, {T}: Add one mana of any color.
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(::CreateObject<CManaProductionAbility>(this, _T("1"), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CSentinelOfLostLoreCard::CSentinelOfLostLoreCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sentinel of Lost Lore"), CardType::Creature, CREATURE_TYPE2(Elf, Knight), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSentinelOfLostLoreCard::OnSelected))
{
	// When this creature enters, choose one or more -
	// - Return target card you own in exile that has an Adventure to your hand.
	// - Put target card you don't own in exile that has an Adventure on the bottom of its owner's library.
	// - Exile target player's graveyard.
	// (partial: target player's graveyard is exiled, and you may return a card you own in exile that has an Adventure to your hand, chosen
	// as it resolves; the second mode isn't implemented)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSentinelOfLostLoreCard::BeforeExile));
	AddAbility(cpAbility.GetPointer());
}

bool CSentinelOfLostLoreCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
	{
		CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
		std::vector<CCard*> cards;
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
			cards.push_back(pGraveyard->GetAt(i));
		for (size_t i = 0; i < cards.size(); ++i)
			if (cards[i]->GetZoneId() == ZoneId::Graveyard)
				CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(cards[i]);
	}

	CZone* pExile = pController->GetZoneById(ZoneId::Exile);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pExile->GetSize(); ++i)
	{
		CCard* pCard = pExile->GetAt(i);
		if (pCard->GetOwner() != pController || !CAdventureSupport::Find(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Return %s to your hand"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return false;
}

void CSentinelOfLostLoreCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Exile)
				CMoveCardModifier(ZoneId::Exile, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
			return;
		}
}

//____________________________________________________________________________
//
CSkybeastTrackerCard::CSkybeastTrackerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skybeast Tracker"), CardType::Creature, CREATURE_TYPE2(Giant, Archer), nID,
		_T("3") GREEN_MANA_TEXT, Power(2), Life(4))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Whenever you cast a spell with mana value 5 or greater, create a Food token.
	WoeAddBigSpellTrigger(this, &CSkybeastTrackerCard::SetSpellContext, &CSkybeastTrackerCard::BeforeFood);
}

bool CSkybeastTrackerCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return pCard && (int)pCard->GetConvertedManaCost() >= 5;
}

bool CSkybeastTrackerCard::BeforeFood(CAbilityAction* pAction)
{
	CreateFood(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CStormkeldVanguardCard::CStormkeldVanguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stormkeld Vanguard"), CardType::Creature, CREATURE_TYPE2(Giant, Warrior), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(7))
	, m_Adventure(this)
	, m_BlockerFilter(_T("a creature with power 3 or greater"), _T("creatures with power 3 or greater"),
		new CreaturePowerComparer<std::greater_equal<int>>(3))
{
	// This creature can't be blocked by creatures with power 2 or less.
	GetCreatureKeyword()->AddUnblockable(FALSE, &m_BlockerFilter);

	// Bear Down {1}{G}, Sorcery - Adventure: Destroy target artifact or enchantment.
	counted_ptr<CTargetSpell> cpBear(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") GREEN_MANA_TEXT,
		new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false), FALSE));
	cpBear->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpBear->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStormkeldVanguardCard::BeforeBearDown));
	m_Adventure.SetAdventureSpell(cpBear.GetPointer(), _T("Bear Down"));
	AddSpell(cpBear.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT);
}

bool CStormkeldVanguardCard::BeforeBearDown(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pTarget, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTanglespanLookoutCard::CTanglespanLookoutCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tanglespan Lookout"), CardType::Creature, CREATURE_TYPE(Satyr), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
{
	// Whenever an Aura you control enters, draw a card.
	WoeAddYourCardEntersTrigger(this, new CardTypeComparer(CardType::_Aura, false), &CTanglespanLookoutCard::BeforeDraw);
}

bool CTanglespanLookoutCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTempestHartCard::CTempestHartCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tempest Hart"), CardType::Creature, CREATURE_TYPE2(Elemental, Elk), nID,
		_T("3") GREEN_MANA_TEXT, Power(3), Life(4))
	, m_Adventure(this)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever you cast a spell with mana value 5 or greater, put a +1/+1 counter on this creature.
	WoeAddBigSpellTrigger(this, &CTempestHartCard::SetSpellContext, &CTempestHartCard::BeforeCounter);

	// Scan the Clouds {1}{U}, Instant - Adventure: Draw two cards, then discard two cards.
	counted_ptr<CGenericSpell> cpScan(::CreateObject<CGenericSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT));
	cpScan->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTempestHartCard::BeforeScan));
	m_Adventure.SetAdventureSpell(cpScan.GetPointer(), _T("Scan the Clouds"));
	AddSpell(cpScan.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("3") GREEN_MANA_TEXT);
}

bool CTempestHartCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return pCard && (int)pCard->GetConvertedManaCost() >= 5;
}

bool CTempestHartCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

bool CTempestHartCard::BeforeScan(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	DiscardCards(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CTerritorialWitchstalkerCard::CTerritorialWitchstalkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Territorial Witchstalker"), CardType::Creature, CREATURE_TYPE(Wolf), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(3))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// At the beginning of combat on your turn, if you control a creature with power 4 or greater, this creature gets +1/+0 until end of
	// turn and can attack this turn as though it didn't have defender.
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CTerritorialWitchstalkerCard::SetCombatContext,
		&CTerritorialWitchstalkerCard::BeforePump);
}

bool CTerritorialWitchstalkerCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return ControlsPowerFourCreature(GetController()) == TRUE;
}

bool CTerritorialWitchstalkerCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 0, CreatureKeyword::DefenderMayAttack);
	return true;
}

//____________________________________________________________________________
//
CToadstoolAdmirerCard::CToadstoolAdmirerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Toadstool Admirer"), CardType::Creature, CREATURE_TYPE(Ouphe), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
	, m_Ward(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// {3}{G}: Put a +1/+1 counter on this creature.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") GREEN_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on this creature. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CToadstoolAdmirerCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CToadstoolAdmirerCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CToughCookieCard::CToughCookieCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tough Cookie"), CardType::_ArtifactCreature | CardType::Food, CREATURE_TYPE(Golem), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, create a Food token.
	AddEnterTrigger(this, &CToughCookieCard::BeforeFood);

	// {2}{G}: Until end of turn, target noncreature artifact you control becomes a 4/4 artifact creature. (the 4/4 Animated Artifact (AFR)
	// of ATokens, as Sydri)
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") GREEN_MANA_TEXT, NewNoncreatureArtifactComparer(), FALSE));
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetAbilityText(_T("Target noncreature artifact you control becomes a 4/4 artifact creature until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CToughCookieCard::BeforeAnimate));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}, {T}, Sacrifice this creature: You gain 3 life.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("You gain 3 life. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CToughCookieCard::BeforeGain));
	AddAbility(cpAbility.GetPointer());
}

bool CToughCookieCard::BeforeFood(CAbilityAction* pAction)
{
	CreateFood(this, pAction->GetController());
	return true;
}

bool CToughCookieCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pArtifact = pAction->GetAssociatedCard();
	if (!pArtifact || pArtifact->GetZoneId() != ZoneId::Battlefield || pArtifact->GetCardType().IsCreature() || pArtifact->GetIsAlsoA())
		return false;
	CCardIsAlsoAModifier* pAnimate = new CCardIsAlsoAModifier(_T("Animated Artifact (AFR)"), 64188, pAction->GetController());
	CScheduledCardModifier pRemove = CScheduledCardModifier(GetGame(), pAnimate,
		TurnNumberDelta(-1), NodeId::CleanupStep2, true, CScheduledCardModifier::Operation::RemoveFromLater);
	pAnimate->ApplyTo(pArtifact);
	pRemove.ApplyTo(pArtifact);
	return false;
}

bool CToughCookieCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CTroublemakerOupheCard::CTroublemakerOupheCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Troublemaker Ouphe"), CardType::Creature, CREATURE_TYPE(Ouphe), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_Bargain(this)
{
	// Bargain
	m_Bargain.AddBargainPermanent();

	// When this creature enters, if it was bargained, exile target artifact or enchantment an opponent controls.
	CTargeting* pTargeting = AddEnterIfTargetTrigger(this, &CTroublemakerOupheCard::SetBargainContext, &CTroublemakerOupheCard::BeforeExile,
		Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false));
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CTroublemakerOupheCard::SetBargainContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && m_Bargain.WasBargained();
}

bool CTroublemakerOupheCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CVerdantOutriderCard::CVerdantOutriderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Verdant Outrider"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("2") GREEN_MANA_TEXT, Power(4), Life(2))
	, m_BlockerFilter(_T("a creature with power 3 or greater"), _T("creatures with power 3 or greater"),
		new CreaturePowerComparer<std::greater_equal<int>>(3))
{
	// {1}{G}: This creature can't be blocked by creatures with power 2 or less this turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") GREEN_MANA_TEXT));
	cpAbility->SetAbilityText(_T("This creature can't be blocked by creatures with power 2 or less this turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVerdantOutriderCard::BeforeEvade));
	AddAbility(cpAbility.GetPointer());
}

bool CVerdantOutriderCard::BeforeEvade(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCreatureKeyword()->AddUnblockable(TRUE, &m_BlockerFilter);
	return true;
}

//____________________________________________________________________________
//
CWildwoodMentorCard::CWildwoodMentorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wildwood Mentor"), CardType::Creature, CREATURE_TYPE(Treefolk), nID,
		_T("2") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// Whenever a token you control enters, put a +1/+1 counter on this creature.
	WoeAddYourCardEntersTrigger(this, new CardTypeComparer(CardType::Token, false), &CWildwoodMentorCard::BeforeCounter);

	// Whenever this creature attacks, another target attacking creature gets +X/+X until end of turn, where X is this creature's power.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CWildwoodMentorCard::BeforePump, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
}

bool CWildwoodMentorCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

bool CWildwoodMentorCard::BeforePump(CAbilityAction* pAction)
{
	int nX = GET_INTEGER(GetPower());
	if (nX > 0)
		PumpCreature(pAction->GetAssociatedCard(), nX, nX);
	return false;
}

//____________________________________________________________________________
//
// Number of cards in the graveyard that are instant cards, sorcery cards, and/or have an Adventure (Hearth Elemental)
static int WoeCountHearthCards(CCard* pCard)
{
	CPlayer* pPlayer = pCard->GetController();
	if (!pPlayer)
		return 0;
	CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
	int nCount = 0;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCard* p = pGraveyard->GetAt(i);
		if ((p->GetCardType() & (CardType::Instant | CardType::Sorcery)).Any() || CAdventureSupport::Find(p))
			++nCount;
	}
	return nCount;
}

// Creates Rat (E) tokens (1/1 black Rat with "This token can't block.")
static void WoeCreateRats(CGame* pGame, CPlayer* pPlayer, int nCount)
{
	CreateTokens(pGame, pPlayer, _T("Rat (E)"), 55288, nCount);
}

//____________________________________________________________________________
//
CBelligerentOfTheBallCard::CBelligerentOfTheBallCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Belligerent of the Ball"), CardType::Creature, CREATURE_TYPE2(Ogre, Warrior), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(3))
{
	// Celebration - At the beginning of combat on your turn, if two or more nonland permanents entered the battlefield under your
	// control this turn, target creature you control gets +1/+0 and gains menace until end of turn.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::BeginningOfCombatStep, &CBelligerentOfTheBallCard::SetCombatContext,
		&CBelligerentOfTheBallCard::BeforePump, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CBelligerentOfTheBallCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return HasCelebration(GetController()) == TRUE;
}

bool CBelligerentOfTheBallCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 1, 0, CreatureKeyword::CantBeBlockedBy1);
	return false;
}

//____________________________________________________________________________
//
CBellowingBruiserCard::CBellowingBruiserCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bellowing Bruiser"), CardType::Creature, CREATURE_TYPE(Ogre), nID,
		_T("4") RED_MANA_TEXT, Power(4), Life(4))
	, m_Adventure(this)
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Beat a Path {2}{R}, Sorcery - Adventure: Up to two target creatures can't block this turn.
	counted_ptr<CTargetSpell> cpBeat(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("2") RED_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpBeat->GetTargeting()->SetSubjectCount(0, 2);
	cpBeat->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpBeat->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBellowingBruiserCard::BeforeBeat));
	m_Adventure.SetAdventureSpell(cpBeat.GetPointer(), _T("Beat a Path"));
	AddSpell(cpBeat.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("4") RED_MANA_TEXT);
}

bool CBellowingBruiserCard::BeforeBeat(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		PumpCreature(targets.GetAt(i), 0, 0, CreatureKeyword::CantBlock);
	return true;
}

//____________________________________________________________________________
//
CBoundaryLandsRangerCard::CBoundaryLandsRangerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Boundary Lands Ranger"), CardType::Creature, CREATURE_TYPE2(Human, Ranger), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// At the beginning of combat on your turn, if you control a creature with power 4 or greater, you may discard a card. If you do,
	// draw a card.
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CBoundaryLandsRangerCard::SetCombatContext,
		&CBoundaryLandsRangerCard::BeforeRummage);
}

bool CBoundaryLandsRangerCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return ControlsPowerFourCreature(GetController()) == TRUE;
}

bool CBoundaryLandsRangerCard::BeforeRummage(CAbilityAction* pAction)
{
	Rummage(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CChargingHooliganCard::CChargingHooliganCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Charging Hooligan"), CardType::Creature, CREATURE_TYPE2(Human, Peasant), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(3))
{
	// Whenever this creature attacks, it gets +1/+0 until end of turn for each attacking creature. If a Rat is attacking, this
	// creature gains trample until end of turn.
	AddSelfAttackTrigger(this, &CChargingHooliganCard::BeforePump);
}

bool CChargingHooliganCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer attackers;
	GetYourAttackers(pAction->GetController(), attackers);
	BOOL bRat = FALSE;
	for (int i = 0; i < attackers.GetSize(); ++i)
		if (CreatureTypeComparer(CREATURE_TYPE(Rat), false)(attackers.GetAt(i)))
			bRat = TRUE;
	PumpCreature(this, attackers.GetSize(), 0, bRat ? CreatureKeyword::Trample : CreatureKeyword::Null);
	return true;
}

//____________________________________________________________________________
//
CCharmingScoundrelCard::CCharmingScoundrelCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Charming Scoundrel"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(1))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CCharmingScoundrelCard::OnSelected))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// When this creature enters, choose one - Discard a card, then draw a card; or Create a Treasure token; or Create a Wicked Role
	// token attached to target creature you control.
	// (The target, up to one, is chosen when the ability triggers; the mode, when it resolves)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CCharmingScoundrelCard::BeforeChoose, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CCharmingScoundrelCard::BeforeChoose(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Discard a card, then draw a card");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("Create a Treasure token");
		entries.push_back(entry);
	}
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
	{
		SelectionEntry entry;
		entry.dwContext = 3;
		entry.strText.Format(_T("Create a Wicked Role token attached to %s"), pTarget->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController(), (DWORD)pTarget);
	return false;
}

void CCharmingScoundrelCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
		{
			DiscardCards(GetGame(), pSelectionPlayer, 1);
			DrawCards(GetGame(), pSelectionPlayer, 1);
		}
		else if (it->dwContext == 2)
			CreateTreasure(GetGame(), pSelectionPlayer, 1);
		else if (it->dwContext == 3)
			CreateRole(GetGame(), pSelectionPlayer, WICKED_ROLE_NAME, WICKED_ROLE_ID, (CCard*)dwContext1);
	}
}

//____________________________________________________________________________
//
CDecadentDragonCard::CDecadentDragonCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Decadent Dragon"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
{
	// Flying, trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever this creature attacks, create a Treasure token.
	AddSelfAttackTrigger(this, &CDecadentDragonCard::BeforeTreasure);

	// Not implemented: Expensive Taste {2}{B}, Instant - Adventure: Exile the top two cards of target opponent's library face down.
	// You may look at and play those cards for as long as they remain exiled. (cards can't be played from exile)
}

bool CDecadentDragonCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CEdgewallPackCard::CEdgewallPackCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Edgewall Pack"), CardType::Creature, CREATURE_TYPE(Dog), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(3))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// When this creature enters, create a 1/1 black Rat creature token with "This token can't block."
	AddEnterTrigger(this, &CEdgewallPackCard::BeforeRat);
}

bool CEdgewallPackCard::BeforeRat(CAbilityAction* pAction)
{
	WoeCreateRats(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CEmberethVeteranCard::CEmberethVeteranCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Embereth Veteran"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		RED_MANA_TEXT, Power(2), Life(1))
{
	// {1}, Sacrifice this creature: Create a Young Hero Role token attached to another target creature.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"), new AnyCreatureComparer, FALSE));
	cpAbility->GetTargeting()->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->AddSacrificeCost();
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEmberethVeteranCard::BeforeRole));
	AddAbility(cpAbility.GetPointer());
}

bool CEmberethVeteranCard::BeforeRole(CAbilityAction* pAction)
{
	CreateRole(GetGame(), pAction->GetController(), YOUNG_HERO_ROLE_NAME, YOUNG_HERO_ROLE_ID, pAction->GetAssociatedCard());
	return true;
}

//____________________________________________________________________________
//
CGoddricCloakedRevelerCard::CGoddricCloakedRevelerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Goddric, Cloaked Reveler"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Noble), nID,
		_T("1") RED_MANA_TEXT RED_MANA_TEXT, Power(3), Life(3))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Celebration - As long as two or more nonland permanents entered the battlefield under your control this turn, Goddric is a
	// Dragon with base power and toughness 4/4, flying, and "{R}: Dragons you control get +1/+0 until end of turn."
	// Partial: +1/+1 and flying (4/4); it doesn't become a Dragon nor gain the {R} ability.
	WoeAddCelebrationBonus(this, 1, 1, CreatureKeyword::Flying);
}

//____________________________________________________________________________
//
CGrabbyGiantCard::CGrabbyGiantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Grabby Giant"), CardType::Creature, CREATURE_TYPE(Giant), nID,
		_T("3") RED_MANA_TEXT, Power(4), Life(3))
	, m_Adventure(this)
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// {2}{R}, Sacrifice an artifact or land: Draw a card.
	m_SacrificeFilter.AddComparer(new CardTypeComparer(CardType::Artifact | CardType::_Land, false));
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") RED_MANA_TEXT));
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
		cpAbility->SetAbilityText(_T("Draw a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGrabbyGiantCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// That's Mine {1}{R}, Instant - Adventure: Create a Treasure token.
	counted_ptr<CGenericSpell> cpMine(::CreateObject<CGenericSpell>(this, AbilityType::Instant, _T("1") RED_MANA_TEXT));
	cpMine->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGrabbyGiantCard::BeforeMine));
	m_Adventure.SetAdventureSpell(cpMine.GetPointer(), _T("That's Mine"));
	AddSpell(cpMine.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("3") RED_MANA_TEXT);
}

bool CGrabbyGiantCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CGrabbyGiantCard::BeforeMine(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CGrandBallGuestCard::CGrandBallGuestCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Grand Ball Guest"), CardType::Creature, CREATURE_TYPE2(Human, Peasant), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// Celebration - This creature gets +1/+1 and has trample as long as two or more nonland permanents entered the battlefield under
	// your control this turn.
	WoeAddCelebrationBonus(this, 1, 1, CreatureKeyword::Trample);
}

//____________________________________________________________________________
//
CHarriedSpearguardCard::CHarriedSpearguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Harried Spearguard"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		RED_MANA_TEXT, Power(1), Life(1))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// When this creature dies, create a 1/1 black Rat creature token with "This token can't block."
	AddDiesTrigger(this, &CHarriedSpearguardCard::BeforeRat);
}

bool CHarriedSpearguardCard::BeforeRat(CAbilityAction* pAction)
{
	WoeCreateRats(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CHearthElementalCard::CHearthElementalCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hearth Elemental"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("5") RED_MANA_TEXT, Power(4), Life(5))
	, m_Adventure(this)
{
	// This spell costs {X} less to cast, where X is the number of cards in your graveyard that are instant cards, sorcery cards,
	// and/or have an Adventure. (Partial: not when cast from exile after its Adventure)
	AddCountReductionSpells(this, m_Reductions, 5, RED_MANA_TEXT, 1, &WoeCountHearthCards);

	// Stoke Genius {1}{R}, Sorcery - Adventure: Discard your hand, then draw two cards.
	counted_ptr<CGenericSpell> cpStoke(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, _T("1") RED_MANA_TEXT));
	cpStoke->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHearthElementalCard::BeforeStoke));
	m_Adventure.SetAdventureSpell(cpStoke.GetPointer(), _T("Stoke Genius"));
	AddSpell(cpStoke.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("5") RED_MANA_TEXT);
}

bool CHearthElementalCard::BeforeStoke(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	CCountedCardContainer cards;
	for (int i = 0; i < pHand->GetSize(); ++i)
		cards.AddCard(pHand->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < cards.GetSize(); ++i)
		CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pController).ApplyTo(cards.GetAt(i));
	DrawCards(GetGame(), pController, 2);
	return true;
}

//____________________________________________________________________________
//
CImodanesRecruiterCard::CImodanesRecruiterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Imodane's Recruiter"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(2))
	, m_Adventure(this)
{
	// When this creature enters, creatures you control get +1/+0 and gain haste until end of turn.
	AddEnterTrigger(this, &CImodanesRecruiterCard::BeforePump);

	// Train Troops {4}{W}, Sorcery - Adventure: Create two 2/2 white Knight creature tokens with vigilance.
	counted_ptr<CGenericSpell> cpTroops(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, _T("4") WHITE_MANA_TEXT));
	cpTroops->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CImodanesRecruiterCard::BeforeTroops));
	m_Adventure.SetAdventureSpell(cpTroops.GetPointer(), _T("Train Troops"));
	AddSpell(cpTroops.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("2") RED_MANA_TEXT);
}

bool CImodanesRecruiterCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		PumpCreature(creatures.GetAt(i), 1, 0, CreatureKeyword::Haste);
	return true;
}

bool CImodanesRecruiterCard::BeforeTroops(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), KNIGHT_E_TOKEN_NAME, KNIGHT_E_TOKEN_ID, 2);
	return true;
}

//____________________________________________________________________________
//
CImodaneThePyrohammerCard::CImodaneThePyrohammerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Imodane, the Pyrohammer"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Knight), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
{
	// Whenever an instant or sorcery spell you control that targets only a single creature deals damage to that creature, Imodane deals
	// that much damage to each opponent.
	// Partial: any instant or sorcery spell you control that deals damage to a creature (the number of targets isn't checked).
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::CreatureEventCallback, &CWhenDamageDealt::SetCreatureEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CImodaneThePyrohammerCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CImodaneThePyrohammerCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CImodaneThePyrohammerCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CCreatureCard* pToCreature, Damage damage) const
{
	if (!pFromCard || pFromCard->GetController() != GetController())
		return false;
	if (!(pFromCard->GetCardType() & (CardType::Instant | CardType::Sorcery)).Any())
		return false;
	int nDamage = -(int)damage.m_nLifeDelta;
	if (nDamage <= 0)
		return false;
	triggerContext.nValue1 = (DWORD)nDamage;
	return true;
}

bool CImodaneThePyrohammerCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), GetTriggerValue1(pAction));
	return true;
}

//____________________________________________________________________________
//
CKellanTheFaeBloodedCard::CKellanTheFaeBloodedCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kellan, the Fae-Blooded"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Faerie), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(2))
	, m_Adventure(this)
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// Other creatures you control get +1/+0 for each Aura and Equipment attached to Kellan.
	// (one +1/+0 bonus for each number of attachments, up to six)
	for (int n = 1; n <= 6; ++n)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new WoeKellanAttachmentsComparer(this, n), Power(+1), Life(+0), CreatureKeyword::Null));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Birthright Boon {1}{W}, Sorcery - Adventure: Search your library for an Aura or Equipment card, reveal it, put it into your hand,
	// then shuffle.
	m_SearchFilter.AddComparer(new CardTypeComparer(CardType::_Aura | CardType::Equipment, false));
	counted_ptr<CGenericSpell> cpBoon(::CreateObject<CGenericSpell>(this, AbilityType::Sorcery, _T("1") WHITE_MANA_TEXT));
	cpBoon->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKellanTheFaeBloodedCard::BeforeSearch));
	m_Adventure.SetAdventureSpell(cpBoon.GetPointer(), _T("Birthright Boon"));
	AddSpell(cpBoon.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("2") RED_MANA_TEXT);
}

bool CKellanTheFaeBloodedCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_SearchFilter);
	return true;
}

//____________________________________________________________________________
//
CMerryBardsCard::CMerryBardsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Merry Bards"), CardType::Creature, CREATURE_TYPE2(Human, Bard), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, you may pay {1}. When you do, create a Young Hero Role token attached to target creature you control.
	// (The target is chosen when the ability triggers)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1"));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMerryBardsCard::BeforeRole));
	AddAbility(cpAbility.GetPointer());
}

bool CMerryBardsCard::BeforeRole(CAbilityAction* pAction)
{
	CreateRole(GetGame(), pAction->GetController(), YOUNG_HERO_ROLE_NAME, YOUNG_HERO_ROLE_ID, pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
//
CMinecartDaredevilCard::CMinecartDaredevilCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Minecart Daredevil"), CardType::Creature, CREATURE_TYPE2(Dwarf, Knight), nID,
		_T("2") RED_MANA_TEXT, Power(4), Life(2))
	, m_Adventure(this)
{
	// Ride the Rails {1}{R}, Instant - Adventure: Target creature gets +2/+1 until end of turn.
	counted_ptr<CTargetSpell> cpRide(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") RED_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpRide->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpRide->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMinecartDaredevilCard::BeforeRide));
	m_Adventure.SetAdventureSpell(cpRide.GetPointer(), _T("Ride the Rails"));
	AddSpell(cpRide.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("2") RED_MANA_TEXT);
}

bool CMinecartDaredevilCard::BeforeRide(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 2, 1);
	return true;
}

//____________________________________________________________________________
//
COgreChitterlordCard::COgreChitterlordCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ogre Chitterlord"), CardType::Creature, CREATURE_TYPE2(Ogre, Warrior), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(6), Life(5))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever this creature enters or attacks, create two 1/1 black Rat creature tokens with "This token can't block." Then if you
	// control five or more Rats, each Rat you control gets +2/+0 until end of turn.
	AddEnterTrigger(this, &COgreChitterlordCard::BeforeRats);
	AddSelfAttackTrigger(this, &COgreChitterlordCard::BeforeRats);
}

bool COgreChitterlordCard::BeforeRats(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	WoeCreateRats(GetGame(), pController, 2);

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pController, TRUE, creatures);
	CCountedCardContainer rats;
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (CreatureTypeComparer(CREATURE_TYPE(Rat), false)(creatures.GetAt(i)))
			rats.AddCard(creatures.GetAt(i), CardPlacement::Top);
	if (rats.GetSize() >= 5)
		for (int i = 0; i < rats.GetSize(); ++i)
			PumpCreature(rats.GetAt(i), 2, 0);
	return true;
}

//____________________________________________________________________________
//
CPicnicRuinerCard::CPicnicRuinerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Picnic Ruiner"), CardType::Creature, CREATURE_TYPE2(Goblin, Rogue), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
	, m_Adventure(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CPicnicRuinerCard::OnSelected))
{
	// Whenever this creature attacks while you control a creature with power 4 or greater, this creature gains double strike until end
	// of turn.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
							   CWhenSelfAttackedBlocked::AttackEventCallback,
							   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPicnicRuinerCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPicnicRuinerCard::BeforeDoubleStrike));
		AddAbility(cpAbility.GetPointer());
	}

	// Stolen Goodies {3}{G}, Sorcery - Adventure: Distribute three +1/+1 counters among any number of target creatures you control.
	// (The counters are distributed when it resolves, one at a time)
	counted_ptr<CTargetSpell> cpGoodies(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("3") GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpGoodies->GetTargeting()->SetIncludeControllerCardsOnly();
	cpGoodies->GetTargeting()->SetSubjectCount(1, 3);
	cpGoodies->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpGoodies->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPicnicRuinerCard::BeforeGoodies));
	m_Adventure.SetAdventureSpell(cpGoodies.GetPointer(), _T("Stolen Goodies"));
	AddSpell(cpGoodies.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("1") RED_MANA_TEXT);
}

bool CPicnicRuinerCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return ControlsPowerFourCreature(GetController()) == TRUE;
}

bool CPicnicRuinerCard::BeforeDoubleStrike(CAbilityAction* pAction)
{
	PumpCreature(this, 0, 0, CreatureKeyword::DoubleStrike);
	return true;
}

bool CPicnicRuinerCard::BeforeGoodies(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);

	while (m_Targets.GetSize() > 0)
		m_Targets.RemoveCard(m_Targets.GetAt(0));
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			m_Targets.AddCard(targets.GetAt(i), CardPlacement::Top);

	if (m_Targets.GetSize() == 1)
		AddPlusCounter(m_Targets.GetAt(0), 3);
	else if (m_Targets.GetSize() > 1)
		RequestCounter(pAction->GetController(), 3);
	return true;
}

void CPicnicRuinerCard::RequestCounter(CPlayer* pController, int nRemaining)
{
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < m_Targets.GetSize(); ++i)
	{
		CCard* pCard = m_Targets.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put a +1/+1 counter on %s (%d left)"), pCard->GetCardName(TRUE), nRemaining);
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController, (DWORD)nRemaining);
}

void CPicnicRuinerCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			AddPlusCounter((CCard*)it->dwContext, 1);

	int nRemaining = (int)dwContext1 - 1;
	if (nRemaining > 0)
		RequestCounter(pSelectionPlayer, nRemaining);
}

//____________________________________________________________________________
//
CRagingBattleMouseCard::CRagingBattleMouseCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Raging Battle Mouse"), CardType::Creature, CREATURE_TYPE(Mouse), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1))
{
	// Not implemented: The second spell you cast each turn costs {1} less to cast. (no cost reduction for other spells by order)

	// Celebration - At the beginning of combat on your turn, if two or more nonland permanents entered the battlefield under your
	// control this turn, target creature you control gets +1/+1 until end of turn.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::BeginningOfCombatStep, &CRagingBattleMouseCard::SetCombatContext,
		&CRagingBattleMouseCard::BeforePump, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CRagingBattleMouseCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return HasCelebration(GetController()) == TRUE;
}

bool CRagingBattleMouseCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 1, 1);
	return false;
}

//____________________________________________________________________________
//
CRatcatcherTraineeCard::CRatcatcherTraineeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ratcatcher Trainee"), CardType::Creature, CREATURE_TYPE2(Human, Peasant), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1))
	, m_Adventure(this)
{
	// During your turn, this creature has first strike.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new WoeSelfYourTurnComparer(this), Power(+0), Life(+0), CreatureKeyword::FirstStrike));
		AddAbility(cpAbility.GetPointer());
	}

	// Pest Problem {2}{R}, Instant - Adventure: Create two 1/1 black Rat creature tokens with "This token can't block."
	counted_ptr<CGenericSpell> cpPest(::CreateObject<CGenericSpell>(this, AbilityType::Instant, _T("2") RED_MANA_TEXT));
	cpPest->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRatcatcherTraineeCard::BeforePest));
	m_Adventure.SetAdventureSpell(cpPest.GetPointer(), _T("Pest Problem"));
	AddSpell(cpPest.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("1") RED_MANA_TEXT);
}

bool CRatcatcherTraineeCard::BeforePest(CAbilityAction* pAction)
{
	WoeCreateRats(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CRealmScorcherHellkiteCard::CRealmScorcherHellkiteCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Realm-Scorcher Hellkite"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(6))
	, m_Bargain(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CRealmScorcherHellkiteCard::OnSelected))
{
	// Bargain. Flying, haste
	m_Bargain.AddBargainPermanent();
	GetCreatureKeyword()->AddHaste(FALSE);

	// When this creature enters, if it was bargained, add four mana in any combination of colors.
	AddEnterIfTrigger(this, &CRealmScorcherHellkiteCard::SetBargainContext, &CRealmScorcherHellkiteCard::BeforeMana);

	// {1}{R}: This creature deals 1 damage to any target.
	CActivatedAbility<CTargetSpell>* pAbility = AddAnyTargetAbility(this, _T("1") RED_MANA_TEXT, FALSE, &CRealmScorcherHellkiteCard::BeforeDamage);
	SetAnyTarget(pAbility->GetTargeting());
}

bool CRealmScorcherHellkiteCard::SetBargainContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && m_Bargain.WasBargained();
}

bool CRealmScorcherHellkiteCard::BeforeMana(CAbilityAction* pAction)
{
	RequestMana(pAction->GetController(), 4);
	return true;
}

// One mana at a time (four selections)
void CRealmScorcherHellkiteCard::RequestMana(CPlayer* pController, int nRemaining)
{
	static LPCTSTR s_Colors[] = { _T("white"), _T("blue"), _T("black"), _T("red"), _T("green") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 5; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)i;
		entry.strText.Format(_T("Add one %s mana (%d left)"), s_Colors[i], nRemaining);
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController, (DWORD)nRemaining);
}

void CRealmScorcherHellkiteCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		LPCTSTR strMana = WHITE_MANA_TEXT;
		switch (it->dwContext)
		{
			case 1: strMana = BLUE_MANA_TEXT; break;
			case 2: strMana = BLACK_MANA_TEXT; break;
			case 3: strMana = RED_MANA_TEXT; break;
			case 4: strMana = GREEN_MANA_TEXT; break;
		}
		CManaPoolModifier pModifier = CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(strMana));
		pModifier.ApplyTo(pSelectionPlayer);
	}

	int nRemaining = (int)dwContext1 - 1;
	if (nRemaining > 0)
		RequestMana(pSelectionPlayer, nRemaining);
}

bool CRealmScorcherHellkiteCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 1);
	return false;
}

//____________________________________________________________________________
//
CRedcapGutterDwellerCard::CRedcapGutterDwellerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Redcap Gutter-Dweller"), CardType::Creature, CREATURE_TYPE2(Goblin, Warrior), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(3), Life(3))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// When this creature enters, create two 1/1 black Rat creature tokens with "This token can't block."
	AddEnterTrigger(this, &CRedcapGutterDwellerCard::BeforeRats);

	// At the beginning of your upkeep, you may sacrifice another creature. If you do, put a +1/+1 counter on this creature and exile
	// the top card of your library. You may play that card this turn.
	// Partial: the top card of the library isn't exiled (cards can't be played from exile).
	m_SacrificeFilter.AddComparer(new AnyCreatureComparer);
	m_SacrificeFilter.AddNegateComparer(new SpecificCardComparer(this));
	AddStepTrigger<CRedcapGutterDwellerCard>(this, NodeId::UpkeepStep, false, NULL, &CRedcapGutterDwellerCard::BeforeSacrifice);
}

bool CRedcapGutterDwellerCard::BeforeRats(CAbilityAction* pAction)
{
	WoeCreateRats(GetGame(), pAction->GetController(), 2);
	return true;
}

bool CRedcapGutterDwellerCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = m_SacrificeFilter.CountIncluded(pBattlefield->GetCardContainer());
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 0, 1, &m_SacrificeFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	if (m_SacrificeFilter.CountIncluded(pBattlefield->GetCardContainer()) < nBefore)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CRedcapThiefCard::CRedcapThiefCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Redcap Thief"), CardType::Creature, CREATURE_TYPE2(Goblin, Rogue), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3))
{
	// When this creature enters, create a Treasure token.
	AddEnterTrigger(this, &CRedcapThiefCard::BeforeTreasure);
}

bool CRedcapThiefCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CScaldingViperCard::CScaldingViperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scalding Viper"), CardType::Creature, CREATURE_TYPE2(Elemental, Snake), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1))
	, m_Adventure(this)
{
	// Whenever an opponent casts a spell with mana value 3 or less, this creature deals 1 damage to that player.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorOpponentsOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CScaldingViperCard::SetSpellContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CScaldingViperCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}

	// Steam Clean {1}{U}, Sorcery - Adventure: Return target nonland permanent to its owner's hand.
	counted_ptr<CTargetSpell> cpSteam(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") BLUE_MANA_TEXT,
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE));
	cpSteam->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSteam->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CScaldingViperCard::BeforeSteam));
	m_Adventure.SetAdventureSpell(cpSteam.GetPointer(), _T("Steam Clean"));
	AddSpell(cpSteam.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("1") RED_MANA_TEXT);
}

bool CScaldingViperCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (!pCard || (int)pCard->GetConvertedManaCost() > 3)
		return false;
	triggerContext.nValue1 = (DWORD)pCard->GetController();
	return true;
}

bool CScaldingViperCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)GetTriggerValue1(pAction);
	if (pPlayer)
		DealDamageToPlayer(this, pPlayer, 1);
	return true;
}

bool CScaldingViperCard::BeforeSteam(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	return true;
}

//____________________________________________________________________________
//
CSkewerSlingerCard::CSkewerSlingerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skewer Slinger"), CardType::Creature, CREATURE_TYPE2(Dwarf, Knight), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(3))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Whenever this creature blocks or becomes blocked by a creature, this creature deals 1 damage to that creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::BlockEventCallback2,
						   &CWhenSelfAttackedBlocked::SetBlockingOrBlockedEachTimeEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSkewerSlingerCard::SetBlockContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSkewerSlingerCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CSkewerSlingerCard::SetBlockContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature, BOOL bBlocking,
	CCreatureCard* pOther, int nCount, int nIndex) const
{
	if (!pOther)
		return false;
	triggerContext.nValue1 = (DWORD)pOther;
	return true;
}

bool CSkewerSlingerCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreature(this, (CCard*)GetTriggerValue1(pAction), 1);
	return true;
}

//____________________________________________________________________________
//
CTatteredRatterCard::CTatteredRatterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tattered Ratter"), CardType::Creature, CREATURE_TYPE2(Human, Peasant), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// Whenever a Rat you control becomes blocked, it gets +2/+0 until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::EventCallback, &CWhenAttackedBlocked::SetBlockedEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTatteredRatterCard::SetBlockedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTatteredRatterCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CTatteredRatterCard::SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature) const
{
	if (!pCreature || pCreature->GetController() != GetController())
		return false;
	if (!CreatureTypeComparer(CREATURE_TYPE(Rat), false)(pCreature))
		return false;
	triggerContext.nValue1 = (DWORD)pCreature;
	return true;
}

bool CTatteredRatterCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature((CCard*)GetTriggerValue1(pAction), 2, 0);
	return true;
}

//____________________________________________________________________________
//
CTwoHeadedHunterCard::CTwoHeadedHunterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Two-Headed Hunter"), CardType::Creature, CREATURE_TYPE(Giant), nID,
		_T("4") RED_MANA_TEXT, Power(5), Life(4))
	, m_Adventure(this)
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Twice the Rage {1}{R}, Instant - Adventure: Target creature gains double strike until end of turn.
	counted_ptr<CTargetSpell> cpRage(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") RED_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpRage->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpRage->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTwoHeadedHunterCard::BeforeRage));
	m_Adventure.SetAdventureSpell(cpRage.GetPointer(), _T("Twice the Rage"));
	AddSpell(cpRage.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("4") RED_MANA_TEXT);
}

bool CTwoHeadedHunterCard::BeforeRage(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 0, 0, CreatureKeyword::DoubleStrike);
	return true;
}

//____________________________________________________________________________
//
CUnrulyCatapultCard::CUnrulyCatapultCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Unruly Catapult"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("2") RED_MANA_TEXT, Power(0), Life(4))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// {T}: This creature deals 1 damage to each opponent.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("1 damage to each opponent. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUnrulyCatapultCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you cast an instant or sorcery spell, untap this creature.
	AddInstantSorceryCastTrigger(this, &CUnrulyCatapultCard::BeforeUntap);
}

bool CUnrulyCatapultCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 1);
	return true;
}

bool CUnrulyCatapultCard::BeforeUntap(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(FALSE).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
// "Each opponent loses nLife life"
static void WoeEachOpponentLosesLife(CCard* pSource, CPlayer* pPlayer, int nLife)
{
	CGame* pGame = pSource->GetGame();
	for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = pGame->GetPlayer(ip);
		if (pOpponent != pPlayer)
			LoseLife(pSource, pOpponent, nLife);
	}
}

//____________________________________________________________________________
//
CAshioksReaperCard::CAshioksReaperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ashiok's Reaper"), CardType::Creature, CREATURE_TYPE(Nightmare), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(3))
{
	// Whenever an enchantment you control is put into a graveyard from the battlefield, draw a card.
	WoeAddEnchantmentDiesTrigger(this, &CAshioksReaperCard::BeforeDraw);
}

bool CAshioksReaperCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBarrowNaughtyCard::CBarrowNaughtyCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Barrow Naughty"), CardType::Creature, CREATURE_TYPE(Faerie), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(3))
{
	// This creature has lifelink as long as you control another Faerie.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new SpecificCardComparer(this), Power(+0), Life(+0), CreatureKeyword::Null));
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Lifelink);
		cpAbility->SetConditionWork();
		cpAbility->GetConditionFilter().AddComparer(new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Faerie), false),
			new NegateCardComparer(new SpecificCardComparer(this))));
		cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
		cpAbility->SetConditionValue(1);
		AddAbility(cpAbility.GetPointer());
	}

	// {2}{B}: This creature gets +1/+0 until end of turn.
	AddPumpAbility(this, _T("2") BLACK_MANA_TEXT, _T("+1/+0 until end of turn. Activates"), &CBarrowNaughtyCard::BeforePump);
}

bool CBarrowNaughtyCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 0);
	return true;
}

//____________________________________________________________________________
//
CCallousSellSwordCard::CCallousSellSwordCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Callous Sell-Sword"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
	, m_Adventure(this)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CCallousSellSwordCard::OnZoneChanged))
{
	// This creature enters with a +1/+1 counter on it for each creature that died under your control this turn.
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// Burn Together {R}, Sorcery - Adventure: Target creature you control deals damage equal to its power to any other target. Then
	// sacrifice it.
	counted_ptr<CDoubleTargetSpell> cpBurn(::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery, RED_MANA_TEXT,
		new AnyCreatureComparer, FALSE, new AnyCreatureComparer, TRUE, _T("")));
	cpBurn->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpBurn->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	SetAnyTarget(cpBurn->GetTargeting2());
	cpBurn->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpBurn->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCallousSellSwordCard::BeforeBurn));
	m_Adventure.SetAdventureSpell(cpBurn.GetPointer(), _T("Burn Together"));
	AddSpell(cpBurn.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("1") BLACK_MANA_TEXT);
}

void CCallousSellSwordCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield)
		return;
	int nDied = GetController()->GetCertainTypeDiedCount(CardType::Creature);
	if (nDied > 0)
		AddPlusCounter(this, nDied);
}

bool CCallousSellSwordCard::BeforeBurn(CAbilityAction* pAction)
{
	CCard* pCreature = WoeTargetCard(pAction, 1);
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return true;
	CCreatureCard* pAttacker = dynamic_cast<CCreatureCard*>(pCreature);
	int nPower = pAttacker ? (int)pAttacker->GetPower() : 0;

	const CSubjectGroup* pGroup = WoeTargetGroup(pAction, 2);
	CCard* pOther = WoeTargetCard(pAction, 2);
	if (pOther && pOther->GetZoneId() == ZoneId::Battlefield)
	{
		if (pOther->GetCardType().IsCreature())
			DealDamageToCreature(pCreature, pOther, nPower);
		else if (nPower > 0)
			CCardCounterModifier((pOther->GetCardType() & CardType::Battle).Any() ? DEFENSE_COUNTER : LOYALTY_COUNTER, -nPower).ApplyTo(pOther);
	}
	else if (pGroup && pGroup->PlayerSubjectBegin() != pGroup->PlayerSubjectEnd())
		DealDamageToPlayer(pCreature, const_cast<CPlayer*>(pGroup->GetFirstPlayerSubject()), nPower);

	if (pCreature->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pAction->GetController()).ApplyTo(pCreature);
	return true;
}

//____________________________________________________________________________
//
CConceitedWitchCard::CConceitedWitchCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Conceited Witch"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
	, m_Adventure(this)
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Price of Beauty {B}, Sorcery - Adventure: Create a Wicked Role token attached to target creature you control.
	counted_ptr<CTargetSpell> cpPrice(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, BLACK_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpPrice->GetTargeting()->SetIncludeControllerCardsOnly();
	cpPrice->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpPrice->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CConceitedWitchCard::BeforeRole));
	m_Adventure.SetAdventureSpell(cpPrice.GetPointer(), _T("Price of Beauty"));
	AddSpell(cpPrice.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("2") BLACK_MANA_TEXT);
}

bool CConceitedWitchCard::BeforeRole(CAbilityAction* pAction)
{
	CreateRole(GetGame(), pAction->GetController(), WICKED_ROLE_NAME, WICKED_ROLE_ID, pAction->GetAssociatedCard());
	return true;
}

//____________________________________________________________________________
//
CCruelSomnophageCard::CCruelSomnophageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cruel Somnophage"), CardType::Creature, CREATURE_TYPE(Nightmare), nID,
		_T("1") BLACK_MANA_TEXT, Power(0), Life(0))
	, m_Adventure(this)
{
	// Cruel Somnophage's power and toughness are each equal to the number of creature cards in all graveyards.
	// (as Lord of Extinction in Alara Reborn)
	{
		counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
			::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Graveyard, new CardTypeComparer(CardType::Creature, false)));
		cpAbility->SetListenToAllPlayersZones();
		AddAbility(cpAbility.GetPointer());
	}

	// Can't Wake Up {1}{U}, Sorcery - Adventure: Target player mills four cards.
	counted_ptr<CTargetSpell> cpWake(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") BLUE_MANA_TEXT, new FalseCardComparer, TRUE));
	cpWake->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpWake->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCruelSomnophageCard::BeforeMill));
	m_Adventure.SetAdventureSpell(cpWake.GetPointer(), _T("Can't Wake Up"));
	AddSpell(cpWake.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("1") BLACK_MANA_TEXT);
}

bool CCruelSomnophageCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		Mill(pPlayer, 4);
	return true;
}

//____________________________________________________________________________
//
CDevouringSugarmawCard::CDevouringSugarmawCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Devouring Sugarmaw"), CardType::Creature, CREATURE_TYPE(Horror), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(6), Life(6))
	, m_Adventure(this)
{
	// Menace, trample
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);

	// At the beginning of your upkeep, you may sacrifice an artifact, enchantment, or token. If you don't, tap this creature.
	m_SacrificeFilter.AddComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment | CardType::Token, false));
	AddStepTrigger<CDevouringSugarmawCard>(this, NodeId::UpkeepStep, false, NULL, &CDevouringSugarmawCard::BeforeUpkeep);

	// Have for Dinner {1}{W}, Instant - Adventure: Create a 1/1 white Human creature token and a Food token.
	counted_ptr<CGenericSpell> cpDinner(::CreateObject<CGenericSpell>(this, AbilityType::Instant, _T("1") WHITE_MANA_TEXT));
	cpDinner->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDevouringSugarmawCard::BeforeDinner));
	m_Adventure.SetAdventureSpell(cpDinner.GetPointer(), _T("Have for Dinner"));
	AddSpell(cpDinner.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT);
}

bool CDevouringSugarmawCard::BeforeUpkeep(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = m_SacrificeFilter.CountIncluded(pBattlefield->GetCardContainer());
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 0, 1, &m_SacrificeFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	if (m_SacrificeFilter.CountIncluded(pBattlefield->GetCardContainer()) >= nBefore && GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(this);
	return true;
}

bool CDevouringSugarmawCard::BeforeDinner(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), HUMAN_A_TOKEN_NAME, HUMAN_A_TOKEN_ID, 1);
	CreateFood(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CDreamSpoilersCard::CDreamSpoilersCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Dream Spoilers"), CardType::Creature, CREATURE_TYPE2(Faerie, Warlock), nID,
		_T("3") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Whenever you cast a spell during an opponent's turn, up to one target creature an opponent controls gets -1/-1 until end of turn.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting().SetSubjectCount(0, 1);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDreamSpoilersCard::SetSpellContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDreamSpoilersCard::BeforeShrink));
	AddAbility(cpAbility.GetPointer());
}

bool CDreamSpoilersCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return GetGame()->GetActivePlayer() != GetController();
}

bool CDreamSpoilersCard::BeforeShrink(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), -1, -1);
	return false;
}

//____________________________________________________________________________
//
CExperimentalConfectionerCard::CExperimentalConfectionerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Experimental Confectioner"), CardType::Creature, CREATURE_TYPE2(Human, Peasant), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
{
	// When this creature enters, create a Food token.
	AddEnterTrigger(this, &CExperimentalConfectionerCard::BeforeFood);

	// Whenever you sacrifice a Food, create a 1/1 black Rat creature token with "This token can't block."
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Food, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CExperimentalConfectionerCard::SetSacrificeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CExperimentalConfectionerCard::BeforeRat));
	AddAbility(cpAbility.GetPointer());
}

bool CExperimentalConfectionerCard::BeforeFood(CAbilityAction* pAction)
{
	CreateFood(this, pAction->GetController(), 1);
	return true;
}

bool CExperimentalConfectionerCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Sacrifice;
}

bool CExperimentalConfectionerCard::BeforeRat(CAbilityAction* pAction)
{
	WoeCreateRats(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CFaerieDreamthiefCard::CFaerieDreamthiefCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Faerie Dreamthief"), CardType::Creature, CREATURE_TYPE2(Faerie, Warlock), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
	, m_SelfFilter(_T("this card"), _T("this card"), new SpecificCardComparer(this))
{
	// When this creature enters, surveil 1.
	AddEnterTrigger(this, &CFaerieDreamthiefCard::BeforeSurveil);

	// {2}{B}, Exile this card from your graveyard: You draw a card and you lose 1 life.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLACK_MANA_TEXT));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_SelfFilter);
	cpAbility->SetAbilityText(_T("Draw a card and lose 1 life. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFaerieDreamthiefCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CFaerieDreamthiefCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

bool CFaerieDreamthiefCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	LoseLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CFellHorsemanCard::CFellHorsemanCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fell Horseman"), CardType::Creature, CREATURE_TYPE2(Zombie, Knight), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(3))
	, m_Adventure(this)
{
	// When this creature dies, put it on the bottom of its owner's library.
	AddDiesTrigger(this, &CFellHorsemanCard::BeforeBottom);

	// Deathly Ride {1}{B}, Sorcery - Adventure: Return target creature card from your graveyard to your hand.
	counted_ptr<CTargetSpell> cpRide(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") BLACK_MANA_TEXT,
		new CardTypeComparer(CardType::Creature, false), FALSE));
	cpRide->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpRide->GetTargeting()->SetIncludeControllerCardsOnly();
	cpRide->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpRide->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFellHorsemanCard::BeforeRide));
	m_Adventure.SetAdventureSpell(cpRide.GetPointer(), _T("Deathly Ride"));
	AddSpell(cpRide.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("3") BLACK_MANA_TEXT);
}

bool CFellHorsemanCard::BeforeBottom(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others, pAction->GetController());
		pModifier.SetToTop(FALSE);
		pModifier.ApplyTo(this);
	}
	return true;
}

bool CFellHorsemanCard::BeforeRide(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	return true;
}

//____________________________________________________________________________
//
CGumdropPoisonerCard::CGumdropPoisonerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gumdrop Poisoner"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
	, m_Adventure(this)
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// When this creature enters, up to one target creature gets -X/-X until end of turn, where X is the amount of life you gained this
	// turn. (X is counted when it resolves)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CGumdropPoisonerCard::BeforeShrink, false, Characteristic::Negative);
	pTargeting->SetSubjectCount(0, 1);

	// Tempt with Treats {B}, Instant - Adventure: Create a Food token.
	counted_ptr<CGenericSpell> cpTreats(::CreateObject<CGenericSpell>(this, AbilityType::Instant, BLACK_MANA_TEXT));
	cpTreats->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGumdropPoisonerCard::BeforeTreats));
	m_Adventure.SetAdventureSpell(cpTreats.GetPointer(), _T("Tempt with Treats"));
	AddSpell(cpTreats.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("2") BLACK_MANA_TEXT);
}

bool CGumdropPoisonerCard::BeforeShrink(CAbilityAction* pAction)
{
	int nX = GET_INTEGER(pAction->GetController()->GetLifeGainThisTurn());
	if (nX > 0)
		PumpCreature(pAction->GetAssociatedCard(), -nX, -nX);
	return false;
}

bool CGumdropPoisonerCard::BeforeTreats(CAbilityAction* pAction)
{
	CreateFood(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CHighFaeNegotiatorCard::CHighFaeNegotiatorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("High Fae Negotiator"), CardType::Creature, CREATURE_TYPE2(Faerie, Warlock), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(5))
	, m_Bargain(this)
{
	// Bargain. Flying
	m_Bargain.AddBargainPermanent();

	// When this creature enters, if it was bargained, each opponent loses 3 life and you gain 3 life.
	AddEnterIfTrigger(this, &CHighFaeNegotiatorCard::SetBargainContext, &CHighFaeNegotiatorCard::BeforeDrain);
}

bool CHighFaeNegotiatorCard::SetBargainContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && m_Bargain.WasBargained();
}

bool CHighFaeNegotiatorCard::BeforeDrain(CAbilityAction* pAction)
{
	WoeEachOpponentLosesLife(this, pAction->GetController(), 3);
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CLordSkittersButcherCard::CLordSkittersButcherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lord Skitter's Butcher"), CardType::Creature, CREATURE_TYPE2(Rat, Peasant), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CLordSkittersButcherCard::OnSelected))
{
	// When this creature enters, choose one - Create a 1/1 black Rat creature token with "This token can't block."; or You may
	// sacrifice another creature. If you do, scry 2, then draw a card.; or Creatures you control gain menace until end of turn.
	m_SacrificeFilter.AddComparer(new AnyCreatureComparer);
	m_SacrificeFilter.AddNegateComparer(new SpecificCardComparer(this));
	AddEnterTrigger(this, &CLordSkittersButcherCard::BeforeChoose);
}

bool CLordSkittersButcherCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Create a 1/1 black Rat creature token");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("You may sacrifice another creature. If you do, scry 2, then draw a card");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 3;
		entry.strText = _T("Creatures you control gain menace until end of turn");
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CLordSkittersButcherCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
			WoeCreateRats(GetGame(), pSelectionPlayer, 1);
		else if (it->dwContext == 2)
		{
			CZone* pBattlefield = pSelectionPlayer->GetZoneById(ZoneId::Battlefield);
			int nBefore = m_SacrificeFilter.CountIncluded(pBattlefield->GetCardContainer());
			ChooseAndMove(GetGame(), pSelectionPlayer, ZoneId::Battlefield, 0, 1, &m_SacrificeFilter, ZoneId::Graveyard, MoveType::Sacrifice);
			if (m_SacrificeFilter.CountIncluded(pBattlefield->GetCardContainer()) < nBefore)
			{
				CScryModifier(GetGame(), 2, this).ApplyTo(pSelectionPlayer);
				DrawCards(GetGame(), pSelectionPlayer, 1);
			}
		}
		else if (it->dwContext == 3)
		{
			CCountedCardContainer creatures;
			GetCreatures(GetGame(), pSelectionPlayer, TRUE, creatures);
			for (int i = 0; i < creatures.GetSize(); ++i)
				PumpCreature(creatures.GetAt(i), 0, 0, CreatureKeyword::CantBeBlockedBy1);
		}
	}
}

//____________________________________________________________________________
//
CLordSkitterSewerKingCard::CLordSkitterSewerKingCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lord Skitter, Sewer King"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Rat, Noble), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(3))
{
	// Whenever another Rat you control enters, exile up to one target card from an opponent's graveyard.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Rat), false));
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new TrueCardComparer);
		cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
		cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
		cpAbility->GetTargeting().SetSubjectCount(0, 1);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLordSkitterSewerKingCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of combat on your turn, create a 1/1 black Rat creature token with "This token can't block."
	AddStepTrigger<CLordSkitterSewerKingCard>(this, NodeId::BeginningOfCombatStep, false, NULL, &CLordSkitterSewerKingCard::BeforeRat);
}

bool CLordSkitterSewerKingCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	return false;
}

bool CLordSkitterSewerKingCard::BeforeRat(CAbilityAction* pAction)
{
	WoeCreateRats(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CMalevolentWitchkiteCard::CMalevolentWitchkiteCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Malevolent Witchkite"), CardType::Creature, CREATURE_TYPE2(Dragon, Warlock), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(4))
{
	// When this creature enters, sacrifice any number of artifacts, enchantments, and/or tokens, then draw that many cards.
	m_SacrificeFilter.AddComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment | CardType::Token, false));
	AddEnterTrigger(this, &CMalevolentWitchkiteCard::BeforeSacrifice);
}

bool CMalevolentWitchkiteCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = m_SacrificeFilter.CountIncluded(pBattlefield->GetCardContainer());
	if (nBefore <= 0)
		return true;
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 0, nBefore, &m_SacrificeFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	int nSacrificed = nBefore - m_SacrificeFilter.CountIncluded(pBattlefield->GetCardContainer());
	if (nSacrificed > 0)
		DrawCards(GetGame(), pController, nSacrificed);
	return true;
}

//____________________________________________________________________________
//
CMintstrosityCard::CMintstrosityCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mintstrosity"), CardType::Creature, CREATURE_TYPE(Horror), nID,
		_T("1") BLACK_MANA_TEXT, Power(3), Life(1))
{
	// When this creature dies, create a Food token.
	AddDiesTrigger(this, &CMintstrosityCard::BeforeFood);
}

bool CMintstrosityCard::BeforeFood(CAbilityAction* pAction)
{
	CreateFood(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
COldFlitterfangCard::COldFlitterfangCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Old Flitterfang"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Rat, Faerie), nID,
		_T("4") BLACK_MANA_TEXT, Power(3), Life(4))
{
	// At the beginning of each end step, if a creature died this turn, create a Food token.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &COldFlitterfangCard::SetEndContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COldFlitterfangCard::BeforeFood));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}{B}, Sacrifice another creature or artifact: Old Flitterfang gets +2/+2 until end of turn.
	m_SacrificeFilter.AddComparer(new CardTypeComparer(CardType::Creature | CardType::Artifact, false));
	m_SacrificeFilter.AddNegateComparer(new SpecificCardComparer(this));
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLACK_MANA_TEXT));
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
		cpAbility->SetAbilityText(_T("+2/+2 until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COldFlitterfangCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}
}

bool COldFlitterfangCard::SetEndContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetCertainTypeDiedCount(CardType::Creature) > 0;
}

bool COldFlitterfangCard::BeforeFood(CAbilityAction* pAction)
{
	CreateFood(this, pAction->GetController(), 1);
	return true;
}

bool COldFlitterfangCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 2, 2);
	return true;
}

//____________________________________________________________________________
//
CScreamPuffCard::CScreamPuffCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scream Puff"), CardType::Creature, CREATURE_TYPE(Horror), nID,
		_T("4") BLACK_MANA_TEXT, Power(4), Life(5))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Whenever this creature deals combat damage to a player, create a Food token.
	AddCombatDamagePlayerTrigger(this, &CScreamPuffCard::BeforeFood);
}

bool CScreamPuffCard::BeforeFood(CAbilityAction* pAction)
{
	CreateFood(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSpecterOfMortalityCard::CSpecterOfMortalityCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Specter of Mortality"), CardType::Creature, CREATURE_TYPE(Specter), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, you may exile one or more creature cards from your graveyard. When you do, each other creature gets
	// -X/-X until end of turn, where X is the number of cards exiled this way.
	AddEnterTrigger(this, &CSpecterOfMortalityCard::BeforeExile);
}

bool CSpecterOfMortalityCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCardFilter* pCreatures = CCardFilter::GetFilter(_T("creatures"));
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	int nBefore = pCreatures->CountIncluded(pGraveyard->GetCardContainer());
	if (nBefore <= 0)
		return true;
	ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, nBefore, pCreatures, ZoneId::Exile, MoveType::Others);
	int nX = nBefore - pCreatures->CountIncluded(pGraveyard->GetCardContainer());
	if (nX <= 0)
		return true;

	CCountedCardContainer creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CCountedCardContainer playerCreatures;
		GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, playerCreatures);
		for (int i = 0; i < playerCreatures.GetSize(); ++i)
			if (playerCreatures.GetAt(i) != this)
				creatures.AddCard(playerCreatures.GetAt(i), CardPlacement::Top);
	}
	for (int i = 0; i < creatures.GetSize(); ++i)
		PumpCreature(creatures.GetAt(i), -nX, -nX);
	return true;
}

//____________________________________________________________________________
//
CSpellscornCovenCard::CSpellscornCovenCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Spellscorn Coven"), CardType::Creature, CREATURE_TYPE2(Faerie, Warlock), nID,
		_T("3") BLACK_MANA_TEXT, Power(2), Life(3))
	, m_Adventure(this)
{
	// When this creature enters, each opponent discards a card.
	AddEnterTrigger(this, &CSpellscornCovenCard::BeforeDiscard);

	// Take It Back {2}{U}, Instant - Adventure: Return target spell to its owner's hand. (as Memory Lapse, a counterspell that moves
	// the spell to its owner's hand)
	counted_ptr<CCounterSpell> cpTake(::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("2") BLUE_MANA_TEXT, new TrueCardComparer));
	cpTake->SetToZone(ZoneId::Hand, TRUE);
	m_Adventure.SetAdventureSpell(cpTake.GetPointer(), _T("Take It Back"));
	AddSpell(cpTake.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("3") BLACK_MANA_TEXT);
}

bool CSpellscornCovenCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer != pController)
			DiscardCards(GetGame(), pPlayer, 1);
	}
	return true;
}

//____________________________________________________________________________
//
CSpitefulHexmageCard::CSpitefulHexmageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spiteful Hexmage"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		BLACK_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, create a Cursed Role token attached to target creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSpitefulHexmageCard::BeforeRole, false, Characteristic::Negative);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CSpitefulHexmageCard::BeforeRole(CAbilityAction* pAction)
{
	CreateRole(GetGame(), pAction->GetController(), CURSED_ROLE_NAME, CURSED_ROLE_ID, pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
//
CStingbladeAssassinCard::CStingbladeAssassinCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Stingblade Assassin"), CardType::Creature, CREATURE_TYPE2(Faerie, Assassin), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(1))
{
	// Flash. Flying
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, destroy target creature an opponent controls that was dealt damage this turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CStingbladeAssassinCard::BeforeDestroy, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new DamagedThisTurnComparer);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CStingbladeAssassinCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pTarget, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CSweettoothWitchCard::CSweettoothWitchCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sweettooth Witch"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, create a Food token.
	AddEnterTrigger(this, &CSweettoothWitchCard::BeforeFood);

	// {2}, Sacrifice a Food: Target player loses 2 life.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), new FalseCardComparer, TRUE));
	cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("Foods")));
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSweettoothWitchCard::BeforeLoseLife));
	AddAbility(cpAbility.GetPointer());
}

bool CSweettoothWitchCard::BeforeFood(CAbilityAction* pAction)
{
	CreateFood(this, pAction->GetController(), 1);
	return true;
}

bool CSweettoothWitchCard::BeforeLoseLife(CAbilityAction* pAction)
{
	LoseLife(this, pAction->GetAssociatedPlayer(), 2);
	return false;
}

//____________________________________________________________________________
//
CTangledColonyCard::CTangledColonyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tangled Colony"), CardType::Creature, CREATURE_TYPE(Rat), nID,
		_T("1") BLACK_MANA_TEXT, Power(3), Life(2))
	, m_nDamageTurn(-1)
	, m_nDamage(0)
{
	// This creature can't block.
	GetCreatureKeyword()->AddCantBlock(FALSE);

	// (remembers the damage dealt to it this turn, without triggering)
	AddEnrageTrigger(this, &CTangledColonyCard::SetDamageContext, &CTangledColonyCard::BeforeRats);

	// When this creature dies, create X 1/1 black Rat creature tokens with "This token can't block," where X is the amount of damage
	// dealt to it this turn.
	AddDiesTrigger(this, &CTangledColonyCard::BeforeRats);
}

bool CTangledColonyCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CCreatureCard* pToCreature, Damage damage) const
{
	if (pToCreature != (const CCreatureCard*)this)
		return false;
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nDamageTurn != nTurn)
	{
		m_nDamageTurn = nTurn;
		m_nDamage = 0;
	}
	int nDamage = -(int)damage.m_nLifeDelta;
	if (nDamage > 0)
		m_nDamage += nDamage;
	return false;
}

bool CTangledColonyCard::BeforeRats(CAbilityAction* pAction)
{
	if (m_nDamageTurn == GetGame()->GetGameTurnNumber() && m_nDamage > 0)
		WoeCreateRats(GetGame(), pAction->GetController(), m_nDamage);
	return true;
}

//____________________________________________________________________________
//
CTwistedSewerWitchCard::CTwistedSewerWitchCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Twisted Sewer-Witch"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(4))
{
	// When this creature enters, create a 1/1 black Rat creature token with "This creature can't block." Then for each Rat you
	// control, create a Wicked Role token attached to that Rat.
	AddEnterTrigger(this, &CTwistedSewerWitchCard::BeforeRoles);
}

bool CTwistedSewerWitchCard::BeforeRoles(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	WoeCreateRats(GetGame(), pController, 1);

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pController, TRUE, creatures);
	CCountedCardContainer rats;
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (CreatureTypeComparer(CREATURE_TYPE(Rat), false)(creatures.GetAt(i)))
			rats.AddCard(creatures.GetAt(i), CardPlacement::Top);
	for (int i = 0; i < rats.GetSize(); ++i)
		CreateRole(GetGame(), pController, WICKED_ROLE_NAME, WICKED_ROLE_ID, rats.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CVoraciousVerminCard::CVoraciousVerminCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Voracious Vermin"), CardType::Creature, CREATURE_TYPE(Rat), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(1))
{
	// When this creature enters, create a 1/1 black Rat creature token with "This token can't block."
	AddEnterTrigger(this, &CVoraciousVerminCard::BeforeRat);

	// Whenever another creature you control dies, put a +1/+1 counter on this creature.
	AddAnotherCreatureDiesTrigger(this, &CVoraciousVerminCard::SetDiesContext, &CVoraciousVerminCard::BeforeCounter);
}

bool CVoraciousVerminCard::BeforeRat(CAbilityAction* pAction)
{
	WoeCreateRats(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CVoraciousVerminCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this;
}

bool CVoraciousVerminCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CWarehouseTabbyCard::CWarehouseTabbyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Warehouse Tabby"), CardType::Creature, CREATURE_TYPE(Cat), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// Whenever an enchantment you control is put into a graveyard from the battlefield, create a 1/1 black Rat creature token with
	// "This token can't block."
	WoeAddEnchantmentDiesTrigger(this, &CWarehouseTabbyCard::BeforeRat);

	// {1}{B}: This creature gains deathtouch until end of turn.
	AddPumpAbility(this, _T("1") BLACK_MANA_TEXT, _T("Deathtouch until end of turn. Activates"), &CWarehouseTabbyCard::BeforeDeathtouch);
}

bool CWarehouseTabbyCard::BeforeRat(CAbilityAction* pAction)
{
	WoeCreateRats(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CWarehouseTabbyCard::BeforeDeathtouch(CAbilityAction* pAction)
{
	GainCardKeyword(this, CardKeyword::Deathtouch);
	return true;
}

//____________________________________________________________________________
//
CWickedVisitorCard::CWickedVisitorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wicked Visitor"), CardType::Creature, CREATURE_TYPE(Nightmare), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Whenever an enchantment you control is put into a graveyard from the battlefield, each opponent loses 1 life.
	WoeAddEnchantmentDiesTrigger(this, &CWickedVisitorCard::BeforeLoseLife);
}

bool CWickedVisitorCard::BeforeLoseLife(CAbilityAction* pAction)
{
	WoeEachOpponentLosesLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CAquaticAlchemistCard::CAquaticAlchemistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Aquatic Alchemist"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3))
	, m_Adventure(this)
	, m_nTurn(-1)
{
	// Whenever you cast your first instant or sorcery spell each turn, this creature gets +2/+0 until end of turn.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAquaticAlchemistCard::SetSpellContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAquaticAlchemistCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}

	// Bubble Up {2}{U}, Sorcery - Adventure: Put target instant or sorcery card from your graveyard on top of your library.
	counted_ptr<CTargetSpell> cpBubble(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("2") BLUE_MANA_TEXT,
		new CardTypeComparer(CardType::Instant | CardType::Sorcery, false), FALSE));
	cpBubble->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpBubble->GetTargeting()->SetIncludeControllerCardsOnly();
	cpBubble->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpBubble->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAquaticAlchemistCard::BeforeBubble));
	m_Adventure.SetAdventureSpell(cpBubble.GetPointer(), _T("Bubble Up"));
	AddSpell(cpBubble.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("1") BLUE_MANA_TEXT);
}

bool CAquaticAlchemistCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nTurn == nTurn)
		return false;
	m_nTurn = nTurn;
	return true;
}

bool CAquaticAlchemistCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 2, 0);
	return true;
}

bool CAquaticAlchemistCard::BeforeBubble(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	return true;
}

//____________________________________________________________________________
//
CArchiveDragonCard::CArchiveDragonCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Archive Dragon"), CardType::Creature, CREATURE_TYPE2(Dragon, Wizard), nID,
		_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(6))
	, m_Ward(this)
{
	// Flying. Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// When this creature enters, scry 2.
	AddEnterTrigger(this, &CArchiveDragonCard::BeforeScry);
}

bool CArchiveDragonCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CBelunasGatekeeperCard::CBelunasGatekeeperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Beluna's Gatekeeper"), CardType::Creature, CREATURE_TYPE2(Giant, Soldier), nID,
		_T("5") BLUE_MANA_TEXT, Power(6), Life(5))
	, m_Adventure(this)
{
	// Entry Denied {1}{U}, Sorcery - Adventure: Return target creature you don't control with mana value 3 or less to its owner's hand.
	counted_ptr<CTargetSpell> cpDenied(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") BLUE_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new ConvertedManaCostComparer<std::less_equal<int>>(3)), FALSE));
	cpDenied->GetTargeting()->SetIncludeNonControllerCardsOnly();
	cpDenied->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpDenied->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBelunasGatekeeperCard::BeforeDenied));
	m_Adventure.SetAdventureSpell(cpDenied.GetPointer(), _T("Entry Denied"));
	AddSpell(cpDenied.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("5") BLUE_MANA_TEXT);
}

bool CBelunasGatekeeperCard::BeforeDenied(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	return true;
}

//____________________________________________________________________________
//
CDiminisherWitchCard::CDiminisherWitchCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Diminisher Witch"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(2))
	, m_Bargain(this)
{
	// Bargain
	m_Bargain.AddBargainPermanent();

	// When this creature enters, if it was bargained, create a Cursed Role token attached to target creature an opponent controls.
	CTargeting* pTargeting = AddEnterIfTargetTrigger(this, &CDiminisherWitchCard::SetBargainContext, &CDiminisherWitchCard::BeforeRole,
		Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CDiminisherWitchCard::SetBargainContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && m_Bargain.WasBargained();
}

bool CDiminisherWitchCard::BeforeRole(CAbilityAction* pAction)
{
	CreateRole(GetGame(), pAction->GetController(), CURSED_ROLE_NAME, CURSED_ROLE_ID, pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
//
CElusiveOtterCard::CElusiveOtterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Elusive Otter"), CardType::Creature, CREATURE_TYPE(Otter), nID,
		BLUE_MANA_TEXT, Power(1), Life(1))
	, m_Adventure(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CElusiveOtterCard::OnSelected))
{
	// Prowess
	AddProwess(this);

	// Creatures with power less than this creature's power can't block it.
	m_BlockerFilter.AddComparer(new WoeNotLesserPowerComparer(this));
	GetCreatureKeyword()->AddUnblockable(FALSE, &m_BlockerFilter);

	// Grove's Bounty {X}{G}, Sorcery - Adventure: Distribute X +1/+1 counters among any number of target creatures you control.
	// (The counters are distributed when it resolves, one at a time)
	counted_ptr<CTargetSpell> cpBounty(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpBounty->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpBounty->GetTargeting()->SetIncludeControllerCardsOnly();
	cpBounty->GetTargeting()->SetSubjectCount(1, 10);
	cpBounty->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpBounty->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CElusiveOtterCard::BeforeBounty));
	m_Adventure.SetAdventureSpell(cpBounty.GetPointer(), _T("Grove's Bounty"));
	AddSpell(cpBounty.GetPointer());
	m_Adventure.AddCastFromExileSpell(BLUE_MANA_TEXT);
}

bool CElusiveOtterCard::BeforeBounty(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);

	while (m_Targets.GetSize() > 0)
		m_Targets.RemoveCard(m_Targets.GetAt(0));
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			m_Targets.AddCard(targets.GetAt(i), CardPlacement::Top);

	if (nX <= 0)
		return true;
	if (m_Targets.GetSize() == 1)
		AddPlusCounter(m_Targets.GetAt(0), nX);
	else if (m_Targets.GetSize() > 1)
		RequestCounter(pAction->GetController(), nX);
	return true;
}

void CElusiveOtterCard::RequestCounter(CPlayer* pController, int nRemaining)
{
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < m_Targets.GetSize(); ++i)
	{
		CCard* pCard = m_Targets.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put a +1/+1 counter on %s (%d left)"), pCard->GetCardName(TRUE), nRemaining);
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController, (DWORD)nRemaining);
}

void CElusiveOtterCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			AddPlusCounter((CCard*)it->dwContext, 1);

	int nRemaining = (int)dwContext1 - 1;
	if (nRemaining > 0)
		RequestCounter(pSelectionPlayer, nRemaining);
}

//____________________________________________________________________________
//
CFrolickingFamiliarCard::CFrolickingFamiliarCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Frolicking Familiar"), CardType::Creature, CREATURE_TYPE2(Otter, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
	, m_Adventure(this)
{
	// Whenever you cast an instant or sorcery spell, this creature gets +1/+1 until end of turn.
	AddInstantSorceryCastTrigger(this, &CFrolickingFamiliarCard::BeforePump);

	// Blow Off Steam {R}, Instant - Adventure: Blow Off Steam deals 1 damage to any target.
	counted_ptr<CTargetSpell> cpSteam(::CreateObject<CTargetSpell>(this, AbilityType::Instant, RED_MANA_TEXT, new AnyCreatureComparer, TRUE));
	SetAnyTarget(cpSteam->GetTargeting());
	cpSteam->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSteam->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFrolickingFamiliarCard::BeforeSteam));
	m_Adventure.SetAdventureSpell(cpSteam.GetPointer(), _T("Blow Off Steam"));
	AddSpell(cpSteam.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("2") BLUE_MANA_TEXT);
}

bool CFrolickingFamiliarCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 1);
	return true;
}

bool CFrolickingFamiliarCard::BeforeSteam(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 1);
	return true;
}

//____________________________________________________________________________
//
CGalvanicGiantCard::CGalvanicGiantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Galvanic Giant"), CardType::Creature, CREATURE_TYPE2(Giant, Wizard), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
	, m_Adventure(this)
{
	// Whenever you cast a spell with mana value 5 or greater, tap target creature an opponent controls and put a stun counter on it.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGalvanicGiantCard::SetSpellContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGalvanicGiantCard::BeforeStun));
		AddAbility(cpAbility.GetPointer());
	}

	// Storm Reading {5}{U}{U}, Instant - Adventure: Draw four cards, then discard two cards.
	counted_ptr<CGenericSpell> cpReading(::CreateObject<CGenericSpell>(this, AbilityType::Instant, _T("5") BLUE_MANA_TEXT BLUE_MANA_TEXT));
	cpReading->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGalvanicGiantCard::BeforeReading));
	m_Adventure.SetAdventureSpell(cpReading.GetPointer(), _T("Storm Reading"));
	AddSpell(cpReading.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("3") BLUE_MANA_TEXT);
}

bool CGalvanicGiantCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return pCard && (int)pCard->GetConvertedManaCost() >= 5;
}

bool CGalvanicGiantCard::BeforeStun(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
	{
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
		CCardCounterModifier(STUN_COUNTER, +1).ApplyTo(pTarget);
	}
	return false;
}

bool CGalvanicGiantCard::BeforeReading(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 4);
	DiscardCards(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CHornedLochWhaleCard::CHornedLochWhaleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Horned Loch-Whale"), CardType::Creature, CREATURE_TYPE(Whale), nID,
		_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(6), Life(6))
	, m_Adventure(this)
	, m_Ward(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CHornedLochWhaleCard::OnSelected))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CHornedLochWhaleCard::OnZoneChanged))
{
	// Flash. Ward {2}
	GetCardKeyword()->AddFlash(FALSE);
	m_Ward.SetManaCost(_T("2"));

	// This creature enters tapped unless it's your turn.
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// Lagoon Breach {1}{U}, Instant - Adventure: The owner of target attacking creature you don't control puts it on their choice of the
	// top or bottom of their library.
	counted_ptr<CTargetSpell> cpBreach(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new AttackingCreatureComparer), FALSE));
	cpBreach->GetTargeting()->SetIncludeNonControllerCardsOnly();
	cpBreach->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpBreach->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHornedLochWhaleCard::BeforeBreach));
	m_Adventure.SetAdventureSpell(cpBreach.GetPointer(), _T("Lagoon Breach"));
	AddSpell(cpBreach.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT);
}

void CHornedLochWhaleCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield)
		return;
	if (GetGame()->GetActivePlayer() != GetController())
		CCardOrientationModifier(TRUE).ApplyTo(this);
}

bool CHornedLochWhaleCard::BeforeBreach(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return true;

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText.Format(_T("Put %s on top of your library"), pTarget->GetCardName(TRUE));
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText.Format(_T("Put %s on the bottom of your library"), pTarget->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pTarget->GetOwner(), (DWORD)pTarget);
	return true;
}

void CHornedLochWhaleCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pTarget = (CCard*)dwContext1;
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others, pSelectionPlayer);
		pModifier.SetToTop(it->dwContext == 1);
		pModifier.ApplyTo(pTarget);
	}
}

//____________________________________________________________________________
//
CIcewroughtSentryCard::CIcewroughtSentryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Icewrought Sentry"), CardType::Creature, CREATURE_TYPE2(Elemental, Soldier), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(3))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever this creature attacks, you may pay {1}{U}. When you do, tap target creature an opponent controls.
	// Whenever you tap an untapped creature an opponent controls, this creature gets +2/+1 until end of turn.
	// Partial: the target is chosen when the ability triggers, and the +2/+1 only applies when this ability taps the creature.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
								 CWhenSelfAttackedBlocked::AttackEventCallback,
								 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1") BLUE_MANA_TEXT);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIcewroughtSentryCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

bool CIcewroughtSentryCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield && !pTarget->GetOrientation()->IsTapped())
	{
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
		PumpCreature(this, 2, 1);
	}
	return false;
}

//____________________________________________________________________________
//
CIngeniousProdigyCard::CIngeniousProdigyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ingenious Prodigy"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		BLUE_MANA_TEXT, Power(0), Life(1))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CIngeniousProdigyCard::OnZoneChanged))
{
	// Skulk
	GetCreatureKeyword()->AddSkulk(FALSE);

	// This creature enters with X +1/+1 counters on it. (as Hooded Hydra)
	GetSpells().GetAt(0)->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// At the beginning of your upkeep, if this creature has one or more +1/+1 counters on it, you may remove a +1/+1 counter from it.
	// If you do, draw a card.
	AddStepTrigger(this, NodeId::UpkeepStep, true, &CIngeniousProdigyCard::SetUpkeepContext, &CIngeniousProdigyCard::BeforeDraw);
}

void CIngeniousProdigyCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pCard != this || moveType != MoveType::Cast)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield)
		return;
	int nX = GetLastCastingCostConfigEntry().GetExtraValue();
	if (nX > 0)
		AddPlusCounter(this, nX);
}

bool CIngeniousProdigyCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return CardCounterComparer<std::greater_equal<int>>(_T("+1/+1"), 1)(this);
}

bool CIngeniousProdigyCard::BeforeDraw(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield || !CardCounterComparer<std::greater_equal<int>>(_T("+1/+1"), 1)(this))
		return true;
	CCardCounterModifier(_T("+1/+1"), -1).ApplyTo(this);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CLivingLecternCard::CLivingLecternCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Living Lectern"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("1") BLUE_MANA_TEXT, Power(0), Life(4))
{
	// {1}, Sacrifice this creature: Draw a card. Create a Sorcerer Role token attached to up to one other target creature you control.
	// Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"), new AnyCreatureComparer, FALSE));
	cpAbility->GetTargeting()->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetSubjectCount(0, 1);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLivingLecternCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CLivingLecternCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget)
		CreateRole(GetGame(), pAction->GetController(), SORCERER_ROLE_NAME, SORCERER_ROLE_ID, pTarget);
	return true;
}

//____________________________________________________________________________
//
CMerfolkCoralsmithCard::CMerfolkCoralsmithCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Merfolk Coralsmith"), CardType::Creature, CREATURE_TYPE(Merfolk), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(3))
{
	// {1}: This creature gets +1/-1 until end of turn.
	AddPumpAbility(this, _T("1"), _T("+1/-1 until end of turn. Activates"), &CMerfolkCoralsmithCard::BeforePump);

	// When this creature dies, scry 2.
	AddDiesTrigger(this, &CMerfolkCoralsmithCard::BeforeScry);
}

bool CMerfolkCoralsmithCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, -1);
	return true;
}

bool CMerfolkCoralsmithCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMockingSpriteCard::CMockingSpriteCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Mocking Sprite"), CardType::Creature, CREATURE_TYPE2(Faerie, Rogue), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// Instant and sorcery spells you cast cost {1} less to cast.
	counted_ptr<CConsLessManaEnchantment> cpAbility(
		::CreateObject<CConsLessManaEnchantment>(this, new CardTypeComparer(CardType::Instant | CardType::Sorcery, false), _T("1")));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CObyrasAttendantsCard::CObyrasAttendantsCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Obyra's Attendants"), CardType::Creature, CREATURE_TYPE2(Faerie, Wizard), nID,
		_T("4") BLUE_MANA_TEXT, Power(3), Life(4))
	, m_Adventure(this)
{
	// Desperate Parry {1}{U}, Instant - Adventure: Target creature gets -4/-0 until end of turn.
	counted_ptr<CTargetSpell> cpParry(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpParry->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpParry->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CObyrasAttendantsCard::BeforeParry));
	m_Adventure.SetAdventureSpell(cpParry.GetPointer(), _T("Desperate Parry"));
	AddSpell(cpParry.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("4") BLUE_MANA_TEXT);
}

bool CObyrasAttendantsCard::BeforeParry(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), -4, 0);
	return true;
}

//____________________________________________________________________________
//
CPicklockPranksterCard::CPicklockPranksterCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Picklock Prankster"), CardType::Creature, CREATURE_TYPE2(Faerie, Rogue), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3))
	, m_Adventure(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CPicklockPranksterCard::OnSelected))
{
	// Flying, vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Free the Fae {1}{U}, Instant - Adventure: Mill four cards. Then put an instant, sorcery, or Faerie card from among the milled
	// cards into your hand.
	counted_ptr<CGenericSpell> cpFree(::CreateObject<CGenericSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT));
	cpFree->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPicklockPranksterCard::BeforeFree));
	m_Adventure.SetAdventureSpell(cpFree.GetPointer(), _T("Free the Fae"));
	AddSpell(cpFree.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("1") BLUE_MANA_TEXT);
}

bool CPicklockPranksterCard::BeforeFree(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	CCountedCardContainer milled;
	for (int i = 0; i < 4 && i < pLibrary->GetSize(); ++i)
		milled.AddCard(pLibrary->GetAt(pLibrary->GetSize() - 1 - i), CardPlacement::Top);
	Mill(pController, 4);

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < milled.GetSize(); ++i)
	{
		CCard* pCard = milled.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		if (!(pCard->GetCardType() & (CardType::Instant | CardType::Sorcery)).Any() &&
			!CreatureTypeComparer(CREATURE_TYPE(Faerie), false)(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into your hand"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController);
	return true;
}

void CPicklockPranksterCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard && pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CSleepCursedFaerieCard::CSleepCursedFaerieCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Sleep-Cursed Faerie"), CardType::Creature, CREATURE_TYPE2(Faerie, Wizard), nID,
		BLUE_MANA_TEXT, Power(3), Life(3))
	, m_Ward(this)
{
	// Flying, ward {2}
	m_Ward.SetManaCost(_T("2"));

	// This creature enters tapped with three stun counters on it.
	SetIntoPlayTapped();
	GetCounterContainer()->ScheduleCounter(STUN_COUNTER, 3, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// {1}{U}: Untap this creature.
	AddSelfAbility(this, _T("1") BLUE_MANA_TEXT, _T("Untap this creature. Activates"), &CSleepCursedFaerieCard::BeforeUntap);
}

bool CSleepCursedFaerieCard::BeforeUntap(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(FALSE).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CSnaremasterSpriteCard::CSnaremasterSpriteCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Snaremaster Sprite"), CardType::Creature, CREATURE_TYPE2(Faerie, Wizard), nID,
		BLUE_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, you may pay {2}. When you do, tap target creature an opponent controls and put a stun counter on it.
	// (The target is chosen when the ability triggers)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
								 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("2"));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSnaremasterSpriteCard::BeforeStun));
	AddAbility(cpAbility.GetPointer());
}

bool CSnaremasterSpriteCard::BeforeStun(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
	{
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
		CCardCounterModifier(STUN_COUNTER, +1).ApplyTo(pTarget);
	}
	return false;
}

//____________________________________________________________________________
//
CSplashySpellcasterCard::CSplashySpellcasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Splashy Spellcaster"), CardType::Creature, CREATURE_TYPE2(Elemental, Wizard), nID,
		_T("3") BLUE_MANA_TEXT, Power(2), Life(4))
{
	// Whenever you cast an instant or sorcery spell, create a Sorcerer Role token attached to up to one other target creature you
	// control.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetSubjectCount(0, 1);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSplashySpellcasterCard::BeforeRole));
	AddAbility(cpAbility.GetPointer());
}

bool CSplashySpellcasterCard::BeforeRole(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget)
		CreateRole(GetGame(), pAction->GetController(), SORCERER_ROLE_NAME, SORCERER_ROLE_ID, pTarget);
	return false;
}

//____________________________________________________________________________
//
CStormkeldProwlerCard::CStormkeldProwlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stormkeld Prowler"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// Whenever you cast a spell with mana value 5 or greater, put two +1/+1 counters on this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CStormkeldProwlerCard::SetSpellContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStormkeldProwlerCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CStormkeldProwlerCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return pCard && (int)pCard->GetConvertedManaCost() >= 5;
}

bool CStormkeldProwlerCard::BeforeCounters(CAbilityAction* pAction)
{
	AddPlusCounter(this, 2);
	return true;
}

//____________________________________________________________________________
//
CStorytellerPixieCard::CStorytellerPixieCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Storyteller Pixie"), CardType::Creature, CREATURE_TYPE2(Faerie, Wizard), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
{
	// Whenever you cast an Adventure spell, draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CStorytellerPixieCard::SetSpellContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStorytellerPixieCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CStorytellerPixieCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	const CStackAbilityAction* pTop = GetGame()->GetStack().GetTopAction();
	return pTop && CAdventureSupport::IsAdventureSpell(pTop->GetAbility());
}

bool CStorytellerPixieCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTalionsMessengerCard::CTalionsMessengerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Talion's Messenger"), CardType::Creature, CREATURE_TYPE2(Faerie, Noble), nID,
		_T("2") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// Whenever you attack with one or more Faeries, draw a card, then discard a card. When you discard a card this way, put a +1/+1
	// counter on target Faerie you control. (The target is chosen when the ability triggers)
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::DeclareAttackersStep2, &CTalionsMessengerCard::SetAttackContext,
		&CTalionsMessengerCard::BeforeLoot, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Faerie), false));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CTalionsMessengerCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CCountedCardContainer attackers;
	GetYourAttackers(GetController(), attackers);
	for (int i = 0; i < attackers.GetSize(); ++i)
		if (CreatureTypeComparer(CREATURE_TYPE(Faerie), false)(attackers.GetAt(i)))
			return true;
	return false;
}

bool CTalionsMessengerCard::BeforeLoot(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 1, 1, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	if (pHand->GetSize() < nBefore)
		AddPlusCounter(pAction->GetAssociatedCard(), 1);
	return false;
}

//____________________________________________________________________________
//
CTenaciousTomeseekerCard::CTenaciousTomeseekerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tenacious Tomeseeker"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(2))
	, m_Bargain(this)
{
	// Bargain
	m_Bargain.AddBargainPermanent();

	// When this creature enters, if it was bargained, return target instant or sorcery card from your graveyard to your hand.
	CTargeting* pTargeting = AddEnterIfTargetTrigger(this, &CTenaciousTomeseekerCard::SetBargainContext,
		&CTenaciousTomeseekerCard::BeforeReturn, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CTenaciousTomeseekerCard::SetBargainContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && m_Bargain.WasBargained();
}

bool CTenaciousTomeseekerCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CThreadbindCliqueCard::CThreadbindCliqueCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Threadbind Clique"), CardType::Creature, CREATURE_TYPE(Faerie), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
	, m_Adventure(this)
{
	// Rip the Seams {2}{W}, Instant - Adventure: Destroy target tapped creature.
	counted_ptr<CTargetSpell> cpRip(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") WHITE_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new TappedComparer), FALSE));
	cpRip->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpRip->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThreadbindCliqueCard::BeforeRip));
	m_Adventure.SetAdventureSpell(cpRip.GetPointer(), _T("Rip the Seams"));
	AddSpell(cpRip.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("3") BLUE_MANA_TEXT);
}

bool CThreadbindCliqueCard::BeforeRip(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pTarget, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTwiningTwinsCard::CTwiningTwinsCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Twining Twins"), CardType::Creature, CREATURE_TYPE2(Faerie, Wizard), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(4))
	, m_Adventure(this)
	, m_Ward(this)
{
	// Flying, vigilance, ward {1}
	GetCreatureKeyword()->AddVigilance(FALSE);
	m_Ward.SetManaCost(_T("1"));

	// Swift Spiral {1}{W}, Instant - Adventure: Exile target nontoken creature. Return it to the battlefield under its owner's control at
	// the beginning of the next end step.
	counted_ptr<CTargetSpell> cpSpiral(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") WHITE_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new CardTypeComparer(CardType::Token, false))), FALSE));
	cpSpiral->GetTargeting()->SetDefaultCharacteristic(Characteristic::Neutral);
	cpSpiral->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTwiningTwinsCard::BeforeSpiral));
	m_Adventure.SetAdventureSpell(cpSpiral.GetPointer(), _T("Swift Spiral"));
	AddSpell(cpSpiral.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT);
}

bool CTwiningTwinsCard::BeforeSpiral(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return true;
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others).ApplyTo(pTarget);
	if (pTarget->GetZoneId() != ZoneId::Exile)
		return true;

	CScheduledCardModifier pModifier = CScheduledCardModifier(GetGame(),
		new CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others),
		TurnNumberDelta(-1), NodeId::EndStep, false, CScheduledCardModifier::Operation::ApplyToLater);
	pModifier.ApplyTo(pTarget);
	return true;
}

//____________________________________________________________________________
//
CVantressTransmuterCard::CVantressTransmuterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vantress Transmuter"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(4))
	, m_Adventure(this)
{
	// Croaking Curse {1}{U}, Sorcery - Adventure: Tap target creature. Create a Cursed Role token attached to it.
	counted_ptr<CTargetSpell> cpCurse(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") BLUE_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpCurse->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpCurse->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVantressTransmuterCard::BeforeCurse));
	m_Adventure.SetAdventureSpell(cpCurse.GetPointer(), _T("Croaking Curse"));
	AddSpell(cpCurse.GetPointer());
	m_Adventure.AddCastFromExileSpell(_T("3") BLUE_MANA_TEXT);
}

bool CVantressTransmuterCard::BeforeCurse(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
	{
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
		CreateRole(GetGame(), pAction->GetController(), CURSED_ROLE_NAME, CURSED_ROLE_ID, pTarget);
	}
	return true;
}

//____________________________________________________________________________
//
CAgathaOfTheVileCauldronCard::CAgathaOfTheVileCauldronCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Agatha of the Vile Cauldron"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warlock), nID,
		RED_MANA_TEXT GREEN_MANA_TEXT, Power(1), Life(1))
{
	// Not implemented: Activated abilities of creatures you control cost {X} less to activate, where X is Agatha's power. This effect
	// can't reduce the mana in that cost to less than one mana. (no cost reduction for activated abilities)

	// {4}{R}{G}: Other creatures you control get +1/+1 and gain trample and haste until end of turn.
	AddPumpAbility(this, _T("4") RED_MANA_TEXT GREEN_MANA_TEXT, _T("Other creatures you control get +1/+1, trample and haste. Activates"),
		&CAgathaOfTheVileCauldronCard::BeforePump);
}

bool CAgathaOfTheVileCauldronCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCreature = creatures.GetAt(i);
		if (pCreature == this)
			continue;
		PumpCreature(pCreature, 1, 1, CreatureKeyword::Trample);
		PumpCreature(pCreature, 0, 0, CreatureKeyword::Haste);
	}
	return true;
}

//____________________________________________________________________________
//
CAshPartyCrasherCard::CAshPartyCrasherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ash, Party Crasher"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Peasant), nID,
		RED_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Celebration - Whenever Ash attacks, if two or more nonland permanents entered the battlefield under your control this turn, put a
	// +1/+1 counter on Ash.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback,
						   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAshPartyCrasherCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAshPartyCrasherCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CAshPartyCrasherCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return HasCelebration(GetController()) == TRUE;
}

bool CAshPartyCrasherCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CBelunaGrandsquallCard::CBelunaGrandsquallCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Beluna Grandsquall"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Giant, Noble), nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
	, m_Adventure(this)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Permanent spells you cast that have an Adventure cost {1} less to cast.
	// (Partial: the Adventure spells of those cards are also reduced)
	{
		counted_ptr<CConsLessManaEnchantment> cpAbility(
			::CreateObject<CConsLessManaEnchantment>(this,
				new AndCardComparer(new CardTypeComparer(CardType::_Permanent, false), new WoeAdventureCardComparer), _T("1")));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Seek Thrills {2}{G}{U}{R}, Instant - Adventure: Mill seven cards. Then put all cards that have an Adventure from among the milled
	// cards into your hand.
	counted_ptr<CGenericSpell> cpThrills(::CreateObject<CGenericSpell>(this, AbilityType::Instant,
		_T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT));
	cpThrills->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBelunaGrandsquallCard::BeforeThrills));
	m_Adventure.SetAdventureSpell(cpThrills.GetPointer(), _T("Seek Thrills"));
	AddSpell(cpThrills.GetPointer());
	m_Adventure.AddCastFromExileSpell(GREEN_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT);
}

bool CBelunaGrandsquallCard::BeforeThrills(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	CCountedCardContainer milled;
	for (int i = 0; i < 7 && i < pLibrary->GetSize(); ++i)
		milled.AddCard(pLibrary->GetAt(pLibrary->GetSize() - 1 - i), CardPlacement::Top);
	Mill(pController, 7);

	for (int i = 0; i < milled.GetSize(); ++i)
	{
		CCard* pCard = milled.GetAt(i);
		if (pCard->GetZoneId() == ZoneId::Graveyard && CAdventureSupport::Find(pCard))
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	}
	return true;
}

//____________________________________________________________________________
//
CErietteOfTheCharmedAppleCard::CErietteOfTheCharmedAppleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Eriette of the Charmed Apple"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warlock), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(4))
{
	// Not implemented: Each creature that's enchanted by an Aura you control can't attack you or planeswalkers you control.

	// At the beginning of your end step, each opponent loses X life and you gain X life, where X is the number of Auras you control.
	AddStepTrigger<CErietteOfTheCharmedAppleCard>(this, NodeId::EndStep, false, NULL, &CErietteOfTheCharmedAppleCard::BeforeDrain);
}

bool CErietteOfTheCharmedAppleCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nX = 0;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if ((pBattlefield->GetAt(i)->GetCardType() & CardType::_Aura).Any())
			++nX;
	if (nX <= 0)
		return true;
	WoeEachOpponentLosesLife(this, pController, nX);
	GainLife(this, pController, nX);
	return true;
}

//____________________________________________________________________________
//
CFaunsbaneTrollCard::CFaunsbaneTrollCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Faunsbane Troll"), CardType::Creature, CREATURE_TYPE(Troll), nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
{
	// When this creature enters, create a Monster Role token attached to it.
	AddEnterTrigger(this, &CFaunsbaneTrollCard::BeforeRole);

	// {1}, Sacrifice an Aura attached to this creature: This creature fights target creature you don't control. If that creature would
	// die this turn, exile it instead. Activate only as a sorcery.
	m_AuraFilter.AddComparer(new CardTypeComparer(CardType::_Aura, false));
	m_AuraFilter.AddComparer(new WoeAuraAttachedToComparer(this));
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"), new AnyCreatureComparer, FALSE));
	cpAbility->GetTargeting()->SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_AuraFilter);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFaunsbaneTrollCard::BeforeFight));
	AddAbility(cpAbility.GetPointer());
}

bool CFaunsbaneTrollCard::BeforeRole(CAbilityAction* pAction)
{
	CreateRole(GetGame(), pAction->GetController(), MONSTER_ROLE_NAME, MONSTER_ROLE_ID, this);
	return true;
}

bool CFaunsbaneTrollCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield || GetZoneId() != ZoneId::Battlefield)
		return false;
	// (as Lava Coil)
	CReplacementKeywordModifier pModifier;
	pModifier.GetModifier().SetOneTurnOnly(TRUE);
	pModifier.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
	pModifier.ApplyTo(pTarget);
	Fight(this, pTarget);
	return false;
}

//____________________________________________________________________________
//
CGretaSweettoothScourgeCard::CGretaSweettoothScourgeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Greta, Sweettooth Scourge"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
{
	// When Greta enters, create a Food token.
	AddEnterTrigger(this, &CGretaSweettoothScourgeCard::BeforeFood);

	// {G}, Sacrifice a Food: Put a +1/+1 counter on target creature. Activate only as a sorcery.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE));
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("Foods")));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGretaSweettoothScourgeCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// {1}{B}, Sacrifice a Food: You draw a card and you lose 1 life.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT));
		cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("Foods")));
		cpAbility->SetAbilityText(_T("Draw a card and lose 1 life. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGretaSweettoothScourgeCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CGretaSweettoothScourgeCard::BeforeFood(CAbilityAction* pAction)
{
	CreateFood(this, pAction->GetController(), 1);
	return true;
}

bool CGretaSweettoothScourgeCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(pAction->GetAssociatedCard(), 1);
	return false;
}

bool CGretaSweettoothScourgeCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	LoseLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CLikenessLooterCard::CLikenessLooterCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Likeness Looter"), CardType::Creature, CREATURE_TYPE2(Faerie, Shapeshifter), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(1), Life(1))
{
	// {T}: Draw a card, then discard a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Draw a card, then discard a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLikenessLooterCard::BeforeLoot));
	AddAbility(cpAbility.GetPointer());

	// Not implemented: {X}: This creature becomes a copy of target creature card in your graveyard with mana value X, except it has
	// flying and this ability. Activate only as a sorcery. (a permanent can't become a copy of another card)
}

bool CLikenessLooterCard::BeforeLoot(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	DiscardCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CNevaStalkedByNightmaresCard::CNevaStalkedByNightmaresCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Neva, Stalked by Nightmares"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Noble), nID,
		_T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// When Neva enters, return target creature or enchantment card from your graveyard to your hand.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CNevaStalkedByNightmaresCard::BeforeReturn, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Creature | CardType::_Enchantment, false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();

	// Whenever an enchantment you control is put into a graveyard from the battlefield, put a +1/+1 counter on Neva, then scry 1.
	WoeAddEnchantmentDiesTrigger(this, &CNevaStalkedByNightmaresCard::BeforeCounter);
}

bool CNevaStalkedByNightmaresCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	return false;
}

bool CNevaStalkedByNightmaresCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CObyraDreamingDuelistCard::CObyraDreamingDuelistCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Obyra, Dreaming Duelist"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Faerie, Warrior), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Flash. Flying
	GetCardKeyword()->AddFlash(FALSE);

	// Whenever another Faerie you control enters, each opponent loses 1 life.
	WoeAddYourCardEntersTrigger(this, new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Faerie), false),
		new NegateCardComparer(new SpecificCardComparer(this))), &CObyraDreamingDuelistCard::BeforeLoseLife);
}

bool CObyraDreamingDuelistCard::BeforeLoseLife(CAbilityAction* pAction)
{
	WoeEachOpponentLosesLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CRowanScionOfWarCard::CRowanScionOfWarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rowan, Scion of War"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") BLACK_MANA_TEXT RED_MANA_TEXT, Power(4), Life(2))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Not implemented: {T}: Spells you cast this turn that are black and/or red cost {X} less to cast, where X is the amount of life you
	// lost this turn. Activate only as a sorcery. (no variable cost reduction for other spells)
}

//____________________________________________________________________________
//
CRubyDaringTrackerCard::CRubyDaringTrackerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ruby, Daring Tracker"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Scout), nID,
		RED_MANA_TEXT GREEN_MANA_TEXT, Power(1), Life(2))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever Ruby attacks while you control a creature with power 4 or greater, Ruby gets +2/+2 until end of turn.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
							   CWhenSelfAttackedBlocked::AttackEventCallback,
							   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRubyDaringTrackerCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRubyDaringTrackerCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}: Add {R} or {G}.
	AddTapManaAbility(this, RED_MANA_TEXT);
	AddTapManaAbility(this, GREEN_MANA_TEXT);
}

bool CRubyDaringTrackerCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return ControlsPowerFourCreature(GetController()) == TRUE;
}

bool CRubyDaringTrackerCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 2, 2);
	return true;
}

//____________________________________________________________________________
//
CScarecrowGuideCard::CScarecrowGuideCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scarecrow Guide"), CardType::_ArtifactCreature, CREATURE_TYPE(Scarecrow), nID,
		_T("2"), Power(2), Life(1))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// {1}: Add one mana of any color. Activate only once each turn.
	// (Partial: one ability for each color, each of them once each turn)
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T("1"), AbilityType::Activated, mana[i]));
		cpAbility->SetMaxTurnUsageCount(1);
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CSharaeOfNumbingDepthsCard::CSharaeOfNumbingDepthsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sharae of Numbing Depths"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Merfolk, Wizard), nID,
		_T("2") WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(3))
{
	// When Sharae enters, tap target creature an opponent controls and put a stun counter on it.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSharaeOfNumbingDepthsCard::BeforeStun, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// Not implemented: Whenever you tap one or more untapped creatures your opponents control, draw a card. This ability triggers only
	// once each turn. (there is no event for tapping an opponent's creature)
}

bool CSharaeOfNumbingDepthsCard::BeforeStun(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
	{
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
		CCardCounterModifier(STUN_COUNTER, +1).ApplyTo(pTarget);
	}
	return false;
}

//____________________________________________________________________________
//
CSyrArmontTheRedeemerCard::CSyrArmontTheRedeemerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Syr Armont, the Redeemer"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Knight), nID,
		_T("3") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
{
	// When Syr Armont enters, create a Monster Role token attached to another target creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSyrArmontTheRedeemerCard::BeforeRole, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();

	// Enchanted creatures you control get +1/+1.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this, new WoeEnchantedCreatureComparer, Power(+1), Life(+1), CreatureKeyword::Null));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

bool CSyrArmontTheRedeemerCard::BeforeRole(CAbilityAction* pAction)
{
	CreateRole(GetGame(), pAction->GetController(), MONSTER_ROLE_NAME, MONSTER_ROLE_ID, pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
//
CSyrGingerTheMealEnderCard::CSyrGingerTheMealEnderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Syr Ginger, the Meal Ender"), CardType::_ArtifactCreature | CardType::Legendary | CardType::Food,
		CREATURE_TYPE(Knight), nID, _T("2"), Power(3), Life(1))
{
	// Syr Ginger has trample, hexproof, and haste as long as an opponent controls a planeswalker.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new SpecificCardComparer(this), Power(+0), Life(+0), CreatureKeyword::Trample));
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Hexproof);
		cpAbility->SetConditionWork();
		cpAbility->GetConditionFilter().AddComparer(new CardTypeComparer(CardType::Planeswalker, false));
		cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckOpponentsOnly);
		cpAbility->SetConditionValue(1);
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new SpecificCardComparer(this), Power(+0), Life(+0), CreatureKeyword::Haste));
		cpAbility->SetConditionWork();
		cpAbility->GetConditionFilter().AddComparer(new CardTypeComparer(CardType::Planeswalker, false));
		cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckOpponentsOnly);
		cpAbility->SetConditionValue(1);
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever another artifact you control is put into a graveyard from the battlefield, put a +1/+1 counter on Syr Ginger and scry 1.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSyrGingerTheMealEnderCard::SetArtifactContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSyrGingerTheMealEnderCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}, {T}, Sacrifice Syr Ginger: You gain life equal to its power.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		cpAbility->SetAbilityText(_T("Gain life equal to its power. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSyrGingerTheMealEnderCard::BeforeGainLife));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSyrGingerTheMealEnderCard::SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != (const CCard*)this;
}

bool CSyrGingerTheMealEnderCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

bool CSyrGingerTheMealEnderCard::BeforeGainLife(CAbilityAction* pAction)
{
	int nLife = GET_INTEGER(GetLastKnownPower());
	if (nLife > 0)
		GainLife(this, pAction->GetController(), nLife);
	return true;
}

//____________________________________________________________________________
//
CTalionTheKindlyLordCard::CTalionTheKindlyLordCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Talion, the Kindly Lord"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Faerie, Noble), nID,
		_T("2") BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTalionTheKindlyLordCard::OnSelected))
	, m_nNumber(0)
{
	// As Talion enters, choose a number between 1 and 10. (Partial: chosen in a triggered ability when it enters)
	AddEnterTrigger(this, &CTalionTheKindlyLordCard::BeforeChoose);

	// Whenever an opponent casts a spell with mana value, power, or toughness equal to the chosen number, that player loses 2 life and
	// you draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorOpponentsOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTalionTheKindlyLordCard::SetSpellContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTalionTheKindlyLordCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CTalionTheKindlyLordCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	for (int n = 1; n <= 10; ++n)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)n;
		entry.strText.Format(_T("Choose the number %d"), n);
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CTalionTheKindlyLordCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			m_nNumber = (int)it->dwContext;
}

bool CTalionTheKindlyLordCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (!pCard || m_nNumber <= 0)
		return false;
	BOOL bMatch = (int)pCard->GetConvertedManaCost() == m_nNumber;
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (pCreature && (GET_INTEGER(pCreature->GetPower()) == m_nNumber || GET_INTEGER(pCreature->GetToughness()) == m_nNumber))
		bMatch = TRUE;
	if (!bMatch)
		return false;
	triggerContext.nValue1 = (DWORD)pCard->GetController();
	return true;
}

bool CTalionTheKindlyLordCard::BeforeDrain(CAbilityAction* pAction)
{
	LoseLife(this, (CPlayer*)GetTriggerValue1(pAction), 2);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTheGooseMotherCard::CTheGooseMotherCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("The Goose Mother"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Bird, Hydra), nID,
		GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CTheGooseMotherCard::OnZoneChanged))
	, m_nX(0)
{
	// The Goose Mother enters with X +1/+1 counters on it. (as Hooded Hydra)
	GetSpells().GetAt(0)->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// When The Goose Mother enters, create half X Food tokens, rounded up.
	AddEnterTrigger(this, &CTheGooseMotherCard::BeforeFood);

	// Whenever The Goose Mother attacks, you may sacrifice a Food. If you do, draw a card.
	AddSelfAttackTrigger(this, &CTheGooseMotherCard::BeforeSacrifice);
}

void CTheGooseMotherCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pCard != this)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield)
		return;
	m_nX = moveType == MoveType::Cast ? GetLastCastingCostConfigEntry().GetExtraValue() : 0;
	if (m_nX > 0)
		AddPlusCounter(this, m_nX);
}

bool CTheGooseMotherCard::BeforeFood(CAbilityAction* pAction)
{
	int nFood = (m_nX + 1) / 2;
	if (nFood > 0)
		CreateFood(this, pAction->GetController(), nFood);
	return true;
}

bool CTheGooseMotherCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCardFilter* pFoods = CCardFilter::GetFilter(_T("Foods"));
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = pFoods->CountIncluded(pBattlefield->GetCardContainer());
	if (nBefore <= 0)
		return true;
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 0, 1, pFoods, ZoneId::Graveyard, MoveType::Sacrifice);
	if (pFoods->CountIncluded(pBattlefield->GetCardContainer()) < nBefore)
		DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CTotentanzSwarmPiperCard::CTotentanzSwarmPiperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Totentanz, Swarm Piper"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Human, Warlock, Bard), nID,
		_T("1") BLACK_MANA_TEXT RED_MANA_TEXT, Power(2), Life(3))
{
	// Whenever Totentanz or another nontoken creature you control dies, create a 1/1 black Rat creature token with "This token can't
	// block."
	AddDiesTrigger(this, &CTotentanzSwarmPiperCard::BeforeRat);
	AddAnotherCreatureDiesTrigger(this, &CTotentanzSwarmPiperCard::SetDiesContext, &CTotentanzSwarmPiperCard::BeforeRat);

	// {1}{B}: Target attacking Rat you control gains deathtouch until end of turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1") BLACK_MANA_TEXT,
			new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Rat), false), new AttackingCreatureComparer), FALSE));
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTotentanzSwarmPiperCard::BeforeDeathtouch));
	AddAbility(cpAbility.GetPointer());
}

bool CTotentanzSwarmPiperCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != (const CCard*)this && !pCard->GetCardType().IsToken();
}

bool CTotentanzSwarmPiperCard::BeforeRat(CAbilityAction* pAction)
{
	WoeCreateRats(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CTotentanzSwarmPiperCard::BeforeDeathtouch(CAbilityAction* pAction)
{
	GainCardKeyword(pAction->GetAssociatedCard(), CardKeyword::Deathtouch);
	return false;
}

//____________________________________________________________________________
//
CTroyanGutsyExplorerCard::CTroyanGutsyExplorerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Troyan, Gutsy Explorer"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Vedalken, Scout), nID,
		_T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(1), Life(3))
{
	// {T}: Add {G}{U}. Spend this mana only to cast spells with mana value 5 or greater or spells with {X} in their mana costs.
	// (Partial: the mana has no restriction)
	AddTapManaAbility(this, GREEN_MANA_TEXT BLUE_MANA_TEXT);

	// {U}, {T}: Draw a card, then discard a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, BLUE_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Draw a card, then discard a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTroyanGutsyExplorerCard::BeforeLoot));
	AddAbility(cpAbility.GetPointer());
}

bool CTroyanGutsyExplorerCard::BeforeLoot(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	DiscardCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CWillScionOfPeaceCard::CWillScionOfPeaceCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Will, Scion of Peace"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(4))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Not implemented: {T}: Spells you cast this turn that are white and/or blue cost {X} less to cast, where X is the amount of life you
	// gained this turn. Activate only as a sorcery. (no variable cost reduction for other spells)
}

//____________________________________________________________________________
//
