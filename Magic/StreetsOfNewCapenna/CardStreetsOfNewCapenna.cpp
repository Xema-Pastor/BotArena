#include "stdafx.h"
#include "CardStreetsOfNewCapenna.h"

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

//____________________________________________________________________________
//
counted_ptr<CCard> CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID)
{
	counted_ptr<CCard> cpCard;
	do
	{
		DEFINE_CARD(CBotanicalPlazaCard);
		DEFINE_CARD(CRacersRingCard);
		DEFINE_CARD(CSkybridgeTowersCard);
		DEFINE_CARD(CTramwayStationCard);
		DEFINE_CARD(CWaterfrontDistrictCard);
		DEFINE_CARD(CBrokersHideoutCard);
		DEFINE_CARD(CCabarettiCourtyardCard);
		DEFINE_CARD(CMaestrosTheaterCard);
		DEFINE_CARD(CObscuraStorefrontCard);
		DEFINE_CARD(CRiveteersOverlookCard);
		DEFINE_CARD(CJetmirsGardenCard);
		DEFINE_CARD(CRaffinesTowerCard);
		DEFINE_CARD(CSparasHeadquartersCard);
		DEFINE_CARD(CXandersLoungeCard);
		DEFINE_CARD(CZiatorasProvingGroundCard);
		DEFINE_CARD(CElspethResplendentCard);
		DEFINE_CARD(CObNixilistheAdversaryCard);
		DEFINE_CARD(CVivienontheHuntCard);
		DEFINE_CARD(CBrokersAscendancyCard);
		DEFINE_CARD(CCabarettiAscendancyCard);
		DEFINE_CARD(CCemeteryTamperingCard);
		DEFINE_CARD(CFightRiggingCard);
		DEFINE_CARD(CHoldforRansomCard);
		DEFINE_CARD(CMostWantedCard);
		DEFINE_CARD(CObscuraAscendancyCard);
		DEFINE_CARD(CPublicEnemyCard);
		DEFINE_CARD(CRabbleRousingCard);
		DEFINE_CARD(CRaffinesGuidanceCard);
		DEFINE_CARD(CRiveteersAscendancyCard);
		DEFINE_CARD(CSecurityBypassCard);
		DEFINE_CARD(CSleepwiththeFishesCard);
		DEFINE_CARD(CStickyFingersCard);
		DEFINE_CARD(CStimulusPackageCard);
		DEFINE_CARD(CWidespreadThievingCard);
		DEFINE_CARD(CWiretappingCard);
		DEFINE_CARD(CArcSpitterCard);
		DEFINE_CARD(CBootleggersStashCard);
		DEFINE_CARD(CBrassKnucklesCard);
		DEFINE_CARD(CCementShoesCard);
		DEFINE_CARD(CCeremonialGroundbreakerCard);
		DEFINE_CARD(CCitizensCrowbarCard);
		DEFINE_CARD(CCouriersBriefcaseCard);
		DEFINE_CARD(CGildedPinionsCard);
		DEFINE_CARD(CGlitteringStockpileCard);
		DEFINE_CARD(CHaloFountainCard);
		DEFINE_CARD(CJackhammerCard);
		DEFINE_CARD(COminousParcelCard);
		DEFINE_CARD(CQuickDrawDaggerCard);
		DEFINE_CARD(CBuyYourSilenceCard);
		DEFINE_CARD(CCorpseExplosionCard);
		DEFINE_CARD(CCutoftheProfitsCard);
		DEFINE_CARD(CCutYourLossesCard);
		DEFINE_CARD(CDepopulateCard);
		DEFINE_CARD(CExtracttheTruthCard);
		DEFINE_CARD(CFatalGrudgeCard);
		DEFINE_CARD(CGraveyardShiftCard);
		DEFINE_CARD(CGrislySigilCard);
		DEFINE_CARD(CHostileTakeoverCard);
		DEFINE_CARD(CIllicitShipmentCard);
		DEFINE_CARD(CIncandescentAriaCard);
		DEFINE_CARD(CIncriminateCard);
		DEFINE_CARD(CInvoluntaryEmploymentCard);
		DEFINE_CARD(CJointheMaestrosCard);
		DEFINE_CARD(CLightEmUpCard);
		DEFINE_CARD(CPatchUpCard);
		DEFINE_CARD(CReadytoRumbleCard);
		DEFINE_CARD(CRoguesGalleryCard);
		DEFINE_CARD(CRooftopNuisanceCard);
		DEFINE_CARD(CStrangleCard);
		DEFINE_CARD(CStructuralAssaultCard);
		DEFINE_CARD(CTaketotheStreetsCard);
		DEFINE_CARD(CWhackCard);
		DEFINE_CARD(CALittleChatCard);
		DEFINE_CARD(CAnOfferYouCantRefuseCard);
		DEFINE_CARD(CAntagonizeCard);
		DEFINE_CARD(CBigScoreCard);
		DEFINE_CARD(CBoonofSafetyCard);
		DEFINE_CARD(CBouncersBeatdownCard);
		DEFINE_CARD(CBrokersCharmCard);
		DEFINE_CARD(CCabarettiCharmCard);
		DEFINE_CARD(CCallInaProfessionalCard);
		DEFINE_CARD(CCasetheJointCard);
		DEFINE_CARD(CDaringEscapeCard);
		DEFINE_CARD(CDealGoneBadCard);
		DEFINE_CARD(CDemonsDueCard);
		DEFINE_CARD(CDigUptheBodyCard);
		DEFINE_CARD(CEndlessDetourCard);
		DEFINE_CARD(CEventheScoreCard);
		DEFINE_CARD(CExoticPetsCard);
		DEFINE_CARD(CFakeYourOwnDeathCard);
		DEFINE_CARD(CFortheFamilyCard);
		DEFINE_CARD(CKnockoutBlowCard);
		DEFINE_CARD(CLuxuriousLibationCard);
		DEFINE_CARD(CMaestrosCharmCard);
		DEFINE_CARD(CMakeDisappearCard);
		DEFINE_CARD(CObscuraCharmCard);
		DEFINE_CARD(COutoftheWayCard);
		DEFINE_CARD(CPrizefightCard);
		DEFINE_CARD(CRefusetoYieldCard);
		DEFINE_CARD(CRevelationofPowerCard);
		DEFINE_CARD(CRiveteersCharmCard);
		DEFINE_CARD(CRunOutofTownCard);
		DEFINE_CARD(CSlipOuttheBackCard);
		DEFINE_CARD(CTaintedIndulgenceCard);
		DEFINE_CARD(CTorchBreathCard);
		DEFINE_CARD(CUnleashtheInfernoCard);
		DEFINE_CARD(CVoidRendCard);
		DEFINE_CARD(CWarmWelcomeCard);
		DEFINE_CARD(CAngelicObserverCard);
		DEFINE_CARD(CBackupAgentCard);
		DEFINE_CARD(CBallroomBrawlersCard);
		DEFINE_CARD(CBrokersInitiateCard);
		DEFINE_CARD(CCelebrityFencerCard);
		DEFINE_CARD(CDapperShieldmateCard);
		DEFINE_CARD(CExtractionSpecialistCard);
		DEFINE_CARD(CGatheringThrongCard);
		DEFINE_CARD(CGiadaFontofHopeCard);
		DEFINE_CARD(CIlluminatorVirtuosoCard);
		DEFINE_CARD(CInspiringOverseerCard);
		DEFINE_CARD(CMagesAttendantCard);
		DEFINE_CARD(CRaffinesInformantCard);
		DEFINE_CARD(CRumorGathererCard);
		DEFINE_CARD(CSanctuaryWardenCard);
		DEFINE_CARD(CSkyCrierCard);
		DEFINE_CARD(CSpeakeasyServerCard);
		DEFINE_CARD(CSwoopingProtectorCard);
		DEFINE_CARD(CAttendedSocialiteCard);
		DEFINE_CARD(CCabarettiInitiateCard);
		DEFINE_CARD(CCaldaiaStrongarmCard);
		DEFINE_CARD(CCivicGardenerCard);
		DEFINE_CARD(CCleanupCrewCard);
		DEFINE_CARD(CElegantEntourageCard);
		DEFINE_CARD(CFreelanceMuscleCard);
		DEFINE_CARD(CGalaGreetersCard);
		DEFINE_CARD(CGlittermongerCard);
		DEFINE_CARD(CHighRiseSawjackCard);
		DEFINE_CARD(CJewelThiefCard);
		DEFINE_CARD(CRhoxPummelerCard);
		DEFINE_CARD(CRiveteersDecoyCard);
		DEFINE_CARD(CSocialClimberCard);
		DEFINE_CARD(CTitanofIndustryCard);
		DEFINE_CARD(CTopiaryStomperCard);
		DEFINE_CARD(CVenomConnoisseurCard);
		DEFINE_CARD(CVoiceoftheVerminCard);
		DEFINE_CARD(CWorkshopWarchiefCard);
		DEFINE_CARD(CDevilishValetCard);
		DEFINE_CARD(CExhibitionMagicianCard);
		DEFINE_CARD(CGoldhoundCard);
		DEFINE_CARD(CJaxistheTroublemakerCard);
		DEFINE_CARD(CMayhemPatrolCard);
		DEFINE_CARD(CPlasmaJockeyCard);
		DEFINE_CARD(CProfessionalFaceBreakerCard);
		DEFINE_CARD(CPugnaciousPugilistCard);
		DEFINE_CARD(CPyreSledgeArsonistCard);
		DEFINE_CARD(CRiveteersInitiateCard);
		DEFINE_CARD(CRiveteersRequisitionerCard);
		DEFINE_CARD(CSizzlingSoloistCard);
		DEFINE_CARD(CWittyRoastmasterCard);
		DEFINE_CARD(CWreckingCrewCard);
		DEFINE_CARD(CBodyLaundererCard);
		DEFINE_CARD(CCorruptCourtOfficialCard);
		DEFINE_CARD(CCrookedCustodianCard);
		DEFINE_CARD(CCutthroatContenderCard);
		DEFINE_CARD(CDuskManglerCard);
		DEFINE_CARD(CGirderGoonsCard);
		DEFINE_CARD(CMaestrosInitiateCard);
		DEFINE_CARD(CMidnightAssassinCard);
		DEFINE_CARD(CNightClubberCard);
		DEFINE_CARD(CRaffinesSilencerCard);
		DEFINE_CARD(CRevelRuinerCard);
		DEFINE_CARD(CSanguineSpyCard);
		DEFINE_CARD(CShadowofMortalityCard);
		DEFINE_CARD(CShakedownHeavyCard);
		DEFINE_CARD(CTavernSwindlerCard);
		DEFINE_CARD(CTenaciousUnderdogCard);
		DEFINE_CARD(CVampireScrivenerCard);
		DEFINE_CARD(CAllSeeingArbiterCard);
		DEFINE_CARD(CBackstreetBruiserCard);
		DEFINE_CARD(CBrokersVeteranCard);
		DEFINE_CARD(CEchoInspectorCard);
		DEFINE_CARD(CExpendableLackeyCard);
		DEFINE_CARD(CFaerieVandalCard);
		DEFINE_CARD(CHypnoticGrifterCard);
		DEFINE_CARD(CLedgerShredderCard);
		DEFINE_CARD(CObscuraInitiateCard);
		DEFINE_CARD(CPsionicSnoopCard);
		DEFINE_CARD(CPsychicPickpocketCard);
		DEFINE_CARD(CReservoirKrakenCard);
		DEFINE_CARD(CSewerCrocodileCard);
		DEFINE_CARD(CWingshieldAgentCard);
		DEFINE_CARD(CAvenHeartstabberCard);
		DEFINE_CARD(CBlackMarketTycoonCard);
		DEFINE_CARD(CBodyDropperCard);
		DEFINE_CARD(CBrazenUpstartCard);
		DEFINE_CARD(CCelestialRegulatorCard);
		DEFINE_CARD(CChromeCatCard);
		DEFINE_CARD(CCivilServantCard);
		DEFINE_CARD(CCormelaGlamourThiefCard);
		DEFINE_CARD(CCorpseAppraiserCard);
		DEFINE_CARD(CCrewCaptainCard);
		DEFINE_CARD(CDarlingoftheMassesCard);
		DEFINE_CARD(CDisciplinedDuelistCard);
		DEFINE_CARD(CFleetfootDancerCard);
		DEFINE_CARD(CForgeBossCard);
		DEFINE_CARD(CGlamorousOutlawCard);
		DEFINE_CARD(CHaloScarabCard);
		DEFINE_CARD(CJetmirNexusofRevelsCard);
		DEFINE_CARD(CJetmirsFixerCard);
		DEFINE_CARD(CLagrellatheMagpieCard);
		DEFINE_CARD(CLordXandertheCollectorCard);
		DEFINE_CARD(CMaestrosDiabolistCard);
		DEFINE_CARD(CMaskedBanditsCard);
		DEFINE_CARD(CMetropolisAngelCard);
		DEFINE_CARD(CMrOrfeotheBoulderCard);
		DEFINE_CARD(CNimbleLarcenistCard);
		DEFINE_CARD(CObscuraInterceptorCard);
		DEFINE_CARD(COgnistheDragonsLashCard);
		DEFINE_CARD(CParagonofModernityCard);
		DEFINE_CARD(CParkHeightsPegasusCard);
		DEFINE_CARD(CQuezaAugurofAgoniesCard);
		DEFINE_CARD(CRaffineSchemingSeerCard);
		DEFINE_CARD(CRakishRevelersCard);
		DEFINE_CARD(CRigoStreetwiseMentorCard);
		DEFINE_CARD(CRoccoCabarettiCatererCard);
		DEFINE_CARD(CScuttlingButlerCard);
		DEFINE_CARD(CSecurityRhoxCard);
		DEFINE_CARD(CShatteredSeraphCard);
		DEFINE_CARD(CSnoopingNewsieCard);
		DEFINE_CARD(CSoulofEmancipationCard);
		DEFINE_CARD(CSparasAdjudicatorsCard);
		DEFINE_CARD(CSuspiciousBookcaseCard);
		DEFINE_CARD(CSyndicateInfiltratorCard);
		DEFINE_CARD(CToluzCleverConductorCard);
		DEFINE_CARD(CZiatorasEnvoyCard);
		DEFINE_CARD(CZiatoratheIncineratorCard);
		DEFINE_CARD(CCapennaExpressCard);
		DEFINE_CARD(CGetawayCarCard);
		DEFINE_CARD(CHoardHaulerCard);
		DEFINE_CARD(CMysteriousLimousineCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
//____________________________________________________________________________
//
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

//____________________________________________________________________________
//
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

//____________________________________________________________________________
//
CBotanicalPlazaCard::CBotanicalPlazaCard(CGame* pGame, UINT nID)
	: CSncDualBase(pGame, _T("Botanical Plaza"), nID, GREEN_MANA_TEXT, WHITE_MANA_TEXT)
{
}

CRacersRingCard::CRacersRingCard(CGame* pGame, UINT nID)
	: CSncDualBase(pGame, _T("Racers' Ring"), nID, RED_MANA_TEXT, GREEN_MANA_TEXT)
{
}

CSkybridgeTowersCard::CSkybridgeTowersCard(CGame* pGame, UINT nID)
	: CSncDualBase(pGame, _T("Skybridge Towers"), nID, WHITE_MANA_TEXT, BLUE_MANA_TEXT)
{
}

CTramwayStationCard::CTramwayStationCard(CGame* pGame, UINT nID)
	: CSncDualBase(pGame, _T("Tramway Station"), nID, BLACK_MANA_TEXT, RED_MANA_TEXT)
{
}

CWaterfrontDistrictCard::CWaterfrontDistrictCard(CGame* pGame, UINT nID)
	: CSncDualBase(pGame, _T("Waterfront District"), nID, BLUE_MANA_TEXT, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CBrokersHideoutCard::CBrokersHideoutCard(CGame* pGame, UINT nID)
	: CSncFamilyLandBase(pGame, _T("Brokers Hideout"), nID, CardType::Forest | CardType::Plains | CardType::Island)
{
}

CCabarettiCourtyardCard::CCabarettiCourtyardCard(CGame* pGame, UINT nID)
	: CSncFamilyLandBase(pGame, _T("Cabaretti Courtyard"), nID, CardType::Mountain | CardType::Forest | CardType::Plains)
{
}

CMaestrosTheaterCard::CMaestrosTheaterCard(CGame* pGame, UINT nID)
	: CSncFamilyLandBase(pGame, _T("Maestros Theater"), nID, CardType::Island | CardType::Swamp | CardType::Mountain)
{
}

CObscuraStorefrontCard::CObscuraStorefrontCard(CGame* pGame, UINT nID)
	: CSncFamilyLandBase(pGame, _T("Obscura Storefront"), nID, CardType::Plains | CardType::Island | CardType::Swamp)
{
}

CRiveteersOverlookCard::CRiveteersOverlookCard(CGame* pGame, UINT nID)
	: CSncFamilyLandBase(pGame, _T("Riveteers Overlook"), nID, CardType::Swamp | CardType::Mountain | CardType::Forest)
{
}

//____________________________________________________________________________
//
CJetmirsGardenCard::CJetmirsGardenCard(CGame* pGame, UINT nID)
	: CTriomeBase(pGame, _T("Jetmir's Garden"), nID, CardType::Mountain | CardType::Forest | CardType::Plains,
		RED_MANA_TEXT, GREEN_MANA_TEXT, WHITE_MANA_TEXT)
{
}

CRaffinesTowerCard::CRaffinesTowerCard(CGame* pGame, UINT nID)
	: CTriomeBase(pGame, _T("Raffine's Tower"), nID, CardType::Plains | CardType::Island | CardType::Swamp,
		WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT)
{
}

CSparasHeadquartersCard::CSparasHeadquartersCard(CGame* pGame, UINT nID)
	: CTriomeBase(pGame, _T("Spara's Headquarters"), nID, CardType::Forest | CardType::Plains | CardType::Island,
		GREEN_MANA_TEXT, WHITE_MANA_TEXT, BLUE_MANA_TEXT)
{
}

CXandersLoungeCard::CXandersLoungeCard(CGame* pGame, UINT nID)
	: CTriomeBase(pGame, _T("Xander's Lounge"), nID, CardType::Island | CardType::Swamp | CardType::Mountain,
		BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT)
{
}

CZiatorasProvingGroundCard::CZiatorasProvingGroundCard(CGame* pGame, UINT nID)
	: CTriomeBase(pGame, _T("Ziatora's Proving Ground"), nID, CardType::Swamp | CardType::Mountain | CardType::Forest,
		BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
#define ANGEL_K_TOKEN_NAME			_T("Angel (K)")
#define ANGEL_K_TOKEN_ID			55070
#define RHINO_WARRIOR_A_TOKEN_NAME	_T("Rhino Warrior (A)")
#define RHINO_WARRIOR_A_TOKEN_ID	55243

//____________________________________________________________________________
//
CElspethResplendentCard::CElspethResplendentCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Elspeth Resplendent"), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT,
		PlaneswalkerType::Elspeth, 5)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CElspethResplendentCard::OnSelected))
	, m_PermanentFilter(_T("a permanent card with mana value 3 or less"), _T("permanent cards with mana value 3 or less"),
		new AndCardComparer(new CardTypeComparer(CardType::_Permanent, false), new ConvertedManaCostComparer<std::less_equal<int> >(3)))
{
	// +1: Choose up to one target creature. Put a +1/+1 counter and a counter from among flying, first strike, lifelink, or vigilance
	// on it.
	AddTargetLoyaltyAbility(this, +1, new AnyCreatureComparer, FALSE, Characteristic::Positive,
		&CElspethResplendentCard::BeforeCounters)->GetTargeting()->SetSubjectCount(0, 1);

	// -3: Look at the top seven cards of your library. You may put a permanent card with mana value 3 or less from among them onto
	// the battlefield with a shield counter on it. Put the rest on the bottom of your library in a random order.
	AddLoyaltyAbility(this, -3, _T("-3: Look at the top seven cards of your library. You may put a permanent card with mana value 3 or less onto the battlefield with a shield counter on it."),
		&CElspethResplendentCard::BeforeLook);

	// -7: Create five 3/3 white Angel creature tokens with flying.
	AddLoyaltyAbility(this, -7, _T("-7: Create five 3/3 white Angel creature tokens with flying."), &CElspethResplendentCard::BeforeAngels);
}

bool CElspethResplendentCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	AddPlusCounter(pCard);

	LPCTSTR texts[] = { _T("flying"), _T("first strike"), _T("lifelink"), _T("vigilance") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < _countof(texts); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = i;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put a %s counter on %s"), texts[i], pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), (DWORD)pCard);
	return false;
}

void CElspethResplendentCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pCard = (CCard*)dwContext1;
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return;
	LPCTSTR counters[] = { FLYING_COUNTER, FIRST_STRIKE_COUNTER, LIFELINK_COUNTER, VIGILANCE_COUNTER };
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected && it->dwContext < 4)
			CCardCounterModifier(counters[it->dwContext], +1).ApplyTo(pCard);
}

bool CElspethResplendentCard::BeforeLook(CAbilityAction* pAction)
{
	// (the card put onto the battlefield is collected to put the shield counter on it; the rest go to the bottom)
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer selected;
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 7,
		CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, CZoneModifier::RoleType::PrimaryPlayer, &selected);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::AllPlayers, &m_PermanentFilter,
		ZoneId::Battlefield, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.SetReorderInformation(true, ZoneId::Library, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Bottom);
	pModifier.ApplyTo(pController);

	for (int i = 0; i < selected.GetSize(); ++i)
		if (selected.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(SHIELD_COUNTER, +1).ApplyTo(selected.GetAt(i));
	return true;
}

bool CElspethResplendentCard::BeforeAngels(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), ANGEL_K_TOKEN_NAME, ANGEL_K_TOKEN_ID, 5);
	return true;
}

//____________________________________________________________________________
//
CObNixilistheAdversaryCard::CObNixilistheAdversaryCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Ob Nixilis, the Adversary"), nID,
		_T("1") BLACK_MANA_TEXT RED_MANA_TEXT,
		PlaneswalkerType::Nixilis, 3)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CObNixilistheAdversaryCard::OnSelected))
{
	// Casualty X. The copy isn't legendary and has starting loyalty X.
	// Not implemented: the copy of a planeswalker spell.

	// +1: Each opponent loses 2 life unless they discard a card. If you control a Demon or Devil, you gain 2 life.
	AddLoyaltyAbility(this, +1, _T("+1: Each opponent loses 2 life unless they discard a card. If you control a Demon or Devil, you gain 2 life."),
		&CObNixilistheAdversaryCard::BeforeDrain);

	// -2: Create a 1/1 red Devil creature token with "When this token dies, it deals 1 damage to any target."
	AddLoyaltyAbility(this, -2, _T("-2: Create a 1/1 red Devil creature token with \"When this token dies, it deals 1 damage to any target.\""),
		&CObNixilistheAdversaryCard::BeforeDevil);

	// -7: Target player draws seven cards and loses 7 life.
	CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, -7, new FalseCardComparer, TRUE, Characteristic::Negative,
		&CObNixilistheAdversaryCard::BeforeDraw);
	pAbility->SetAbilityText(_T("-7: Target player draws seven cards and loses 7 life."));
}

bool CObNixilistheAdversaryCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent == pController)
			continue;
		if (pOpponent->GetZoneById(ZoneId::Hand)->GetSize() == 0)
		{
			CLifeModifier(Life(-2), this, PreventableType::NotPreventable, DamageType::NotDealingDamage).ApplyTo(pOpponent);
			continue;
		}
		std::vector<SelectionEntry> entries;
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Lose 2 life");
		entries.push_back(entry);
		entry.dwContext = 2;
		entry.strText = _T("Discard a card");
		entries.push_back(entry);
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pOpponent);
	}

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pController, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (CreatureTypeComparer(CREATURE_TYPE2(Demon, Devil), false)(creatures.GetAt(i)))
		{
			GainLife(this, pController, 2);
			break;
		}
	return true;
}

void CObNixilistheAdversaryCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
			CLifeModifier(Life(-2), this, PreventableType::NotPreventable, DamageType::NotDealingDamage).ApplyTo(pSelectionPlayer);
		else
			DiscardCards(GetGame(), pSelectionPlayer, 1);
	}
}

bool CObNixilistheAdversaryCard::BeforeDevil(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), DEVIL_A_TOKEN_NAME, DEVIL_A_TOKEN_ID, 1);
	return true;
}

bool CObNixilistheAdversaryCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
	{
		DrawCards(GetGame(), pPlayer, 7);
		CLifeModifier(Life(-7), this, PreventableType::NotPreventable, DamageType::NotDealingDamage).ApplyTo(pPlayer);
	}
	return false;
}

//____________________________________________________________________________
//
CVivienontheHuntCard::CVivienontheHuntCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Vivien on the Hunt"), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT,
		PlaneswalkerType::Vivien, 4)
{
	// +2: You may sacrifice a creature. If you do, search your library for a creature card with mana value equal to 1 plus the
	// sacrificed creature's mana value, put it onto the battlefield, then shuffle.
	AddLoyaltyAbility(this, +2, _T("+2: You may sacrifice a creature. If you do, search your library for a creature card with mana value equal to 1 plus its mana value, put it onto the battlefield."),
		&CVivienontheHuntCard::BeforeSacrifice);

	// +1: Mill five cards, then put any number of creature cards milled this way into your hand.
	// Partial: all the creature cards milled this way are put into your hand.
	AddLoyaltyAbility(this, +1, _T("+1: Mill five cards, then put the creature cards milled this way into your hand."),
		&CVivienontheHuntCard::BeforeMill);

	// -1: Create a 4/4 green Rhino Warrior creature token.
	AddLoyaltyAbility(this, -1, _T("-1: Create a 4/4 green Rhino Warrior creature token."), &CVivienontheHuntCard::BeforeRhino);
}

bool CVivienontheHuntCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);

	// (the sacrificed creature is the one that isn't on the battlefield after the choice)
	std::set<CCard*> before;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetCardType().IsCreature())
			before.insert(pBattlefield->GetAt(i));

	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 0, 1, CCardFilter::GetFilter(_T("creatures")), ZoneId::Graveyard,
		MoveType::Sacrifice);

	CCard* pSacrificed = NULL;
	for (std::set<CCard*>::const_iterator it = before.begin(); it != before.end(); ++it)
		if ((*it)->GetZoneId() != ZoneId::Battlefield)
			pSacrificed = *it;
	if (!pSacrificed)
		return true;

	int nManaValue = (int)pSacrificed->GetConvertedManaCost() + 1;
	CCardFilter filter(_T("a creature card"), _T("creature cards"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new ConvertedManaCostComparer<std::equal_to<int> >(nManaValue)));
	SearchToBattlefield(GetGame(), pController, 1, &filter, FALSE);
	return true;
}

bool CVivienontheHuntCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	CCountedCardContainer milled;
	for (int i = 0; i < 5 && i < pLibrary->GetSize(); ++i)
		milled.AddCard(pLibrary->GetAt(pLibrary->GetSize() - 1 - i), CardPlacement::Top);

	Mill(pController, 5);

	for (int i = 0; i < milled.GetSize(); ++i)
	{
		CCard* pCard = milled.GetAt(i);
		if (pCard->GetZoneId() == ZoneId::Graveyard && pCard->GetCardType().IsCreature())
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	}
	return true;
}

bool CVivienontheHuntCard::BeforeRhino(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), RHINO_WARRIOR_A_TOKEN_NAME, RHINO_WARRIOR_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
#define CITIZEN_C_TOKEN_NAME		_T("Citizen (C)")
#define CITIZEN_C_TOKEN_ID			55244
#define FISH_A_TOKEN_NAME			_T("Fish (A)")
#define FISH_A_TOKEN_ID				55245
#define SPIRIT_Z_TOKEN_NAME			_T("Spirit (Z)")
#define SPIRIT_Z_TOKEN_ID			55246
#define SOUL_COUNTER_SNC			_T("soul counter")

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

//____________________________________________________________________________
//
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

//____________________________________________________________________________
//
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

//____________________________________________________________________________
//
CBrokersAscendancyCard::CBrokersAscendancyCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Brokers Ascendancy"), CardType::GlobalEnchantment, nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Enchantment)
{
	// At the beginning of your end step, put a +1/+1 counter on each creature you control and a loyalty counter on each planeswalker
	// you control.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBrokersAscendancyCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CBrokersAscendancyCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer creatures, planeswalkers;
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetCardType().IsCreature())
			creatures.AddCard(pCard, CardPlacement::Top);
		if (pCard->GetCardType().IsPlaneswalker())
			planeswalkers.AddCard(pCard, CardPlacement::Top);
	}
	for (int i = 0; i < creatures.GetSize(); ++i)
		AddPlusCounter(creatures.GetAt(i));
	for (int i = 0; i < planeswalkers.GetSize(); ++i)
		CCardCounterModifier(LOYALTY_COUNTER, +1).ApplyTo(planeswalkers.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CCabarettiAscendancyCard::CCabarettiAscendancyCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Cabaretti Ascendancy"), CardType::GlobalEnchantment, nID,
		RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CCabarettiAscendancyCard::OnSelected))
{
	// At the beginning of your upkeep, look at the top card of your library. If it's a creature or planeswalker card, you may reveal
	// it and put it into your hand. If you don't put the card into your hand, you may put it on the bottom of your library.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UpkeepStep));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCabarettiAscendancyCard::BeforeLook));
	AddAbility(cpAbility.GetPointer());
}

bool CCabarettiAscendancyCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;

	CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1);
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	if ((pCard->GetCardType() & (CardType::Creature | CardType::Planeswalker)).Any())
	{
		entry.dwContext = 1;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Reveal %s and put it into your hand"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	entry.dwContext = 2;
	entry.cpAssociatedCard = pCard;
	entry.strText.Format(_T("Put %s on the bottom of your library"), pCard->GetCardName(TRUE));
	entries.push_back(entry);
	entry.dwContext = 3;
	entry.strText.Format(_T("Leave %s on top of your library"), pCard->GetCardName(TRUE));
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController, (DWORD)pCard);
	return true;
}

void CCabarettiAscendancyCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pCard = (CCard*)dwContext1;
	if (!pCard || pCard->GetZoneId() != ZoneId::Library)
		return;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
			CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
		else if (it->dwContext == 2)
		{
			CCountedCardContainer cards;
			cards.AddCard(pCard, CardPlacement::Top);
			pSelectionPlayer->GetZoneById(ZoneId::Library)->ReorderCards(cards, CardPlacement::Bottom);
		}
	}
}

//____________________________________________________________________________
//
CCemeteryTamperingCard::CCemeteryTamperingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Cemetery Tampering"), CardType::GlobalEnchantment, nID,
		_T("2") BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_Hideaway(this)
{
	// Hideaway 5
	m_Hideaway.AddHideaway(5);

	// At the beginning of your upkeep, you may mill three cards. Then if there are twenty or more cards in your graveyard, you may play
	// the exiled card without paying its mana cost.
	// Partial: the exiled card is played with an ability, while there are twenty or more cards in your graveyard.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UpkeepStep));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCemeteryTamperingCard::BeforeMill));
	AddAbility(cpAbility.GetPointer());

	AddPlayableIf(this, m_Hideaway.AddPlayAbility(_T("")), &CCemeteryTamperingCard::CanPlay);
}

bool CCemeteryTamperingCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 3);
	return true;
}

BOOL CCemeteryTamperingCard::CanPlay(BOOL bIncludeTricks)
{
	return GetController() && GetController()->GetZoneById(ZoneId::Graveyard)->GetSize() >= 20;
}

//____________________________________________________________________________
//
CFightRiggingCard::CFightRiggingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Fight Rigging"), CardType::GlobalEnchantment, nID,
		_T("2") GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Hideaway(this)
{
	// Hideaway 5
	m_Hideaway.AddHideaway(5);

	// At the beginning of combat on your turn, put a +1/+1 counter on target creature you control. Then if you control a creature with
	// power 7 or greater, you may play the exiled card without paying its mana cost.
	// Partial: the exiled card is played with an ability, while you control a creature with power 7 or greater.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::BeginningOfCombatStep));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFightRiggingCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());

	AddPlayableIf(this, m_Hideaway.AddPlayAbility(_T("")), &CFightRiggingCard::CanPlay);
}

bool CFightRiggingCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard);
	return false;
}

BOOL CFightRiggingCard::CanPlay(BOOL bIncludeTricks)
{
	CPlayer* pController = GetController();
	if (!pController)
		return FALSE;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pBattlefield->GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature() && pCreature->GetPower() >= Power(7))
			return TRUE;
	}
	return FALSE;
}

//____________________________________________________________________________
//
CHoldforRansomCard::CHoldforRansomCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Hold for Ransom"), nID,
		_T("1") WHITE_MANA_TEXT, Power(+0), Life(+0), CreatureKeyword::CantAttack | CreatureKeyword::CantBlock)
{
	// Enchanted creature can't attack or block and has "{7}: Hold for Ransom's controller sacrifices it and draws a card. Activate
	// only as a sorcery." (a granted ability, as Compulsory Rest)
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().LinkCardModifier(new CCardAbilityModifier(
		CCardAbilityModifier::CreateAbilityCallback(this, &CHoldforRansomCard::CreateRansomAbility)));
}

counted_ptr<CAbility> CHoldforRansomCard::CreateRansomAbility(CCard* pCard)
{
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(pCard, _T("7")));
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("{7}: Hold for Ransom's controller sacrifices it and draws a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHoldforRansomCard::BeforeRansom));
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

bool CHoldforRansomCard::BeforeRansom(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	CPlayer* pController = GetController();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pController).ApplyTo(this);
	DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CMostWantedCard::CMostWantedCard(CGame* pGame, UINT nID)
	: CSncAuraBase(pGame, _T("Most Wanted"), nID, _T("2") GREEN_MANA_TEXT, +2, +1, CreatureKeyword::Null)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When enchanted creature dies, create two Treasure tokens.
	AddEnchantedDiesTrigger(CAbility::ResolutionStartedCallback(this, &CMostWantedCard::BeforeTreasures));
}

bool CMostWantedCard::BeforeTreasures(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CObscuraAscendancyCard::CObscuraAscendancyCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Obscura Ascendancy"), CardType::GlobalEnchantment, nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// Whenever you cast a spell, if its mana value is equal to 1 plus the number of soul counters on this enchantment, put a soul
	// counter on this enchantment, then create a 2/2 white Spirit creature token with flying.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CObscuraAscendancyCard::SetCastContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CObscuraAscendancyCard::BeforeSpirit));
		AddAbility(cpAbility.GetPointer());
	}

	// As long as there are five or more soul counters on this enchantment, Spirits you control get +3/+3.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Spirit), false),
					new SourceCounterAtLeastComparer(this, SOUL_COUNTER_SNC, 5)),
				Power(+3), Life(+3)));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}
}

bool CObscuraAscendancyCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	const Counter* pCounter = GetCounterContainer()->GetCounter(SOUL_COUNTER_SNC);
	int nSouls = pCounter ? pCounter->GetCount() : 0;
	return pCard && (int)pCard->GetConvertedManaCost() == nSouls + 1;
}

bool CObscuraAscendancyCard::BeforeSpirit(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(SOUL_COUNTER_SNC, +1).ApplyTo(this);
	CreateTokens(GetGame(), pAction->GetController(), SPIRIT_Z_TOKEN_NAME, SPIRIT_Z_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CPublicEnemyCard::CPublicEnemyCard(CGame* pGame, UINT nID)
	: CSncAuraBase(pGame, _T("Public Enemy"), nID, _T("2") BLUE_MANA_TEXT, 0, 0, CreatureKeyword::Null)
{
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

	// All creatures attack enchanted creature's controller each combat if able.
	// Partial: the creatures of the other players must attack each combat (the attacked player isn't forced).
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this, new NotEnchantedControllerComparer(this), Power(+0), Life(+0),
			CreatureKeyword::MustAttack));
	AddAbility(cpAbility.GetPointer());

	// When enchanted creature dies, draw a card.
	AddEnchantedDiesTrigger(CAbility::ResolutionStartedCallback(this, &CPublicEnemyCard::BeforeDraw));
}

bool CPublicEnemyCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CRabbleRousingCard::CRabbleRousingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Rabble Rousing"), CardType::GlobalEnchantment, nID,
		_T("4") WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Hideaway(this)
	, m_nTurn(-1)
	, m_nNode(0)
{
	// Hideaway 5
	m_Hideaway.AddHideaway(5);

	// Whenever you attack with one or more creatures, create that many 1/1 green and white Citizen creature tokens. Then if you control
	// ten or more creatures, you may play the exiled card without paying its mana cost. (the context lets only the first attacker of
	// each combat through)
	// Partial: the exiled card is played with an ability, while you control ten or more creatures.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback,
						   &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRabbleRousingCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRabbleRousingCard::BeforeCitizens));
	AddAbility(cpAbility.GetPointer());

	AddPlayableIf(this, m_Hideaway.AddPlayAbility(_T("")), &CRabbleRousingCard::CanPlay);
}

bool CRabbleRousingCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	int nNode = reinterpret_cast<int>(GetGame()->GetCurrentNode());
	if (m_nTurn == GetGame()->GetGameTurnNumber() && m_nNode == nNode)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	m_nNode = nNode;
	return true;
}

bool CRabbleRousingCard::BeforeCitizens(CAbilityAction* pAction)
{
	int nCount = 0;
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pBattlefield->GetAt(i));
		if (pCreature && pCreature->IsAttacking())
			++nCount;
	}
	if (nCount > 0)
		CreateTokens(GetGame(), pAction->GetController(), CITIZEN_C_TOKEN_NAME, CITIZEN_C_TOKEN_ID, nCount);
	return true;
}

BOOL CRabbleRousingCard::CanPlay(BOOL bIncludeTricks)
{
	return GetController() && CountCreatures(GetGame(), GetController()) >= 10;
}

//____________________________________________________________________________
//
CRaffinesGuidanceCard::CRaffinesGuidanceCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Raffine's Guidance"), nID,
		WHITE_MANA_TEXT, Power(+1), Life(+1), CreatureKeyword::Null)
{
	// You may cast this card from your graveyard by paying {2}{W} rather than paying its mana cost. (a second Aura spell, as the
	// Auras with escape of Theros Beyond Death)
	counted_ptr<CChgPwrTghAttrEnchant> cpSpell(
		::CreateObject<CChgPwrTghAttrEnchant>(this, _T("2") WHITE_MANA_TEXT, Power(+1), Life(+1), CreatureKeyword::Null));
	cpSpell->SetGraveyardOnly();
	cpSpell->SetMainSpell(FALSE);
	cpSpell->SetAbilityText(_T("Cast from your graveyard. Casts"));
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CRiveteersAscendancyCard::CRiveteersAscendancyCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Riveteers Ascendancy"), CardType::GlobalEnchantment, nID,
		BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_nTurn(-1)
{
	// Whenever you sacrifice a creature, you may return target creature card with lesser mana value from your graveyard to the
	// battlefield tapped. Do this only once each turn.
	// Partial: it triggers only for the first creature you sacrifice each turn.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
	cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRiveteersAscendancyCard::SetSacrificeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRiveteersAscendancyCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CRiveteersAscendancyCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || moveType != MoveType::Sacrifice || m_nTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	triggerContext.nValue1 = pCard->GetConvertedManaCost();
	return true;
}

bool CRiveteersAscendancyCard::BeforeReturn(CAbilityAction* pAction)
{
	int nManaValue = GetTriggerValue1(pAction);
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard || (int)pCard->GetConvertedManaCost() >= nManaValue)
		return false;

	CMoveCardModifier pReturn = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController());
	pReturn.SetTapped(TRUE);
	pReturn.ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CSecurityBypassCard::CSecurityBypassCard(CGame* pGame, UINT nID)
	: CSncAuraBase(pGame, _T("Security Bypass"), nID, _T("1") BLUE_MANA_TEXT, 0, 0, CreatureKeyword::Null)
{
	// As long as enchanted creature is attacking alone, it can't be blocked.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new EnchantedByComparer(this), new AttackingAloneComparer),
			Power(+0), Life(+0), CreatureKeyword::Unblockable));
	AddAbility(cpAbility.GetPointer());

	// Enchanted creature has "Whenever this creature deals combat damage to a player, it connives."
	AddEnchantedDamageTrigger(CAbility::ResolutionStartedCallback(this, &CSecurityBypassCard::BeforeConnive));
}

bool CSecurityBypassCard::BeforeConnive(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		Connive(pCreature, pCreature->GetController());
	return true;
}

//____________________________________________________________________________
//
CSleepwiththeFishesCard::CSleepwiththeFishesCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Sleep with the Fishes"), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(+0), Life(+0), CreatureKeyword::Null)
{
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

	// Enchanted creature doesn't untap during its controller's untap step.
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::NoUntapInUntapPhase);
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);

	// When this Aura enters, tap enchanted creature and you create a 1/1 blue Fish creature token with "This token can't be blocked."
	AddEnterTrigger(this, &CSleepwiththeFishesCard::BeforeTap);
}

bool CSleepwiththeFishesCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pCreature);
	CreateTokens(GetGame(), pAction->GetController(), FISH_A_TOKEN_NAME, FISH_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CStickyFingersCard::CStickyFingersCard(CGame* pGame, UINT nID)
	: CSncAuraBase(pGame, _T("Sticky Fingers"), nID, RED_MANA_TEXT, 0, 0, CreatureKeyword::CantBeBlockedBy1)
{
	// Enchanted creature has menace and "Whenever this creature deals combat damage to a player, create a Treasure token."
	AddEnchantedDamageTrigger(CAbility::ResolutionStartedCallback(this, &CStickyFingersCard::BeforeTreasure));

	// When enchanted creature dies, draw a card.
	AddEnchantedDiesTrigger(CAbility::ResolutionStartedCallback(this, &CStickyFingersCard::BeforeDraw));
}

bool CStickyFingersCard::BeforeTreasure(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	CreateTreasure(GetGame(), pCreature ? pCreature->GetController() : pAction->GetController(), 1);
	return true;
}

bool CStickyFingersCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CStimulusPackageCard::CStimulusPackageCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Stimulus Package"), CardType::GlobalEnchantment, nID,
		_T("2") RED_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, create two Treasure tokens.
	AddEnterTrigger(this, &CStimulusPackageCard::BeforeTreasures);

	// Sacrifice a Treasure: Create a 1/1 green and white Citizen creature token.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("Treasures")));
	cpAbility->SetAbilityText(_T("Sacrifice a Treasure: Create a 1/1 green and white Citizen creature token. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStimulusPackageCard::BeforeCitizen));
	AddAbility(cpAbility.GetPointer());
}

bool CStimulusPackageCard::BeforeTreasures(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 2);
	return true;
}

bool CStimulusPackageCard::BeforeCitizen(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), CITIZEN_C_TOKEN_NAME, CITIZEN_C_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CWidespreadThievingCard::CWidespreadThievingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Widespread Thieving"), CardType::GlobalEnchantment, nID,
		_T("2") RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Hideaway(this)
{
	// Hideaway 5
	m_Hideaway.AddHideaway(5);

	// Whenever you cast a multicolored spell, create a Treasure token. Then you may pay {W}{U}{B}{R}{G}. If you do, you may play the
	// exiled card without paying its mana cost.
	// Partial: the exiled card is played with an ability that costs {W}{U}{B}{R}{G}.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardMulticoloredComparer);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWidespreadThievingCard::BeforeTreasure));
	AddAbility(cpAbility.GetPointer());

	m_Hideaway.AddPlayAbility(WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT);
}

bool CWidespreadThievingCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CWiretappingCard::CWiretappingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Wiretapping"), CardType::GlobalEnchantment, nID,
		_T("4") BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Hideaway(this)
	, m_nTurn(-1)
{
	// Hideaway 5
	m_Hideaway.AddHideaway(5);

	// Whenever you draw your first card during each of your draw steps, draw a card. Then if you have nine or more cards in hand, you
	// may play the exiled card without paying its mana cost.
	// Partial: the exiled card is played with an ability, while you have nine or more cards in hand.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWiretappingCard::SetDrawContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWiretappingCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());

	AddPlayableIf(this, m_Hideaway.AddPlayAbility(_T("")), &CWiretappingCard::CanPlay);
}

bool CWiretappingCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
	CPlayer* pByPlayer) const
{
	if (GetGame()->GetActivePlayer() != GetController() || m_nTurn == GetGame()->GetGameTurnNumber())
		return false;
	NodeId nodeId = GetGame()->GetCurrentNode()->GetNodeId();
	if (nodeId != NodeId::DrawStep1 && nodeId != NodeId::DrawStep2)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CWiretappingCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

BOOL CWiretappingCard::CanPlay(BOOL bIncludeTricks)
{
	return GetController() && GetController()->GetZoneById(ZoneId::Hand)->GetSize() >= 9;
}

//____________________________________________________________________________
//
CArcSpitterCard::CArcSpitterCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Arc Spitter"), CardType::Artifact | CardType::Equipment, nID,
		_T("1"), AbilityType::Artifact)
{
	// Equipped creature has "{1}: This creature deals 1 damage to target creature that's blocking it." Equip {1}
	// (as Sorcerer's Wand in Dominaria)
	counted_ptr<CEquipAbility> cpEquip(::CreateObject<CEquipAbility>(this, _T("1")));
	cpEquip->AddCardModifier(new CCardAbilityModifier(
		CCardAbilityModifier::CreateAbilityCallback(this, &CArcSpitterCard::CreateSpitterAbility)));
	cpEquip->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CArcSpitterCard::BeforeEquip));
	AddAbility(cpEquip.GetPointer());
}

bool CArcSpitterCard::BeforeEquip(CAbilityAction* pAction)
{
	UnequipAll(this);
	return true;
}

counted_ptr<CAbility> CArcSpitterCard::CreateSpitterAbility(CCard* pCard)
{
	counted_ptr<CActivatedAbility<CTargetChgLifeSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetChgLifeSpell>>(pCard,
			_T("1"),
			new BlockingThisCreatureComparer(dynamic_cast<CCreatureCard*>(pCard)), FALSE,
			Life(-1), PreventableType::Preventable));

	cpAbility->SetDamageType(DamageType::AbilityDamage | DamageType::NonCombatDamage);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CBootleggersStashCard::CBootleggersStashCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Bootleggers' Stash"), CardType::Artifact, nID,
		_T("5") GREEN_MANA_TEXT, AbilityType::Artifact)
{
	// Lands you control have "{T}: Create a Treasure token." (as Prismatic Omen in Shadowmoor)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new CardTypeComparer(CardType::_Land, false),
			Power(+0), Life(+0), CreatureKeyword::Null));

	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
		CCardAbilityModifier::CreateAbilityCallback(this, &CBootleggersStashCard::CreateTreasureAbility)));
	AddAbility(cpAbility.GetPointer());
}

counted_ptr<CAbility> CBootleggersStashCard::CreateTreasureAbility(CCard* pCard)
{
	counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTokenProductionSpell>>(pCard, _T(""),
			TREASURE_TOKEN_NAME, TREASURE_TOKEN_ID, 1));

	cpAbility->AddTapCost();
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CBrassKnucklesCard::CBrassKnucklesCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Brass Knuckles"), CardType::Artifact | CardType::Equipment, nID,
		_T("4"), AbilityType::Artifact)
{
	// When you cast this spell, copy it. (The copy becomes a token.)
	// Partial: the trigger creates a token copy of this Equipment on the battlefield (the copy isn't put onto the stack)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Stack));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBrassKnucklesCard::BeforeCopy));
		AddAbility(cpAbility.GetPointer());
	}

	// Equipped creature has double strike as long as two or more Equipment are attached to it.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new EquippedByComparer(this), new EquipmentAttachedComparer(2)),
				Power(+0), Life(+0), CreatureKeyword::DoubleStrike));
		AddAbility(cpAbility.GetPointer());
	}

	// Equip {1}
	counted_ptr<CEquipAbility> cpEquip(::CreateObject<CEquipAbility>(this, _T("1")));
	AddAbility(cpEquip.GetPointer());
}

bool CBrassKnucklesCard::BeforeCopy(CAbilityAction* pAction)
{
	CCardCopyModifier(GetGame(), this).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CCementShoesCard::CCementShoesCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Cement Shoes"), CardType::Artifact | CardType::Equipment, nID,
		_T("1"), AbilityType::Artifact)
{
	// Equipped creature gets +3/+3 and has "At the beginning of your end step, tap this creature."
	// Equipped creature doesn't untap during its controller's untap step. Equip {2}
	// Partial: the end step trigger is this Equipment's, at its controller's end step
	CEquipAbility* pEquip = AddSimpleEquip(this, _T("2"), +3, +3, CreatureKeyword::Null);
	AddEquipCardKeyword(pEquip, CardKeyword::NoUntapInUntapPhase);

	AddStepTrigger<CCementShoesCard>(this, NodeId::EndStep, false, NULL, &CCementShoesCard::BeforeTap);
}

bool CCementShoesCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCreature = GetEquippedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield && !pCreature->GetOrientation()->IsTapped())
		CCardOrientationModifier(TRUE).ApplyTo(pCreature);
	return true;
}

//____________________________________________________________________________
//
CCeremonialGroundbreakerCard::CCeremonialGroundbreakerCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Ceremonial Groundbreaker"), CardType::Artifact | CardType::Equipment, nID,
		_T("1") GREEN_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Artifact)
{
	// Equipped creature gets +2/+1 and has trample. Equip Citizen {1}
	{
		counted_ptr<CEquipAbility> cpEquip(::CreateObject<CEquipAbility>(this, _T("1"),
			new CreatureTypeComparer(CREATURE_TYPE(Citizen), false)));
		AddEquipBonus(cpEquip.GetPointer(), this, +2, +1, CreatureKeyword::Trample);
		AddAbility(cpEquip.GetPointer());
	}

	// Equip {3}
	AddSimpleEquip(this, _T("3"), +2, +1, CreatureKeyword::Trample);
}

//____________________________________________________________________________
//
CCitizensCrowbarCard::CCitizensCrowbarCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Citizen's Crowbar"), CardType::Artifact | CardType::Equipment, nID,
		_T("1") WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_SelfFilter(_T("Citizen's Crowbar"), _T("Citizen's Crowbar"), new SpecificCardComparer(this))
{
	// When this Equipment enters, create a 1/1 green and white Citizen creature token, then attach this Equipment to it.
	AddEnterTrigger(this, &CCitizensCrowbarCard::BeforeCitizen);

	// Equipped creature gets +1/+1 and has "{W}, {T}, Sacrifice Citizen's Crowbar: Destroy target artifact or enchantment."
	// Equip {2}
	counted_ptr<CEquipAbility> cpEquip(::CreateObject<CEquipAbility>(this, _T("2")));
	AddEquipBonus(cpEquip.GetPointer(), this, +1, +1, CreatureKeyword::Null);
	cpEquip->AddCardModifier(new CCardAbilityModifier(
		CCardAbilityModifier::CreateAbilityCallback(this, &CCitizensCrowbarCard::CreateCrowbarAbility)));
	cpEquip->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCitizensCrowbarCard::BeforeEquip));
	AddAbility(cpEquip.GetPointer());
}

bool CCitizensCrowbarCard::BeforeCitizen(CAbilityAction* pAction)
{
	CreateTokenAndAttach(this, pAction->GetController(), CITIZEN_C_TOKEN_NAME, CITIZEN_C_TOKEN_ID);
	return true;
}

bool CCitizensCrowbarCard::BeforeEquip(CAbilityAction* pAction)
{
	UnequipAll(this);
	return true;
}

counted_ptr<CAbility> CCitizensCrowbarCard::CreateCrowbarAbility(CCard* pCard)
{
	counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(pCard, WHITE_MANA_TEXT,
			new CardTypeComparer(CardType::Artifact | CardType::GlobalEnchantment | CardType::_Aura, false),
			ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy));

	cpAbility->AddTapCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SelfFilter);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CCouriersBriefcaseCard::CCouriersBriefcaseCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Courier's Briefcase"), CardType::Artifact | CardType::Treasure, nID,
		_T("1") GREEN_MANA_TEXT, AbilityType::Artifact)
{
	// When this artifact enters, create a 1/1 green and white Citizen creature token.
	AddEnterTrigger(this, &CCouriersBriefcaseCard::BeforeCitizen);

	// {T}, Sacrifice this artifact: Add one mana of any color. (as the Treasure token)
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < _countof(colors); ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, colors[i]));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		AddAbility(cpAbility.GetPointer());
	}

	// {W}{U}{B}{R}{G}, {T}, Sacrifice this artifact: Draw three cards.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpDraw(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this,
			WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, 3));
	cpDraw->AddTapCost();
	cpDraw->AddSacrificeCost();
	AddAbility(cpDraw.GetPointer());
}

bool CCouriersBriefcaseCard::BeforeCitizen(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), CITIZEN_C_TOKEN_NAME, CITIZEN_C_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CGildedPinionsCard::CGildedPinionsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Gilded Pinions"), CardType::Artifact | CardType::Equipment, nID,
		_T("2"), AbilityType::Artifact)
{
	// When this Equipment enters, create a Treasure token.
	AddEnterTrigger(this, &CGildedPinionsCard::BeforeTreasure);

	// Equipped creature has flying. Equip {2}
	AddSimpleEquip(this, _T("2"), 0, 0, CreatureKeyword::Flying);
}

bool CGildedPinionsCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
#define STASH_COUNTER		_T("stash counter")

CGlitteringStockpileCard::CGlitteringStockpileCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Glittering Stockpile"), CardType::Artifact | CardType::Treasure, nID,
		_T("2") RED_MANA_TEXT, AbilityType::Artifact)
{
	// {T}: Add {R}. Put a stash counter on this artifact. (as Altar of the Pantheon)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, RED_MANA_TEXT));
		cpAbility->AddTapCost();
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGlitteringStockpileCard::BeforeStash));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}, Sacrifice this artifact: Add X mana of any one color, where X is the number of stash counters on this artifact.
	// (one mana ability for each color, as Nyx Lotus; the artifact is sacrificed in the resolution, after counting the counters)
	typedef bool (CGlitteringStockpileCard::*Callback)(CAbilityAction*);
	Callback callbacks[] = { &CGlitteringStockpileCard::BeforeWhite, &CGlitteringStockpileCard::BeforeBlue,
		&CGlitteringStockpileCard::BeforeBlack, &CGlitteringStockpileCard::BeforeRed, &CGlitteringStockpileCard::BeforeGreen };
	LPCTSTR texts[] = { _T("Sacrifice: add {W} for each stash counter"), _T("Sacrifice: add {U} for each stash counter"),
		_T("Sacrifice: add {B} for each stash counter"), _T("Sacrifice: add {R} for each stash counter"),
		_T("Sacrifice: add {G} for each stash counter") };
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

bool CGlitteringStockpileCard::BeforeStash(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(STASH_COUNTER, +1).ApplyTo(this);
	return true;
}

void CGlitteringStockpileCard::AddStashMana(CPlayer* pPlayer, LPCTSTR strMana)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return;

	int nCount = CountCounters(this, STASH_COUNTER);
	CManaPoolModifier pModifier = CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(strMana));
	for (int i = 0; i < nCount; ++i)
		pModifier.ApplyTo(pPlayer);
	SacrificeSelf(this, pPlayer);
}

bool CGlitteringStockpileCard::BeforeWhite(CAbilityAction* pAction)
{
	AddStashMana(pAction->GetController(), WHITE_MANA_TEXT);
	return true;
}

bool CGlitteringStockpileCard::BeforeBlue(CAbilityAction* pAction)
{
	AddStashMana(pAction->GetController(), BLUE_MANA_TEXT);
	return true;
}

bool CGlitteringStockpileCard::BeforeBlack(CAbilityAction* pAction)
{
	AddStashMana(pAction->GetController(), BLACK_MANA_TEXT);
	return true;
}

bool CGlitteringStockpileCard::BeforeRed(CAbilityAction* pAction)
{
	AddStashMana(pAction->GetController(), RED_MANA_TEXT);
	return true;
}

bool CGlitteringStockpileCard::BeforeGreen(CAbilityAction* pAction)
{
	AddStashMana(pAction->GetController(), GREEN_MANA_TEXT);
	return true;
}

//____________________________________________________________________________
//
CHaloFountainCard::CHaloFountainCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Halo Fountain"), CardType::Artifact, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_TappedCreatureFilter(_T("a tapped creature you control"), _T("tapped creatures you control"), new AnyCreatureComparer)
{
	// (the untap costs with AddUntapCardCost, as in Eventide)
	m_TappedCreatureFilter.AddComparer(new TappedComparer);

	// {W}, {T}, Untap a tapped creature you control: Create a 1/1 green and white Citizen creature token.
	{
		counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this, WHITE_MANA_TEXT,
				CITIZEN_C_TOKEN_NAME, CITIZEN_C_TOKEN_ID, 1));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddUntapCardCost(1, &m_TappedCreatureFilter);
		AddAbility(cpAbility.GetPointer());
	}

	// {W}{W}, {T}, Untap two tapped creatures you control: Draw a card.
	{
		counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, WHITE_MANA_TEXT WHITE_MANA_TEXT, 1));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddUntapCardCost(2, &m_TappedCreatureFilter);
		AddAbility(cpAbility.GetPointer());
	}

	// {W}{W}{W}{W}{W}, {T}, Untap fifteen tapped creatures you control: You win the game.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddUntapCardCost(15, &m_TappedCreatureFilter);
		cpAbility->SetAbilityText(_T("You win the game. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHaloFountainCard::BeforeWin));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CHaloFountainCard::BeforeWin(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int i = 0; i < GetGame()->GetPlayerCount(); ++i)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(i);
		if (pPlayer != pController)
			pPlayer->SetLostByOtherReasons();
	}
	return true;
}

//____________________________________________________________________________
//
CJackhammerCard::CJackhammerCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Jackhammer"), CardType::Artifact | CardType::Equipment, nID,
		_T("1") RED_MANA_TEXT, AbilityType::Artifact)
{
	// Equipped creature gets +2/+0. Equip {2}
	AddSimpleEquip(this, _T("2"), +2, 0, CreatureKeyword::Null);
}

//____________________________________________________________________________
//
COminousParcelCard::COminousParcelCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Ominous Parcel"), CardType::Artifact, nID,
		_T("1"), AbilityType::Artifact)
{
	// {2}, {T}, Sacrifice this artifact: Search your library for a basic land card, reveal it, put it into your hand, then shuffle.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		cpAbility->SetAbilityText(_T("Search your library for a basic land card and put it into your hand. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COminousParcelCard::BeforeSearch));
		AddAbility(cpAbility.GetPointer());
	}

	// {5}, {T}, Sacrifice this artifact: It deals 4 damage to target creature.
	{
		counted_ptr<CActivatedAbility<CTargetChgLifeSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetChgLifeSpell>>(this, _T("5"),
				new AnyCreatureComparer, FALSE,
				Life(-4), PreventableType::Preventable));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		cpAbility->SetDamageType(DamageType::AbilityDamage | DamageType::NonCombatDamage);
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		AddAbility(cpAbility.GetPointer());
	}
}

bool COminousParcelCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

//____________________________________________________________________________
//
CQuickDrawDaggerCard::CQuickDrawDaggerCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Quick-Draw Dagger"), CardType::Artifact | CardType::Equipment, nID,
		_T("3"), AbilityType::Artifact)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this Equipment enters, attach it to target creature you control. That creature gains first strike until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CQuickDrawDaggerCard::BeforeAttach, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	// Equipped creature gets +1/+1. Equip {1}
	AddSimpleEquip(this, _T("1"), +1, +1, CreatureKeyword::Null);
}

bool CQuickDrawDaggerCard::BeforeAttach(CAbilityAction* pAction)
{
	CCard* pCreature = pAction->GetAssociatedCard();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
	{
		AttachEquipment(this, pCreature);
		PumpCreature(pCreature, 0, 0, CreatureKeyword::FirstStrike);
	}
	return false;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CBuyYourSilenceCard::CBuyYourSilenceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Buy Your Silence"), CardType::Sorcery, nID)
{
	// Exile target nonland permanent. Its controller creates a Treasure token.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery,
			_T("4") WHITE_MANA_TEXT,
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE));

	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBuyYourSilenceCard::BeforeExile));
	AddSpell(cpSpell.GetPointer());
}

bool CBuyYourSilenceCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CPlayer* pController = pCard->GetController();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	CreateTreasure(GetGame(), pController, 1);
	return false;
}

//____________________________________________________________________________
//
CCorpseExplosionCard::CCorpseExplosionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Corpse Explosion"), CardType::Sorcery, nID)
	, m_CreatureCardFilter(_T("a creature card"), _T("creature cards"), new AnyCreatureComparer)
{
	// As an additional cost to cast this spell, exile a creature card from your graveyard.
	// Corpse Explosion deals damage equal to the exiled card's power to each creature and each planeswalker.
	CGenericSpell* pSpell = AddSorcery(this, _T("1") BLACK_MANA_TEXT RED_MANA_TEXT, &CCorpseExplosionCard::BeforeDamage);
	pSpell->GetCost().AddExileGraveyardCardCost(1, &m_CreatureCardFilter);
}

bool CCorpseExplosionCard::BeforeDamage(CAbilityAction* pAction)
{
	const CCountedCardContainer* pExiled = pAction->GetCostConfigEntry().GetExileGraveyardCards();
	if (!pExiled || pExiled->GetSize() == 0)
		return true;

	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pExiled->GetAt(0));
	int nDamage = pCreature ? (int)pCreature->GetPower() : 0;
	if (nDamage <= 0)
		return true;

	CCountedCardContainer cards;
	GetCreaturesAndPlaneswalkers(GetGame(), cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		DealDamageToCreatureOrPlaneswalker(this, cards.GetAt(i), nDamage);
	return true;
}

//____________________________________________________________________________
//
CCutoftheProfitsCard::CCutoftheProfitsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cut of the Profits"), CardType::Sorcery, nID)
	, m_Casualty(3)
{
	// You draw X cards and you lose X life.
	CGenericSpell* pSpell = AddSorcery(this, BLACK_MANA_TEXT BLACK_MANA_TEXT, &CCutoftheProfitsCard::BeforeDraw);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);

	// Casualty 3
	CGenericSpell* pCasualty = AddSorcery(this, BLACK_MANA_TEXT BLACK_MANA_TEXT, &CCutoftheProfitsCard::BeforeDraw);
	pCasualty->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	m_Casualty.SetCasualtySpell(pCasualty);
}

bool CCutoftheProfitsCard::BeforeDraw(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	int nTimes = m_Casualty.IsCasualty(pAction) ? 2 : 1;
	for (int i = 0; i < nTimes; ++i)
	{
		DrawCards(GetGame(), pAction->GetController(), nX);
		LoseLife(this, pAction->GetController(), nX);
	}
	return true;
}

//____________________________________________________________________________
//
CCutYourLossesCard::CCutYourLossesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cut Your Losses"), CardType::Sorcery, nID)
	, m_Casualty(2)
{
	// Target player mills half their library, rounded down.
	AddPlayerSorcery(this, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CCutYourLossesCard::BeforeMill);

	// Casualty 2 (partial: the copy has the same target)
	m_Casualty.SetCasualtySpell(AddPlayerSorcery(this, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CCutYourLossesCard::BeforeMill));
}

bool CCutYourLossesCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;

	int nTimes = m_Casualty.IsCasualty(pAction) ? 2 : 1;
	for (int i = 0; i < nTimes; ++i)
		Mill(pPlayer, pPlayer->GetZoneById(ZoneId::Library)->GetSize() / 2);
	return false;
}

//____________________________________________________________________________
//
CDepopulateCard::CDepopulateCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Depopulate"), CardType::Sorcery, nID)
{
	// Each player who controls a multicolored creature draws a card. Then destroy all creatures.
	AddSorcery(this, _T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, &CDepopulateCard::BeforeDestroy);
}

bool CDepopulateCard::BeforeDestroy(CAbilityAction* pAction)
{
	CardMulticoloredComparer multicolored;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard->GetCardType().IsCreature() && multicolored(pCard))
			{
				DrawCards(GetGame(), pPlayer, 1);
				break;
			}
		}
	}

	DestroyAll(GetGame(), AnyCreatureComparer());
	return true;
}

//____________________________________________________________________________
//
CExtracttheTruthCard::CExtracttheTruthCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Extract the Truth"), CardType::Sorcery, nID)
	, m_DiscardFilter(_T("a creature, enchantment, or planeswalker card"), _T("creature, enchantment, or planeswalker cards"),
		new CardTypeComparer(CardType::Creature | CardType::_Enchantment | CardType::Planeswalker, false))
	, m_EnchantmentFilter(_T("an enchantment"), _T("enchantments"), new CardTypeComparer(CardType::_Enchantment, false))
{
	// Choose one -
	// * Target opponent reveals their hand. You may choose a creature, enchantment, or planeswalker card from it. That player
	//   discards that card.
	{
		counted_ptr<CTargetPlayerDiscardCardSpell> cpSpell(
			::CreateObject<CTargetPlayerDiscardCardSpell>(this, AbilityType::Sorcery,
				_T("1") BLACK_MANA_TEXT,
				1, MoveType::Discard, ZoneId::Graveyard, TRUE, FALSE, &m_DiscardFilter));
		cpSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
		cpSpell->SetAbilityText(_T("Target opponent reveals their hand and discards a creature, enchantment, or planeswalker card of your choice. Casts"));
		AddSpell(cpSpell.GetPointer());
	}

	// * Target opponent sacrifices an enchantment of their choice.
	CTargetSpell* pSpell = AddPlayerSorcery(this, _T("1") BLACK_MANA_TEXT, &CExtracttheTruthCard::BeforeSacrifice);
	pSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
	pSpell->SetAbilityText(_T("Target opponent sacrifices an enchantment of their choice. Casts"));
}

bool CExtracttheTruthCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, 1, 1, &m_EnchantmentFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	return false;
}

//____________________________________________________________________________
//
CFatalGrudgeCard::CFatalGrudgeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fatal Grudge"), CardType::Sorcery, nID)
	, m_NonlandFilter(_T("a nonland permanent"), _T("nonland permanents"), new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)))
	, m_SharedTypeFilter(_T("a permanent that shares a card type"), _T("permanents that share a card type"), new TrueCardComparer)
{
	// As an additional cost to cast this spell, sacrifice a nonland permanent.
	// Each opponent chooses a permanent they control that shares a card type with the sacrificed permanent and sacrifices it.
	// Draw a card.
	CGenericSpell* pSpell = AddSorcery(this, BLACK_MANA_TEXT RED_MANA_TEXT, &CFatalGrudgeCard::BeforeSacrifice);
	pSpell->GetCost().AddSacrificeCardCost(1, &m_NonlandFilter);
}

bool CFatalGrudgeCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCountedCardContainer* pSacrificed = pAction->GetCostConfigEntry().GetSacrificeCards();
	if (pSacrificed && pSacrificed->GetSize() > 0)
	{
		CardType types = pSacrificed->GetAt(0)->GetCardType() &
			(CardType::Artifact | CardType::Creature | CardType::_Enchantment | CardType::_Land | CardType::Planeswalker);
		if (types.Any())
		{
			m_SharedTypeFilter.RemoveAllComparers();
			m_SharedTypeFilter.AddComparer(new CardTypeComparer(types, false));
			for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
			{
				CPlayer* pOpponent = GetGame()->GetPlayer(ip);
				if (pOpponent != pController)
					ChooseAndMove(GetGame(), pOpponent, ZoneId::Battlefield, 1, 1, &m_SharedTypeFilter, ZoneId::Graveyard, MoveType::Sacrifice);
			}
		}
	}

	DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CGraveyardShiftCard::CGraveyardShiftCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Graveyard Shift"), CardType::Sorcery, nID)
{
	// Return target creature card from your graveyard to the battlefield.
	AddGraveyardSorcery(this, _T("4") BLACK_MANA_TEXT, new AnyCreatureComparer, &CGraveyardShiftCard::BeforeReturn);

	// This spell has flash as long as there are five or more mana values among cards in your graveyard.
	CTargetSpell* pFlash = AddGraveyardInstant(this, _T("4") BLACK_MANA_TEXT, new AnyCreatureComparer, &CGraveyardShiftCard::BeforeReturn);
	pFlash->SetMainSpell(FALSE);
	AddPlayableIf(this, pFlash, &CGraveyardShiftCard::CanFlash);
}

BOOL CGraveyardShiftCard::CanFlash(BOOL bIncludeTricks)
{
	if (!GetController())
		return FALSE;
	std::set<int> values;
	CZone* pGraveyard = GetController()->GetZoneById(ZoneId::Graveyard);
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		values.insert((int)pGraveyard->GetAt(i)->GetConvertedManaCost());
	return values.size() >= 5;
}

bool CGraveyardShiftCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CGrislySigilCard::CGrislySigilCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Grisly Sigil"), CardType::Sorcery, nID)
	, m_Casualty(1)
{
	// Choose target creature or planeswalker. If it was dealt noncombat damage this turn, Grisly Sigil deals 3 damage to it
	// and you gain 3 life. Otherwise, Grisly Sigil deals 1 damage to it and you gain 1 life.
	// Partial: any damage this turn counts (the engine doesn't remember the kind of damage), and a planeswalker always takes 1
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, BLACK_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGrislySigilCard::BeforeDamage));
		AddSpell(cpSpell.GetPointer());
	}

	// Casualty 1 (the copy may choose a new target: up to two targets)
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, BLACK_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), FALSE));
		cpSpell->GetTargeting()->SetSubjectCount(1, 2);
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGrislySigilCard::BeforeDamage));
		m_Casualty.SetCasualtySpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

void CGrislySigilCard::DamageAndGain(CCard* pTarget, CPlayer* pController)
{
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return;
	int nAmount = DamagedThisTurnComparer()(pTarget) ? 3 : 1;
	DealDamageToCreatureOrPlaneswalker(this, pTarget, nAmount);
	GainLife(this, pController, nAmount);
}

bool CGrislySigilCard::BeforeDamage(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		DamageAndGain(targets.GetAt(i), pAction->GetController());
	if (m_Casualty.IsCasualty(pAction) && targets.GetSize() == 1)
		DamageAndGain(targets.GetAt(0), pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CHostileTakeoverCard::CHostileTakeoverCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Hostile Takeover"), CardType::Sorcery, nID)
{
	// Up to one target creature has base power and toughness 1/1 until end of turn. Up to one other target creature has base
	// power and toughness 4/4 until end of turn. Then Hostile Takeover deals 3 damage to each creature.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery,
			_T("2") BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new AnyCreatureComparer, FALSE, _T("")));

	cpSpell->GetTargeting1()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->GetTargeting2()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHostileTakeoverCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CHostileTakeoverCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	if (pCard1)
		SetBasePowerToughness(pCard1, 1, 1, TRUE);
	if (pCard2 && pCard2 != pCard1)
		SetBasePowerToughness(pCard2, 4, 4, TRUE);
	DamageEachCreature(this, 3, FALSE);
	return false;
}

//____________________________________________________________________________
//
CIllicitShipmentCard::CIllicitShipmentCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Illicit Shipment"), CardType::Sorcery, nID)
	, m_Casualty(3)
{
	// Search your library for a card, put it into your hand, then shuffle.
	AddSorcery(this, _T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CIllicitShipmentCard::BeforeSearch);

	// Casualty 3
	m_Casualty.SetCasualtySpell(AddSorcery(this, _T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CIllicitShipmentCard::BeforeSearch));
}

bool CIllicitShipmentCard::BeforeSearch(CAbilityAction* pAction)
{
	int nTimes = m_Casualty.IsCasualty(pAction) ? 2 : 1;
	for (int i = 0; i < nTimes; ++i)
		SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CIncandescentAriaCard::CIncandescentAriaCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Incandescent Aria"), CardType::Sorcery, nID)
{
	// Incandescent Aria deals 3 damage to each nontoken creature.
	AddSorcery(this, RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT, &CIncandescentAriaCard::BeforeDamage);
}

bool CIncandescentAriaCard::BeforeDamage(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard->GetCardType().IsCreature() && !pCard->GetCardType().IsToken())
				creatures.AddCard(pCard, CardPlacement::Top);
		}
	}
	for (int i = 0; i < creatures.GetSize(); ++i)
		DealDamageToCreature(this, creatures.GetAt(i), 3);
	return true;
}

//____________________________________________________________________________
//
CIncriminateCard::CIncriminateCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Incriminate"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CIncriminateCard::OnSelected))
{
	// Choose two target creatures controlled by the same player. That player sacrifices one of them of their choice.
	// Partial: the two creatures must be controlled by your opponents (the same player in a two-player game)
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") BLACK_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetSubjectCount(2, 2);
	cpSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIncriminateCard::BeforeSacrifice));
	AddSpell(cpSpell.GetPointer());
}

bool CIncriminateCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CCountedCardContainer targets, creatures;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			creatures.AddCard(targets.GetAt(i), CardPlacement::Top);

	if (creatures.GetSize() == 1)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, creatures.GetAt(0)->GetController()).ApplyTo(creatures.GetAt(0));
	else if (creatures.GetSize() == 2)
	{
		CPlayer* pPlayer = creatures.GetAt(0)->GetController();
		std::vector<SelectionEntry> entries;
		for (int i = 0; i < creatures.GetSize(); ++i)
		{
			SelectionEntry entry;
			entry.dwContext = (DWORD)creatures.GetAt(i);
			entry.cpAssociatedCard = creatures.GetAt(i);
			entry.strText.Format(_T("Sacrifice %s"), creatures.GetAt(i)->GetCardName(TRUE));
			entries.push_back(entry);
		}
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pPlayer);
	}
	return false;
}

void CIncriminateCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CInvoluntaryEmploymentCard::CInvoluntaryEmploymentCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Involuntary Employment"), CardType::Sorcery, nID)
{
	// Gain control of target creature until end of turn. Untap that creature. It gains haste until end of turn. Create a
	// Treasure token.
	AddCreatureSorcery(this, _T("3") RED_MANA_TEXT, Characteristic::Negative, &CInvoluntaryEmploymentCard::BeforeControl);
}

bool CInvoluntaryEmploymentCard::BeforeControl(CAbilityAction* pAction)
{
	GainControlUntilEndOfTurn(this, pAction->GetAssociatedCard());
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
#define OGRE_WARRIOR_A_TOKEN_NAME		_T("Ogre Warrior (A)")
#define OGRE_WARRIOR_A_TOKEN_ID			55247

CJointheMaestrosCard::CJointheMaestrosCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Join the Maestros"), CardType::Sorcery, nID)
	, m_Casualty(2)
{
	// Create a 4/3 black Ogre Warrior creature token.
	AddSorcery(this, _T("4") BLACK_MANA_TEXT, &CJointheMaestrosCard::BeforeOgre);

	// Casualty 2
	m_Casualty.SetCasualtySpell(AddSorcery(this, _T("4") BLACK_MANA_TEXT, &CJointheMaestrosCard::BeforeOgre));
}

bool CJointheMaestrosCard::BeforeOgre(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), OGRE_WARRIOR_A_TOKEN_NAME, OGRE_WARRIOR_A_TOKEN_ID,
		m_Casualty.IsCasualty(pAction) ? 2 : 1);
	return true;
}

//____________________________________________________________________________
//
CLightEmUpCard::CLightEmUpCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Light 'Em Up"), CardType::Sorcery, nID)
	, m_Casualty(2)
{
	// Light 'Em Up deals 2 damage to target creature or planeswalker.
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLightEmUpCard::BeforeDamage));
		AddSpell(cpSpell.GetPointer());
	}

	// Casualty 2 (the copy may choose a new target: up to two targets)
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), FALSE));
		cpSpell->GetTargeting()->SetSubjectCount(1, 2);
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLightEmUpCard::BeforeDamage));
		m_Casualty.SetCasualtySpell(cpSpell.GetPointer());
		AddSpell(cpSpell.GetPointer());
	}
}

bool CLightEmUpCard::BeforeDamage(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		DealDamageToCreatureOrPlaneswalker(this, targets.GetAt(i), 2);
	if (m_Casualty.IsCasualty(pAction) && targets.GetSize() == 1)
		DealDamageToCreatureOrPlaneswalker(this, targets.GetAt(0), 2);
	return false;
}

//____________________________________________________________________________
//
CPatchUpCard::CPatchUpCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Patch Up"), CardType::Sorcery, nID)
{
	// Return up to three target creature cards with total mana value 3 or less from your graveyard to the battlefield.
	// Partial: each target has mana value 3 or less, and they return in order while the total is 3 or less
	CTargetSpell* pSpell = AddGraveyardSorcery(this, _T("2") WHITE_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new ConvertedManaCostComparer<std::less_equal<int>>(3)),
		&CPatchUpCard::BeforeReturn);
	pSpell->GetTargeting()->SetSubjectCount(0, 3);
}

bool CPatchUpCard::BeforeReturn(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	int nTotal = 0;
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCard* pCard = targets.GetAt(i);
		int nValue = (int)pCard->GetConvertedManaCost();
		if (pCard->GetZoneId() != ZoneId::Graveyard || nTotal + nValue > 3)
			continue;
		nTotal += nValue;
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CReadytoRumbleCard::CReadytoRumbleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ready to Rumble"), CardType::Sorcery, nID)
{
	// Choose one -
	// * Ready to Rumble deals 5 damage to target creature or planeswalker.
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("4") RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetAbilityText(_T("Deals 5 damage to target creature or planeswalker. Casts"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CReadytoRumbleCard::BeforeDamage));
		AddSpell(cpSpell.GetPointer());
	}

	// * Destroy target artifact.
	CTargetMoveCardSpell* pDestroy = AddMoveSorcery(this, _T("4") RED_MANA_TEXT,
		new CardTypeComparer(CardType::Artifact, false), ZoneId::Graveyard, MoveType::Destroy);
	pDestroy->SetAbilityText(_T("Destroy target artifact. Casts"));
}

bool CReadytoRumbleCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), 5);
	return false;
}

//____________________________________________________________________________
//
CRoguesGalleryCard::CRoguesGalleryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rogues' Gallery"), CardType::Sorcery, nID)
	, m_WhiteFilter(_T("a white creature card"), _T("white creature cards"),
		new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::White, false)))
	, m_BlueFilter(_T("a blue creature card"), _T("blue creature cards"),
		new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Blue, false)))
	, m_BlackFilter(_T("a black creature card"), _T("black creature cards"),
		new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Black, false)))
	, m_RedFilter(_T("a red creature card"), _T("red creature cards"),
		new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Red, false)))
	, m_GreenFilter(_T("a green creature card"), _T("green creature cards"),
		new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Green, false)))
{
	// For each color, return up to one target creature card of that color from your graveyard to your hand.
	// Partial: the cards are chosen at resolution (they aren't targets)
	AddSorcery(this, _T("2") BLACK_MANA_TEXT, &CRoguesGalleryCard::BeforeReturn);
}

bool CRoguesGalleryCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCardFilter* filters[] = { &m_WhiteFilter, &m_BlueFilter, &m_BlackFilter, &m_RedFilter, &m_GreenFilter };
	for (int i = 0; i < 5; ++i)
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, filters[i], ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CRooftopNuisanceCard::CRooftopNuisanceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rooftop Nuisance"), CardType::Sorcery, nID)
	, m_Casualty(1)
{
	// Tap target creature. It doesn't untap during its controller's next untap step. Draw a card.
	AddCreatureSorcery(this, _T("2") BLUE_MANA_TEXT, Characteristic::Negative, &CRooftopNuisanceCard::BeforeTap);

	// Casualty 1 (the copy may choose a new target: up to two targets)
	CTargetSpell* pCasualty = AddCreatureSorcery(this, _T("2") BLUE_MANA_TEXT, Characteristic::Negative, &CRooftopNuisanceCard::BeforeTap);
	pCasualty->GetTargeting()->SetSubjectCount(1, 2);
	m_Casualty.SetCasualtySpell(pCasualty);
}

bool CRooftopNuisanceCard::BeforeTap(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		TapAndSkipUntap(targets.GetAt(i));
	DrawCards(GetGame(), pAction->GetController(), m_Casualty.IsCasualty(pAction) ? 2 : 1);
	return false;
}

//____________________________________________________________________________
//
CStrangleCard::CStrangleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Strangle"), CardType::Sorcery, nID)
{
	// Strangle deals 3 damage to target creature or planeswalker.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStrangleCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CStrangleCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), 3);
	return false;
}

//____________________________________________________________________________
//
CStructuralAssaultCard::CStructuralAssaultCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Structural Assault"), CardType::Sorcery, nID)
	, m_nTurn(-1)
	, m_nCount(0)
{
	// Destroy all artifacts, then Structural Assault deals damage to each creature equal to the number of artifacts that were
	// put into graveyards from the battlefield this turn.
	AddSorcery(this, _T("3") RED_MANA_TEXT RED_MANA_TEXT, &CStructuralAssaultCard::BeforeDestroy);

	// (the artifacts put into graveyards this turn are counted from any zone, as Brought Back in M20; the trigger never fires)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CStructuralAssaultCard::SetArtifactContext));
	AddAbility(cpAbility.GetPointer());
}

bool CStructuralAssaultCard::SetArtifactContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (GetGame()->GetGameTurnNumber() != m_nTurn)
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_nCount = 0;
	}
	++m_nCount;
	return false;
}

bool CStructuralAssaultCard::BeforeDestroy(CAbilityAction* pAction)
{
	DestroyAll(GetGame(), CardTypeComparer(CardType::Artifact, false));

	int nDamage = (GetGame()->GetGameTurnNumber() == m_nTurn) ? m_nCount : 0;
	if (nDamage > 0)
		DamageEachCreature(this, nDamage, FALSE);
	return true;
}

//____________________________________________________________________________
//
CTaketotheStreetsCard::CTaketotheStreetsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Take to the Streets"), CardType::Sorcery, nID)
{
	// Creatures you control get +2/+2 until end of turn. Citizens you control get an additional +1/+1 and gain vigilance until
	// end of turn.
	AddSorcery(this, _T("4") GREEN_MANA_TEXT, &CTaketotheStreetsCard::BeforePump);
}

bool CTaketotheStreetsCard::BeforePump(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	PumpCreatures(GetGame(), pController, 2, 2);

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pController, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (CreatureTypeComparer(CREATURE_TYPE(Citizen), false)(creatures.GetAt(i)))
			PumpCreature(creatures.GetAt(i), 1, 1, CreatureKeyword::Vigilance);
	return true;
}

//____________________________________________________________________________
//
CWhackCard::CWhackCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Whack"), CardType::Sorcery, nID)
{
	// Target creature gets -4/-4 until end of turn.
	AddCreatureSorcery(this, _T("3") BLACK_MANA_TEXT, Characteristic::Negative, &CWhackCard::BeforeShrink);

	// This spell costs {3} less to cast if it targets a white creature. (as Price of Fame in GRN)
	CTargetSpell* pCheaper = AddCreatureSorcery(this, BLACK_MANA_TEXT, Characteristic::Negative, &CWhackCard::BeforeShrink);
	pCheaper->GetTargeting()->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::White, false));
	pCheaper->SetMainSpell(FALSE);
}

bool CWhackCard::BeforeShrink(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), -4, -4);
	return false;
}

//____________________________________________________________________________
//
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

//____________________________________________________________________________
//
CALittleChatCard::CALittleChatCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("A Little Chat"), CardType::Instant, nID)
	, m_Casualty(1)
{
	// Look at the top two cards of your library. Put one of them into your hand and the other on the bottom of your library.
	AddInstant(this, _T("1") BLUE_MANA_TEXT, &CALittleChatCard::BeforeLook);

	// Casualty 1
	m_Casualty.SetCasualtySpell(AddInstant(this, _T("1") BLUE_MANA_TEXT, &CALittleChatCard::BeforeLook));
}

bool CALittleChatCard::BeforeLook(CAbilityAction* pAction)
{
	int nTimes = m_Casualty.IsCasualty(pAction) ? 2 : 1;
	for (int i = 0; i < nTimes; ++i)
		LookTopToHandRestBottom(GetGame(), pAction->GetController(), 2, 1, 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CAnOfferYouCantRefuseCard::CAnOfferYouCantRefuseCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("An Offer You Can't Refuse"), CardType::Instant, nID)
{
	// Counter target noncreature spell. Its controller creates two Treasure tokens.
	counted_ptr<CCounterSpell> cpSpell(
		::CreateObject<CCounterSpell>(this, AbilityType::Instant,
			BLUE_MANA_TEXT,
			new NegateCardComparer(new CardTypeComparer(CardType::Creature, false))));
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAnOfferYouCantRefuseCard::BeforeCounter));
	AddSpell(cpSpell.GetPointer());
}

bool CAnOfferYouCantRefuseCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pSpell = pAction->GetAssociatedCard();
	if (pSpell && pSpell->GetController())
		CreateTreasure(GetGame(), pSpell->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CAntagonizeCard::CAntagonizeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Antagonize"), CardType::Instant, nID)
{
	// Target creature gets +4/+3 until end of turn.
	AddPumpInstant(this, _T("1") RED_MANA_TEXT, +4, +3);
}

//____________________________________________________________________________
//
CBigScoreCard::CBigScoreCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Big Score"), CardType::Instant, nID)
{
	// As an additional cost to cast this spell, discard a card.
	// Draw two cards and create two Treasure tokens.
	CGenericSpell* pSpell = AddInstant(this, _T("3") RED_MANA_TEXT, &CBigScoreCard::BeforeDraw);
	pSpell->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
}

bool CBigScoreCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	CreateTreasure(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CBoonofSafetyCard::CBoonofSafetyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Boon of Safety"), CardType::Instant, nID)
{
	// Put a shield counter on target creature. Scry 1.
	AddCreatureInstant(this, WHITE_MANA_TEXT, Characteristic::Positive, &CBoonofSafetyCard::BeforeShield);
}

bool CBoonofSafetyCard::BeforeShield(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(SHIELD_COUNTER, +1).ApplyTo(pCard);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CBouncersBeatdownCard::CBouncersBeatdownCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Bouncer's Beatdown"), CardType::Instant, nID)
{
	// Bouncer's Beatdown deals X damage to target creature or planeswalker, where X is the greatest power among creatures you
	// control. If that creature or planeswalker would die this turn, exile it instead.
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") GREEN_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBouncersBeatdownCard::BeforeDamage));
		AddSpell(cpSpell.GetPointer());
	}

	// This spell costs {2} less to cast if it targets a black permanent. (as Price of Fame in GRN)
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant, GREEN_MANA_TEXT,
				new AndCardComparer(NewCreatureOrPlaneswalkerComparer(), new CardTypeComparer(CardType::Black, false)), FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetMainSpell(FALSE);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBouncersBeatdownCard::BeforeDamage));
		AddSpell(cpSpell.GetPointer());
	}
}

bool CBouncersBeatdownCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	int nDamage = 0;
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && GET_INTEGER(pCreature->GetPower()) > nDamage)
			nDamage = GET_INTEGER(pCreature->GetPower());
	}

	// (as Lava Coil in GRN)
	CReplacementKeywordModifier pModifier;
	pModifier.GetModifier().SetOneTurnOnly(TRUE);
	pModifier.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
	pModifier.ApplyTo(pCard);

	DealDamageToCreatureOrPlaneswalker(this, pCard, nDamage);
	return false;
}

//____________________________________________________________________________
//
CBrokersCharmCard::CBrokersCharmCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Brokers Charm"), CardType::Instant, nID)
{
	// Choose one -
	// * Target creature you control gets +1/+0 until end of turn. It deals damage equal to its power to target creature or
	//   planeswalker an opponent controls.
	{
		counted_ptr<CDoubleTargetSpell> cpSpell(
			::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant,
				GREEN_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT,
				new AnyCreatureComparer, FALSE,
				NewCreatureOrPlaneswalkerComparer(), FALSE, _T("")));
		cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
		cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
		cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetAbilityText(_T("Target creature you control gets +1/+0 and deals damage equal to its power to target creature or planeswalker an opponent controls. Casts"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBrokersCharmCard::BeforeDamage));
		AddSpell(cpSpell.GetPointer());
	}

	// * Destroy target enchantment.
	CTargetMoveCardSpell* pDestroy = AddMoveInstant(this, GREEN_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT,
		new CardTypeComparer(CardType::_Enchantment, false), ZoneId::Graveyard, MoveType::Destroy);
	pDestroy->SetAbilityText(_T("Destroy target enchantment. Casts"));

	// * Draw two cards.
	CGenericSpell* pDraw = AddInstant(this, GREEN_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT, &CBrokersCharmCard::BeforeDraw);
	pDraw->SetAbilityText(_T("Draw two cards. Casts"));
}

bool CBrokersCharmCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard1);
	if (!pCreature)
		return false;

	PumpCreature(pCreature, 1, 0);
	if (pCard2)
		DealDamageToCreatureOrPlaneswalker(pCreature, pCard2, GET_INTEGER(pCreature->GetPower()));
	return false;
}

bool CBrokersCharmCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CCabarettiCharmCard::CCabarettiCharmCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cabaretti Charm"), CardType::Instant, nID)
{
	// Choose one -
	// * Cabaretti Charm deals damage equal to the number of creatures you control to target creature or planeswalker.
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant, RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT,
				NewCreatureOrPlaneswalkerComparer(), FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetAbilityText(_T("Deals damage equal to the number of creatures you control to target creature or planeswalker. Casts"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCabarettiCharmCard::BeforeDamage));
		AddSpell(cpSpell.GetPointer());
	}

	// * Creatures you control get +1/+1 and gain trample until end of turn.
	CGenericSpell* pPump = AddInstant(this, RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT, &CCabarettiCharmCard::BeforePump);
	pPump->SetAbilityText(_T("Creatures you control get +1/+1 and gain trample until end of turn. Casts"));

	// * Create two 1/1 green and white Citizen creature tokens.
	CGenericSpell* pCitizens = AddInstant(this, RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT, &CCabarettiCharmCard::BeforeCitizens);
	pCitizens->SetAbilityText(_T("Create two 1/1 green and white Citizen creature tokens. Casts"));
}

bool CCabarettiCharmCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), CountCreatures(GetGame(), pAction->GetController()));
	return false;
}

bool CCabarettiCharmCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 1, CreatureKeyword::Trample);
	return true;
}

bool CCabarettiCharmCard::BeforeCitizens(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), CITIZEN_C_TOKEN_NAME, CITIZEN_C_TOKEN_ID, 2);
	return true;
}

//____________________________________________________________________________
//
CCallInaProfessionalCard::CCallInaProfessionalCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Call In a Professional"), CardType::Instant, nID)
{
	// Players can't gain life this turn. Damage can't be prevented this turn. Call In a Professional deals 3 damage to any
	// target. (as Skullcrack in Gatecrash)
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), TRUE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCallInaProfessionalCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CCallInaProfessionalCard::BeforeDamage(CAbilityAction* pAction)
{
	CScheduledPlayerModifier pModifier1 = CScheduledPlayerModifier(GetGame(),
		new CPlayerEffectModifier(PlayerEffectType::CantGainLife),
		TurnNumberDelta(-1), NodeId::CleanupStep2, CScheduledPlayerModifier::Operation::ApplyToNowRemoveLater);
	CScheduledPlayerModifier pModifier2 = CScheduledPlayerModifier(GetGame(),
		new CPlayerEffectModifier(PlayerEffectType::CantPreventDamage),
		TurnNumberDelta(-1), NodeId::CleanupStep2, CScheduledPlayerModifier::Operation::ApplyToNowRemoveLater);
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		pModifier1.ApplyTo(GetGame()->GetPlayer(ip));
		pModifier2.ApplyTo(GetGame()->GetPlayer(ip));
	}

	DealDamageToAnyTarget(this, pAction, 3);
	return false;
}

//____________________________________________________________________________
//
CCasetheJointCard::CCasetheJointCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Case the Joint"), CardType::Instant, nID)
{
	// Draw two cards, then look at the top card of each player's library.
	// Partial: the top cards aren't shown
	counted_ptr<CDrawCardSpell> cpSpell(
		::CreateObject<CDrawCardSpell>(this, AbilityType::Instant, _T("3") BLUE_MANA_TEXT, 2));
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CDaringEscapeCard::CDaringEscapeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Daring Escape"), CardType::Instant, nID)
{
	// Target creature gets +1/+0 and gains first strike until end of turn. Scry 1.
	AddCreatureInstant(this, RED_MANA_TEXT, Characteristic::Positive, &CDaringEscapeCard::BeforePump);
}

bool CDaringEscapeCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 1, 0, CreatureKeyword::FirstStrike);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CDealGoneBadCard::CDealGoneBadCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Deal Gone Bad"), CardType::Instant, nID)
{
	// Target creature gets -3/-3 until end of turn. Target player mills three cards.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant,
			_T("3") BLACK_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			FALSE_CARD_COMPARER, TRUE, _T("")));
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDealGoneBadCard::BeforeShrink));
	AddSpell(cpSpell.GetPointer());
}

bool CDealGoneBadCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	if (pCard1)
		PumpCreature(pCard1, -3, -3);

	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (pDoubleAction)
	{
		CPlayer* pPlayer = (CPlayer*)pDoubleAction->GetTargetGroup2().GetFirstPlayerSubject();
		if (pPlayer)
			Mill(pPlayer, 3);
	}
	return false;
}

//____________________________________________________________________________
//
CDemonsDueCard::CDemonsDueCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Demon's Due"), CardType::Instant, nID)
{
	// Scry 2, then draw two cards. You lose 2 life.
	AddInstant(this, _T("3") BLACK_MANA_TEXT, &CDemonsDueCard::BeforeScry);
}

bool CDemonsDueCard::BeforeScry(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CScryModifier(GetGame(), 2, this).ApplyTo(pController);
	DrawCards(GetGame(), pController, 2);
	LoseLife(this, pController, 2);
	return true;
}

//____________________________________________________________________________
//
CDigUptheBodyCard::CDigUptheBodyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Dig Up the Body"), CardType::Instant, nID)
	, m_Casualty(1)
	, m_CreatureCardFilter(_T("a creature card"), _T("creature cards"), new AnyCreatureComparer)
{
	// Mill two cards, then you may return a creature card from your graveyard to your hand.
	AddInstant(this, _T("2") BLACK_MANA_TEXT, &CDigUptheBodyCard::BeforeMill);

	// Casualty 1
	m_Casualty.SetCasualtySpell(AddInstant(this, _T("2") BLACK_MANA_TEXT, &CDigUptheBodyCard::BeforeMill));
}

bool CDigUptheBodyCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nTimes = m_Casualty.IsCasualty(pAction) ? 2 : 1;
	for (int i = 0; i < nTimes; ++i)
	{
		Mill(pController, 2);
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 1, &m_CreatureCardFilter, ZoneId::Hand, MoveType::Others);
	}
	return true;
}

//____________________________________________________________________________
//
CEndlessDetourCard::CEndlessDetourCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Endless Detour"), CardType::Instant, nID)
	, m_TopOrBottom(this)
{
	// The owner of target spell, nonland permanent, or card in a graveyard puts it on their choice of the top or bottom of their
	// library.
	// Partial: a spell can't be targeted
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant, GREEN_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT,
				new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetAbilityText(_T("Target nonland permanent. Casts"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEndlessDetourCard::BeforeMove));
		AddSpell(cpSpell.GetPointer());
	}
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant, GREEN_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT,
				new TrueCardComparer, FALSE));
		cpSpell->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetAbilityText(_T("Target card in a graveyard. Casts"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEndlessDetourCard::BeforeMove));
		AddSpell(cpSpell.GetPointer());
	}
}

bool CEndlessDetourCard::BeforeMove(CAbilityAction* pAction)
{
	m_TopOrBottom.Request(pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
//
CEventheScoreCard::CEventheScoreCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Even the Score"), CardType::Instant, nID)
{
	// Draw X cards.
	CGenericSpell* pSpell = AddInstant(this, BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT, &CEventheScoreCard::BeforeDraw);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);

	// This spell costs {U}{U}{U} less to cast if an opponent has drawn four or more cards this turn.
	CGenericSpell* pCheaper = AddInstant(this, _T(""), &CEventheScoreCard::BeforeDraw);
	pCheaper->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	pCheaper->SetMainSpell(FALSE);
	AddPlayableIf(this, pCheaper, &CEventheScoreCard::CanReduce);
}

BOOL CEventheScoreCard::CanReduce(BOOL bIncludeTricks)
{
	if (!GetController())
		return FALSE;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer != GetController() && pPlayer->GetCardsDrawnThisTurn().GetSize() >= 4)
			return TRUE;
	}
	return FALSE;
}

bool CEventheScoreCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), GetX(pAction));
	return true;
}

//____________________________________________________________________________
//
CExoticPetsCard::CExoticPetsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Exotic Pets"), CardType::Instant, nID)
{
	// Create two 1/1 blue Fish creature tokens with "This token can't be blocked." Then for each kind of counter among
	// creatures you control, put a counter of that kind on either of those tokens.
	// Partial: the counters go on the first token
	AddInstant(this, _T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT, &CExoticPetsCard::BeforeFish);
}

bool CExoticPetsCard::BeforeFish(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), FISH_A_TOKEN_NAME, FISH_A_TOKEN_ID, 2, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
	if (tokens.GetSize() == 0 || tokens.GetAt(0)->GetZoneId() != ZoneId::Battlefield)
		return true;

	std::set<CString> kinds;
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pController, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		creatures.GetAt(i)->GetCounterContainer()->ForEachCounter([&kinds](Counter* pCounter)
		{
			if (pCounter->GetCount() > 0)
				kinds.insert(CString(pCounter->GetName()));
		});
	}
	for (std::set<CString>::const_iterator it = kinds.begin(); it != kinds.end(); ++it)
		CCardCounterModifier(*it, +1).ApplyTo(tokens.GetAt(0));
	return true;
}

//____________________________________________________________________________
//
CFakeYourOwnDeathCard::CFakeYourOwnDeathCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fake Your Own Death"), CardType::Instant, nID)
	, m_pTarget(NULL)
	, m_nTurn(-1)
{
	// Until end of turn, target creature gets +2/+0 and gains "When this creature dies, return it to the battlefield tapped
	// under its owner's control and you create a Treasure token." (as Abnormal Endurance in M19)
	AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Positive, &CFakeYourOwnDeathCard::BeforePump);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this,
		ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));

	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFakeYourOwnDeathCard::SetTriggerContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFakeYourOwnDeathCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CFakeYourOwnDeathCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	PumpCreature(pCard, +2, +0);
	m_pTarget = pCard;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CFakeYourOwnDeathCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard == m_pTarget && GetGame()->GetGameTurnNumber() == m_nTurn;
}

bool CFakeYourOwnDeathCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = m_pTarget;
	m_pTarget = NULL;
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others);
		pModifier.SetTapped(TRUE);
		pModifier.ApplyTo(pCard);
	}
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CFortheFamilyCard::CFortheFamilyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("For the Family"), CardType::Instant, nID)
{
	// Target creature gets +2/+2 until end of turn. If you control four or more creatures, that creature gets +4/+4 until end
	// of turn instead.
	AddCreatureInstant(this, GREEN_MANA_TEXT, Characteristic::Positive, &CFortheFamilyCard::BeforePump);
}

bool CFortheFamilyCard::BeforePump(CAbilityAction* pAction)
{
	int n = CountCreatures(GetGame(), pAction->GetController()) >= 4 ? 4 : 2;
	PumpCreature(pAction->GetAssociatedCard(), n, n);
	return false;
}

//____________________________________________________________________________
//
CKnockoutBlowCard::CKnockoutBlowCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Knockout Blow"), CardType::Instant, nID)
{
	// Knockout Blow deals 4 damage to target attacking or blocking creature and you gain 2 life.
	AddTargetInstant(this, _T("2") WHITE_MANA_TEXT, new AttackingBlockingCreatureComparer, Characteristic::Negative,
		&CKnockoutBlowCard::BeforeDamage);

	// This spell costs {2} less to cast if it targets a red creature. (as Price of Fame in GRN)
	CTargetSpell* pCheaper = AddTargetInstant(this, WHITE_MANA_TEXT,
		new AndCardComparer(new AttackingBlockingCreatureComparer, new CardTypeComparer(CardType::Red, false)),
		Characteristic::Negative, &CKnockoutBlowCard::BeforeDamage);
	pCheaper->SetMainSpell(FALSE);
}

bool CKnockoutBlowCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	CLifeModifier(Life(-4), this, PreventableType::Preventable, DamageType::SpellDamage | DamageType::NonCombatDamage).ApplyTo(
		dynamic_cast<CCreatureCard*>(pCard));
	GainLife(this, pAction->GetController(), 2);
	return false;
}

//____________________________________________________________________________
//
CLuxuriousLibationCard::CLuxuriousLibationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Luxurious Libation"), CardType::Instant, nID)
{
	// Target creature gets +X/+X until end of turn. Create a 1/1 green and white Citizen creature token.
	CTargetSpell* pSpell = AddCreatureInstant(this, GREEN_MANA_TEXT, Characteristic::Positive, &CLuxuriousLibationCard::BeforePump);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
}

bool CLuxuriousLibationCard::BeforePump(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	PumpCreature(pAction->GetAssociatedCard(), nX, nX);
	CreateTokens(GetGame(), pAction->GetController(), CITIZEN_C_TOKEN_NAME, CITIZEN_C_TOKEN_ID, 1);
	return false;
}

//____________________________________________________________________________
//
CMaestrosCharmCard::CMaestrosCharmCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Maestros Charm"), CardType::Instant, nID)
{
	// Choose one -
	// * Look at the top five cards of your library. Put one of those cards into your hand and the rest into your graveyard.
	CGenericSpell* pLook = AddInstant(this, BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT, &CMaestrosCharmCard::BeforeLook);
	pLook->SetAbilityText(_T("Look at the top five cards of your library. Put one into your hand and the rest into your graveyard. Casts"));

	// * Each opponent loses 3 life and you gain 3 life.
	CGenericSpell* pDrain = AddInstant(this, BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT, &CMaestrosCharmCard::BeforeDrain);
	pDrain->SetAbilityText(_T("Each opponent loses 3 life and you gain 3 life. Casts"));

	// * Maestros Charm deals 5 damage to target creature or planeswalker.
	CTargetSpell* pDamage = AddTargetInstant(this, BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(),
		Characteristic::Negative, &CMaestrosCharmCard::BeforeDamage);
	pDamage->SetAbilityText(_T("Deals 5 damage to target creature or planeswalker. Casts"));
}

bool CMaestrosCharmCard::BeforeLook(CAbilityAction* pAction)
{
	// (as Ral, Izzet Viceroy in GRN)
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 5, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(1), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::PrimaryPlayer, CCardFilter::GetFilter(_T("cards")),
		ZoneId::Hand, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.SetReorderInformation(true, ZoneId::Graveyard, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
	pModifier.ApplyTo(pAction->GetController());
	return true;
}

bool CMaestrosCharmCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 3, TRUE);
	return true;
}

bool CMaestrosCharmCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), 5);
	return false;
}

//____________________________________________________________________________
//
CMakeDisappearCard::CMakeDisappearCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Make Disappear"), CardType::Instant, nID)
{
	// Counter target spell unless its controller pays {2}. (as Mana Leak)
	// Not implemented: Casualty 1 (a copy of a counterspell with its own payment)
	counted_ptr<CCounterSpell> cpSpell(
		::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT, new TrueCardComparer));
	cpSpell->SetCanBeDenied();
	cpSpell->GetDenialCost().SetManaCost(_T("2"));
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CObscuraCharmCard::CObscuraCharmCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Obscura Charm"), CardType::Instant, nID)
{
	// Choose one -
	// * Return target multicolored permanent card with mana value 3 or less from your graveyard to the battlefield tapped.
	CTargetSpell* pReturn = AddGraveyardInstant(this, WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT,
		new AndCardComparer(new AndCardComparer(new CardMulticoloredComparer, new CardTypeComparer(CardType::_Permanent, false)),
			new ConvertedManaCostComparer<std::less_equal<int>>(3)),
		&CObscuraCharmCard::BeforeReturn);
	pReturn->SetAbilityText(_T("Return target multicolored permanent card with mana value 3 or less from your graveyard to the battlefield tapped. Casts"));

	// * Counter target instant or sorcery spell.
	{
		counted_ptr<CCounterSpell> cpSpell(
			::CreateObject<CCounterSpell>(this, AbilityType::Instant, WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT,
				new CardTypeComparer(CardType::Instant | CardType::Sorcery, false)));
		cpSpell->SetAbilityText(_T("Counter target instant or sorcery spell. Casts"));
		AddSpell(cpSpell.GetPointer());
	}

	// * Destroy target creature or planeswalker with mana value 3 or less.
	CTargetMoveCardSpell* pDestroy = AddMoveInstant(this, WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT,
		new AndCardComparer(NewCreatureOrPlaneswalkerComparer(), new ConvertedManaCostComparer<std::less_equal<int>>(3)),
		ZoneId::Graveyard, MoveType::Destroy);
	pDestroy->SetAbilityText(_T("Destroy target creature or planeswalker with mana value 3 or less. Casts"));
}

bool CObscuraCharmCard::BeforeReturn(CAbilityAction* pAction)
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
COutoftheWayCard::COutoftheWayCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Out of the Way"), CardType::Instant, nID)
{
	// Return target nonland permanent an opponent controls to its owner's hand. Draw a card.
	CTargetSpell* pSpell = AddTargetInstant(this, _T("3") BLUE_MANA_TEXT,
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), Characteristic::Negative, &COutoftheWayCard::BeforeBounce);
	pSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();

	// This spell costs {2} less to cast if it targets a green permanent. (as Price of Fame in GRN)
	CTargetSpell* pCheaper = AddTargetInstant(this, _T("1") BLUE_MANA_TEXT,
		new AndCardComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), new CardTypeComparer(CardType::Green, false)),
		Characteristic::Negative, &COutoftheWayCard::BeforeBounce);
	pCheaper->GetTargeting()->SetIncludeNonControllerCardsOnly();
	pCheaper->SetMainSpell(FALSE);
}

bool COutoftheWayCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CPrizefightCard::CPrizefightCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Prizefight"), CardType::Instant, nID)
{
	// Target creature you control fights target creature you don't control. Create a Treasure token.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant,
			_T("1") GREEN_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPrizefightCard::BeforeFight));
	AddSpell(cpSpell.GetPointer());
}

bool CPrizefightCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	if (pCard1 && pCard2)
		Fight(pCard1, pCard2);
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CRefusetoYieldCard::CRefusetoYieldCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Refuse to Yield"), CardType::Instant, nID)
{
	// Target creature gets +2/+7 until end of turn. Untap it.
	AddCreatureInstant(this, _T("1") WHITE_MANA_TEXT, Characteristic::Positive, &CRefusetoYieldCard::BeforePump);
}

bool CRefusetoYieldCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	PumpCreature(pCard, 2, 7);
	CCardOrientationModifier(FALSE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CRevelationofPowerCard::CRevelationofPowerCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Revelation of Power"), CardType::Instant, nID)
{
	// Target creature gets +2/+2 until end of turn. If it has a counter on it, it also gains flying and lifelink until end of
	// turn.
	AddCreatureInstant(this, _T("1") WHITE_MANA_TEXT, Characteristic::Positive, &CRevelationofPowerCard::BeforePump);
}

bool CRevelationofPowerCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	bool bCounter = false;
	pCard->GetCounterContainer()->ForEachCounter([&bCounter](Counter* pCounter)
	{
		if (pCounter->GetCount() > 0)
			bCounter = true;
	});

	if (bCounter)
	{
		PumpCreature(pCard, 2, 2, CreatureKeyword::Flying);
		GainCardKeyword(pCard, CardKeyword::Lifelink);
	}
	else
		PumpCreature(pCard, 2, 2);
	return false;
}

//____________________________________________________________________________
//
CRiveteersCharmCard::CRiveteersCharmCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Riveteers Charm"), CardType::Instant, nID)
	, m_GreatestFilter(_T("a creature or planeswalker with the greatest mana value"),
		_T("creatures or planeswalkers with the greatest mana value"), new TrueCardComparer)
{
	// Choose one -
	// * Target opponent sacrifices a creature or planeswalker they control with the greatest mana value among creatures and
	//   planeswalkers they control.
	CTargetSpell* pSacrifice = AddPlayerInstant(this, BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, &CRiveteersCharmCard::BeforeSacrifice);
	pSacrifice->GetTargeting()->SetIncludeOpponentPlayersOnly();
	pSacrifice->SetAbilityText(_T("Target opponent sacrifices a creature or planeswalker with the greatest mana value among those they control. Casts"));

	// * Exile the top three cards of your library. Until your next end step, you may play those cards.
	// Not implemented: the engine can't play exiled cards

	// * Exile target player's graveyard.
	CTargetSpell* pExile = AddPlayerInstant(this, BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, &CRiveteersCharmCard::BeforeExile);
	pExile->SetAbilityText(_T("Exile target player's graveyard. Casts"));
}

bool CRiveteersCharmCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;

	int nGreatest = -1;
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if ((pCard->GetCardType().IsCreature() || pCard->GetCardType().IsPlaneswalker()) && (int)pCard->GetConvertedManaCost() > nGreatest)
			nGreatest = (int)pCard->GetConvertedManaCost();
	}
	if (nGreatest < 0)
		return false;

	m_GreatestFilter.RemoveAllComparers();
	m_GreatestFilter.AddComparer(NewCreatureOrPlaneswalkerComparer());
	m_GreatestFilter.AddComparer(new ConvertedManaCostComparer<std::equal_to<int>>(nGreatest));
	ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, 1, 1, &m_GreatestFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	return false;
}

bool CRiveteersCharmCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;

	CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
	CCountedCardContainer cards;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		cards.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < cards.GetSize(); ++i)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(cards.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CRunOutofTownCard::CRunOutofTownCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Run Out of Town"), CardType::Instant, nID)
	, m_TopOrBottom(this)
{
	// The owner of target nonland permanent puts it on their choice of the top or bottom of their library.
	AddTargetInstant(this, _T("3") BLUE_MANA_TEXT, new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
		Characteristic::Negative, &CRunOutofTownCard::BeforeMove);
}

bool CRunOutofTownCard::BeforeMove(CAbilityAction* pAction)
{
	m_TopOrBottom.Request(pAction->GetAssociatedCard());
	return false;
}

//____________________________________________________________________________
//
CSlipOuttheBackCard::CSlipOuttheBackCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Slip Out the Back"), CardType::Instant, nID)
{
	// Put a +1/+1 counter on target creature. It phases out. (in PhasingCardNameComparer, as Teferi, Master of Time)
	AddCreatureInstant(this, BLUE_MANA_TEXT, Characteristic::Positive, &CSlipOuttheBackCard::BeforePhase);
}

bool CSlipOuttheBackCard::BeforePhase(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	AddPlusCounter(pCard, 1);
	PhaseOut(pCard, TRUE);
	return false;
}

//____________________________________________________________________________
//
CTaintedIndulgenceCard::CTaintedIndulgenceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Tainted Indulgence"), CardType::Instant, nID)
{
	// Draw two cards. Then discard a card unless there are five or more mana values among cards in your graveyard.
	AddInstant(this, BLUE_MANA_TEXT BLACK_MANA_TEXT, &CTaintedIndulgenceCard::BeforeDraw);
}

bool CTaintedIndulgenceCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 2);

	std::set<int> values;
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		values.insert((int)pGraveyard->GetAt(i)->GetConvertedManaCost());
	if (values.size() < 5)
		DiscardCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CTorchBreathCard::CTorchBreathCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Torch Breath"), CardType::Instant, nID)
	, m_pCheaperSpell(NULL)
{
	// This spell can't be countered.
	GetCardKeyword()->AddCantBeCountered(FALSE);

	// Torch Breath deals X damage to target creature or planeswalker.
	CTargetSpell* pSpell = AddTargetInstant(this, RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), Characteristic::Negative,
		&CTorchBreathCard::BeforeDamage);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);

	// This spell costs {2} less to cast if it targets a blue permanent. (a version whose X is 2 more than the paid X)
	CTargetSpell* pCheaper = AddTargetInstant(this, RED_MANA_TEXT,
		new AndCardComparer(NewCreatureOrPlaneswalkerComparer(), new CardTypeComparer(CardType::Blue, false)), Characteristic::Negative,
		&CTorchBreathCard::BeforeDamage);
	pCheaper->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	pCheaper->SetMainSpell(FALSE);
	pCheaper->SetAbilityText(_T("Costs {2} less (X is 2 more than the paid X). Casts"));
	m_pCheaperSpell = pCheaper;
}

bool CTorchBreathCard::BeforeDamage(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (pAction->GetAbility() == m_pCheaperSpell)
		nX += 2;
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), nX);
	return false;
}

//____________________________________________________________________________
//
CUnleashtheInfernoCard::CUnleashtheInfernoCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Unleash the Inferno"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CUnleashtheInfernoCard::OnSelected))
{
	// Unleash the Inferno deals 7 damage to target creature or planeswalker. When it deals excess damage this way, destroy
	// target artifact or enchantment an opponent controls with mana value less than or equal to that amount of excess damage.
	// Partial: the artifact or enchantment is chosen at resolution (it isn't a target)
	AddTargetInstant(this, _T("1") BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(),
		Characteristic::Negative, &CUnleashtheInfernoCard::BeforeDamage);
}

bool CUnleashtheInfernoCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	int nLethal = 0;
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (pCard->GetCardType().IsCreature() && pCreature)
		nLethal = GET_INTEGER(pCreature->GetToughness());
	else if (pCard->GetCardType().IsPlaneswalker())
		nLethal = CountCounters(pCard, LOYALTY_COUNTER);
	if (nLethal < 0)
		nLethal = 0;
	int nExcess = 7 - nLethal;

	DealDamageToCreatureOrPlaneswalker(this, pCard, 7);
	if (nExcess <= 0)
		return false;

	CPlayer* pController = pAction->GetController();
	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent == pController)
			continue;
		CZone* pBattlefield = pOpponent->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pPermanent = pBattlefield->GetAt(i);
			if ((pPermanent->GetCardType().IsArtifact() || pPermanent->GetCardType().IsEnchantment()) &&
				(int)pPermanent->GetConvertedManaCost() <= nExcess)
			{
				SelectionEntry entry;
				entry.dwContext = (DWORD)pPermanent;
				entry.cpAssociatedCard = pPermanent;
				entry.strText.Format(_T("Destroy %s"), pPermanent->GetCardName(TRUE));
				entries.push_back(entry);
			}
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController);
	return false;
}

void CUnleashtheInfernoCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			DestroyPermanent((CCard*)it->dwContext, pSelectionPlayer);
}

//____________________________________________________________________________
//
CVoidRendCard::CVoidRendCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Void Rend"), CardType::Instant, nID)
{
	// This spell can't be countered.
	GetCardKeyword()->AddCantBeCountered(FALSE);

	// Destroy target nonland permanent.
	AddMoveInstant(this, WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT,
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), ZoneId::Graveyard, MoveType::Destroy);
}

//____________________________________________________________________________
//
CWarmWelcomeCard::CWarmWelcomeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Warm Welcome"), CardType::Instant, nID)
	, m_CreatureCardFilter(_T("a creature card"), _T("creature cards"), new AnyCreatureComparer)
{
	// Look at the top five cards of your library. You may reveal a creature card from among them and put it into your hand. Put
	// the rest on the bottom of your library in a random order. Create a 1/1 green and white Citizen creature token.
	// (the rest go to the bottom in any order)
	AddInstant(this, _T("2") GREEN_MANA_TEXT, &CWarmWelcomeCard::BeforeLook);
}

bool CWarmWelcomeCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 5, 0, 1, &m_CreatureCardFilter);
	CreateTokens(GetGame(), pAction->GetController(), CITIZEN_C_TOKEN_NAME, CITIZEN_C_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CAngelicObserverCard::CAngelicObserverCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Angelic Observer"), CardType::Creature, CREATURE_TYPE2(Angel, Advisor), nID,
		_T("5") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Affinity for Citizens (as the affinity of Emry in ELD)
	AddCountReductionSpells(this, m_Reductions, 5, WHITE_MANA_TEXT, 1, &CountYourCitizens);
}

//____________________________________________________________________________
//
CBackupAgentCard::CBackupAgentCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Backup Agent"), CardType::Creature, CREATURE_TYPE2(Human, Citizen), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, put a +1/+1 counter on target creature.
	AddEnterTargetTrigger(this, &CBackupAgentCard::BeforeCounter, false, Characteristic::Positive);
}

bool CBackupAgentCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
CBallroomBrawlersCard::CBallroomBrawlersCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ballroom Brawlers"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(5))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CBallroomBrawlersCard::OnSelected))
{
	// Whenever this creature attacks, this creature and up to one other target creature you control both gain your choice of
	// first strike or lifelink until end of turn.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CBallroomBrawlersCard::BeforeChoose, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CBallroomBrawlersCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.strText = _T("First strike");
	entries.push_back(entry);
	entry.dwContext = 2;
	entry.strText = _T("Lifelink");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController(), (DWORD)pAction->GetAssociatedCard());
	return false;
}

void CBallroomBrawlersCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* cards[] = { this, (CCard*)dwContext1 };
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		for (int i = 0; i < 2; ++i)
		{
			CCard* pCard = cards[i];
			if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield || (i == 1 && pCard == this))
				continue;
			if (it->dwContext == 1)
				PumpCreature(pCard, 0, 0, CreatureKeyword::FirstStrike);
			else
				GainCardKeyword(pCard, CardKeyword::Lifelink);
		}
	}
}

//____________________________________________________________________________
//
CBrokersInitiateCard::CBrokersInitiateCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Brokers Initiate"), CardType::Creature, CREATURE_TYPE2(Cat, Citizen), nID,
		WHITE_MANA_TEXT, Power(0), Life(4))
{
	// {4}{G/U}: This creature has base power and toughness 5/5 until end of turn. (one ability for each color of the hybrid
	// symbol, as the Lockets of GRN)
	LPCTSTR costs[] = { _T("4") GREEN_MANA_TEXT, _T("4") BLUE_MANA_TEXT };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		cpAbility->SetAbilityText(_T("This creature has base power and toughness 5/5 until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBrokersInitiateCard::BeforeGrow));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CBrokersInitiateCard::BeforeGrow(CAbilityAction* pAction)
{
	SetBasePowerToughness(this, 5, 5, TRUE);
	return true;
}

//____________________________________________________________________________
//
CCelebrityFencerCard::CCelebrityFencerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Celebrity Fencer"), CardType::Creature, CREATURE_TYPE2(Elf, Druid), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(2))
{
	// Alliance - Whenever another creature you control enters, put a +1/+1 counter on this creature.
	AddAllianceTrigger(this, &CCelebrityFencerCard::BeforeCounter);
}

bool CCelebrityFencerCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CDapperShieldmateCard::CDapperShieldmateCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dapper Shieldmate"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_DuringYourTurn(this)
{
	// This creature enters with a shield counter on it.
	GetCounterContainer()->ScheduleCounter(SHIELD_COUNTER, 1, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// During your turn, this creature gets +2/+0. (as Nahiri, Storm of Stone in WAR)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new SpecificCardComparer(this),
			Power(+2), Life(+0), CreatureKeyword::Null));
	AddAbility(cpAbility.GetPointer());
	m_DuringYourTurn.Add(cpAbility.GetPointer());
	m_DuringYourTurn.AddTurnTriggers();
}

//____________________________________________________________________________
//
CExtractionSpecialistCard::CExtractionSpecialistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Extraction Specialist"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(2))
	, m_pReturned(NULL)
	, m_Restriction(CreatureKeyword::CantAttack | CreatureKeyword::CantBlock, TRUE, FALSE)
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// When this creature enters, return target creature card with mana value 2 or less from your graveyard to the battlefield.
	// That creature can't attack or block for as long as you control this creature.
	// Partial: the restriction lasts until this creature leaves the battlefield (a change of control isn't checked)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CExtractionSpecialistCard::BeforeReturn, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new ConvertedManaCostComparer<std::less_equal<int>>(2));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();

	AddLeaveTrigger(this, &CExtractionSpecialistCard::BeforeRelease);
}

bool CExtractionSpecialistCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield && GetZoneId() == ZoneId::Battlefield)
	{
		m_Restriction.ApplyTo(pCreature);
		m_pReturned = pCreature;
	}
	return false;
}

bool CExtractionSpecialistCard::BeforeRelease(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(m_pReturned);
	m_pReturned = NULL;
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		m_Restriction.RemoveFrom(pCreature);
	return true;
}

//____________________________________________________________________________
//
CGatheringThrongCard::CGatheringThrongCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gathering Throng"), CardType::Creature, CREATURE_TYPE2(Human, Citizen), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(1))
	, m_NameFilter(_T("a card named Gathering Throng"), _T("cards named Gathering Throng"), new CardNameComparer(_T("Gathering Throng")))
{
	// When this creature enters, you may search your library for any number of cards named Gathering Throng, reveal them, put
	// them into your hand, then shuffle.
	AddEnterTrigger(this, &CGatheringThrongCard::BeforeSearch, true);
}

bool CGatheringThrongCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 60, &m_NameFilter);
	return true;
}

//____________________________________________________________________________
//
CGiadaFontofHopeCard::CGiadaFontofHopeCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Giada, Font of Hope"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Angel), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Each other Angel you control enters with an additional +1/+1 counter on it for each Angel you already control.
	// (the counters are put without the stack, as Mysterious Pathlighter in ELD)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Angel), false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGiadaFontofHopeCard::SetAngelContext));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}: Add {W}. Spend this mana only to cast an Angel spell.
	// Partial: the mana has no restriction
	AddTapManaAbility(this, WHITE_MANA_TEXT);
}

bool CGiadaFontofHopeCard::SetAngelContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard == this || GetZoneId() != ZoneId::Battlefield || !GetController())
		return false;

	int nAngels = 0;
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pOther = pBattlefield->GetAt(i);
		if (pOther != pCard && pOther->GetCardType().IsCreature() && CreatureTypeComparer(CREATURE_TYPE(Angel), false)(pOther))
			++nAngels;
	}
	if (nAngels > 0)
		AddPlusCounter(pCard, nAngels);
	return false;
}

//____________________________________________________________________________
//
CIlluminatorVirtuosoCard::CIlluminatorVirtuosoCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Illuminator Virtuoso"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// Whenever this creature becomes the target of a spell you control, it connives. (as the heroic of THB)
	AddHeroicPumpTrigger(this, &CIlluminatorVirtuosoCard::SetTargetedContext, &CIlluminatorVirtuosoCard::BeforeConnive);
}

bool CIlluminatorVirtuosoCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard,
	CPlayer* pPlayer) const
{
	return IsYourSpellOnTop(GetGame(), pPlayer, GetController()) == TRUE;
}

bool CIlluminatorVirtuosoCard::BeforeConnive(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		Connive(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CInspiringOverseerCard::CInspiringOverseerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Inspiring Overseer"), CardType::Creature, CREATURE_TYPE2(Angel, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(1))
{
	// When this creature enters, you gain 1 life and draw a card.
	AddEnterTrigger(this, &CInspiringOverseerCard::BeforeDraw);
}

bool CInspiringOverseerCard::BeforeDraw(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
#define WIZARD_B_TOKEN_NAME		_T("Wizard (B)")
#define WIZARD_B_TOKEN_ID		55248

CMagesAttendantCard::CMagesAttendantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mage's Attendant"), CardType::Creature, CREATURE_TYPE2(Cat, Rogue), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, create a 1/1 blue Wizard creature token with "{1}, Sacrifice this token: Counter target
	// noncreature spell unless its controller pays {1}."
	AddEnterTrigger(this, &CMagesAttendantCard::BeforeWizard);
}

bool CMagesAttendantCard::BeforeWizard(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), WIZARD_B_TOKEN_NAME, WIZARD_B_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CRaffinesInformantCard::CRaffinesInformantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Raffine's Informant"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(1))
{
	// When this creature enters, it connives.
	AddEnterTrigger(this, &CRaffinesInformantCard::BeforeConnive);
}

bool CRaffinesInformantCard::BeforeConnive(CAbilityAction* pAction)
{
	Connive(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CRumorGathererCard::CRumorGathererCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rumor Gatherer"), CardType::Creature, CREATURE_TYPE2(Elf, Wizard), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(1))
	, m_nTurn(-1)
	, m_nCount(0)
{
	// Alliance - Whenever another creature you control enters, scry 1. If this is the second time this ability has resolved
	// this turn, draw a card instead.
	AddAllianceTrigger(this, &CRumorGathererCard::BeforeScry);
}

bool CRumorGathererCard::BeforeScry(CAbilityAction* pAction)
{
	if (GetGame()->GetGameTurnNumber() != m_nTurn)
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_nCount = 0;
	}
	++m_nCount;

	if (m_nCount == 2)
		DrawCards(GetGame(), pAction->GetController(), 1);
	else
		CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSanctuaryWardenCard::CSanctuaryWardenCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Sanctuary Warden"), CardType::Creature, CREATURE_TYPE2(Angel, Soldier), nID,
		_T("4") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(5), Life(5))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSanctuaryWardenCard::OnSelected))
{
	// This creature enters with two shield counters on it.
	GetCounterContainer()->ScheduleCounter(SHIELD_COUNTER, 2, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// Whenever this creature enters or attacks, you may remove a counter from a creature or planeswalker you control. If you
	// do, draw a card and create a 1/1 green and white Citizen creature token.
	AddEnterTrigger(this, &CSanctuaryWardenCard::BeforeRemove);
	AddSelfAttackTrigger(this, &CSanctuaryWardenCard::BeforeRemove);
}

bool CSanctuaryWardenCard::BeforeRemove(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	m_Choices.clear();
	std::vector<SelectionEntry> entries;
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!pCard->GetCardType().IsCreature() && !pCard->GetCardType().IsPlaneswalker())
			continue;
		std::vector<CString> names;
		pCard->GetCounterContainer()->ForEachCounter([&names](Counter* pCounter)
		{
			if (pCounter->GetCount() > 0)
				names.push_back(pCounter->GetName());
		});
		for (size_t j = 0; j < names.size(); ++j)
		{
			SelectionEntry entry;
			entry.dwContext = (DWORD)m_Choices.size();
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Remove a %s from %s"), (LPCTSTR)names[j], pCard->GetCardName(TRUE));
			entries.push_back(entry);
			m_Choices.push_back(std::make_pair(pCard, names[j]));
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, NULL, pController);
	return true;
}

void CSanctuaryWardenCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || it->dwContext >= m_Choices.size())
			continue;
		CCard* pCard = m_Choices[it->dwContext].first;
		if (pCard->GetZoneId() != ZoneId::Battlefield || CountCounters(pCard, m_Choices[it->dwContext].second) <= 0)
			continue;
		CCardCounterModifier(m_Choices[it->dwContext].second, -1).ApplyTo(pCard);
		DrawCards(GetGame(), pSelectionPlayer, 1);
		CreateTokens(GetGame(), pSelectionPlayer, CITIZEN_C_TOKEN_NAME, CITIZEN_C_TOKEN_ID, 1);
	}
}

//____________________________________________________________________________
//
CSkyCrierCard::CSkyCrierCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Sky Crier"), CardType::Creature, CREATURE_TYPE2(Bird, Citizen), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// {3}{W}: You and target opponent each draw a card.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("3") WHITE_MANA_TEXT, FALSE_CARD_COMPARER, TRUE));
	cpAbility->GetTargeting()->SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSkyCrierCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CSkyCrierCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (pOpponent)
		DrawCards(GetGame(), pOpponent, 1);
	return false;
}

//____________________________________________________________________________
//
CSpeakeasyServerCard::CSpeakeasyServerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Speakeasy Server"), CardType::Creature, CREATURE_TYPE2(Bird, Citizen), nID,
		_T("4") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, you gain 1 life for each other creature you control.
	AddEnterTrigger(this, &CSpeakeasyServerCard::BeforeGain);
}

bool CSpeakeasyServerCard::BeforeGain(CAbilityAction* pAction)
{
	int nCount = CountCreatures(GetGame(), pAction->GetController());
	if (GetZoneId() == ZoneId::Battlefield && GetController() == pAction->GetController())
		--nCount;
	if (nCount > 0)
		GainLife(this, pAction->GetController(), nCount);
	return true;
}

//____________________________________________________________________________
//
CSwoopingProtectorCard::CSwoopingProtectorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Swooping Protector"), CardType::Creature, CREATURE_TYPE2(Bird, Citizen), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(1))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// This creature enters with a shield counter on it.
	GetCounterContainer()->ScheduleCounter(SHIELD_COUNTER, 1, true, ZoneId::_AllZones, ZoneId::Battlefield, true);
}

//____________________________________________________________________________
//
// Blitz (see the .h)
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

//____________________________________________________________________________
//
CAttendedSocialiteCard::CAttendedSocialiteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Attended Socialite"), CardType::Creature, CREATURE_TYPE2(Elf, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(1))
{
	// Alliance - Whenever another creature you control enters, this creature gets +1/+1 until end of turn.
	AddAllianceTrigger(this, &CAttendedSocialiteCard::BeforePump);
}

bool CAttendedSocialiteCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 1);
	return true;
}

//____________________________________________________________________________
//
CCabarettiInitiateCard::CCabarettiInitiateCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cabaretti Initiate"), CardType::Creature, CREATURE_TYPE2(Raccoon, Citizen), nID,
		GREEN_MANA_TEXT, Power(1), Life(2))
{
	// {2}{R/W}: This creature gains double strike until end of turn. (one ability for each color of the hybrid symbol)
	LPCTSTR costs[] = { _T("2") RED_MANA_TEXT, _T("2") WHITE_MANA_TEXT };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		cpAbility->SetAbilityText(_T("This creature gains double strike until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCabarettiInitiateCard::BeforeDoubleStrike));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CCabarettiInitiateCard::BeforeDoubleStrike(CAbilityAction* pAction)
{
	PumpCreature(this, 0, 0, CreatureKeyword::DoubleStrike);
	return true;
}

//____________________________________________________________________________
//
CCaldaiaStrongarmCard::CCaldaiaStrongarmCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Caldaia Strongarm"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("4") GREEN_MANA_TEXT, Power(2), Life(3))
	, m_Blitz(this)
{
	// When this creature enters, put two +1/+1 counters on target creature.
	AddEnterTargetTrigger(this, &CCaldaiaStrongarmCard::BeforeCounters, false, Characteristic::Positive);

	// Blitz {3}{G}
	m_Blitz.AddBlitz(_T("3") GREEN_MANA_TEXT);
}

bool CCaldaiaStrongarmCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 2);
	return false;
}

//____________________________________________________________________________
//
CCivicGardenerCard::CCivicGardenerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Civic Gardener"), CardType::Creature, CREATURE_TYPE2(Human, Citizen), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Whenever this creature attacks, untap target creature or land.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CCivicGardenerCard::BeforeUntap, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Creature | CardType::_Land, false));
}

bool CCivicGardenerCard::BeforeUntap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(FALSE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CCleanupCrewCard::CCleanupCrewCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cleanup Crew"), CardType::Creature, CREATURE_TYPE2(Human, Citizen), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(6))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CCleanupCrewCard::OnSelected))
{
	// When this creature enters, choose one - Destroy target artifact. / Destroy target enchantment. / Exile target card from
	// a graveyard. / You gain 4 life.
	// Partial: the mode and its permanent or card are chosen at resolution (they aren't targets)
	AddEnterTrigger(this, &CCleanupCrewCard::BeforeChoose);
}

bool CCleanupCrewCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	LPCTSTR texts[] = { _T("Destroy an artifact"), _T("Destroy an enchantment"), _T("Exile a card from a graveyard"), _T("Gain 4 life") };
	for (int i = 0; i < 4; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = i + 1;
		entry.strText = texts[i];
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController(), 0);
	return true;
}

void CCleanupCrewCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (dwContext1 == 1)		// destroy the chosen artifact or enchantment
		{
			DestroyPermanent((CCard*)it->dwContext, pSelectionPlayer);
			continue;
		}
		if (dwContext1 == 2)		// exile the chosen card
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard->GetZoneId() == ZoneId::Graveyard)
				CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
			continue;
		}

		// The mode
		if (it->dwContext == 4)
		{
			GainLife(this, pSelectionPlayer, 4);
			continue;
		}

		std::vector<SelectionEntry> entries;
		for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		{
			CPlayer* pPlayer = GetGame()->GetPlayer(ip);
			CZone* pZone = pPlayer->GetZoneById(it->dwContext == 3 ? ZoneId::Graveyard : ZoneId::Battlefield);
			for (int i = 0; i < pZone->GetSize(); ++i)
			{
				CCard* pCard = pZone->GetAt(i);
				if ((it->dwContext == 1 && !pCard->GetCardType().IsArtifact()) ||
					(it->dwContext == 2 && !pCard->GetCardType().IsEnchantment()))
					continue;
				SelectionEntry entry;
				entry.dwContext = (DWORD)pCard;
				entry.cpAssociatedCard = pCard;
				entry.strText.Format(it->dwContext == 3 ? _T("Exile %s") : _T("Destroy %s"), pCard->GetCardName(TRUE));
				entries.push_back(entry);
			}
		}
		if (!entries.empty())
			m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pSelectionPlayer, it->dwContext == 3 ? 2 : 1);
	}
}

//____________________________________________________________________________
//
CElegantEntourageCard::CElegantEntourageCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Elegant Entourage"), CardType::Creature, CREATURE_TYPE2(Elf, Druid), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(4))
{
	// Alliance - Whenever another creature you control enters, target creature other than this creature gets +1/+1 and gains
	// trample until end of turn. (as Forerunner of the Legion in RIX)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CElegantEntourageCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CElegantEntourageCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 1, 1, CreatureKeyword::Trample);
	return false;
}

//____________________________________________________________________________
//
CFreelanceMuscleCard::CFreelanceMuscleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Freelance Muscle"), CardType::Creature, CREATURE_TYPE2(Rhino, Warrior), nID,
		_T("4") GREEN_MANA_TEXT, Power(4), Life(4))
{
	// Whenever this creature attacks or blocks, it gets +X/+X until end of turn, where X is the greatest power and/or toughness
	// among other creatures you control.
	AddSelfAttackTrigger(this, &CFreelanceMuscleCard::BeforePump);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::BlockEventCallback, &CWhenSelfAttackedBlocked::SetBlockingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFreelanceMuscleCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CFreelanceMuscleCard::BeforePump(CAbilityAction* pAction)
{
	int nX = 0;
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (!pCreature || pCreature == this)
			continue;
		int nPower = GET_INTEGER(pCreature->GetPower());
		int nToughness = GET_INTEGER(pCreature->GetToughness());
		if (nPower > nX)
			nX = nPower;
		if (nToughness > nX)
			nX = nToughness;
	}
	if (nX > 0)
		PumpCreature(this, nX, nX);
	return true;
}

//____________________________________________________________________________
//
CGalaGreetersCard::CGalaGreetersCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gala Greeters"), CardType::Creature, CREATURE_TYPE2(Elf, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(1))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGalaGreetersCard::OnSelected))
	, m_nTurn(-1)
	, m_nChosen(0)
{
	// Alliance - Whenever another creature you control enters, choose one that hasn't been chosen this turn - Put a +1/+1
	// counter on this creature. / Create a tapped Treasure token. / You gain 2 life.
	AddAllianceTrigger(this, &CGalaGreetersCard::BeforeChoose);
}

bool CGalaGreetersCard::BeforeChoose(CAbilityAction* pAction)
{
	if (GetGame()->GetGameTurnNumber() != m_nTurn)
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_nChosen = 0;
	}

	std::vector<SelectionEntry> entries;
	LPCTSTR texts[] = { _T("Put a +1/+1 counter on this creature"), _T("Create a tapped Treasure token"), _T("Gain 2 life") };
	for (int i = 0; i < 3; ++i)
	{
		if (m_nChosen & (1 << i))
			continue;
		SelectionEntry entry;
		entry.dwContext = i;
		entry.strText = texts[i];
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CGalaGreetersCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		m_nChosen |= (1 << it->dwContext);
		if (it->dwContext == 0)
		{
			if (GetZoneId() == ZoneId::Battlefield)
				AddPlusCounter(this, 1);
		}
		else if (it->dwContext == 1)
		{
			CCountedCardContainer tokens;
			CTokenCreationModifier(GetGame(), TREASURE_TOKEN_NAME, TREASURE_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pSelectionPlayer);
			for (int i = 0; i < tokens.GetSize(); ++i)
				if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
					CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
		}
		else
			GainLife(this, pSelectionPlayer, 2);
	}
}

//____________________________________________________________________________
//
CGlittermongerCard::CGlittermongerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Glittermonger"), CardType::Creature, CREATURE_TYPE2(Elf, Rogue), nID,
		_T("3") GREEN_MANA_TEXT, Power(1), Life(4))
{
	// {T}: Create a Treasure token.
	counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this, _T(""),
			TREASURE_TOKEN_NAME, TREASURE_TOKEN_ID, 1));
	cpAbility->AddTapCost();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CHighRiseSawjackCard::CHighRiseSawjackCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("High-Rise Sawjack"), CardType::Creature, CREATURE_TYPE2(Elf, Citizen), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// Whenever this creature blocks a creature with flying, this creature gets +2/+0 until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::BlockEventCallback, &CWhenSelfAttackedBlocked::SetBlockingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHighRiseSawjackCard::SetBlockContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHighRiseSawjackCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CHighRiseSawjackCard::SetBlockContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pCreature1, CCreatureCard* pCreature2, int nValue1, int nValue2) const
{
	// (the blocked creature is the one that isn't this creature, as Illusion (D) of RNA)
	CCreatureCard* pBlocked = (pCreature1 == this) ? pCreature2 : pCreature1;
	return pBlocked && pBlocked->GetCreatureKeyword()->Flying();
}

bool CHighRiseSawjackCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 2, 0);
	return true;
}

//____________________________________________________________________________
//
CJewelThiefCard::CJewelThiefCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jewel Thief"), CardType::Creature, CREATURE_TYPE2(Cat, Rogue), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Vigilance, trample
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, create a Treasure token.
	AddEnterTrigger(this, &CJewelThiefCard::BeforeTreasure);
}

bool CJewelThiefCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CRhoxPummelerCard::CRhoxPummelerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rhox Pummeler"), CardType::Creature, CREATURE_TYPE2(Rhino, Soldier), nID,
		_T("5") GREEN_MANA_TEXT, Power(6), Life(3))
{
	// This creature enters with a shield counter on it.
	GetCounterContainer()->ScheduleCounter(SHIELD_COUNTER, 1, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// This creature has trample as long as it has a shield counter on it. (as Pelt Collector in GRN)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new CardCounterComparer<std::greater_equal<int>>(SHIELD_COUNTER, 1)),
			Power(+0), Life(+0), CreatureKeyword::Trample));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CRiveteersDecoyCard::CRiveteersDecoyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Riveteers Decoy"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") GREEN_MANA_TEXT, Power(3), Life(1))
	, m_Blitz(this)
{
	// This creature must be blocked if able.
	// Not implemented: the engine has no "must be blocked" (Lure would force every creature to block it)

	// Blitz {3}{G}
	m_Blitz.AddBlitz(_T("3") GREEN_MANA_TEXT);
}

//____________________________________________________________________________
//
CSocialClimberCard::CSocialClimberCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Social Climber"), CardType::Creature, CREATURE_TYPE2(Human, Druid), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(2))
{
	// Alliance - Whenever another creature you control enters, you gain 1 life.
	AddAllianceTrigger(this, &CSocialClimberCard::BeforeGain);
}

bool CSocialClimberCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTitanofIndustryCard::CTitanofIndustryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Titan of Industry"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(7), Life(7))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTitanofIndustryCard::OnSelected))
{
	// Reach, trample
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, choose two - Destroy target artifact or enchantment. / Target player gains 5 life. / Create a
	// 4/4 green Rhino Warrior creature token. / Put a shield counter on a creature you control.
	// Partial: the modes and the artifact or enchantment are chosen at resolution, and you are the player who gains 5 life
	AddEnterTrigger(this, &CTitanofIndustryCard::BeforeChoose);
}

bool CTitanofIndustryCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	LPCTSTR texts[] = { _T("Destroy an artifact or enchantment"), _T("Gain 5 life"), _T("Create a 4/4 green Rhino Warrior creature token"),
		_T("Put a shield counter on a creature you control") };
	for (int i = 0; i < 4; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = i + 1;
		entry.strText = texts[i];
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 2, 2, NULL, pAction->GetController(), 0);
	return true;
}

void CTitanofIndustryCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (dwContext1 == 1)		// destroy the chosen artifact or enchantment
		{
			DestroyPermanent((CCard*)it->dwContext, pSelectionPlayer);
			continue;
		}
		if (dwContext1 == 2)		// the shield counter
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard->GetZoneId() == ZoneId::Battlefield)
				CCardCounterModifier(SHIELD_COUNTER, +1).ApplyTo(pCard);
			continue;
		}

		// The modes
		if (it->dwContext == 2)
			GainLife(this, pSelectionPlayer, 5);
		else if (it->dwContext == 3)
			CreateTokens(GetGame(), pSelectionPlayer, RHINO_WARRIOR_A_TOKEN_NAME, RHINO_WARRIOR_A_TOKEN_ID, 1);
		else
		{
			std::vector<SelectionEntry> entries;
			for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
			{
				CPlayer* pPlayer = GetGame()->GetPlayer(ip);
				if (it->dwContext == 4 && pPlayer != pSelectionPlayer)
					continue;
				CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
				for (int i = 0; i < pBattlefield->GetSize(); ++i)
				{
					CCard* pCard = pBattlefield->GetAt(i);
					if (it->dwContext == 1 ? !(pCard->GetCardType().IsArtifact() || pCard->GetCardType().IsEnchantment())
						: !pCard->GetCardType().IsCreature())
						continue;
					SelectionEntry entry;
					entry.dwContext = (DWORD)pCard;
					entry.cpAssociatedCard = pCard;
					entry.strText.Format(it->dwContext == 1 ? _T("Destroy %s") : _T("Put a shield counter on %s"), pCard->GetCardName(TRUE));
					entries.push_back(entry);
				}
			}
			if (!entries.empty())
				m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pSelectionPlayer, it->dwContext == 1 ? 1 : 2);
		}
	}
}

//____________________________________________________________________________
//
CTopiaryStomperCard::CTopiaryStomperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Topiary Stomper"), CardType::Creature, CREATURE_TYPE2(Plant, Dinosaur), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When this creature enters, search your library for a basic land card, put it onto the battlefield tapped, then shuffle.
	AddEnterTrigger(this, &CTopiaryStomperCard::BeforeSearch);

	// This creature can't attack or block unless you control seven or more lands. (as Lovestruck Beast in ELD)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new FewerThanSevenLandsComparer),
			Power(+0), Life(+0), CreatureKeyword::CantAttack | CreatureKeyword::CantBlock));
	AddAbility(cpAbility.GetPointer());
}

bool CTopiaryStomperCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	return true;
}

//____________________________________________________________________________
//
CVenomConnoisseurCard::CVenomConnoisseurCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Venom Connoisseur"), CardType::Creature, CREATURE_TYPE2(Human, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_nTurn(-1)
	, m_nCount(0)
{
	// Alliance - Whenever another creature you control enters, this creature gains deathtouch until end of turn. If this is the
	// second time this ability has resolved this turn, all creatures you control gain deathtouch until end of turn.
	AddAllianceTrigger(this, &CVenomConnoisseurCard::BeforeDeathtouch);
}

bool CVenomConnoisseurCard::BeforeDeathtouch(CAbilityAction* pAction)
{
	if (GetGame()->GetGameTurnNumber() != m_nTurn)
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_nCount = 0;
	}
	++m_nCount;

	GainCardKeyword(this, CardKeyword::Deathtouch);
	if (m_nCount == 2)
	{
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
			GainCardKeyword(creatures.GetAt(i), CardKeyword::Deathtouch);
	}
	return true;
}

//____________________________________________________________________________
//
CVoiceoftheVerminCard::CVoiceoftheVerminCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Voice of the Vermin"), CardType::Creature, CREATURE_TYPE2(Human, Citizen), nID,
		_T("3") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// This creature enters with a shield counter on it.
	GetCounterContainer()->ScheduleCounter(SHIELD_COUNTER, 1, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// Whenever this creature attacks, target creature you control has base power and toughness 4/4 until end of turn.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CVoiceoftheVerminCard::BeforeBase, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CVoiceoftheVerminCard::BeforeBase(CAbilityAction* pAction)
{
	SetBasePowerToughness(pAction->GetAssociatedCard(), 4, 4, TRUE);
	return false;
}

//____________________________________________________________________________
//
CWorkshopWarchiefCard::CWorkshopWarchiefCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Workshop Warchief"), CardType::Creature, CREATURE_TYPE2(Rhino, Warrior), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(3))
	, m_Blitz(this)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, you gain 3 life.
	AddEnterTrigger(this, &CWorkshopWarchiefCard::BeforeGain);

	// When this creature dies, create a 4/4 green Rhino Warrior creature token.
	AddDiesTrigger(this, &CWorkshopWarchiefCard::BeforeRhino);

	// Blitz {4}{G}{G}
	m_Blitz.AddBlitz(_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT);
}

bool CWorkshopWarchiefCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	return true;
}

bool CWorkshopWarchiefCard::BeforeRhino(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), RHINO_WARRIOR_A_TOKEN_NAME, RHINO_WARRIOR_A_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CDevilishValetCard::CDevilishValetCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Devilish Valet"), CardType::Creature, CREATURE_TYPE2(Devil, Warrior), nID,
		_T("2") RED_MANA_TEXT, Power(1), Life(3))
{
	// Trample, haste
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Alliance - Whenever another creature you control enters, double this creature's power until end of turn.
	AddAllianceTrigger(this, &CDevilishValetCard::BeforeDouble);
}

bool CDevilishValetCard::BeforeDouble(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	int nPower = GET_INTEGER(GetPower());
	if (nPower > 0)
		PumpCreature(this, nPower, 0);
	return true;
}

//____________________________________________________________________________
//
CExhibitionMagicianCard::CExhibitionMagicianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Exhibition Magician"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(1))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CExhibitionMagicianCard::OnSelected))
{
	// When this creature enters, choose one - Create a 1/1 green and white Citizen creature token. / Create a Treasure token.
	AddEnterTrigger(this, &CExhibitionMagicianCard::BeforeChoose);
}

bool CExhibitionMagicianCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.strText = _T("Create a 1/1 green and white Citizen creature token");
	entries.push_back(entry);
	entry.dwContext = 2;
	entry.strText = _T("Create a Treasure token");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CExhibitionMagicianCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
			CreateTokens(GetGame(), pSelectionPlayer, CITIZEN_C_TOKEN_NAME, CITIZEN_C_TOKEN_ID, 1);
		else
			CreateTreasure(GetGame(), pSelectionPlayer, 1);
	}
}

//____________________________________________________________________________
//
CGoldhoundCard::CGoldhoundCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Goldhound"), CardType::_ArtifactCreature | CardType::Treasure, CREATURE_TYPE(Dog), nID,
		RED_MANA_TEXT, Power(1), Life(1))
{
	// First strike, menace
	GetCreatureKeyword()->AddFirstStrike(FALSE);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// {T}, Sacrifice this creature: Add one mana of any color. (as the Treasure token)
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < _countof(colors); ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, colors[i]));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CJaxistheTroublemakerCard::CJaxistheTroublemakerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jaxis, the Troublemaker"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warrior), nID,
		_T("3") RED_MANA_TEXT, Power(2), Life(3))
	, m_Blitz(this)
{
	// {R}, {T}, Discard a card: Create a token that's a copy of another target creature you control. It gains haste and "When
	// this token dies, draw a card." Sacrifice it at the beginning of the next end step. Activate only as a sorcery.
	// (as Kiki-Jiki: CCardCopyModifier and End Step Sacrifice Effect)
	// Partial: the token doesn't draw a card when it dies
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, RED_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	cpAbility->GetTargeting()->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJaxistheTroublemakerCard::BeforeCopy));
	AddAbility(cpAbility.GetPointer());

	// Blitz {1}{R}
	m_Blitz.AddBlitz(_T("1") RED_MANA_TEXT);
}

bool CJaxistheTroublemakerCard::BeforeCopy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CPlayer* pController = pAction->GetController();
	CCountedCardContainer created;
	CCardCopyModifier(GetGame(), this, NULL, NULL, &created).ApplyTo(pCard);

	CCountedCardContainer subjects;
	for (int i = 0; i < created.GetSize(); ++i)
	{
		CCard* pToken = created.GetAt(i);
		if (pToken->GetZoneId() != ZoneId::Battlefield)
			continue;
		PumpCreature(pToken, 0, 0, CreatureKeyword::Haste);
		subjects.AddCard(pToken, CardPlacement::Top);
	}
	if (subjects.GetSize() > 0)
		CContainerEffectModifier(GetGame(), _T("End Step Sacrifice Effect"), 61058, &subjects).ApplyTo(pController);
	return false;
}

//____________________________________________________________________________
//
CMayhemPatrolCard::CMayhemPatrolCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mayhem Patrol"), CardType::Creature, CREATURE_TYPE2(Devil, Warrior), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(2))
	, m_Blitz(this)
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever this creature attacks, target creature gets +1/+0 until end of turn.
	AddSelfAttackTargetTrigger(this, &CMayhemPatrolCard::BeforePump, Characteristic::Positive);

	// Blitz {1}{R}
	m_Blitz.AddBlitz(_T("1") RED_MANA_TEXT);
}

bool CMayhemPatrolCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 1, 0);
	return false;
}

//____________________________________________________________________________
//
CPlasmaJockeyCard::CPlasmaJockeyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Plasma Jockey"), CardType::Creature, CREATURE_TYPE2(Lizard, Warrior), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(1))
	, m_Blitz(this)
{
	// Whenever this creature attacks, target creature an opponent controls can't block this turn.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CPlasmaJockeyCard::BeforeCantBlock, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// Blitz {2}{R}
	m_Blitz.AddBlitz(_T("2") RED_MANA_TEXT);
}

bool CPlasmaJockeyCard::BeforeCantBlock(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 0, 0, CreatureKeyword::CantBlock);
	return false;
}

//____________________________________________________________________________
//
CProfessionalFaceBreakerCard::CProfessionalFaceBreakerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Professional Face-Breaker"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3))
	, m_nTurn(-1)
	, m_pNode(NULL)
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever one or more creatures you control deal combat damage to a player, create a Treasure token.
	// (as Stensia Masquerade; only the first damage of each combat damage step triggers, as Storm the Vault in RIX)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().SetToOpponentsOnly(TRUE);
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CProfessionalFaceBreakerCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CProfessionalFaceBreakerCard::BeforeTreasure));
	AddAbility(cpAbility.GetPointer());

	// Sacrifice a Treasure: Exile the top card of your library. You may play that card this turn.
	// Not implemented: the engine can't play exiled cards
}

bool CProfessionalFaceBreakerCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CPlayer* pToPlayer, Damage damage) const
{
	if (GetGame()->GetGameTurnNumber() == m_nTurn && GetGame()->GetCurrentNode() == m_pNode)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	m_pNode = GetGame()->GetCurrentNode();
	return true;
}

bool CProfessionalFaceBreakerCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CPugnaciousPugilistCard::CPugnaciousPugilistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pugnacious Pugilist"), CardType::Creature, CREATURE_TYPE2(Ogre, Warrior), nID,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
	, m_Blitz(this)
{
	// Whenever this creature attacks, create a tapped and attacking 1/1 red Devil creature token with "When this token dies, it
	// deals 1 damage to any target."
	// Partial: the token enters tapped but not attacking (a token can't enter attacking)
	AddSelfAttackTrigger(this, &CPugnaciousPugilistCard::BeforeDevil);

	// Blitz {3}{R}
	m_Blitz.AddBlitz(_T("3") RED_MANA_TEXT);
}

bool CPugnaciousPugilistCard::BeforeDevil(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), DEVIL_A_TOKEN_NAME, DEVIL_A_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CPyreSledgeArsonistCard::CPyreSledgeArsonistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Pyre-Sledge Arsonist"), CardType::Creature, CREATURE_TYPE2(Lizard, Shaman), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(2))
	, m_nTurn(-1)
	, m_nCount(0)
{
	// {1}, {T}: This creature deals X damage to any target, where X is the number of permanents you've sacrificed this turn.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"), NewCreatureOrPlaneswalkerComparer(), TRUE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPyreSledgeArsonistCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}

	// (the sacrifices of the turn are counted from any zone, as Brought Back in M20; the trigger never fires)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPyreSledgeArsonistCard::SetSacrificeContext));
	AddAbility(cpAbility.GetPointer());
}

bool CPyreSledgeArsonistCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Sacrifice)
		return false;
	if (GetGame()->GetGameTurnNumber() != m_nTurn)
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_nCount = 0;
	}
	++m_nCount;
	return false;
}

bool CPyreSledgeArsonistCard::BeforeDamage(CAbilityAction* pAction)
{
	int nX = (GetGame()->GetGameTurnNumber() == m_nTurn) ? m_nCount : 0;
	if (nX > 0)
		DealDamageToAnyTarget(this, pAction, nX);
	return false;
}

//____________________________________________________________________________
//
CRiveteersInitiateCard::CRiveteersInitiateCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Riveteers Initiate"), CardType::Creature, CREATURE_TYPE2(Lizard, Citizen), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// {1}{B/G}: This creature gains deathtouch until end of turn. (one ability for each color of the hybrid symbol)
	LPCTSTR costs[] = { _T("1") BLACK_MANA_TEXT, _T("1") GREEN_MANA_TEXT };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		cpAbility->SetAbilityText(_T("This creature gains deathtouch until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRiveteersInitiateCard::BeforeDeathtouch));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CRiveteersInitiateCard::BeforeDeathtouch(CAbilityAction* pAction)
{
	GainCardKeyword(this, CardKeyword::Deathtouch);
	return true;
}

//____________________________________________________________________________
//
CRiveteersRequisitionerCard::CRiveteersRequisitionerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Riveteers Requisitioner"), CardType::Creature, CREATURE_TYPE2(Lizard, Rogue), nID,
		_T("1") RED_MANA_TEXT, Power(3), Life(1))
	, m_Blitz(this)
{
	// When this creature dies, create a Treasure token.
	AddDiesTrigger(this, &CRiveteersRequisitionerCard::BeforeTreasure);

	// Blitz {2}{R}
	m_Blitz.AddBlitz(_T("2") RED_MANA_TEXT);
}

bool CRiveteersRequisitionerCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSizzlingSoloistCard::CSizzlingSoloistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sizzling Soloist"), CardType::Creature, CREATURE_TYPE2(Human, Citizen), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(2))
{
	// Alliance - Whenever another creature you control enters, target creature an opponent controls can't block this turn. If
	// this is the second time this ability has resolved this turn, that creature attacks during its controller's next combat
	// phase if able. (as Elegant Entourage)
	// Partial: the creature isn't forced to attack
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSizzlingSoloistCard::BeforeCantBlock));
	AddAbility(cpAbility.GetPointer());
}

bool CSizzlingSoloistCard::BeforeCantBlock(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 0, 0, CreatureKeyword::CantBlock);
	return false;
}

//____________________________________________________________________________
//
CWittyRoastmasterCard::CWittyRoastmasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Witty Roastmaster"), CardType::Creature, CREATURE_TYPE2(Devil, Citizen), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(2))
{
	// Alliance - Whenever another creature you control enters, this creature deals 1 damage to each opponent.
	AddAllianceTrigger(this, &CWittyRoastmasterCard::BeforeDamage);
}

bool CWittyRoastmasterCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CWreckingCrewCard::CWreckingCrewCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wrecking Crew"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("4") RED_MANA_TEXT, Power(4), Life(5))
{
	// Reach, trample
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);
}

//____________________________________________________________________________
//
CBodyLaundererCard::CBodyLaundererCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Body Launderer"), CardType::Creature, CREATURE_TYPE2(Ogre, Rogue), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Whenever another nontoken creature you control dies, this creature connives.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddNegateComparer(new CardTypeComparer(CardType::Token, false));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBodyLaundererCard::BeforeConnive));
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature dies, return another target non-Rogue creature card with equal or lesser power from your graveyard to
	// the battlefield.
	// Partial: the power is checked at resolution
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CBodyLaundererCard::BeforeReturn, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new CreatureTypeComparer(CREATURE_TYPE(Rogue), false));
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CBodyLaundererCard::BeforeConnive(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		Connive(this, pAction->GetController());
	return true;
}

bool CBodyLaundererCard::BeforeReturn(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Graveyard)
		return false;
	if (GET_INTEGER(pCreature->GetPower()) > GET_INTEGER(GetLastKnownPower()))
		return false;
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCreature);
	return false;
}

//____________________________________________________________________________
//
CCorruptCourtOfficialCard::CCorruptCourtOfficialCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Corrupt Court Official"), CardType::Creature, CREATURE_TYPE2(Human, Advisor), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, target opponent discards a card.
	AddEnterTargetPlayerTrigger(this, &CCorruptCourtOfficialCard::BeforeDiscard, Characteristic::Negative);
}

bool CCorruptCourtOfficialCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer && pPlayer != pAction->GetController())
		DiscardCards(GetGame(), pPlayer, 1);
	return false;
}

//____________________________________________________________________________
//
CCrookedCustodianCard::CCrookedCustodianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Crooked Custodian"), CardType::Creature, CREATURE_TYPE2(Ogre, Rogue), nID,
		_T("1") BLACK_MANA_TEXT, Power(3), Life(2))
{
	// This creature enters tapped.
	SetIntoPlayTapped();
}

//____________________________________________________________________________
//
CCutthroatContenderCard::CCutthroatContenderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cutthroat Contender"), CardType::Creature, CREATURE_TYPE2(Vampire, Warrior), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// Pay 1 life: This creature gets +1/+0 until end of turn. Activate only once each turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddPayLifeDeltaCost(Life(-1));
	cpAbility->SetMaxTurnUsageCount(1);
	cpAbility->SetAbilityText(_T("This creature gets +1/+0 until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCutthroatContenderCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CCutthroatContenderCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 0);
	return true;
}

//____________________________________________________________________________
//
CDuskManglerCard::CDuskManglerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dusk Mangler"), CardType::Creature, CREATURE_TYPE(Horror), nID,
		_T("5") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(4))
{
	// As an additional cost to cast this spell, sacrifice a creature, discard a card, or pay 4 life.
	// (one version of the spell for each cost, as Daring Buccaneer in RIX)
	GetSpells().GetAt(0)->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
	{
		counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(),
			_T("5") BLACK_MANA_TEXT BLACK_MANA_TEXT, TRUE));
		cpSpell->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
		cpSpell->SetMainSpell(FALSE);
		AddSpell(cpSpell.GetPointer());
	}
	{
		counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(),
			_T("5") BLACK_MANA_TEXT BLACK_MANA_TEXT, TRUE));
		cpSpell->AddPayLifeDeltaCost(Life(-4));
		cpSpell->SetMainSpell(FALSE);
		AddSpell(cpSpell.GetPointer());
	}

	// When this creature enters, each opponent sacrifices a creature of their choice, discards a card, and loses 4 life.
	AddEnterTrigger(this, &CDuskManglerCard::BeforeTorment);
}

bool CDuskManglerCard::BeforeTorment(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent == pController)
			continue;
		ChooseAndMove(GetGame(), pOpponent, ZoneId::Battlefield, 1, 1, CCardFilter::GetFilter(_T("creatures")), ZoneId::Graveyard, MoveType::Sacrifice);
		DiscardCards(GetGame(), pOpponent, 1);
		LoseLife(this, pOpponent, 4);
	}
	return true;
}

//____________________________________________________________________________
//
#define ROGUE_A_TOKEN_NAME		_T("Rogue (A)")
#define ROGUE_A_TOKEN_ID		55249

CGirderGoonsCard::CGirderGoonsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Girder Goons"), CardType::Creature, CREATURE_TYPE2(Ogre, Warrior), nID,
		_T("4") BLACK_MANA_TEXT, Power(4), Life(4))
	, m_Blitz(this)
{
	// When this creature dies, create a tapped 2/2 black Rogue creature token.
	AddDiesTrigger(this, &CGirderGoonsCard::BeforeRogue);

	// Blitz {3}{B}
	m_Blitz.AddBlitz(_T("3") BLACK_MANA_TEXT);
}

bool CGirderGoonsCard::BeforeRogue(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), ROGUE_A_TOKEN_NAME, ROGUE_A_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CMaestrosInitiateCard::CMaestrosInitiateCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Maestros Initiate"), CardType::Creature, CREATURE_TYPE2(Human, Citizen), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(1))
	, m_SelfFilter(_T("Maestros Initiate"), _T("Maestros Initiate"), new SpecificCardComparer(this))
{
	// {4}{U/R}, Exile this card from your graveyard: Draw two cards, then discard a card.
	// (one ability for each color of the hybrid symbol; the exile cost as Bone Dragon in M19)
	LPCTSTR costs[] = { _T("4") BLUE_MANA_TEXT, _T("4") RED_MANA_TEXT };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		cpAbility->SetPlayableFrom(ZoneId::Graveyard);
		cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_SelfFilter);
		cpAbility->SetAbilityText(_T("Draw two cards, then discard a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMaestrosInitiateCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CMaestrosInitiateCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	DiscardCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CMidnightAssassinCard::CMidnightAssassinCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Midnight Assassin"), CardType::Creature, CREATURE_TYPE2(Vampire, Assassin), nID,
		_T("2") BLACK_MANA_TEXT, Power(1), Life(2))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);
}

//____________________________________________________________________________
//
CNightClubberCard::CNightClubberCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Night Clubber"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(2))
	, m_Blitz(this)
{
	// When this creature enters, creatures your opponents control get -1/-1 until end of turn.
	AddEnterTrigger(this, &CNightClubberCard::BeforeShrink);

	// Blitz {2}{B}
	m_Blitz.AddBlitz(_T("2") BLACK_MANA_TEXT);
}

bool CNightClubberCard::BeforeShrink(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pOpponent = GetGame()->GetPlayer(ip);
		if (pOpponent == pController)
			continue;
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), pOpponent, TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
			PumpCreature(creatures.GetAt(i), -1, -1);
	}
	return true;
}

//____________________________________________________________________________
//
CRaffinesSilencerCard::CRaffinesSilencerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Raffine's Silencer"), CardType::Creature, CREATURE_TYPE2(Human, Assassin), nID,
		_T("2") BLACK_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, it connives.
	AddEnterTrigger(this, &CRaffinesSilencerCard::BeforeConnive);

	// When this creature dies, target creature an opponent controls gets -X/-X until end of turn, where X is this creature's
	// power.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CRaffinesSilencerCard::BeforeShrink, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CRaffinesSilencerCard::BeforeConnive(CAbilityAction* pAction)
{
	Connive(this, pAction->GetController());
	return true;
}

bool CRaffinesSilencerCard::BeforeShrink(CAbilityAction* pAction)
{
	int nX = GET_INTEGER(GetLastKnownPower());
	if (nX > 0)
		PumpCreature(pAction->GetAssociatedCard(), -nX, -nX);
	return false;
}

//____________________________________________________________________________
//
CRevelRuinerCard::CRevelRuinerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Revel Ruiner"), CardType::Creature, CREATURE_TYPE2(Octopus, Rogue), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(1))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// When this creature enters, it connives.
	AddEnterTrigger(this, &CRevelRuinerCard::BeforeConnive);
}

bool CRevelRuinerCard::BeforeConnive(CAbilityAction* pAction)
{
	Connive(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSanguineSpyCard::CSanguineSpyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sanguine Spy"), CardType::Creature, CREATURE_TYPE2(Vampire, Rogue), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"), new AnyCreatureComparer)
{
	m_OtherCreatureFilter.AddNegateComparer(new SpecificCardComparer(this));

	// Menace, lifelink
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);

	// {1}, Sacrifice another creature: Surveil 1.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherCreatureFilter);
	cpAbility->SetAbilityText(_T("Surveil 1. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSanguineSpyCard::BeforeSurveil));
	AddAbility(cpAbility.GetPointer());

	// At the beginning of your end step, if there are five or more mana values among cards in your graveyard, you may pay 2
	// life. If you do, draw a card.
	AddStepTrigger(this, NodeId::EndStep, true, &CSanguineSpyCard::SetEndStepContext, &CSanguineSpyCard::BeforeDraw);
}

bool CSanguineSpyCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

bool CSanguineSpyCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (!GetController())
		return false;
	std::set<int> values;
	CZone* pGraveyard = GetController()->GetZoneById(ZoneId::Graveyard);
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		values.insert((int)pGraveyard->GetAt(i)->GetConvertedManaCost());
	return values.size() >= 5;
}

bool CSanguineSpyCard::BeforeDraw(CAbilityAction* pAction)
{
	LoseLife(this, pAction->GetController(), 2);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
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

CShadowofMortalityCard::CShadowofMortalityCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shadow of Mortality"), CardType::Creature, CREATURE_TYPE(Avatar), nID,
		_T("13") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(7), Life(7))
{
	// If your life total is less than your starting life total, this spell costs {X} less to cast, where X is the difference.
	// (as the reductions of ELD)
	AddCountReductionSpells(this, m_Reductions, 13, BLACK_MANA_TEXT BLACK_MANA_TEXT, 1, &CountLifeBelowStarting);
}

//____________________________________________________________________________
//
CShakedownHeavyCard::CShakedownHeavyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shakedown Heavy"), CardType::Creature, CREATURE_TYPE2(Ogre, Warrior), nID,
		_T("2") BLACK_MANA_TEXT, Power(6), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CShakedownHeavyCard::OnSelected))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever this creature attacks, defending player may have you draw a card. If they do, untap this creature and remove it
	// from combat. (the defending player is the first opponent)
	AddSelfAttackTrigger(this, &CShakedownHeavyCard::BeforeOffer);
}

bool CShakedownHeavyCard::BeforeOffer(CAbilityAction* pAction)
{
	CPlayer* pOpponent = GetFirstOpponent(GetGame(), pAction->GetController());
	if (!pOpponent)
		return true;

	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.strText.Format(_T("%s draws a card and %s is removed from combat"), pAction->GetController()->GetPlayerName(), GetCardName(TRUE));
	entries.push_back(entry);
	entry.dwContext = 2;
	entry.strText = _T("Don't let them draw");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pOpponent, (DWORD)pAction->GetController());
	return true;
}

void CShakedownHeavyCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || it->dwContext != 1)
			continue;
		DrawCards(GetGame(), (CPlayer*)dwContext1, 1);
		if (GetZoneId() == ZoneId::Battlefield)
		{
			CCardOrientationModifier(FALSE).ApplyTo(this);
			RemoveFromCombat(FALSE);
		}
	}
}

//____________________________________________________________________________
//
CTavernSwindlerCard::CTavernSwindlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tavern Swindler"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// {T}, Pay 3 life: Flip a coin. If you win the flip, you gain 6 life.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->AddPayLifeDeltaCost(Life(-3));
	cpAbility->SetAbilityText(_T("Flip a coin. If you win the flip, you gain 6 life. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTavernSwindlerCard::BeforeFlip));
	AddAbility(cpAbility.GetPointer());
}

bool CTavernSwindlerCard::BeforeFlip(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (pController->GetRand() % 2 == 0)
		GainLife(this, pController, 6);
	return true;
}

//____________________________________________________________________________
//
CTenaciousUnderdogCard::CTenaciousUnderdogCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tenacious Underdog"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") BLACK_MANA_TEXT, Power(3), Life(2))
	, m_Blitz(this)
{
	// Blitz-{2}{B}{B}, Pay 2 life.
	m_Blitz.AddBlitz(_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT);
	GetSpells().GetAt(1)->AddPayLifeDeltaCost(Life(-2));

	// You may cast this card from your graveyard using its blitz ability. (a second blitz spell, as Oathsworn Vampire in RIX)
	CSpell* pGraveyard = m_Blitz.AddBlitzSpell(_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT);
	pGraveyard->AddPayLifeDeltaCost(Life(-2));
	pGraveyard->SetGraveyardOnly();
}

//____________________________________________________________________________
//
CVampireScrivenerCard::CVampireScrivenerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Vampire Scrivener"), CardType::Creature, CREATURE_TYPE2(Vampire, Warlock), nID,
		_T("4") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Whenever you gain life during your turn, put a +1/+1 counter on this creature.
	// Whenever you lose life during your turn, put a +1/+1 counter on this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenPlayerLifeChanged > TriggeredAbility;

	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this,
			i == 0 ? &CVampireScrivenerCard::SetGainContext : &CVampireScrivenerCard::SetLoseContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVampireScrivenerCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CVampireScrivenerCard::SetGainContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer,
	Life nFromLife, Life nToLife) const
{
	return nToLife > nFromLife && GetGame()->GetActivePlayer() == GetController();
}

bool CVampireScrivenerCard::SetLoseContext(CTriggeredAbility<>::TriggerContextType& triggerContext, const CPlayer* pPlayer,
	Life nFromLife, Life nToLife) const
{
	return nToLife < nFromLife && GetGame()->GetActivePlayer() == GetController();
}

bool CVampireScrivenerCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CAllSeeingArbiterCard::CAllSeeingArbiterCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("All-Seeing Arbiter"), CardType::Creature, CREATURE_TYPE(Avatar), nID,
		_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(4))
{
	// Whenever this creature enters or attacks, draw two cards, then discard a card.
	AddEnterTrigger(this, &CAllSeeingArbiterCard::BeforeLoot);
	AddSelfAttackTrigger(this, &CAllSeeingArbiterCard::BeforeLoot);

	// Whenever you discard a card, target creature an opponent controls gets -X/-0 until your next turn, where X is the number of
	// different mana values among cards in your graveyard. (as Fell Specter in M19)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardDiscarded > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAllSeeingArbiterCard::BeforeShrink));
	AddAbility(cpAbility.GetPointer());
}

bool CAllSeeingArbiterCard::BeforeLoot(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	DiscardCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CAllSeeingArbiterCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nX = CountGraveyardManaValues(pAction->GetController());
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nX > 0)
		ApplyCreatureUntilYourNextTurn(pCard, new CPowerModifier(Power(-nX), FALSE), pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CBackstreetBruiserCard::CBackstreetBruiserCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Backstreet Bruiser"), CardType::Creature, CREATURE_TYPE2(Octopus, Rogue), nID,
		_T("1") BLUE_MANA_TEXT, Power(3), Life(3))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// As long as there are two or more counters among creatures you control, this creature can attack as though it didn't have
	// defender. (as Assault Formation in RNA: DefenderMayAttack)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new TwoCountersAmongCreaturesComparer),
			Power(+0), Life(+0), CreatureKeyword::DefenderMayAttack));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CBrokersVeteranCard::CBrokersVeteranCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Brokers Veteran"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// When this creature dies, put a shield counter on target creature you control.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CBrokersVeteranCard::BeforeShield, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CBrokersVeteranCard::BeforeShield(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(SHIELD_COUNTER, +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CEchoInspectorCard::CEchoInspectorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Echo Inspector"), CardType::Creature, CREATURE_TYPE2(Bird, Rogue), nID,
		_T("3") BLUE_MANA_TEXT, Power(2), Life(3))
{
	// When this creature enters, it connives.
	AddEnterTrigger(this, &CEchoInspectorCard::BeforeConnive);
}

bool CEchoInspectorCard::BeforeConnive(CAbilityAction* pAction)
{
	Connive(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CExpendableLackeyCard::CExpendableLackeyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Expendable Lackey"), CardType::Creature, CREATURE_TYPE2(Human, Citizen), nID,
		BLUE_MANA_TEXT, Power(1), Life(1))
	, m_SelfFilter(_T("Expendable Lackey"), _T("Expendable Lackey"), new SpecificCardComparer(this))
{
	// {1}{U}, Exile this card from your graveyard: Create a 1/1 blue Fish creature token with "This token can't be blocked."
	// Activate only as a sorcery. (the exile cost as Bone Dragon in M19)
	counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this, _T("1") BLUE_MANA_TEXT,
			FISH_A_TOKEN_NAME, FISH_A_TOKEN_ID, 1));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_SelfFilter);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CFaerieVandalCard::CFaerieVandalCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Faerie Vandal"), CardType::Creature, CREATURE_TYPE2(Faerie, Rogue), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(2))
	, m_nTurn(-1)
	, m_nDraws(0)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Whenever you draw your second card each turn, put a +1/+1 counter on this creature. (as the cards of ELD)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFaerieVandalCard::SetDrawContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFaerieVandalCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CFaerieVandalCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
	CPlayer* pByPlayer) const
{
	return IsSecondDrawThisTurn(GetGame(), m_nTurn, m_nDraws);
}

bool CFaerieVandalCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CHypnoticGrifterCard::CHypnoticGrifterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hypnotic Grifter"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		BLUE_MANA_TEXT, Power(1), Life(2))
{
	// {3}: This creature connives.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3")));
	cpAbility->SetAbilityText(_T("This creature connives. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHypnoticGrifterCard::BeforeConnive));
	AddAbility(cpAbility.GetPointer());
}

bool CHypnoticGrifterCard::BeforeConnive(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		Connive(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CLedgerShredderCard::CLedgerShredderCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Ledger Shredder"), CardType::Creature, CREATURE_TYPE2(Bird, Advisor), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// Whenever a player casts their second spell each turn, this creature connives.
	// (the spells of the turn are counted by the core before the cast event: GetTurnCastedSpellCount)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CLedgerShredderCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLedgerShredderCard::BeforeConnive));
	AddAbility(cpAbility.GetPointer());
}

bool CLedgerShredderCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return pCard && pCard->GetController() && pCard->GetController()->GetTurnCastedSpellCount() == 2;
}

bool CLedgerShredderCard::BeforeConnive(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		Connive(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CObscuraInitiateCard::CObscuraInitiateCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Obscura Initiate"), CardType::Creature, CREATURE_TYPE2(Bird, Citizen), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// {1}{W/B}: This creature gains lifelink until end of turn. (one ability for each color of the hybrid symbol)
	LPCTSTR costs[] = { _T("1") WHITE_MANA_TEXT, _T("1") BLACK_MANA_TEXT };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		cpAbility->SetAbilityText(_T("This creature gains lifelink until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CObscuraInitiateCard::BeforeLifelink));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CObscuraInitiateCard::BeforeLifelink(CAbilityAction* pAction)
{
	GainCardKeyword(this, CardKeyword::Lifelink);
	return true;
}

//____________________________________________________________________________
//
CPsionicSnoopCard::CPsionicSnoopCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Psionic Snoop"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("2") BLUE_MANA_TEXT, Power(0), Life(3))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, it connives.
	AddEnterTrigger(this, &CPsionicSnoopCard::BeforeConnive);
}

bool CPsionicSnoopCard::BeforeConnive(CAbilityAction* pAction)
{
	Connive(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CPsychicPickpocketCard::CPsychicPickpocketCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Psychic Pickpocket"), CardType::Creature, CREATURE_TYPE2(Octopus, Rogue), nID,
		_T("4") BLUE_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, it connives. When it connives this way, return up to one target nonland permanent to its
	// owner's hand.
	// Partial: the target is chosen when the enter trigger triggers, before conniving
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CPsychicPickpocketCard::BeforeConnive, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->SetSubjectCount(0, 1);
}

bool CPsychicPickpocketCard::BeforeConnive(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		Connive(this, pAction->GetController());

	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CReservoirKrakenCard::CReservoirKrakenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Reservoir Kraken"), CardType::Creature, CREATURE_TYPE(Kraken), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(6), Life(6))
	, m_Ward(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CReservoirKrakenCard::OnSelected))
{
	// Trample, ward {2}
	GetCreatureKeyword()->AddTrample(FALSE);
	m_Ward.SetManaCost(_T("2"));

	// At the beginning of each combat, if this creature is untapped, any opponent may tap an untapped creature they control. If
	// they do, tap this creature and create a 1/1 blue Fish creature token with "This token can't be blocked."
	// (the opponent who taps the creature creates the Fish; in a two-player game, the opponent)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::BeginningOfCombatStep));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CReservoirKrakenCard::SetCombatContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CReservoirKrakenCard::BeforeOffer));
	AddAbility(cpAbility.GetPointer());
}

bool CReservoirKrakenCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return !GetOrientation()->IsTapped();
}

bool CReservoirKrakenCard::BeforeOffer(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield || GetOrientation()->IsTapped())
		return true;

	CPlayer* pOpponent = GetFirstOpponent(GetGame(), pAction->GetController());
	if (!pOpponent)
		return true;

	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 0;
	entry.strText = _T("Don't tap a creature");
	entries.push_back(entry);

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pOpponent, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCreature = creatures.GetAt(i);
		if (pCreature->GetOrientation()->IsTapped())
			continue;
		SelectionEntry creatureEntry;
		creatureEntry.dwContext = (DWORD)pCreature;
		creatureEntry.cpAssociatedCard = pCreature;
		creatureEntry.strText.Format(_T("Tap %s: tap %s and create a Fish"), pCreature->GetCardName(TRUE), GetCardName(TRUE));
		entries.push_back(creatureEntry);
	}
	if (entries.size() > 1)
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pOpponent);
	return true;
}

void CReservoirKrakenCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || it->dwContext == 0)
			continue;
		CCard* pCreature = (CCard*)it->dwContext;
		if (pCreature->GetZoneId() != ZoneId::Battlefield || pCreature->GetOrientation()->IsTapped())
			continue;
		CCardOrientationModifier(TRUE).ApplyTo(pCreature);
		if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsTapped())
			CCardOrientationModifier(TRUE).ApplyTo(this);
		CreateTokens(GetGame(), pSelectionPlayer, FISH_A_TOKEN_NAME, FISH_A_TOKEN_ID, 1);
	}
}

//____________________________________________________________________________
//
CSewerCrocodileCard::CSewerCrocodileCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sewer Crocodile"), CardType::Creature, CREATURE_TYPE(Crocodile), nID,
		_T("5") BLUE_MANA_TEXT, Power(4), Life(6))
{
	// {3}{U}: This creature can't be blocked this turn. This ability costs {3} less to activate if there are five or more mana
	// values among cards in your graveyard. (a cheaper version with AddPlayableIf, as Ghalta)
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, i == 0 ? _T("3") BLUE_MANA_TEXT : BLUE_MANA_TEXT));
		cpAbility->SetAbilityText(_T("This creature can't be blocked this turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSewerCrocodileCard::BeforeUnblockable));
		AddAbility(cpAbility.GetPointer());
		AddPlayableIf(this, cpAbility.GetPointer(), i == 0 ? &CSewerCrocodileCard::CantReduce : &CSewerCrocodileCard::CanReduce);
	}
}

BOOL CSewerCrocodileCard::CanReduce(BOOL bIncludeTricks)
{
	return CountGraveyardManaValues(GetController()) >= 5;
}

BOOL CSewerCrocodileCard::CantReduce(BOOL bIncludeTricks)
{
	return !CanReduce(bIncludeTricks);
}

bool CSewerCrocodileCard::BeforeUnblockable(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCreatureKeyword()->AddUnblockable(TRUE);
	return true;
}

//____________________________________________________________________________
//
CWingshieldAgentCard::CWingshieldAgentCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wingshield Agent"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(3))
{
	// This creature enters with a shield counter on it.
	GetCounterContainer()->ScheduleCounter(SHIELD_COUNTER, 1, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// Whenever this creature attacks, up to one other target creature gains flying until end of turn.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CWingshieldAgentCard::BeforeFlying, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	pTargeting->SetSubjectCount(0, 1);
}

bool CWingshieldAgentCard::BeforeFlying(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 0, 0, CreatureKeyword::Flying);
	return false;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CAvenHeartstabberCard::CAvenHeartstabberCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Aven Heartstabber"), CardType::Creature, CREATURE_TYPE2(Bird, Assassin), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(1), Life(1))
{
	// As long as there are five or more mana values among cards in your graveyard, this creature gets +2/+2 and has deathtouch.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new FiveManaValuesComparer),
			Power(+2), Life(+2), CreatureKeyword::Null));
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Deathtouch);
	AddAbility(cpAbility.GetPointer());

	// When this creature dies, mill two cards, then draw a card.
	AddDiesTrigger(this, &CAvenHeartstabberCard::BeforeMill);
}

bool CAvenHeartstabberCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 2);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBlackMarketTycoonCard::CBlackMarketTycoonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Black Market Tycoon"), CardType::Creature, CREATURE_TYPE2(Cat, Rogue), nID,
		RED_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(2))
{
	// At the beginning of your upkeep, this creature deals 2 damage to you for each Treasure you control.
	AddStepTrigger<CBlackMarketTycoonCard>(this, NodeId::UpkeepStep, false, NULL, &CBlackMarketTycoonCard::BeforeDamage);

	// {T}: Create a Treasure token.
	counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this, _T(""),
			TREASURE_TOKEN_NAME, TREASURE_TOKEN_ID, 1));
	cpAbility->AddTapCost();
	AddAbility(cpAbility.GetPointer());
}

bool CBlackMarketTycoonCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nTreasures = CCardFilter::GetFilter(_T("Treasures"))->CountIncluded(
		pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	if (nTreasures > 0)
		DealDamageToPlayer(this, pController, 2 * nTreasures);
	return true;
}

//____________________________________________________________________________
//
CBodyDropperCard::CBodyDropperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Body Dropper"), CardType::Creature, CREATURE_TYPE2(Devil, Warrior), nID,
		BLACK_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"), new AnyCreatureComparer)
{
	m_OtherCreatureFilter.AddNegateComparer(new SpecificCardComparer(this));

	// Whenever you sacrifice another creature, put a +1/+1 counter on this creature.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBodyDropperCard::SetSacrificeContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBodyDropperCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// {B}{R}, Sacrifice another creature: This creature gains menace until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, BLACK_MANA_TEXT RED_MANA_TEXT));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherCreatureFilter);
	cpAbility->SetAbilityText(_T("This creature gains menace until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBodyDropperCard::BeforeMenace));
	AddAbility(cpAbility.GetPointer());
}

bool CBodyDropperCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Sacrifice && pCard != this;
}

bool CBodyDropperCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

bool CBodyDropperCard::BeforeMenace(CAbilityAction* pAction)
{
	PumpCreature(this, 0, 0, CreatureKeyword::CantBeBlockedBy1);
	return true;
}

//____________________________________________________________________________
//
CBrazenUpstartCard::CBrazenUpstartCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Brazen Upstart"), CardType::Creature, CREATURE_TYPE2(Elf, Shaman), nID,
		RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(2))
	, m_CreatureCardFilter(_T("a creature card"), _T("creature cards"), new AnyCreatureComparer)
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When this creature dies, look at the top five cards of your library. You may reveal a creature card from among them and put
	// it into your hand. Put the rest on the bottom of your library in a random order. (the rest in any order)
	AddDiesTrigger(this, &CBrazenUpstartCard::BeforeLook);
}

bool CBrazenUpstartCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 5, 0, 1, &m_CreatureCardFilter);
	return true;
}

//____________________________________________________________________________
//
CCelestialRegulatorCard::CCelestialRegulatorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Celestial Regulator"), CardType::Creature, CREATURE_TYPE2(Angel, Advisor), nID,
		_T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(3))
{
	// When this creature enters, choose target creature you don't control and tap it. If you control a creature with a counter
	// on it, the chosen creature doesn't untap during its controller's next untap step.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CCelestialRegulatorCard::BeforeTap, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CCelestialRegulatorCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	bool bCounter = false;
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize() && !bCounter; ++i)
		creatures.GetAt(i)->GetCounterContainer()->ForEachCounter([&bCounter](Counter* pCounter)
		{
			if (pCounter->GetCount() > 0)
				bCounter = true;
		});

	if (bCounter)
		TapAndSkipUntap(pCard);
	else
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CChromeCatCard::CChromeCatCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Chrome Cat"), CardType::_ArtifactCreature, CREATURE_TYPE(Cat), nID,
		_T("3"), Power(3), Life(2))
{
	// When this creature enters, scry 1.
	AddEnterTrigger(this, &CChromeCatCard::BeforeScry);
}

bool CChromeCatCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CCivilServantCard::CCivilServantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Civil Servant"), CardType::Creature, CREATURE_TYPE2(Cat, Citizen), nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CCivilServantCard::OnSelected))
{
	// Whenever this creature attacks, you may tap another untapped Citizen you control. If you do, this creature gets +1/+0 and
	// gains lifelink until end of turn.
	AddSelfAttackTrigger(this, &CCivilServantCard::BeforeTap);
}

bool CCivilServantCard::BeforeTap(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCard = creatures.GetAt(i);
		if (pCard == this || pCard->GetOrientation()->IsTapped() || !CreatureTypeComparer(CREATURE_TYPE(Citizen), false)(pCard))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Tap %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, NULL, pAction->GetController());
	return true;
}

void CCivilServantCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Battlefield || pCard->GetOrientation()->IsTapped())
			continue;
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
		if (GetZoneId() == ZoneId::Battlefield)
		{
			PumpCreature(this, 1, 0);
			GainCardKeyword(this, CardKeyword::Lifelink);
		}
	}
}

//____________________________________________________________________________
//
CCormelaGlamourThiefCard::CCormelaGlamourThiefCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cormela, Glamour Thief"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Vampire, Rogue), nID,
		_T("1") BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT, Power(2), Life(4))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// {1}, {T}: Add {U}{B}{R}. Spend this mana only to cast instant and/or sorcery spells.
	// Partial: the mana has no restriction
	counted_ptr<CManaProductionAbility> cpMana(
		::CreateObject<CManaProductionAbility>(this, _T("1"), AbilityType::Activated, BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT));
	cpMana->AddTapCost();
	AddAbility(cpMana.GetPointer());

	// When Cormela dies, return up to one target instant or sorcery card from your graveyard to your hand.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CCormelaGlamourThiefCard::BeforeReturn, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CCormelaGlamourThiefCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CCorpseAppraiserCard::CCorpseAppraiserCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Corpse Appraiser"), CardType::Creature, CREATURE_TYPE2(Vampire, Rogue), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, exile up to one target creature card from a graveyard. If a card is put into exile this way,
	// look at the top three cards of your library, then put one of those cards into your hand and the rest into your graveyard.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CCorpseAppraiserCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetSubjectCount(0, 1);
}

bool CCorpseAppraiserCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Exile)
		return false;

	// (as Ral, Izzet Viceroy in GRN)
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 3, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(1), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::PrimaryPlayer, CCardFilter::GetFilter(_T("cards")),
		ZoneId::Hand, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.SetReorderInformation(true, ZoneId::Graveyard, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
	pModifier.ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CCrewCaptainCard::CCrewCaptainCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Crew Captain"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(2))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// This creature has indestructible as long as it entered this turn. (indestructible until end of turn when it enters,
	// without the stack)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetSkipStack(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCrewCaptainCard::SetEnterContext));
	AddAbility(cpAbility.GetPointer());
}

bool CCrewCaptainCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	GainCardKeyword(const_cast<CCrewCaptainCard*>(this), CardKeyword::Indestructible);
	return false;
}

//____________________________________________________________________________
//
CDarlingoftheMassesCard::CDarlingoftheMassesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Darling of the Masses"), CardType::Creature, CREATURE_TYPE2(Elf, Citizen), nID,
		_T("2") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(4))
{
	// Other Citizens you control get +1/+0.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Citizen), false), new NegateCardComparer(new SpecificCardComparer(this))),
			Power(+1), Life(+0), CreatureKeyword::Null));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());

	// Whenever this creature attacks, create a 1/1 green and white Citizen creature token.
	AddSelfAttackTrigger(this, &CDarlingoftheMassesCard::BeforeCitizen);
}

bool CDarlingoftheMassesCard::BeforeCitizen(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), CITIZEN_C_TOKEN_NAME, CITIZEN_C_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CDisciplinedDuelistCard::CDisciplinedDuelistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Disciplined Duelist"), CardType::Creature, CREATURE_TYPE2(Human, Citizen), nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(1))
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// This creature enters with a shield counter on it.
	GetCounterContainer()->ScheduleCounter(SHIELD_COUNTER, 1, true, ZoneId::_AllZones, ZoneId::Battlefield, true);
}

//____________________________________________________________________________
//
CFleetfootDancerCard::CFleetfootDancerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fleetfoot Dancer"), CardType::Creature, CREATURE_TYPE2(Elf, Druid), nID,
		_T("1") RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
{
	// Trample, lifelink, haste
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
}

//____________________________________________________________________________
//
CForgeBossCard::CForgeBossCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Forge Boss"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") BLACK_MANA_TEXT RED_MANA_TEXT, Power(3), Life(4))
	, m_nTurn(-1)
{
	// Whenever you sacrifice one or more other creatures, this creature deals 2 damage to each opponent. This ability triggers
	// only once each turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CForgeBossCard::SetSacrificeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CForgeBossCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CForgeBossCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Sacrifice || pCard == this || GetGame()->GetGameTurnNumber() == m_nTurn)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CForgeBossCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CGlamorousOutlawCard::CGlamorousOutlawCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Glamorous Outlaw"), CardType::Creature, CREATURE_TYPE2(Vampire, Rogue), nID,
		_T("3") BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT, Power(4), Life(5))
{
	// When this creature enters, it deals 2 damage to each opponent and you scry 2.
	AddEnterTrigger(this, &CGlamorousOutlawCard::BeforeDamage);

	// {2}, Exile this card from your hand: Target land gains "{T}: Add {U}, {B}, or {R}" until this card is cast from exile.
	// You may cast this card for as long as it remains exiled.
	// Not implemented: the engine can't cast cards from exile
}

bool CGlamorousOutlawCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 2);
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CHaloScarabCard::CHaloScarabCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Halo Scarab"), CardType::_ArtifactCreature, CREATURE_TYPE(Insect), nID,
		_T("2"), Power(2), Life(1))
	, m_SelfFilter(_T("Halo Scarab"), _T("Halo Scarab"), new SpecificCardComparer(this))
{
	// {2}, Exile this card from your graveyard: Create a Treasure token. (the exile cost as Bone Dragon in M19)
	counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this, _T("2"),
			TREASURE_TOKEN_NAME, TREASURE_TOKEN_ID, 1));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_SelfFilter);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CJetmirNexusofRevelsCard::CJetmirNexusofRevelsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jetmir, Nexus of Revels"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Cat, Demon), nID,
		_T("1") RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(5), Life(4))
{
	// Creatures you control get +1/+0 and have vigilance as long as you control three or more creatures.
	// Creatures you control also get +1/+0 and have trample as long as you control six or more creatures.
	// Creatures you control also get +1/+0 and have double strike as long as you control nine or more creatures.
	int counts[] = { 3, 6, 9 };
	CreatureKeyword keywords[] = { CreatureKeyword::Vigilance, CreatureKeyword::Trample, CreatureKeyword::DoubleStrike };
	for (int i = 0; i < 3; ++i)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AnyCreatureComparer,
				Power(+1), Life(+0), keywords[i]));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->SetConditionWork();
		cpAbility->GetConditionFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
		cpAbility->SetConditionValue(counts[i]);
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CJetmirsFixerCard::CJetmirsFixerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jetmir's Fixer"), CardType::Creature, CREATURE_TYPE2(Cat, Warrior), nID,
		RED_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(2))
{
	// {R}{G}: This creature gets +1/+1 until end of turn. If mana from a Treasure was spent to activate this ability, put a +1/+1
	// counter on this creature instead.
	// Partial: the engine doesn't know where the mana came from; it always gets +1/+1 until end of turn
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, RED_MANA_TEXT GREEN_MANA_TEXT));
	cpAbility->SetAbilityText(_T("This creature gets +1/+1 until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJetmirsFixerCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CJetmirsFixerCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 1);
	return true;
}

//____________________________________________________________________________
//
CLagrellatheMagpieCard::CLagrellatheMagpieCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lagrella, the Magpie"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Soldier), nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(3))
{
	// When Lagrella enters, exile any number of other target creatures controlled by different players until Lagrella leaves the
	// battlefield. When an exiled card enters under your control this way, put two +1/+1 counters on it.
	// Partial: up to two targets (one for each player of a two-player game; "different players" isn't checked)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CLagrellatheMagpieCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	pTargeting->SetSubjectCount(0, 2);

	AddLeaveTrigger(this, &CLagrellatheMagpieCard::BeforeReturn);
}

bool CLagrellatheMagpieCard::BeforeExile(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (GetZoneId() == ZoneId::Battlefield)
			ExileUntilLeaves(m_Exiled, targets.GetAt(i), pAction->GetController());
	return false;
}

bool CLagrellatheMagpieCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer cards;
	for (int i = 0; i < m_Exiled.GetSize(); ++i)
		cards.AddCard(m_Exiled.GetAt(i), CardPlacement::Top);
	ReturnExiled(m_Exiled, pController);
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		if (pCard->GetZoneId() == ZoneId::Battlefield && pCard->GetController() == pController)
			AddPlusCounter(pCard, 2);
	}
	return true;
}

//____________________________________________________________________________
//
CLordXandertheCollectorCard::CLordXandertheCollectorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lord Xander, the Collector"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Vampire, Demon, Noble), nID,
		_T("4") BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT, Power(6), Life(6))
	, m_NonlandFilter(_T("a nonland permanent"), _T("nonland permanents"), new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)))
{
	// When Lord Xander enters, target opponent discards half the cards in their hand, rounded down.
	AddEnterTargetPlayerTrigger(this, &CLordXandertheCollectorCard::BeforeDiscard, Characteristic::Negative);

	// Whenever Lord Xander attacks, defending player mills half their library, rounded down. (the first opponent)
	AddSelfAttackTrigger(this, &CLordXandertheCollectorCard::BeforeMill);

	// When Lord Xander dies, target opponent sacrifices half the nonland permanents they control of their choice, rounded down.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CLordXandertheCollectorCard::BeforeSacrifice, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	pTargeting->SetIncludePlayers(TRUE);
	pTargeting->SetIncludeOpponentPlayersOnly();
}

bool CLordXandertheCollectorCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer && pPlayer != pAction->GetController())
		DiscardCards(GetGame(), pPlayer, pPlayer->GetZoneById(ZoneId::Hand)->GetSize() / 2);
	return false;
}

bool CLordXandertheCollectorCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pOpponent = GetFirstOpponent(GetGame(), pAction->GetController());
	if (pOpponent)
		Mill(pOpponent, pOpponent->GetZoneById(ZoneId::Library)->GetSize() / 2);
	return true;
}

bool CLordXandertheCollectorCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;
	int nCount = m_NonlandFilter.CountIncluded(pPlayer->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) / 2;
	if (nCount > 0)
		ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, nCount, nCount, &m_NonlandFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	return false;
}

//____________________________________________________________________________
//
CMaestrosDiabolistCard::CMaestrosDiabolistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Maestros Diabolist"), CardType::Creature, CREATURE_TYPE2(Vampire, Warrior), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT, Power(1), Life(4))
{
	// Deathtouch, haste
	GetCardKeyword()->AddDeathtouch(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever this creature attacks, if you don't control a Devil token, create a tapped and attacking 1/1 red Devil creature
	// token with "When this token dies, it deals 1 damage to any target."
	// Partial: the token enters tapped but not attacking (a token can't enter attacking)
	AddSelfAttackTrigger(this, &CMaestrosDiabolistCard::BeforeDevil);
}

bool CMaestrosDiabolistCard::BeforeDevil(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetCardType().IsToken() && CreatureTypeComparer(CREATURE_TYPE(Devil), false)(pCard))
			return true;
	}

	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), DEVIL_A_TOKEN_NAME, DEVIL_A_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CMaskedBanditsCard::CMaskedBanditsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Masked Bandits"), CardType::Creature, CREATURE_TYPE2(Raccoon, Rogue), nID,
		_T("3") BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(5))
{
	// Vigilance, menace
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// {2}, Exile this card from your hand: Target land gains "{T}: Add {B}, {R}, or {G}" until this card is cast from exile.
	// You may cast this card for as long as it remains exiled.
	// Not implemented: the engine can't cast cards from exile
}

//____________________________________________________________________________
//
CMetropolisAngelCard::CMetropolisAngelCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Metropolis Angel"), CardType::Creature, CREATURE_TYPE2(Angel, Soldier), nID,
		_T("2") WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(1))
{
	// Whenever you attack with one or more creatures with counters on them, draw a card. (once every attacker is declared)
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CMetropolisAngelCard::SetAttackContext, &CMetropolisAngelCard::BeforeDraw);
}

bool CMetropolisAngelCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CCountedCardContainer attackers;
	GetYourAttackers(GetController(), attackers);
	bool bCounter = false;
	for (int i = 0; i < attackers.GetSize() && !bCounter; ++i)
		attackers.GetAt(i)->GetCounterContainer()->ForEachCounter([&bCounter](Counter* pCounter)
		{
			if (pCounter->GetCount() > 0)
				bCounter = true;
		});
	return bCounter;
}

bool CMetropolisAngelCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CMrOrfeotheBoulderCard::CMrOrfeotheBoulderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mr. Orfeo, the Boulder"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Rhino, Warrior), nID,
		_T("1") BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(4))
{
	// Whenever you attack, double target creature's power until end of turn. (once every attacker is declared)
	AddStepTargetTrigger(this, NodeId::DeclareAttackersStep2, &CMrOrfeotheBoulderCard::SetAttackContext, &CMrOrfeotheBoulderCard::BeforeDouble,
		Characteristic::Positive);
}

bool CMrOrfeotheBoulderCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CCountedCardContainer attackers;
	GetYourAttackers(GetController(), attackers);
	return attackers.GetSize() > 0;
}

bool CMrOrfeotheBoulderCard::BeforeDouble(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
	{
		int nPower = GET_INTEGER(pCreature->GetPower());
		if (nPower > 0)
			PumpCreature(pCreature, nPower, 0);
	}
	return false;
}

//____________________________________________________________________________
//
CNimbleLarcenistCard::CNimbleLarcenistCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Nimble Larcenist"), CardType::Creature, CREATURE_TYPE2(Bird, Rogue), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(1))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CNimbleLarcenistCard::OnSelected))
{
	// When this creature enters, target opponent reveals their hand. You choose an artifact, instant, or sorcery card from it and
	// exile that card.
	AddEnterTargetPlayerTrigger(this, &CNimbleLarcenistCard::BeforeReveal, Characteristic::Negative);
}

bool CNimbleLarcenistCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer || pPlayer == pAction->GetController())
		return false;

	std::vector<SelectionEntry> entries;
	CZone* pHand = pPlayer->GetZoneById(ZoneId::Hand);
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		if (!(pCard->GetCardType() & (CardType::Artifact | CardType::Instant | CardType::Sorcery)).Any())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Exile %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return false;
}

void CNimbleLarcenistCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() == ZoneId::Hand)
			CMoveCardModifier(ZoneId::Hand, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CObscuraInterceptorCard::CObscuraInterceptorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Obscura Interceptor"), CardType::Creature, CREATURE_TYPE2(Octopus, Wizard), nID,
		_T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(1))
{
	// Flash, lifelink
	GetCardKeyword()->AddFlash(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);

	// When this creature enters, it connives. When it connives this way, return up to one target spell to its owner's hand.
	// Partial: the spell isn't returned (a trigger can't target a spell)
	AddEnterTrigger(this, &CObscuraInterceptorCard::BeforeConnive);
}

bool CObscuraInterceptorCard::BeforeConnive(CAbilityAction* pAction)
{
	Connive(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
COgnistheDragonsLashCard::COgnistheDragonsLashCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ognis, the Dragon's Lash"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Lizard, Warrior), nID,
		_T("1") RED_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT, Power(3), Life(3))
{
	// {1}{B/R}{R}{R/G} (the other combinations of the hybrid symbols)
	LPCTSTR costs[] = { _T("1") BLACK_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT, _T("1") RED_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT,
		_T("1") BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT };
	AddCostVariants(this, costs, 3);

	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever a creature you control with haste attacks, create a tapped Treasure token. (as Ancestral Katana in NEO)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback,
						   &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &COgnistheDragonsLashCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COgnistheDragonsLashCard::BeforeTreasure));
	AddAbility(cpAbility.GetPointer());
}

bool COgnistheDragonsLashCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	return pCreature && pCreature->GetCreatureKeyword()->Haste();
}

bool COgnistheDragonsLashCard::BeforeTreasure(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), TREASURE_TOKEN_NAME, TREASURE_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CParagonofModernityCard::CParagonofModernityCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Paragon of Modernity"), CardType::_ArtifactCreature, CREATURE_TYPE2(Angel, Warrior), nID,
		_T("4"), Power(2), Life(2))
{
	// {3}: This creature gets +1/+1 until end of turn. If exactly three colors of mana were spent to activate this ability, put a
	// +1/+1 counter on it instead. (the mana spent, as WasSpent of IKO)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3")));
	cpAbility->SetAbilityText(_T("This creature gets +1/+1 until end of turn (a +1/+1 counter with three colors of mana). Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CParagonofModernityCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CParagonofModernityCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	const CManaPool& pool = pAction->GetCostConfigEntry().GetManaPool();
	CManaPool::Color colors[] = { CManaPool::Color::White, CManaPool::Color::Blue, CManaPool::Color::Black,
		CManaPool::Color::Red, CManaPool::Color::Green };
	int nColors = 0;
	for (int i = 0; i < 5; ++i)
		if (pool.GetMana(colors[i]) >= 1)
			++nColors;

	if (nColors == 3)
		AddPlusCounter(this, 1);
	else
		PumpCreature(this, 1, 1);
	return true;
}

//____________________________________________________________________________
//
CParkHeightsPegasusCard::CParkHeightsPegasusCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Park Heights Pegasus"), CardType::Creature, CREATURE_TYPE(Pegasus), nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(1))
	, m_nTurn(-1)
	, m_nCount(0)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever this creature deals combat damage to a player, draw a card if you had two or more creatures enter the battlefield
	// under your control this turn.
	AddCombatDamagePlayerTrigger(this, &CParkHeightsPegasusCard::BeforeDraw);

	// (the creatures that entered this turn are counted from any zone, as Brought Back in M20; the trigger never fires)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield, FALSE, TRUE, FALSE));
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CParkHeightsPegasusCard::SetEnterContext));
	AddAbility(cpAbility.GetPointer());
}

bool CParkHeightsPegasusCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (GetGame()->GetGameTurnNumber() != m_nTurn)
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_nCount = 0;
	}
	++m_nCount;
	return false;
}

bool CParkHeightsPegasusCard::BeforeDraw(CAbilityAction* pAction)
{
	if (GetGame()->GetGameTurnNumber() == m_nTurn && m_nCount >= 2)
		DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CQuezaAugurofAgoniesCard::CQuezaAugurofAgoniesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Queza, Augur of Agonies"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Octopus, Advisor), nID,
		_T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(4))
{
	// Whenever you draw a card, target opponent loses 1 life and you gain 1 life. (as Niv-Mizzet in GRN)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	cpAbility->GetTargeting().SetIncludePlayers(TRUE);
	cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CQuezaAugurofAgoniesCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CQuezaAugurofAgoniesCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		LoseLife(this, pPlayer, 1);
	GainLife(this, pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CRaffineSchemingSeerCard::CRaffineSchemingSeerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Raffine, Scheming Seer"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Sphinx, Demon), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(1), Life(4))
	, m_Ward(this)
{
	// Ward {1}
	m_Ward.SetManaCost(_T("1"));

	// Whenever you attack, target attacking creature connives X, where X is the number of attacking creatures. (once every
	// attacker is declared)
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::DeclareAttackersStep2, &CRaffineSchemingSeerCard::SetAttackContext,
		&CRaffineSchemingSeerCard::BeforeConnive, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CRaffineSchemingSeerCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CCountedCardContainer attackers;
	GetYourAttackers(GetController(), attackers);
	return attackers.GetSize() > 0;
}

bool CRaffineSchemingSeerCard::BeforeConnive(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	CCountedCardContainer attackers;
	GetYourAttackers(pAction->GetController(), attackers);
	ConniveX(pCard, pAction->GetController(), attackers.GetSize());
	return false;
}

//____________________________________________________________________________
//
CRakishRevelersCard::CRakishRevelersCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rakish Revelers"), CardType::Creature, CREATURE_TYPE3(Elf, Druid, Rogue), nID,
		_T("2") RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(5), Life(3))
{
	// When this creature enters, create a 1/1 green and white Citizen creature token.
	AddEnterTrigger(this, &CRakishRevelersCard::BeforeCitizen);

	// {2}, Exile this card from your hand: Target land gains "{T}: Add {R}, {G}, or {W}" until this card is cast from exile.
	// You may cast this card for as long as it remains exiled.
	// Not implemented: the engine can't cast cards from exile
}

bool CRakishRevelersCard::BeforeCitizen(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), CITIZEN_C_TOKEN_NAME, CITIZEN_C_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CRigoStreetwiseMentorCard::CRigoStreetwiseMentorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rigo, Streetwise Mentor"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Cat, Citizen), nID,
		WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
{
	// {G/W}{W}{W/U} (the other combinations of the hybrid symbols)
	LPCTSTR costs[] = { GREEN_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, WHITE_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT,
		GREEN_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT };
	AddCostVariants(this, costs, 3);

	// Rigo enters with a shield counter on it.
	GetCounterContainer()->ScheduleCounter(SHIELD_COUNTER, 1, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// Whenever you attack a player or planeswalker with one or more creatures with power 1 or less, draw a card. (once every
	// attacker is declared)
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CRigoStreetwiseMentorCard::SetAttackContext,
		&CRigoStreetwiseMentorCard::BeforeDraw);
}

bool CRigoStreetwiseMentorCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CCountedCardContainer attackers;
	GetYourAttackers(GetController(), attackers);
	for (int i = 0; i < attackers.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(attackers.GetAt(i));
		if (pCreature && GET_INTEGER(pCreature->GetPower()) <= 1)
			return true;
	}
	return false;
}

bool CRigoStreetwiseMentorCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CRoccoCabarettiCatererCard::CRoccoCabarettiCatererCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rocco, Cabaretti Caterer"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elf, Druid), nID,
		RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(1))
	, m_nX(0)
	, m_SearchFilter(_T("a creature card"), _T("creature cards"), new AnyCreatureComparer)
{
	// {X}{R}{G}{W} (creature spell with {X} as Hydroid Krasis in RNA: the main spell can't be cast, the X spell remembers X)
	AddPlayableIf(this, GetSpells().GetAt(0), &CRoccoCabarettiCatererCard::Never);

	counted_ptr<CGenericSpell> cpSpell(
		::CreateObject<CGenericSpell>(this, AbilityType::Creature, RED_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT));
	cpSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpSpell->SetToZoneIfSuccess(ZoneId::Battlefield, TRUE);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRoccoCabarettiCatererCard::BeforeCast));
	AddSpell(cpSpell.GetPointer());

	// When Rocco enters, if you cast it, you may search your library for a creature card with mana value X or less, put it onto
	// the battlefield, then shuffle.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRoccoCabarettiCatererCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRoccoCabarettiCatererCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool CRoccoCabarettiCatererCard::BeforeCast(CAbilityAction* pAction)
{
	m_nX = GetX(pAction);
	return true;
}

bool CRoccoCabarettiCatererCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast;
}

bool CRoccoCabarettiCatererCard::BeforeSearch(CAbilityAction* pAction)
{
	m_SearchFilter.RemoveAllComparers();
	m_SearchFilter.AddComparer(new AnyCreatureComparer);
	m_SearchFilter.AddComparer(new ConvertedManaCostComparer<std::less_equal<int>>(m_nX));
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &m_SearchFilter, FALSE);
	return true;
}

//____________________________________________________________________________
//
CScuttlingButlerCard::CScuttlingButlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scuttling Butler"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("3"), Power(4), Life(1))
{
	// At the beginning of combat on your turn, if you control two or more multicolored permanents, this creature gains double
	// strike until end of turn.
	AddStepTrigger(this, NodeId::BeginningOfCombatStep, false, &CScuttlingButlerCard::SetCombatContext,
		&CScuttlingButlerCard::BeforeDoubleStrike);
}

bool CScuttlingButlerCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (!GetController())
		return false;
	CardMulticoloredComparer multicolored;
	int nCount = 0;
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (multicolored(pBattlefield->GetAt(i)))
			++nCount;
	return nCount >= 2;
}

bool CScuttlingButlerCard::BeforeDoubleStrike(CAbilityAction* pAction)
{
	PumpCreature(this, 0, 0, CreatureKeyword::DoubleStrike);
	return true;
}

//____________________________________________________________________________
//
CSecurityRhoxCard::CSecurityRhoxCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Security Rhox"), CardType::Creature, CREATURE_TYPE2(Rhino, Warrior), nID,
		_T("2") RED_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(4))
{
	// You may pay {R}{G} rather than pay this spell's mana cost. Spend only mana produced by Treasures to cast it this way.
	// Partial: a version that sacrifices two Treasures instead (as SetTreasureVersion of AFR)
	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), _T(""), TRUE));
	cpSpell->GetCost().AddSacrificeCardCost(2, CCardFilter::GetFilter(_T("Treasures")));
	cpSpell->SetAbilityText(_T("Casts with mana from two Treasures"));
	cpSpell->SetMainSpell(FALSE);
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CShatteredSeraphCard::CShatteredSeraphCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Shattered Seraph"), CardType::Creature, CREATURE_TYPE2(Angel, Rogue), nID,
		_T("4") WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
{
	// When this creature enters, you gain 3 life.
	AddEnterTrigger(this, &CShatteredSeraphCard::BeforeGain);

	// {2}, Exile this card from your hand: Target land gains "{T}: Add {W}, {U}, or {B}" until this card is cast from exile.
	// You may cast this card for as long as it remains exiled.
	// Not implemented: the engine can't cast cards from exile
}

bool CShatteredSeraphCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CSnoopingNewsieCard::CSnoopingNewsieCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Snooping Newsie"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, mill two cards.
	AddEnterTrigger(this, &CSnoopingNewsieCard::BeforeMill);

	// As long as there are five or more mana values among cards in your graveyard, this creature gets +1/+1 and has lifelink.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new FiveManaValuesComparer),
			Power(+1), Life(+1), CreatureKeyword::Null));
	cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Lifelink);
	AddAbility(cpAbility.GetPointer());
}

bool CSnoopingNewsieCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CSoulofEmancipationCard::CSoulofEmancipationCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Soul of Emancipation"), CardType::Creature, CREATURE_TYPE(Avatar), nID,
		_T("4") GREEN_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(7))
{
	// When this creature enters, destroy up to three other target nonland permanents. For each of those permanents, its
	// controller creates a 3/3 white Angel creature token with flying.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSoulofEmancipationCard::BeforeDestroy, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	pTargeting->SetSubjectCount(0, 3);
}

bool CSoulofEmancipationCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCard* pCard = targets.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		CPlayer* pController = pCard->GetController();
		DestroyPermanent(pCard, pAction->GetController());
		CreateTokens(GetGame(), pController, ANGEL_K_TOKEN_NAME, ANGEL_K_TOKEN_ID, 1);
	}
	return false;
}

//____________________________________________________________________________
//
CSparasAdjudicatorsCard::CSparasAdjudicatorsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spara's Adjudicators"), CardType::Creature, CREATURE_TYPE2(Cat, Citizen), nID,
		_T("2") GREEN_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(4))
{
	// When this creature enters, target creature an opponent controls can't attack or block until your next turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSparasAdjudicatorsCard::BeforeRestrict, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// {2}, Exile this card from your hand: Target land gains "{T}: Add {G}, {W}, or {U}" until this card is cast from exile.
	// You may cast this card for as long as it remains exiled.
	// Not implemented: the engine can't cast cards from exile
}

bool CSparasAdjudicatorsCard::BeforeRestrict(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CreatureKeywordUntilYourNextTurn(pCard, CreatureKeyword::CantAttack | CreatureKeyword::CantBlock, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CSuspiciousBookcaseCard::CSuspiciousBookcaseCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Suspicious Bookcase"), CardType::_ArtifactCreature, CREATURE_TYPE(Wall), nID,
		_T("2"), Power(0), Life(4))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// {3}, {T}: Target creature can't be blocked this turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("3"), new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSuspiciousBookcaseCard::BeforeUnblockable));
	AddAbility(cpAbility.GetPointer());
}

bool CSuspiciousBookcaseCard::BeforeUnblockable(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		pCreature->GetCreatureKeyword()->AddUnblockable(TRUE);
	return false;
}

//____________________________________________________________________________
//
CSyndicateInfiltratorCard::CSyndicateInfiltratorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Syndicate Infiltrator"), CardType::Creature, CREATURE_TYPE2(Vampire, Wizard), nID,
		_T("2") BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
{
	// As long as there are five or more mana values among cards in your graveyard, this creature gets +2/+2.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new FiveManaValuesComparer),
			Power(+2), Life(+2), CreatureKeyword::Null));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CToluzCleverConductorCard::CToluzCleverConductorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Toluz, Clever Conductor"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Rogue), nID,
		BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(1))
{
	// {W/U}{U}{U/B} (the other combinations of the hybrid symbols)
	LPCTSTR costs[] = { WHITE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT, BLUE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT,
		WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT };
	AddCostVariants(this, costs, 3);

	// When Toluz enters, it connives.
	AddEnterTrigger(this, &CToluzCleverConductorCard::BeforeConnive);

	// Whenever you discard one or more cards, exile them from your graveyard. (one trigger for each card; the card in nValue1)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardDiscarded > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CToluzCleverConductorCard::SetDiscardContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CToluzCleverConductorCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}

	// When Toluz dies, put the cards exiled with it into their owner's hand.
	AddDiesTrigger(this, &CToluzCleverConductorCard::BeforeReturn);
}

bool CToluzCleverConductorCard::BeforeConnive(CAbilityAction* pAction)
{
	Connive(this, pAction->GetController());
	return true;
}

bool CToluzCleverConductorCard::SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer,
	CCard* pCard, CPlayer* pByPlayer) const
{
	triggerContext.nValue1 = (DWORD)pCard;
	return pCard != NULL;
}

bool CToluzCleverConductorCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = reinterpret_cast<CCard*>(GetTriggerValue1(pAction));
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile)
			m_Exiled.AddCard(pCard, CardPlacement::Top);
	}
	return true;
}

bool CToluzCleverConductorCard::BeforeReturn(CAbilityAction* pAction)
{
	while (m_Exiled.GetSize() > 0)
	{
		CCard* pCard = m_Exiled.GetAt(0);
		m_Exiled.RemoveCard(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile)
			CMoveCardModifier(ZoneId::Exile, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	}
	return true;
}

//____________________________________________________________________________
//
CZiatorasEnvoyCard::CZiatorasEnvoyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ziatora's Envoy"), CardType::Creature, CREATURE_TYPE2(Lizard, Warrior), nID,
		_T("1") BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(4))
	, m_Blitz(this)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever this creature deals combat damage to a player, look at the top card of your library. You may play a land from the
	// top of your library or cast a spell with mana value less than or equal to the damage dealt from the top of your library
	// without paying its mana cost. If you don't, put that card into your hand.
	// Partial: the card is always put into your hand (the engine can't play cards from the library)
	AddCombatDamagePlayerTrigger(this, &CZiatorasEnvoyCard::BeforeLook);

	// Blitz {2}{B}{R}{G}
	m_Blitz.AddBlitz(_T("2") BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT);
}

bool CZiatorasEnvoyCard::BeforeLook(CAbilityAction* pAction)
{
	CZone* pLibrary = pAction->GetController()->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() > 0)
		CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(
			pLibrary->GetAt(pLibrary->GetSize() - 1));
	return true;
}

//____________________________________________________________________________
//
CZiatoratheIncineratorCard::CZiatoratheIncineratorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Ziatora, the Incinerator"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Demon, Dragon), nID,
		_T("3") BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(6))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CZiatoratheIncineratorCard::OnSelected))
{
	// At the beginning of your end step, you may sacrifice another creature. When you do, Ziatora deals damage equal to that
	// creature's power to any target and you create three Treasure tokens.
	// Partial: the target is chosen when the end step trigger triggers, before the sacrifice
	CTargeting* pTargeting = AddStepTargetTrigger<CZiatoratheIncineratorCard>(this, NodeId::EndStep, NULL,
		&CZiatoratheIncineratorCard::BeforeChoose, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	pTargeting->SetIncludePlayers(TRUE);
}

bool CZiatoratheIncineratorCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry none;
	none.dwContext = 0;
	none.strText = _T("Don't sacrifice a creature");
	entries.push_back(none);

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCard = creatures.GetAt(i);
		if (pCard == this)
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Sacrifice %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.size() > 1)
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController(),
			(DWORD)pAction->GetAssociatedCard(), (DWORD)pAction->GetAssociatedPlayer());
	return false;
}

void CZiatoratheIncineratorCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || it->dwContext == 0)
			continue;
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>((CCard*)it->dwContext);
		if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
			continue;

		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pSelectionPlayer).ApplyTo(pCreature);
		int nPower = GET_INTEGER(pCreature->GetLastKnownPower());

		CCard* pTarget = (CCard*)dwContext1;
		CPlayer* pPlayer = (CPlayer*)dwContext2;
		if (nPower > 0)
		{
			if (pPlayer)
				DealDamageToPlayer(this, pPlayer, nPower);
			else if (pTarget)
				DealDamageToCreatureOrPlaneswalker(this, pTarget, nPower);
		}
		CreateTreasure(GetGame(), pSelectionPlayer, 3);
	}
}

//____________________________________________________________________________
//
// The creatures the Vehicles become when crewed (ATokens, see CCrewSupport)
#define CAPENNA_EXPRESS_VEHICLE_NAME		_T("Capenna Express (Vehicle)")
#define CAPENNA_EXPRESS_VEHICLE_ID			64199
#define GETAWAY_CAR_VEHICLE_NAME			_T("Getaway Car (Vehicle)")
#define GETAWAY_CAR_VEHICLE_ID				64200
#define HOARD_HAULER_VEHICLE_NAME			_T("Hoard Hauler (Vehicle)")
#define HOARD_HAULER_VEHICLE_ID				64201
#define MYSTERIOUS_LIMOUSINE_VEHICLE_NAME	_T("Mysterious Limousine (Vehicle)")
#define MYSTERIOUS_LIMOUSINE_VEHICLE_ID		64202

//____________________________________________________________________________
//
CCapennaExpressCard::CCapennaExpressCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Capenna Express"), CardType::Artifact, nID,
		_T("3") GREEN_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// Crew 3
	m_Crew.AddCrewAbility(3, CAPENNA_EXPRESS_VEHICLE_NAME, CAPENNA_EXPRESS_VEHICLE_ID);

	// Sacrifice a Treasure: This Vehicle becomes an artifact creature until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("Treasures")));
	cpAbility->SetAbilityText(_T("This Vehicle becomes an artifact creature until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCapennaExpressCard::BeforeAnimate));
	AddAbility(cpAbility.GetPointer());
}

bool CCapennaExpressCard::BeforeAnimate(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		m_Crew.Animate(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGetawayCarCard::CGetawayCarCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Getaway Car"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
	, m_Crew(this)
{
	// Haste. Whenever this Vehicle attacks or blocks, return up to one target creature that crewed it this turn to its owner's
	// hand. (in the crewed creature) Crew 1
	m_Crew.AddCrewAbility(1, GETAWAY_CAR_VEHICLE_NAME, GETAWAY_CAR_VEHICLE_ID);
}

//____________________________________________________________________________
//
CHoardHaulerCard::CHoardHaulerCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Hoard Hauler"), CardType::Artifact, nID,
		_T("3") RED_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// Trample. Whenever this Vehicle deals combat damage to a player, create a Treasure token for each artifact they control.
	// (in the crewed creature) Crew 3
	m_Crew.AddCrewAbility(3, HOARD_HAULER_VEHICLE_NAME, HOARD_HAULER_VEHICLE_ID);
}

//____________________________________________________________________________
//
CMysteriousLimousineCard::CMysteriousLimousineCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Mysterious Limousine"), CardType::Artifact, nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// Crew 2
	m_Crew.AddCrewAbility(2, MYSTERIOUS_LIMOUSINE_VEHICLE_NAME, MYSTERIOUS_LIMOUSINE_VEHICLE_ID);

	// Whenever this Vehicle enters or attacks, exile up to one other target creature until this Vehicle leaves the battlefield.
	// If a creature is put into exile this way, return each other card exiled with this Vehicle to the battlefield under its
	// owner's control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CMysteriousLimousineCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->SetSubjectCount(0, 1);

	// (the attack trigger is on the Vehicle card: the attacking creature is this card or the creature it is also, GetIsAlsoA)
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
									 CWhenAttackedBlocked::PlayerEventCallback,
									 &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		cpAbility->GetTargeting().SetSubjectCount(0, 1);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMysteriousLimousineCard::SetAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMysteriousLimousineCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}

	AddLeaveTrigger(this, &CMysteriousLimousineCard::BeforeReturn);
}

bool CMysteriousLimousineCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	const CCard* pAttacker = pCreature;
	return pAttacker && (pAttacker == static_cast<const CCard*>(this) || pAttacker == GetIsAlsoA());
}

bool CMysteriousLimousineCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield || GetZoneId() != ZoneId::Battlefield ||
		pCard == this || pCard == GetIsAlsoA())
		return false;

	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Exile)
		return false;

	// The other cards exiled with this Vehicle return; the new one stays exiled
	ReturnExiled(m_Exiled, pAction->GetController());
	if (!pCard->GetCardType().IsToken())
		m_Exiled.AddCard(pCard, CardPlacement::Top);
	return false;
}

bool CMysteriousLimousineCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
