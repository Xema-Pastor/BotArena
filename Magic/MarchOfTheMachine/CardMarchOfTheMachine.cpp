#include "stdafx.h"
#include "CardMarchOfTheMachine.h"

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

//____________________________________________________________________________
//
counted_ptr<CCard> CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID)
{
	counted_ptr<CCard> cpCard;
	do
	{
		DEFINE_CARD(CArchangelElspethCard);
		DEFINE_CARD(CChandraHopesBeaconCard);
		DEFINE_CARD(CInvasionOfNewPhyrexiaCard);
		DEFINE_CARD(CTeferiAkosaOfZhalfirCard);
		DEFINE_CARD(CWrennAndRealmbreakerCard);
		DEFINE_CARD(CAstralWingspanCard);
		DEFINE_CARD(CBlightedBurgeoningCard);
		DEFINE_CARD(CCorruptionOfTowashiCard);
		DEFINE_CARD(CCrystalCarapaceCard);
		DEFINE_CARD(CDisturbingConversionCard);
		DEFINE_CARD(CFailedConversionCard);
		DEFINE_CARD(CGiftOfCompleationCard);
		DEFINE_CARD(CPhyrexianAwakeningCard);
		DEFINE_CARD(CRealmbreakersGraspCard);
		DEFINE_CARD(CSculptedPerfectionCard);
		DEFINE_CARD(CSealFromExistenceCard);
		DEFINE_CARD(CTangledSkylineCard);
		DEFINE_CARD(CTributeToTheWorldTreeCard);
		DEFINE_CARD(CBeamtownBeatstickCard);
		DEFINE_CARD(CBladedBattleFanCard);
		DEFINE_CARD(CFlywheelRacerCard);
		DEFINE_CARD(CKorHalberdCard);
		DEFINE_CARD(CMaraudingDreadshipCard);
		DEFINE_CARD(CMirranBanesplitterCard);
		DEFINE_CARD(COzolithTheShatteredSpireCard);
		DEFINE_CARD(CRamosianGreatswordCard);
		DEFINE_CARD(CRealmbreakerTheInvasionTreeCard);
		DEFINE_CARD(CSwordOfOnceAndFutureCard);
		DEFINE_CARD(CUrnOfGodfireCard);
		DEFINE_CARD(CAtraxasFallCard);
		DEFINE_CARD(CBreachTheMultiverseCard);
		DEFINE_CARD(CEyesOfGitaxiasCard);
		DEFINE_CARD(CFurnaceReinsCard);
		DEFINE_CARD(CGlisteningDawnCard);
		DEFINE_CARD(CGlisteningDelugeCard);
		DEFINE_CARD(CIntoTheFireCard);
		DEFINE_CARD(CLithomanticBarrageCard);
		DEFINE_CARD(CNahirisWarcraftingCard);
		DEFINE_CARD(CRalsReinforcementsCard);
		DEFINE_CARD(CRenderInertCard);
		DEFINE_CARD(CSearingBarbCard);
		DEFINE_CARD(CStormTheSeedcoreCard);
		DEFINE_CARD(CSunderTheGatewayCard);
		DEFINE_CARD(CSunfallCard);
		DEFINE_CARD(CTemporalCleansingCard);
		DEFINE_CARD(CTraumaticRevelationCard);
		DEFINE_CARD(CAerialBoostCard);
		DEFINE_CARD(CAngelicInterventionCard);
		DEFINE_CARD(CArachnoidAdaptationCard);
		DEFINE_CARD(CArtisticRefusalCard);
		DEFINE_CARD(CAssimilateEssenceCard);
		DEFINE_CARD(CBurningSunsFuryCard);
		DEFINE_CARD(CChangeTheEquationCard);
		DEFINE_CARD(CCollectiveNightmareCard);
		DEFINE_CARD(CComingInHotCard);
		DEFINE_CARD(CCorruptedConvictionCard);
		DEFINE_CARD(CCosmicHungerCard);
		DEFINE_CARD(CCutShortCard);
		DEFINE_CARD(CDeadlyDerisionCard);
		DEFINE_CARD(CElspethsSmiteCard);
		DEFINE_CARD(CEpharasDispersalCard);
		DEFINE_CARD(CFertilidsFavorCard);
		DEFINE_CARD(CFinalFlourishCard);
		DEFINE_CARD(CMeetingOfMindsCard);
		DEFINE_CARD(CMercilessRepurposingCard);
		DEFINE_CARD(CMirrodinAvengedCard);
		DEFINE_CARD(CMomentOfTruthCard);
		DEFINE_CARD(CPileOnCard);
		DEFINE_CARD(CScrollshiftCard);
		DEFINE_CARD(CSeedOfHopeCard);
		DEFINE_CARD(CSeeDoubleCard);
		DEFINE_CARD(CShatterTheSourceCard);
		DEFINE_CARD(CStokeTheFlamesCard);
		DEFINE_CARD(CSurgeOfSalvationCard);
		DEFINE_CARD(CTandemTakedownCard);
		DEFINE_CARD(CTranscendentMessageCard);
		DEFINE_CARD(CUnsealTheNecropolisCard);
		DEFINE_CARD(CVengeantEarthCard);
		DEFINE_CARD(CVolcanicSpiteCard);
		DEFINE_CARD(CWickedSlumberCard);
		DEFINE_CARD(CZhalfirinShapecraftCard);
		DEFINE_CARD(CInvasionOfAmonkhetCard);
		DEFINE_CARD(CLazotepConvertCard);
		DEFINE_CARD(CInvasionOfArcaviosCard);
		DEFINE_CARD(CInvocationOfTheFoundersCard);
		DEFINE_CARD(CInvasionOfAzgolCard);
		DEFINE_CARD(CAshenReaperCard);
		DEFINE_CARD(CInvasionOfBelenonCard);
		DEFINE_CARD(CBelenonWarAnthemCard);
		DEFINE_CARD(CInvasionOfDominariaCard);
		DEFINE_CARD(CSerraFaithkeeperCard);
		DEFINE_CARD(CInvasionOfEldraineCard);
		DEFINE_CARD(CPrickleFaeriesCard);
		DEFINE_CARD(CInvasionOfErgamonCard);
		DEFINE_CARD(CTrugaCliffchargerCard);
		DEFINE_CARD(CInvasionOfFioraCard);
		DEFINE_CARD(CMarchesaResoluteMonarchCard);
		DEFINE_CARD(CInvasionOfIkoriaCard);
		DEFINE_CARD(CZilorthaApexOfIkoriaCard);
		DEFINE_CARD(CInvasionOfInnistradCard);
		DEFINE_CARD(CDelugeOfTheDeadCard);
		DEFINE_CARD(CInvasionOfIxalanCard);
		DEFINE_CARD(CBelligerentRegisaurCard);
		DEFINE_CARD(CInvasionOfKaladeshCard);
		DEFINE_CARD(CAetherwingGoldenScaleFlagshipCard);
		DEFINE_CARD(CInvasionOfKamigawaCard);
		DEFINE_CARD(CRooftopSaboteursCard);
		DEFINE_CARD(CInvasionOfKarsusCard);
		DEFINE_CARD(CRefractionElementalCard);
		DEFINE_CARD(CInvasionOfKylemCard);
		DEFINE_CARD(CValorsReachTagTeamCard);
		DEFINE_CARD(CInvasionOfLorwynCard);
		DEFINE_CARD(CWinnowingForcesCard);
		DEFINE_CARD(CInvasionOfMercadiaCard);
		DEFINE_CARD(CKyrenFlamewrightCard);
		DEFINE_CARD(CInvasionOfMoagCard);
		DEFINE_CARD(CBloomwielderDryadsCard);
		DEFINE_CARD(CInvasionOfMuragandaCard);
		DEFINE_CARD(CPrimordialPlasmCard);
		DEFINE_CARD(CInvasionOfNewCapennaCard);
		DEFINE_CARD(CHolyFrazzleCannonCard);
		DEFINE_CARD(CInvasionOfPyruleaCard);
		DEFINE_CARD(CGargantuanSlabhornCard);
		DEFINE_CARD(CInvasionOfRavnicaCard);
		DEFINE_CARD(CGuildpactParagonCard);
		DEFINE_CARD(CInvasionOfRegathaCard);
		DEFINE_CARD(CDisciplesOfTheInfernoCard);
		DEFINE_CARD(CInvasionOfSegoviaCard);
		DEFINE_CARD(CCaetusSeaTyrantOfSegoviaCard);
		DEFINE_CARD(CInvasionOfShandalarCard);
		DEFINE_CARD(CLeylineSurgeCard);
		DEFINE_CARD(CInvasionOfTarkirCard);
		DEFINE_CARD(CDefiantThundermawCard);
		DEFINE_CARD(CInvasionOfTherosCard);
		DEFINE_CARD(CEpharaEverShelteringCard);
		DEFINE_CARD(CInvasionOfTolvadaCard);
		DEFINE_CARD(CTheBrokenSkyCard);
		DEFINE_CARD(CInvasionOfUlgrothaCard);
		DEFINE_CARD(CGrandmotherRaviSengirCard);
		DEFINE_CARD(CInvasionOfVrynCard);
		DEFINE_CARD(COverloadedMageRingCard);
		DEFINE_CARD(CInvasionOfXerexCard);
		DEFINE_CARD(CVertexPaladinCard);
		DEFINE_CARD(CInvasionOfZendikarCard);
		DEFINE_CARD(CAwakenedSkyclaveCard);
		DEFINE_CARD(CAlabasterHostIntercessorCard);
		DEFINE_CARD(CAlabasterHostSanctifierCard);
		DEFINE_CARD(CAttentiveSkywardenCard);
		DEFINE_CARD(CBolaSlingerCard);
		DEFINE_CARD(CBoonBringerValkyrieCard);
		DEFINE_CARD(CDuskLegionDuelistCard);
		DEFINE_CARD(CEleshNornCard);
		DEFINE_CARD(CTheArgentEtchingsCard);
		DEFINE_CARD(CEnduringBondwardenCard);
		DEFINE_CARD(CEssenceOfOrthodoxyCard);
		DEFINE_CARD(CGoldenScaleAeronautCard);
		DEFINE_CARD(CGuardianOfGhirapurCard);
		DEFINE_CARD(CHeliodTheRadiantDawnCard);
		DEFINE_CARD(CHeliodTheWarpedEclipseCard);
		DEFINE_CARD(CInfectedDefectorCard);
		DEFINE_CARD(CKithkinBillyriderCard);
		DEFINE_CARD(CKnightErrantOfEosCard);
		DEFINE_CARD(CKnightOfTheNewCoalitionCard);
		DEFINE_CARD(CMonasteryMentorCard);
		DEFINE_CARD(CNornsInquisitorCard);
		DEFINE_CARD(CPhyrexianCensorCard);
		DEFINE_CARD(CPhyrexianPegasusCard);
		DEFINE_CARD(CProgenitorExarchCard);
		DEFINE_CARD(CSeedpodCaretakerCard);
		DEFINE_CARD(CSeraphOfNewCapennaCard);
		DEFINE_CARD(CSeraphOfNewPhyrexiaCard);
		DEFINE_CARD(CSigiledSentinelCard);
		DEFINE_CARD(CSunBlessedGuardianCard);
		DEFINE_CARD(CFurnaceBlessedConquerorCard);
		DEFINE_CARD(CSwordswornCavalierCard);
		DEFINE_CARD(CTarkirDuneshaperCard);
		DEFINE_CARD(CBurnishedDunestomperCard);
		DEFINE_CARD(CTillerOfFleshCard);
		DEFINE_CARD(CZhalfirinLancerCard);
		DEFINE_CARD(CAncientImperiosaurCard);
		DEFINE_CARD(CBondedHerdbeastCard);
		DEFINE_CARD(CPlatedKilnbeastCard);
		DEFINE_CARD(CChompingKavuCard);
		DEFINE_CARD(CConverterBeastCard);
		DEFINE_CARD(CCopperHostCrusherCard);
		DEFINE_CARD(CDeeprootWayfinderCard);
		DEFINE_CARD(CDoomskarWarriorCard);
		DEFINE_CARD(CFairgroundsTrumpeterCard);
		DEFINE_CARD(CGnottvoldHermitCard);
		DEFINE_CARD(CChromeHostHulkCard);
		DEFINE_CARD(CHerbologyInstructorCard);
		DEFINE_CARD(CMaladyInvokerCard);
		DEFINE_CARD(CIridescentBlademasterCard);
		DEFINE_CARD(CKamiOfWhisperedHopesCard);
		DEFINE_CARD(COvergrownPestCard);
		DEFINE_CARD(CPlacidRottentailCard);
		DEFINE_CARD(CPolukranosRebornCard);
		DEFINE_CARD(CPolukranosEngineOfRuinCard);
		DEFINE_CARD(CPortentTrackerCard);
		DEFINE_CARD(CRavenousSailbackCard);
		DEFINE_CARD(CRuinsRecluseCard);
		DEFINE_CARD(CSandstalkerMolochCard);
		DEFINE_CARD(CSerpentBladeAssailantCard);
		DEFINE_CARD(CStreetwiseNegotiatorCard);
		DEFINE_CARD(CSurrakAndGoreclawCard);
		DEFINE_CARD(CTimberlandAncientCard);
		DEFINE_CARD(CVorinclexCard);
		DEFINE_CARD(CTheGrandEvolutionCard);
		DEFINE_CARD(CWarHistorianCard);
		DEFINE_CARD(CWaryThespianCard);
		DEFINE_CARD(CWildwoodEscortCard);
		DEFINE_CARD(CAkkiScrapchomperCard);
		DEFINE_CARD(CAxgardArtisanCard);
		DEFINE_CARD(CBloodfeatherPhoenixCard);
		DEFINE_CARD(CCragsmasherYetiCard);
		DEFINE_CARD(CEtaliPrimalConquerorCard);
		DEFINE_CARD(CEtaliPrimalSicknessCard);
		DEFINE_CARD(CFearlessSkaldCard);
		DEFINE_CARD(CFurnaceGremlinCard);
		DEFINE_CARD(CFurnaceHostChargerCard);
		DEFINE_CARD(CHangarScroungerCard);
		DEFINE_CARD(CHarriedArtisanCard);
		DEFINE_CARD(CPhyrexianSkyflayerCard);
		DEFINE_CARD(CKarsusDepthguardCard);
		DEFINE_CARD(CKhenraSpellspearCard);
		DEFINE_CARD(CGitaxianSpellstalkerCard);
		DEFINE_CARD(COnakkeJavelineerCard);
		DEFINE_CARD(COrthionHeroOfLavabrinkCard);
		DEFINE_CARD(CPyreticPranksterCard);
		DEFINE_CARD(CGlisteningGoremongerCard);
		DEFINE_CARD(CRampagingRaptorCard);
		DEFINE_CARD(CRedcapHeelslasherCard);
		DEFINE_CARD(CScrappyBruiserCard);
		DEFINE_CARD(CShivanBranchBurnerCard);
		DEFINE_CARD(CThrashingFrontlinerCard);
		DEFINE_CARD(CTrailblazingHistorianCard);
		DEFINE_CARD(CUrabraskCard);
		DEFINE_CARD(CTheGreatWorkCard);
		DEFINE_CARD(CVoldarenThrillseekerCard);
		DEFINE_CARD(CWarTrainedSlasherCard);
		DEFINE_CARD(CAetherbladeAgentCard);
		DEFINE_CARD(CGitaxianMindstingerCard);
		DEFINE_CARD(CArchpriestOfShadowsCard);
		DEFINE_CARD(CAyaraWidowOfTheRealmCard);
		DEFINE_CARD(CAyaraFurnaceQueenCard);
		DEFINE_CARD(CBlightreaperThallidCard);
		DEFINE_CARD(CBlightsowerThallidCard);
		DEFINE_CARD(CBloatedProcessorCard);
		DEFINE_CARD(CCompleatedHuntmasterCard);
		DEFINE_CARD(CConsumingAetherbornCard);
		DEFINE_CARD(CDregRecyclerCard);
		DEFINE_CARD(CEtchedFamiliarCard);
		DEFINE_CARD(CEtchedHostDoombringerCard);
		DEFINE_CARD(CFlittingGuerrillaCard);
		DEFINE_CARD(CGloomfangMaulerCard);
		DEFINE_CARD(CGraftedButcherCard);
		DEFINE_CARD(CIchorDrinkerCard);
		DEFINE_CARD(CIchorShadeCard);
		DEFINE_CARD(CInjectorCrocodileCard);
		DEFINE_CARD(CNezumiFreewheelerCard);
		DEFINE_CARD(CHideousFleshwheelerCard);
		DEFINE_CARD(CNezumiInformantCard);
		DEFINE_CARD(CPhyrexianGargantuaCard);
		DEFINE_CARD(CScornBladeBerserkerCard);
		DEFINE_CARD(CSeerOfStolenSightCard);
		DEFINE_CARD(CSheoldredCard);
		DEFINE_CARD(CTheTrueScripturesCard);
		DEFINE_CARD(CTenuredOilcasterCard);
		DEFINE_CARD(CTerrorOfTowashiCard);
		DEFINE_CARD(CCaptiveWeirdCard);
		DEFINE_CARD(CCompleatedConjurerCard);
		DEFINE_CARD(CChromeHostSeedsharkCard);
		DEFINE_CARD(CExpeditionLookoutCard);
		DEFINE_CARD(CFaerieMastermindCard);
		DEFINE_CARD(CFurtiveAnalystCard);
		DEFINE_CARD(CHaloChargedSkaabCard);
		DEFINE_CARD(CInterdisciplinaryMascotCard);
		DEFINE_CARD(CJinGitaxiasCard);
		DEFINE_CARD(CTheGreatSynthesisCard);
		DEFINE_CARD(COculusWhelpCard);
		DEFINE_CARD(COmenHawkerCard);
		DEFINE_CARD(COracleOfTragedyCard);
		DEFINE_CARD(COrderOfTheMirrorCard);
		DEFINE_CARD(COrderOfTheAlabasterHostCard);
		DEFINE_CARD(CPreeningChampionCard);
		DEFINE_CARD(CProtocolKnightCard);
		DEFINE_CARD(CRefereeSquadCard);
		DEFINE_CARD(CRonaHeraldOfInvasionCard);
		DEFINE_CARD(CRonaTolarianObliteratorCard);
		DEFINE_CARD(CSaibaCryptomancerCard);
		DEFINE_CARD(CSkyclaveAerialistCard);
		DEFINE_CARD(CSkyclaveInvaderCard);
		DEFINE_CARD(CThunderheadSquadronCard);
		DEFINE_CARD(CTidalTerrorCard);
		DEFINE_CARD(CXerexStrobeKnightCard);
		DEFINE_CARD(CZephyrSingerCard);
		DEFINE_CARD(CZephyrWinderCard);
		DEFINE_CARD(CBaralAndKariZevCard);
		DEFINE_CARD(CBorborygmosAndFblthpCard);
		DEFINE_CARD(CBotanicalBrawlerCard);
		DEFINE_CARD(CDjeruAndHazoretCard);
		DEFINE_CARD(CDranaAndLinvalaCard);
		DEFINE_CARD(CElvishVatkeeperCard);
		DEFINE_CARD(CGhaltaAndMavrenCard);
		DEFINE_CARD(CGlissaHeraldOfPredationCard);
		DEFINE_CARD(CHaloHopperCard);
		DEFINE_CARD(CHidetsuguAndKairiCard);
		DEFINE_CARD(CJoyfulStormsculptorCard);
		DEFINE_CARD(CKoglaAndYidaroCard);
		DEFINE_CARD(CKroxaAndKunorosCard);
		DEFINE_CARD(CMarshalOfZhalfirCard);
		DEFINE_CARD(CMutagenConnoisseurCard);
		DEFINE_CARD(COmnathLocusOfAllCard);
		DEFINE_CARD(CPhyrexianArchivistCard);
		DEFINE_CARD(CQuintoriusLoremasterCard);
		DEFINE_CARD(CRampagingGeodermCard);
		DEFINE_CARD(CRankleAndTorbranCard);
		DEFINE_CARD(CStormclawRagerCard);
		DEFINE_CARD(CThaliaAndTheGitrogMonsterCard);
		DEFINE_CARD(CYargleAndMultaniCard);
		DEFINE_CARD(CZimoneAndDinaCard);
		DEFINE_CARD(CZurgoAndOjutaiCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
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

//____________________________________________________________________________
//
CArchangelElspethCard::CArchangelElspethCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Archangel Elspeth"), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, PlaneswalkerType::Elspeth, 4)
{
	// +1: Create a 1/1 white Soldier creature token with lifelink.
	AddLoyaltyAbility(this, +1, _T("+1: Create a 1/1 white Soldier creature token with lifelink."), &CArchangelElspethCard::BeforeSoldier);

	// -2: Put two +1/+1 counters on target creature. It becomes an Angel in addition to its other types and gains flying.
	CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, -2, new AnyCreatureComparer, FALSE, Characteristic::Positive,
		&CArchangelElspethCard::BeforeAngel);
	pAbility->SetAbilityText(_T("-2: Put two +1/+1 counters on target creature. It becomes an Angel in addition to its other types and gains flying."));

	// -6: Return all nonland permanent cards with mana value 3 or less from your graveyard to the battlefield.
	AddLoyaltyAbility(this, -6, _T("-6: Return all nonland permanent cards with mana value 3 or less from your graveyard to the battlefield."),
		&CArchangelElspethCard::BeforeReturn);
}

bool CArchangelElspethCard::BeforeSoldier(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Soldier (T)"), 55118, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CArchangelElspethCard::BeforeAngel(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(GetFirstCardTarget(pAction));
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return false;
	CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(pCreature);
	CCreatureTypeModifier(SingleCreatureType::Angel, TRUE).ApplyTo(pCreature);
	CCreatureKeywordModifier(CreatureKeyword::Flying, TRUE, FALSE).ApplyTo(pCreature);
	return false;
}

bool CArchangelElspethCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	std::vector<CCard*> cards;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCard* pCard = pGraveyard->GetAt(i);
		if ((pCard->GetCardType() & CardType::_Permanent).Any() && !(pCard->GetCardType() & CardType::_Land).Any() &&
			pCard->GetConvertedManaCost() <= 3)
			cards.push_back(pCard);
	}
	for (size_t i = 0; i < cards.size(); ++i)
		if (cards[i]->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(cards[i]);
	return true;
}

//____________________________________________________________________________
//
CChandraHopesBeaconCard::CChandraHopesBeaconCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Chandra, Hope's Beacon"), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, PlaneswalkerType::Chandra, 5)
	, m_ManaSelection(pGame, CSelectionSupport::SelectionCallback(this, &CChandraHopesBeaconCard::OnManaSelected))
	, m_nCopyTurn(-1)
{
	// Whenever you cast an instant or sorcery spell, copy it. You may choose new targets for the copy. This ability triggers only once
	// each turn. (as Cloven Casting)
	{
		typedef
			TTriggeredAbility< CTriggeredCopyCastAbility1, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CChandraHopesBeaconCard::SetCopyContext));
		AddAbility(cpAbility.GetPointer());
	}

	// +2: Add two mana in any combination of colors.
	AddLoyaltyAbility(this, +2, _T("+2: Add two mana in any combination of colors."), &CChandraHopesBeaconCard::BeforeMana);

	// +1: Exile the top five cards of your library. Until the end of your next turn, you may cast an instant or sorcery spell from among
	// those exiled cards.
	// Not implemented: cards can't be cast from exile.

	// -X: Chandra deals X damage to each of up to two targets.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), NewAnyTargetComparer(), TRUE));
	cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), SpecialNumber::AnyNegative);
	cpAbility->GetTargeting()->SetSubjectCount(0, 2);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("-X: Chandra deals X damage to each of up to two targets."));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CChandraHopesBeaconCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CChandraHopesBeaconCard::SetCopyContext(CTriggeredCopyCastAbility1::TriggerContextType& triggerContext, CCard* pCard) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nCopyTurn == nTurn)
		return false;

	triggerContext.m_pCard = pCard;
	triggerContext.m_pStackAction = NULL;
	const CStack& stack = GetGame()->GetStack();
	for (int l = 0; l < stack.GetStackSize(); ++l)
	{
		CStackAbilityAction* pStackAction = const_cast<CStackAbilityAction*>(stack.GetStackAction(l).GetPointer());
		if (pStackAction->IsSpell() && pStackAction->GetAbility()->GetCard() == pCard)
		{
			triggerContext.m_pStackAction = pStackAction;
			break;
		}
	}
	if (!triggerContext.m_pStackAction)
		return false;

	m_nCopyTurn = nTurn;
	return true;
}

bool CChandraHopesBeaconCard::BeforeMana(CAbilityAction* pAction)
{
	// The fifteen combinations of two colors
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	LPCTSTR names[] = { _T("white"), _T("blue"), _T("black"), _T("red"), _T("green") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 5; ++i)
		for (int j = i; j < 5; ++j)
		{
			SelectionEntry entry;
			entry.dwContext = (DWORD)(i * 5 + j);
			entry.strText.Format(_T("Add %s and %s mana"), names[i], names[j]);
			entries.push_back(entry);
		}
	m_ManaSelection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CChandraHopesBeaconCard::OnManaSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			int i = (int)it->dwContext / 5, j = (int)it->dwContext % 5;
			CString strMana = CString(colors[i]) + colors[j];
			CManaPoolModifier pModifier = CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(strMana));
			pModifier.ApplyTo(pSelectionPlayer);
		}
}

bool CChandraHopesBeaconCard::BeforeDamage(CAbilityAction* pAction)
{
	int nX = -pAction->GetCostConfigEntry().GetExtraValue();
	if (nX <= 0)
		return false;

	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			DealDamageToCreatureOrPlaneswalker(this, cards.GetAt(i), nX);

	CTargetSpellAction* pTargetAction = dynamic_cast<CTargetSpellAction*>(pAction);
	if (pTargetAction)
	{
		CPlayerContainer players;
		pTargetAction->GetTargetGroup().GetPlayerSubjects(players);
		for (int i = 0; i < players.GetSize(); ++i)
			DealDamageToPlayer(this, players.GetAt(i), nX);
	}
	return false;
}

//____________________________________________________________________________
//
CInvasionOfNewPhyrexiaCard::CInvasionOfNewPhyrexiaCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of New Phyrexia"), nID, WHITE_MANA_TEXT BLUE_MANA_TEXT, 6, _T("Teferi Akosa of Zhalfir"))
{
	// {X}{W}{U}
	GetSpells().GetAt(0)->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);

	// When this Siege enters, create X 2/2 white and blue Knight creature tokens with vigilance.
	AddEnterIfTrigger(this, &CInvasionOfNewPhyrexiaCard::SetCastContext, &CInvasionOfNewPhyrexiaCard::BeforeKnights);
}

bool CInvasionOfNewPhyrexiaCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	// (X is 0 unless it was cast)
	triggerContext.nValue1 = moveType == MoveType::Cast ? (DWORD)GetLastCastingCostConfigEntry().GetExtraValue() : 0;
	return triggerContext.nValue1 > 0;
}

bool CInvasionOfNewPhyrexiaCard::BeforeKnights(CAbilityAction* pAction)
{
	int nX = GetTriggerValue1(pAction);
	if (nX > 0)
		CTokenCreationModifier(GetGame(), _T("Knight (F)"), 55272, nX).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTeferiAkosaOfZhalfirCard::CTeferiAkosaOfZhalfirCard(CGame* pGame, UINT nID)
	: CTransformedPlaneswalkerCard(pGame, _T("Teferi Akosa of Zhalfir"), nID, PlaneswalkerType::Teferi, 4,
		CardType::White | CardType::Blue)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTeferiAkosaOfZhalfirCard::OnSelected))
{
	// +1: Draw two cards. Then discard two cards unless you discard a creature card.
	AddLoyaltyAbility(this, +1, _T("+1: Draw two cards. Then discard two cards unless you discard a creature card."),
		&CTeferiAkosaOfZhalfirCard::BeforeDraw);

	// -2: You get an emblem with "Knights you control get +1/+0 and have ward {1}." (partial: the emblem without the ward)
	AddEmblemLoyaltyAbility(this, -2, _T("Teferi Akosa of Zhalfir Emblem"), 61193,
		_T("-2: You get an emblem with \"Knights you control get +1/+0 and have ward {1}.\" Activates"));

	// -3: Tap any number of untapped creatures you control. When you do, shuffle target nonland permanent an opponent controls with mana
	// value X or less into its owner's library, where X is the number of creatures tapped this way. (the target is chosen when the
	// ability is activated)
	CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, -3,
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE, Characteristic::Negative,
		&CTeferiAkosaOfZhalfirCard::BeforeShuffle);
	pAbility->GetTargeting()->SetIncludeNonControllerCardsOnly();
	pAbility->SetAbilityText(_T("-3: Tap any number of untapped creatures you control, then shuffle target nonland permanent an opponent controls with mana value X or less into its owner's library."));
}

bool CTeferiAkosaOfZhalfirCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 2);

	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		if (!pCard->GetCardType().IsCreature())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Discard %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.empty())
	{
		DiscardCards(GetGame(), pController, 2);
		return true;
	}
	SelectionEntry entry;
	entry.dwContext = 0;
	entry.strText = _T("Discard two cards");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController, 1);
	return true;
}

bool CTeferiAkosaOfZhalfirCard::BeforeShuffle(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (!pTarget)
		return false;

	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!pCard->GetCardType().IsCreature() || pCard->GetOrientation()->IsTapped())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Tap %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.empty())
	{
		// X is 0
		if (pTarget->GetZoneId() == ZoneId::Battlefield && pTarget->GetConvertedManaCost() == 0)
		{
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others, pController).ApplyTo(pTarget);
			pTarget->GetOwner()->GetZoneById(ZoneId::Library)->Shuffle();
		}
		return false;
	}
	m_Selection.AddSelectionRequest(entries, 0, (int)entries.size(), this, pController, 2, (DWORD)pTarget);
	return false;
}

void CTeferiAkosaOfZhalfirCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	if (dwContext1 == 1)
	{
		// Discard a creature card or two cards
		for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
			if (it->bSelected)
			{
				CCard* pCard = (CCard*)it->dwContext;
				if (pCard && pCard->GetZoneId() == ZoneId::Hand)
					CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pSelectionPlayer).ApplyTo(pCard);
				else
					DiscardCards(GetGame(), pSelectionPlayer, 2);
				return;
			}
		return;
	}

	// Tap the chosen creatures, then shuffle the target
	int nTapped = 0;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && !pCard->GetOrientation()->IsTapped())
			{
				CCardOrientationModifier(TRUE).ApplyTo(pCard);
				++nTapped;
			}
		}

	CCard* pTarget = (CCard*)dwContext2;
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield && (int)pTarget->GetConvertedManaCost() <= nTapped)
	{
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pTarget);
		pTarget->GetOwner()->GetZoneById(ZoneId::Library)->Shuffle();
	}
}

//____________________________________________________________________________
//
CWrennAndRealmbreakerCard::CWrennAndRealmbreakerCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Wrenn and Realmbreaker"), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, PlaneswalkerType::Wrenn, 4)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CWrennAndRealmbreakerCard::OnSelected))
{
	// Lands you control have "{T}: Add one mana of any color." (as Dryad of the Ilysian Grove)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CardTypeComparer(CardType::_Land, false),
				Power(+0), Life(+0), CreatureKeyword::Null));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CWrennAndRealmbreakerCard::CreateAbility1)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CWrennAndRealmbreakerCard::CreateAbility2)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CWrennAndRealmbreakerCard::CreateAbility3)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CWrennAndRealmbreakerCard::CreateAbility4)));
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CWrennAndRealmbreakerCard::CreateAbility5)));
		AddAbility(cpAbility.GetPointer());
	}

	// +1: Up to one target land you control becomes a 3/3 Elemental creature with vigilance, hexproof, and haste until your next turn.
	// It's still a land. (Elemental (BG) in ATokens)
	CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, +1, new CardTypeComparer(CardType::_Land, false), FALSE,
		Characteristic::Positive, &CWrennAndRealmbreakerCard::BeforeAnimate);
	pAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	pAbility->GetTargeting()->SetSubjectCount(0, 1);
	pAbility->SetAbilityText(_T("+1: Up to one target land you control becomes a 3/3 Elemental creature with vigilance, hexproof, and haste until your next turn."));

	// -2: Mill three cards. You may put a permanent card from among the milled cards into your hand.
	AddLoyaltyAbility(this, -2, _T("-2: Mill three cards. You may put a permanent card from among the milled cards into your hand."),
		&CWrennAndRealmbreakerCard::BeforeMill);

	// -7: You get an emblem with "You may play lands and cast permanent spells from your graveyard."
	AddEmblemLoyaltyAbility(this, -7, _T("Wrenn and Realmbreaker Emblem"), 61194,
		_T("-7: You get an emblem with \"You may play lands and cast permanent spells from your graveyard.\" Activates"));
}

counted_ptr<CAbility> CWrennAndRealmbreakerCard::CreateAbility1(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, WHITE_MANA_TEXT);
}

counted_ptr<CAbility> CWrennAndRealmbreakerCard::CreateAbility2(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, BLUE_MANA_TEXT);
}

counted_ptr<CAbility> CWrennAndRealmbreakerCard::CreateAbility3(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, BLACK_MANA_TEXT);
}

counted_ptr<CAbility> CWrennAndRealmbreakerCard::CreateAbility4(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, RED_MANA_TEXT);
}

counted_ptr<CAbility> CWrennAndRealmbreakerCard::CreateAbility5(CCard* pCard)
{
	return CreateBasicLandManaAbility(pCard, GREEN_MANA_TEXT);
}

bool CWrennAndRealmbreakerCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pLand = GetFirstCardTarget(pAction);
	if (!pLand || pLand->GetZoneId() != ZoneId::Battlefield || pLand->GetIsAlsoA() || pLand->GetCardType().IsCreature())
		return false;

	CPlayer* pController = pAction->GetController();
	ApplyUntilYourNextTurn(pLand, new CCardIsAlsoAModifier(_T("Elemental (BG)"), 64209, pController), pController);
	// (the hexproof on the land itself)
	ApplyUntilYourNextTurn(pLand, new CCardKeywordModifier(CardKeyword::Hexproof, TRUE, FALSE), pController);
	return false;
}

bool CWrennAndRealmbreakerCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	std::vector<CCard*> milled;
	for (int i = pLibrary->GetSize() - 1; i >= 0 && (int)milled.size() < 3; --i)
		milled.push_back(pLibrary->GetAt(i));
	Mill(pController, 3);

	std::vector<SelectionEntry> entries;
	for (size_t i = 0; i < milled.size(); ++i)
	{
		CCard* pCard = milled[i];
		if (pCard->GetZoneId() != ZoneId::Graveyard || !(pCard->GetCardType() & CardType::_Permanent).Any())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into your hand"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return true;
}

void CWrennAndRealmbreakerCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
				CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		}
}

//____________________________________________________________________________
//
CAstralWingspanCard::CAstralWingspanCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Astral Wingspan"), nID,
		_T("4") BLUE_MANA_TEXT,
		Power(+2), Life(+2), CreatureKeyword::Flying)
{
	// Convoke
	// Not implemented: an Aura can't have the versions of Convoke (they aren't enchant spells).

	// When this Aura enters, draw a card.
	AddEnterTrigger(this, &CAstralWingspanCard::BeforeDraw);
}

bool CAstralWingspanCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBlightedBurgeoningCard::CBlightedBurgeoningCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Blighted Burgeoning"), CardType::EnchantLand, nID)
{
	// Enchant land. Whenever enchanted land is tapped for mana, its controller adds an additional one mana of any color. (as Gift of
	// Paradise and Fertile Ground)
	counted_ptr<CAbilityEnchant> cpSpell(
		::CreateObject<CAbilityEnchant>(this,
			_T("2") GREEN_MANA_TEXT,
			new CardTypeComparer(CardType::_Land, false),
			CAbilityEnchant::CreateAbilityCallback(this, &CBlightedBurgeoningCard::CreateEnchantAbility),
			CAbilityEnchant::AdditionType::ToEnchantCard));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	AddSpell(cpSpell.GetPointer());

	// When this Aura enters, incubate 2.
	AddEnterTrigger(this, &CBlightedBurgeoningCard::BeforeIncubate);
}

counted_ptr<CAbility> CBlightedBurgeoningCard::CreateEnchantAbility(CCard* pEnchantedCard, CCard* pEnchantCard, ContextValue_& contextValue)
{
	typedef
		TTriggeredAbility< CTriggeredProdManaAbility, CWhenSelfTappedForMana > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(pEnchantCard, pEnchantedCard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetTriggerToPlayerOption(TriggerToPlayerOption::TriggerToParameter1);
	cpAbility->SetSkipStack(TRUE);
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

bool CBlightedBurgeoningCard::BeforeIncubate(CAbilityAction* pAction)
{
	CIncubateSupport::Incubate(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CCorruptionOfTowashiCard::CCorruptionOfTowashiCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Corruption of Towashi"), CardType::GlobalEnchantment, nID,
		_T("4") BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_nTurn(-1)
{
	// When this enchantment enters, incubate 4.
	AddEnterTrigger(this, &CCorruptionOfTowashiCard::BeforeIncubate);

	// Whenever a permanent you control transforms or a permanent you control enters transformed, you may draw a card. Do this only once
	// each turn. (TRANSFORM_TRIGGER_ID on a permanent you control; partial: not when it enters transformed)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(TRANSFORM_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(this));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCorruptionOfTowashiCard::SetTransformContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCorruptionOfTowashiCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CCorruptionOfTowashiCard::BeforeIncubate(CAbilityAction* pAction)
{
	CIncubateSupport::Incubate(this, pAction->GetController(), 4);
	return true;
}

bool CCorruptionOfTowashiCard::SetTransformContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	// (only once each turn)
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nTurn == nTurn)
		return false;
	m_nTurn = nTurn;
	return true;
}

bool CCorruptionOfTowashiCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CCrystalCarapaceCard::CCrystalCarapaceCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Crystal Carapace"), nID,
		_T("3") GREEN_MANA_TEXT,
		Power(+3), Life(+3), CreatureKeyword::Null)
{
	// Enchanted creature gets +3/+3 and has ward {2}.
	// Partial: without the ward (it can't be granted to another permanent).

	// Cycling {2}
	AddCycling(this, _T("2"));
}

//____________________________________________________________________________
//
CDisturbingConversionCard::CDisturbingConversionCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Disturbing Conversion"), nID,
		_T("1") BLUE_MANA_TEXT,
		Power(+0), Life(+0), CreatureKeyword::Null)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

	// When this Aura enters, each player mills two cards.
	AddEnterTrigger(this, &CDisturbingConversionCard::BeforeMill);

	// Enchanted creature gets -X/-0, where X is the number of cards in its controller's graveyard. (-1/-0 for each number of cards, up
	// to forty)
	for (int i = 1; i <= 40; ++i)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new EnchantedByComparer(this), new MomControllerGraveyardAtLeastComparer(i)),
				Power(-1), Life(+0)));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CDisturbingConversionCard::BeforeMill(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		Mill(GetGame()->GetPlayer(ip), 2);
	return true;
}

//____________________________________________________________________________
//
CFailedConversionCard::CFailedConversionCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Failed Conversion"), nID,
		_T("4") BLACK_MANA_TEXT,
		Power(-4), Life(-4), CreatureKeyword::Null)
{
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

	// When enchanted creature dies, surveil 2. (as Infernal Scarring)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFailedConversionCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFailedConversionCard::BeforeSurveil));
	AddAbility(cpAbility.GetPointer());
}

bool CFailedConversionCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard == GetEnchantedOn();
}

bool CFailedConversionCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGiftOfCompleationCard::CGiftOfCompleationCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Gift of Compleation"), CardType::GlobalEnchantment, nID,
		_T("1") BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, incubate 3.
	AddEnterTrigger(this, &CGiftOfCompleationCard::BeforeIncubate);

	// Whenever a Phyrexian you control dies, surveil 1.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
		new AndCardComparer(new AnyCreatureComparer, new CreatureTypeComparer(CREATURE_TYPE(Phyrexian), false)));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGiftOfCompleationCard::BeforeSurveil));
	AddAbility(cpAbility.GetPointer());
}

bool CGiftOfCompleationCard::BeforeIncubate(CAbilityAction* pAction)
{
	CIncubateSupport::Incubate(this, pAction->GetController(), 3);
	return true;
}

bool CGiftOfCompleationCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CPhyrexianAwakeningCard::CPhyrexianAwakeningCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Phyrexian Awakening"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, incubate 4.
	AddEnterTrigger(this, &CPhyrexianAwakeningCard::BeforeIncubate);

	// Phyrexians you control have vigilance.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new CreatureTypeComparer(CREATURE_TYPE(Phyrexian), false),
			Power(+0), Life(+0), CreatureKeyword::Vigilance));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

bool CPhyrexianAwakeningCard::BeforeIncubate(CAbilityAction* pAction)
{
	CIncubateSupport::Incubate(this, pAction->GetController(), 4);
	return true;
}

//____________________________________________________________________________
//
CRealmbreakersGraspCard::CRealmbreakersGraspCard(CGame* pGame, UINT nID)
	: CNeoAuraBase(pGame, _T("Realmbreaker's Grasp"), nID, _T("1") WHITE_MANA_TEXT, 0, 0,
		CreatureKeyword::CantAttack | CreatureKeyword::CantBlock, Characteristic::Negative)
	, m_CardFilter(_T("enchanted by this"), _T("enchanted by this"), new EnchantedByComparer(this))
{
	// Enchant artifact or creature. Enchanted permanent can't attack or block, and its activated abilities can't be activated unless
	// they're mana abilities. (as Demotion and Arrest; partial: only while it's a creature, and its mana abilities can't be activated
	// either)
	CCantActivateAbilitiesModifier* pModifier = new CCantActivateAbilitiesModifier(pGame, &m_CardFilter);
	m_pBonus->GetCreatureKeywordMod().LinkCardModifier(pModifier);
}

//____________________________________________________________________________
//
CSculptedPerfectionCard::CSculptedPerfectionCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Sculpted Perfection"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, incubate 2.
	AddEnterTrigger(this, &CSculptedPerfectionCard::BeforeIncubate);

	// Phyrexians you control get +1/+1.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new CreatureTypeComparer(CREATURE_TYPE(Phyrexian), false),
			Power(+1), Life(+1)));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

bool CSculptedPerfectionCard::BeforeIncubate(CAbilityAction* pAction)
{
	CIncubateSupport::Incubate(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CSealFromExistenceCard::CSealFromExistenceCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Seal from Existence"), CardType::GlobalEnchantment, nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Ward(this)
{
	// Ward {3}
	m_Ward.SetManaCost(_T("3"));

	// When this enchantment enters, exile target nonland permanent an opponent controls until this enchantment leaves the battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSealFromExistenceCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();

	AddLeaveTrigger(this, &CSealFromExistenceCard::BeforeReturn);
}

bool CSealFromExistenceCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CSealFromExistenceCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTangledSkylineCard::CTangledSkylineCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Tangled Skyline"), CardType::GlobalEnchantment, nID,
		_T("4") GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, you gain 5 life and incubate 5.
	AddEnterTrigger(this, &CTangledSkylineCard::BeforeIncubate);

	// Phyrexians you control have reach.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new CreatureTypeComparer(CREATURE_TYPE(Phyrexian), false),
			Power(+0), Life(+0), CreatureKeyword::Reach));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

bool CTangledSkylineCard::BeforeIncubate(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 5);
	CIncubateSupport::Incubate(this, pAction->GetController(), 5);
	return true;
}

//____________________________________________________________________________
//
CTributeToTheWorldTreeCard::CTributeToTheWorldTreeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Tribute to the World Tree"), CardType::GlobalEnchantment, nID,
		GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
{
	// Whenever a creature you control enters, draw a card if its power is 3 or greater. Otherwise, put two +1/+1 counters on it.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTributeToTheWorldTreeCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTributeToTheWorldTreeCard::BeforeTribute));
	AddAbility(cpAbility.GetPointer());
}

bool CTributeToTheWorldTreeCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CTributeToTheWorldTreeCard::BeforeTribute(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>((CCard*)GetTriggerValue1(pAction));
	if (!pCreature)
		return true;
	int nPower = GET_INTEGER(pCreature->GetLastKnownPower());	// (the power on the battlefield, or the last known one)
	if (nPower >= 3)
		DrawCards(GetGame(), pAction->GetController(), 1);
	else if (pCreature->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(pCreature);
	return true;
}

//____________________________________________________________________________
//
CBeamtownBeatstickCard::CBeamtownBeatstickCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Beamtown Beatstick"), CardType::Artifact | CardType::Equipment, nID,
		RED_MANA_TEXT, AbilityType::Artifact)
{
	// Equipped creature gets +1/+0 and has menace. Equip {2}
	AddSimpleEquip(this, _T("2"), 1, 0, CreatureKeyword::CantBeBlockedBy1);

	// Whenever equipped creature deals combat damage to a player or battle, create a Treasure token.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new EquippedByComparer(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBeamtownBeatstickCard::BeforeTreasure));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlaneswalkerEventCallback, &CWhenDamageDealt::SetPlaneswalkerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new EquippedByComparer(this));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBeamtownBeatstickCard::SetBattleContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBeamtownBeatstickCard::BeforeTreasure));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CBeamtownBeatstickCard::SetBattleContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CPlaneswalkerCard* pPlaneswalker, Damage damage) const
{
	return pPlaneswalker && (pPlaneswalker->GetCardType() & CardType::Battle).Any();
}

bool CBeamtownBeatstickCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBladedBattleFanCard::CBladedBattleFanCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Bladed Battle-Fan"), CardType::Artifact | CardType::Equipment, nID,
		_T("1") BLACK_MANA_TEXT, AbilityType::Artifact)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Equipped creature gets +1/+0. Equip {1}
	AddSimpleEquip(this, _T("1"), 1, 0, CreatureKeyword::Null);

	// When this Equipment enters, attach it to target creature you control. That creature gains indestructible until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CBladedBattleFanCard::BeforeAttach, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CBladedBattleFanCard::BeforeAttach(CAbilityAction* pAction)
{
	CCard* pCreature = pAction->GetAssociatedCard();
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return false;
	AttachEquipment(this, pCreature);
	GainCardKeyword(pCreature, CardKeyword::Indestructible);
	return false;
}

//____________________________________________________________________________
//
CFlywheelRacerCard::CFlywheelRacerCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Flywheel Racer"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
	, m_Crew(this)
{
	// Vigilance (the creature it becomes). Crew 1
	m_Crew.AddCrewAbility(1, _T("Flywheel Racer (Vehicle)"), 64210);

	// {T}: Add one mana of any color. Activate only if this permanent is a creature.
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, colors[i]));
		cpAbility->AddTapCost();
		AddPlayableIf(this, cpAbility.GetPointer(), &CFlywheelRacerCard::IsCreature);
		AddAbility(cpAbility.GetPointer());
	}
}

BOOL CFlywheelRacerCard::IsCreature(BOOL bIncludeTricks)
{
	// (a crewed Vehicle is its creature, an IsAlsoA token)
	return GetIsAlsoA() != NULL || GetCardType().IsCreature();
}

//____________________________________________________________________________
//
CKorHalberdCard::CKorHalberdCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Kor Halberd"), CardType::Artifact | CardType::Equipment, nID,
		WHITE_MANA_TEXT, AbilityType::Artifact)
{
	// Equipped creature gets +1/+1 and has vigilance. Equip {1}
	AddSimpleEquip(this, _T("1"), 1, 1, CreatureKeyword::Vigilance);
}

//____________________________________________________________________________
//
CMaraudingDreadshipCard::CMaraudingDreadshipCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Marauding Dreadship"), CardType::Artifact, nID,
		_T("2") RED_MANA_TEXT, AbilityType::Artifact)
	, m_Crew(this)
{
	// Haste (the creature it becomes). Crew 2
	m_Crew.AddCrewAbility(2, _T("Marauding Dreadship (Vehicle)"), 64211);

	// When this Vehicle enters, incubate 2.
	AddEnterTrigger(this, &CMaraudingDreadshipCard::BeforeIncubate);
}

bool CMaraudingDreadshipCard::BeforeIncubate(CAbilityAction* pAction)
{
	CIncubateSupport::Incubate(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CMirranBanesplitterCard::CMirranBanesplitterCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Mirran Banesplitter"), CardType::Artifact | CardType::Equipment, nID,
		RED_MANA_TEXT, AbilityType::Artifact)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Equipped creature gets +2/+0. Equip {3}
	AddSimpleEquip(this, _T("3"), 2, 0, CreatureKeyword::Null);

	// When this Equipment enters, attach it to target creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CMirranBanesplitterCard::BeforeAttach, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CMirranBanesplitterCard::BeforeAttach(CAbilityAction* pAction)
{
	CCard* pCreature = pAction->GetAssociatedCard();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		AttachEquipment(this, pCreature);
	return false;
}

//____________________________________________________________________________
//
bool COzolithTheShatteredSpireCard::s_bAdding = false;

COzolithTheShatteredSpireCard::COzolithTheShatteredSpireCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Ozolith, the Shattered Spire"), CardType::_LegendaryArtifact, nID,
		_T("1") GREEN_MANA_TEXT, AbilityType::Artifact)
{
	// If one or more +1/+1 counters would be put on an artifact or creature you control, that many plus one +1/+1 counters are put
	// on it instead. (as Hardened Scales: there are no replacement effects on counters; whenever +1/+1 counters are put on an
	// artifact or creature you control, one more is put on it, without the stack)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().SetOnIncreaseOnly(TRUE);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &COzolithTheShatteredSpireCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// {1}{G}, {T}: Put a +1/+1 counter on target artifact or creature you control. Activate only as a sorcery.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1") GREEN_MANA_TEXT,
				new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)), FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardCounterModifier(_T("+1/+1"), +1));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddAbility(cpAbility.GetPointer());
	}

	// Cycling {2}
	AddCycling(this, _T("2"));
}

bool COzolithTheShatteredSpireCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name,
	int old, int n_value)
{
	// The extra counter is put here (the ability itself doesn't trigger)
	if (s_bAdding || !pFromCard || n_value <= old || _tcscmp(name, _T("+1/+1")) != 0)
		return false;
	if (!(pFromCard->GetCardType().IsCreature() || (pFromCard->GetCardType() & CardType::Artifact).Any()) ||
		pFromCard->GetZoneId() != ZoneId::Battlefield || GetZoneId() != ZoneId::Battlefield)
		return false;
	s_bAdding = true;
	CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pFromCard);
	s_bAdding = false;
	return false;
}

//____________________________________________________________________________
//
CRamosianGreatswordCard::CRamosianGreatswordCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Ramosian Greatsword"), CardType::Artifact | CardType::Equipment, nID,
		_T("4") RED_MANA_TEXT, AbilityType::Artifact)
{
	// Convoke (partial: the creatures only pay generic mana, as Guilds of Ravnica)
	AddConvokeSpells(this, 4, RED_MANA_TEXT, &CRamosianGreatswordCard::AddConvokeSpell, 1);

	// Equipped creature gets +3/+1 and has trample. Equip {2}
	AddSimpleEquip(this, _T("2"), 3, 1, CreatureKeyword::Trample);
}

void CRamosianGreatswordCard::AddConvokeSpell(LPCTSTR strCost, int nTapped)
{
	counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), strCost, TRUE));
	SetConvoke(cpSpell.GetPointer(), nTapped);
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CRealmbreakerTheInvasionTreeCard::CRealmbreakerTheInvasionTreeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Realmbreaker, the Invasion Tree"), CardType::_LegendaryArtifact, nID,
		_T("3"), AbilityType::Artifact)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CRealmbreakerTheInvasionTreeCard::OnSelected))
	, m_PraetorFilter(_T("a Praetor card"), _T("Praetor cards"), new CreatureTypeComparer(CREATURE_TYPE(Praetor), false))
{
	// {2}, {T}: Target opponent mills three cards. Put a land card from their graveyard onto the battlefield tapped under your control.
	// It gains "If this land would leave the battlefield, exile it instead of putting it anywhere else." (partial: only instead of going
	// to a graveyard)
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), FALSE_CARD_COMPARER, TRUE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetIncludeOpponentPlayersOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetAbilityText(_T("Target opponent mills three cards; put a land card from their graveyard onto the battlefield under your control. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRealmbreakerTheInvasionTreeCard::BeforeMill));
		AddAbility(cpAbility.GetPointer());
	}

	// {10}, {T}, Sacrifice Realmbreaker: Search your library for any number of Praetor cards, put them onto the battlefield, then shuffle.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("10")));
		cpAbility->AddTapCost();
		cpAbility->AddSacrificeCost();
		cpAbility->SetAbilityText(_T("Search your library for any number of Praetor cards and put them onto the battlefield. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRealmbreakerTheInvasionTreeCard::BeforeSearch));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CRealmbreakerTheInvasionTreeCard::BeforeMill(CAbilityAction* pAction)
{
	CTargetSpellAction* pTargetAction = dynamic_cast<CTargetSpellAction*>(pAction);
	if (!pTargetAction)
		return false;
	CPlayerContainer players;
	pTargetAction->GetTargetGroup().GetPlayerSubjects(players);
	if (players.GetSize() == 0)
		return false;
	CPlayer* pOpponent = players.GetAt(0);
	Mill(pOpponent, 3);

	CZone* pGraveyard = pOpponent->GetZoneById(ZoneId::Graveyard);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCard* pCard = pGraveyard->GetAt(i);
		if (!(pCard->GetCardType() & CardType::_Land).Any())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s onto the battlefield"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return false;
}

void CRealmbreakerTheInvasionTreeCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pLand = (CCard*)it->dwContext;
			if (!pLand || pLand->GetZoneId() != ZoneId::Graveyard)
				return;
			CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer);
			pModifier.SetToPlayer(pSelectionPlayer);
			pModifier.SetTapped(TRUE);
			pModifier.ApplyTo(pLand);
			if (pLand->GetZoneId() == ZoneId::Battlefield)
			{
				CReplacementKeywordModifier pExile;
				pExile.GetModifier().SetOneTurnOnly(FALSE);
				pExile.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
				pExile.ApplyTo(pLand);
			}
			return;
		}
}

bool CRealmbreakerTheInvasionTreeCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 60, &m_PraetorFilter, FALSE);
	return true;
}

//____________________________________________________________________________
//
CSwordOfOnceAndFutureCard::CSwordOfOnceAndFutureCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Sword of Once and Future"), CardType::Artifact | CardType::Equipment, nID,
		_T("3"), AbilityType::Artifact)
{
	// Equipped creature gets +2/+2 and has protection from blue and from black. Equip {2} (as Sword of Fire and Ice)
	CEquipAbility* pEquip = AddSimpleEquip(this, _T("2"), 2, 2, CreatureKeyword::Null);
	{
		CCardKeywordModifier* pModifier = new CCardKeywordModifier;
		pModifier->GetModifier().SetToAdd(CardKeyword::ProtectionFromBlue);
		pModifier->GetModifier().SetOneTurnOnly(FALSE);
		pEquip->AddCardModifier(pModifier);
	}
	{
		CCardKeywordModifier* pModifier = new CCardKeywordModifier;
		pModifier->GetModifier().SetToAdd(CardKeyword::ProtectionFromBlack);
		pModifier->GetModifier().SetOneTurnOnly(FALSE);
		pEquip->AddCardModifier(pModifier);
	}

	// Whenever equipped creature deals combat damage to a player, surveil 2. Then you may cast an instant or sorcery spell with mana
	// value 2 or less from your graveyard without paying its mana cost. If that spell would be put into your graveyard, exile it
	// instead. (partial: only surveil 2; a card can't be cast without paying its cost during a resolution)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new EquippedByComparer(this));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSwordOfOnceAndFutureCard::BeforeSurveil));
	AddAbility(cpAbility.GetPointer());
}

bool CSwordOfOnceAndFutureCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CUrnOfGodfireCard::CUrnOfGodfireCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Urn of Godfire"), CardType::Artifact, nID,
		_T("1"), AbilityType::Artifact)
{
	// {2}: Add one mana of any color.
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T("2"), AbilityType::Activated, colors[i]));
		AddAbility(cpAbility.GetPointer());
	}

	// {6}, {T}, Sacrifice this artifact: Destroy target creature or enchantment.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("6"),
			new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::_Enchantment, false)), FALSE));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("Destroy target creature or enchantment. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUrnOfGodfireCard::BeforeDestroy));
	AddAbility(cpAbility.GetPointer());
}

bool CUrnOfGodfireCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pTarget, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CAtraxasFallCard::CAtraxasFallCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Atraxa's Fall"), CardType::Sorcery, nID)
{
	// Destroy target artifact, battle, enchantment, or creature with flying.
	AddMoveSorcery(this, _T("1") GREEN_MANA_TEXT,
		new OrCardComparer(new CardTypeComparer(CardType::Artifact | CardType::Battle | CardType::_Enchantment, false),
			new AndCardComparer(new AnyCreatureComparer, new CreatureKeywordComparer(CreatureKeyword::Flying, false))),
		ZoneId::Graveyard, MoveType::Destroy);
}

//____________________________________________________________________________
//
CBreachTheMultiverseCard::CBreachTheMultiverseCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Breach the Multiverse"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CBreachTheMultiverseCard::OnSelected))
{
	// Each player mills ten cards. For each player, choose a creature or planeswalker card in that player's graveyard. Put those cards
	// onto the battlefield under your control. Then each creature you control becomes a Phyrexian in addition to its other types.
	// (the cards are put onto the battlefield one player after another)
	AddSorcery(this, _T("5") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CBreachTheMultiverseCard::BeforeMill);
}

bool CBreachTheMultiverseCard::BeforeMill(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		Mill(GetGame()->GetPlayer(ip), 10);
	AskPlayer(pAction->GetController(), 0);
	return true;
}

void CBreachTheMultiverseCard::AskPlayer(CPlayer* pController, int nPlayer)
{
	for (; nPlayer < GetGame()->GetPlayerCount(); ++nPlayer)
	{
		CZone* pGraveyard = GetGame()->GetPlayer(nPlayer)->GetZoneById(ZoneId::Graveyard);
		std::vector<SelectionEntry> entries;
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
		{
			CCard* pCard = pGraveyard->GetAt(i);
			if (!pCard->GetCardType().IsCreature() && !(pCard->GetCardType() & CardType::Planeswalker).Any())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Put %s onto the battlefield"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
		if (!entries.empty())
		{
			m_Selection.AddSelectionRequest(entries, 1, 1, this, pController, (DWORD)nPlayer);
			return;
		}
	}
	FinishBreach(pController);
}

void CBreachTheMultiverseCard::FinishBreach(CPlayer* pController)
{
	// Each creature you control becomes a Phyrexian in addition to its other types.
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pBattlefield->GetAt(i));
		if (pCreature && pCreature->GetCardType().IsCreature())
			CCreatureTypeModifier(SingleCreatureType::Phyrexian, TRUE).ApplyTo(pCreature);
	}
}

void CBreachTheMultiverseCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
			{
				CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer);
				pModifier.SetToPlayer(pSelectionPlayer);
				pModifier.ApplyTo(pCard);
			}
		}
	AskPlayer(pSelectionPlayer, (int)dwContext1 + 1);
}

//____________________________________________________________________________
//
CEyesOfGitaxiasCard::CEyesOfGitaxiasCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Eyes of Gitaxias"), CardType::Sorcery, nID)
{
	// Incubate 3. Draw a card.
	AddSorcery(this, _T("2") BLUE_MANA_TEXT, &CEyesOfGitaxiasCard::BeforeResolve);
}

bool CEyesOfGitaxiasCard::BeforeResolve(CAbilityAction* pAction)
{
	CIncubateSupport::Incubate(this, pAction->GetController(), 3);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CFurnaceReinsCard::CFurnaceReinsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Furnace Reins"), CardType::Sorcery, nID)
{
	// Gain control of target creature until end of turn. Untap that creature. Until end of turn, it gains haste and "Whenever this
	// creature deals combat damage to a player or battle, create a Treasure token."
	// Partial: without the Treasure ability (a triggered ability can't be granted until end of turn).
	AddCreatureSorcery(this, _T("2") RED_MANA_TEXT, Characteristic::Negative, &CFurnaceReinsCard::BeforeControl);
}

bool CFurnaceReinsCard::BeforeControl(CAbilityAction* pAction)
{
	GainControlUntilEndOfTurn(this, GetFirstCardTarget(pAction));
	return false;
}

//____________________________________________________________________________
//
CGlisteningDawnCard::CGlisteningDawnCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Glistening Dawn"), CardType::Sorcery, nID)
{
	// Incubate X twice, where X is the number of lands you control.
	AddSorcery(this, _T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, &CGlisteningDawnCard::BeforeResolve);
}

bool CGlisteningDawnCard::BeforeResolve(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nX = CCardFilter::GetFilter(_T("lands"))->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	CIncubateSupport::Incubate(this, pController, nX);
	CIncubateSupport::Incubate(this, pController, nX);
	return true;
}

//____________________________________________________________________________
//
CGlisteningDelugeCard::CGlisteningDelugeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Glistening Deluge"), CardType::Sorcery, nID)
{
	// All creatures get -1/-1 until end of turn. Creatures that are green and/or white get an additional -2/-2 until end of turn.
	AddSorcery(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CGlisteningDelugeCard::BeforeResolve);
}

bool CGlisteningDelugeCard::BeforeResolve(CAbilityAction* pAction)
{
	std::vector<CCard*> creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (pBattlefield->GetAt(i)->GetCardType().IsCreature())
				creatures.push_back(pBattlefield->GetAt(i));
	}
	for (size_t i = 0; i < creatures.size(); ++i)
	{
		BOOL bGreenWhite = (creatures[i]->GetCardType() & (CardType::Green | CardType::White)).Any();
		int nDelta = bGreenWhite ? -3 : -1;
		PumpCreature(creatures[i], nDelta, nDelta);
	}
	return true;
}

//____________________________________________________________________________
//
CIntoTheFireCard::CIntoTheFireCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Into the Fire"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CIntoTheFireCard::OnSelected))
{
	// Choose one -
	// - Into the Fire deals 2 damage to each creature, planeswalker, and battle.
	CGenericSpell* pSpell = AddSorcery(this, _T("2") RED_MANA_TEXT, &CIntoTheFireCard::BeforeDamage);
	pSpell->SetAbilityText(_T("Into the Fire deals 2 damage to each creature, planeswalker, and battle. Casts"));

	// - Put any number of cards from your hand on the bottom of your library, then draw that many cards plus one.
	pSpell = AddSorcery(this, _T("2") RED_MANA_TEXT, &CIntoTheFireCard::BeforeCycle);
	pSpell->SetAbilityText(_T("Put any number of cards from your hand on the bottom of your library, then draw that many cards plus one. Casts"));
}

bool CIntoTheFireCard::BeforeDamage(CAbilityAction* pAction)
{
	std::vector<CCard*> permanents;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard->GetCardType().IsCreature() || (pCard->GetCardType() & (CardType::Planeswalker | CardType::Battle)).Any())
				permanents.push_back(pCard);
		}
	}
	for (size_t i = 0; i < permanents.size(); ++i)
		DealDamageToCreatureOrPlaneswalker(this, permanents[i], 2);
	return true;
}

bool CIntoTheFireCard::BeforeCycle(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		if (pCard == this)
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s on the bottom of your library"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.empty())
	{
		DrawCards(GetGame(), pController, 1);
		return true;
	}
	m_Selection.AddSelectionRequest(entries, 0, (int)entries.size(), this, pController);
	return true;
}

void CIntoTheFireCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int nCount = 0;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Hand)
			{
				CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Hand, ZoneId::Library, TRUE, MoveType::Others, pSelectionPlayer);
				pModifier.SetToTop(FALSE);
				pModifier.ApplyTo(pCard);
				++nCount;
			}
		}
	DrawCards(GetGame(), pSelectionPlayer, nCount + 1);
}

//____________________________________________________________________________
//
CLithomanticBarrageCard::CLithomanticBarrageCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Lithomantic Barrage"), CardType::Sorcery, nID)
{
	// This spell can't be countered.
	GetCardKeyword()->AddCantBeCountered(FALSE);

	// Lithomantic Barrage deals 1 damage to target creature or planeswalker. It deals 5 damage instead if that target is white and/or
	// blue.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLithomanticBarrageCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CLithomanticBarrageCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (!pTarget)
		return false;
	int nDamage = (pTarget->GetCardType() & (CardType::White | CardType::Blue)).Any() ? 5 : 1;
	DealDamageToCreatureOrPlaneswalker(this, pTarget, nDamage);
	return false;
}

//____________________________________________________________________________
//
CNahirisWarcraftingCard::CNahirisWarcraftingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Nahiri's Warcrafting"), CardType::Sorcery, nID)
{
	// Nahiri's Warcrafting deals 5 damage to target creature, planeswalker, or battle. Look at the top X cards of your library, where X
	// is the excess damage dealt this way. You may exile one of those cards. Put the rest on the bottom of your library in a random
	// order. You may play the exiled card this turn.
	// Partial: only the damage (the exiled card can't be played).
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") RED_MANA_TEXT RED_MANA_TEXT, NewAnyTargetComparer(), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNahirisWarcraftingCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CNahirisWarcraftingCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, GetFirstCardTarget(pAction), 5);
	return false;
}

//____________________________________________________________________________
//
CRalsReinforcementsCard::CRalsReinforcementsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ral's Reinforcements"), CardType::Sorcery, nID)
{
	// Create two 1/1 blue and red Elemental creature tokens.
	AddSorcery(this, _T("1") RED_MANA_TEXT, &CRalsReinforcementsCard::BeforeResolve);
}

bool CRalsReinforcementsCard::BeforeResolve(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Elemental (BH)"), 55273, 2).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CRenderInertCard::CRenderInertCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Render Inert"), CardType::Sorcery, nID)
{
	// Remove up to five counters from target permanent. Draw a card. (the first counters of the permanent)
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("2") BLACK_MANA_TEXT, new TrueCardComparer, FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRenderInertCard::BeforeResolve));
	AddSpell(cpSpell.GetPointer());
}

bool CRenderInertCard::BeforeResolve(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
	{
		std::vector<std::pair<CString, int> > counters;
		pTarget->GetCounterContainer()->ForEachCounter([&counters](Counter* pCounter)
		{
			if (pCounter->GetCount() > 0)
				counters.push_back(std::make_pair(pCounter->GetName(), pCounter->GetCount()));
		});
		int nLeft = 5;
		for (size_t i = 0; i < counters.size() && nLeft > 0; ++i)
		{
			int nRemove = counters[i].second < nLeft ? counters[i].second : nLeft;
			CCardCounterModifier(counters[i].first, -nRemove).ApplyTo(pTarget);
			nLeft -= nRemove;
		}
	}
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CSearingBarbCard::CSearingBarbCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Searing Barb"), CardType::Sorcery, nID)
{
	// Searing Barb deals 2 damage to any target. If it's a creature, it can't block this turn. Incubate 1.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("2") RED_MANA_TEXT, NewAnyTargetComparer(), TRUE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSearingBarbCard::BeforeResolve));
	AddSpell(cpSpell.GetPointer());
}

bool CSearingBarbCard::BeforeResolve(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
	{
		DealDamageToCreatureOrPlaneswalker(this, pTarget, 2);
		if (pTarget->GetZoneId() == ZoneId::Battlefield && pTarget->GetCardType().IsCreature())
			PumpCreature(pTarget, 0, 0, CreatureKeyword::CantBlock);
	}
	else
	{
		CTargetSpellAction* pTargetAction = dynamic_cast<CTargetSpellAction*>(pAction);
		if (pTargetAction)
		{
			CPlayerContainer players;
			pTargetAction->GetTargetGroup().GetPlayerSubjects(players);
			for (int i = 0; i < players.GetSize(); ++i)
				DealDamageToPlayer(this, players.GetAt(i), 2);
		}
	}
	CIncubateSupport::Incubate(this, pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CStormTheSeedcoreCard::CStormTheSeedcoreCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Storm the Seedcore"), CardType::Sorcery, nID)
{
	// Distribute four +1/+1 counters among up to four target creatures you control. Creatures you control gain vigilance and trample
	// until end of turn. (partial: the counters are split as evenly as possible among the targets)
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetSubjectCount(0, 4);
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStormTheSeedcoreCard::BeforeResolve));
	AddSpell(cpSpell.GetPointer());
}

bool CStormTheSeedcoreCard::BeforeResolve(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	std::vector<CCard*> legal;
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			legal.push_back(targets.GetAt(i));
	int nCount = (int)legal.size();
	for (int i = 0; i < nCount; ++i)
	{
		int nCounters = 4 / nCount + (i < 4 % nCount ? 1 : 0);
		if (nCounters > 0)
			CCardCounterModifier(_T("+1/+1"), +nCounters).ApplyTo(legal[i]);
	}

	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetCardType().IsCreature())
			PumpCreature(pBattlefield->GetAt(i), 0, 0, CreatureKeyword::Vigilance | CreatureKeyword::Trample);
	return false;
}

//____________________________________________________________________________
//
CSunderTheGatewayCard::CSunderTheGatewayCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sunder the Gateway"), CardType::Sorcery, nID)
{
	// Choose one -
	// - Destroy target nontoken artifact or enchantment an opponent controls. Incubate 2.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") WHITE_MANA_TEXT,
			new AndCardComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false),
				new NegateCardComparer(new CardTypeComparer(CardType::Token, false))), FALSE));
	cpSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetAbilityText(_T("Destroy target nontoken artifact or enchantment an opponent controls. Incubate 2. Casts"));
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSunderTheGatewayCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());

	// - Incubate 2, then transform an Incubator token you control. (the new one)
	CGenericSpell* pSpell = AddSorcery(this, _T("1") WHITE_MANA_TEXT, &CSunderTheGatewayCard::BeforeTransform);
	pSpell->SetAbilityText(_T("Incubate 2, then transform the Incubator token. Casts"));
}

bool CSunderTheGatewayCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pTarget, pAction->GetController());
	CIncubateSupport::Incubate(this, pAction->GetController(), 2);
	return false;
}

bool CSunderTheGatewayCard::BeforeTransform(CAbilityAction* pAction)
{
	CCard* pToken = CIncubateSupport::Incubate(this, pAction->GetController(), 2);
	if (pToken)
		CIncubateSupport::Transform(pToken);
	return true;
}

//____________________________________________________________________________
//
CSunfallCard::CSunfallCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sunfall"), CardType::Sorcery, nID)
{
	// Exile all creatures. Incubate X, where X is the number of creatures exiled this way.
	AddSorcery(this, _T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, &CSunfallCard::BeforeResolve);
}

bool CSunfallCard::BeforeResolve(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	std::vector<CCard*> creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (pBattlefield->GetAt(i)->GetCardType().IsCreature())
				creatures.push_back(pBattlefield->GetAt(i));
	}
	int nExiled = 0;
	for (size_t i = 0; i < creatures.size(); ++i)
	{
		if (creatures[i]->GetZoneId() != ZoneId::Battlefield)
			continue;
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(creatures[i]);
		if (creatures[i]->GetZoneId() != ZoneId::Battlefield)
			++nExiled;
	}
	CIncubateSupport::Incubate(this, pController, nExiled);
	return true;
}

//____________________________________________________________________________
//
CTemporalCleansingCard::CTemporalCleansingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Temporal Cleansing"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTemporalCleansingCard::OnSelected))
{
	// Convoke (partial: the creatures only pay generic mana, as Guilds of Ravnica)
	// The owner of target nonland permanent puts it into their library second from the top or on the bottom.
	AddConvokeSpells(this, 3, BLUE_MANA_TEXT, &CTemporalCleansingCard::AddCleansingSpell);
}

void CTemporalCleansingCard::AddCleansingSpell(LPCTSTR strCost, int nTapped)
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, strCost,
			new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	SetConvoke(cpSpell.GetPointer(), nTapped);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTemporalCleansingCard::BeforeResolve));
	AddSpell(cpSpell.GetPointer());
}

bool CTemporalCleansingCard::BeforeResolve(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText.Format(_T("Put %s second from the top of your library"), pTarget->GetCardName(TRUE));
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText.Format(_T("Put %s on the bottom of your library"), pTarget->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pTarget->GetOwner(), (DWORD)pTarget);
	return false;
}

void CTemporalCleansingCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pTarget = (CCard*)dwContext1;
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CZone* pLibrary = pTarget->GetOwner()->GetZoneById(ZoneId::Library);
			CCountedCardContainer top;
			if (it->dwContext == 1 && pLibrary->GetSize() > 0)
				top.AddCard(pLibrary->GetAt(pLibrary->GetSize() - 1), CardPlacement::Top);

			CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others, pSelectionPlayer);
			pModifier.SetToTop(it->dwContext == 1);
			pModifier.ApplyTo(pTarget);

			// Second from the top: the previous top card goes back on top (as Teferi, Hero of Dominaria)
			if (top.GetSize() > 0)
				pLibrary->ReorderCards(top, CardPlacement::Top);
			return;
		}
}

//____________________________________________________________________________
//
CTraumaticRevelationCard::CTraumaticRevelationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Traumatic Revelation"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTraumaticRevelationCard::OnSelected))
{
	// Target opponent reveals their hand. You may choose a creature or battle card from it. If you do, that player discards that card.
	// If you don't, incubate 3.
	CTargetSpell* pSpell = AddPlayerSorcery(this, _T("1") BLACK_MANA_TEXT, &CTraumaticRevelationCard::BeforeResolve);
	pSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
}

bool CTraumaticRevelationCard::BeforeResolve(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CTargetSpellAction* pTargetAction = dynamic_cast<CTargetSpellAction*>(pAction);
	CPlayerContainer players;
	if (pTargetAction)
		pTargetAction->GetTargetGroup().GetPlayerSubjects(players);
	if (players.GetSize() == 0)
		return false;

	CZone* pHand = players.GetAt(0)->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		if (!pCard->GetCardType().IsCreature() && !(pCard->GetCardType() & CardType::Battle).Any())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("%s discards %s"), (LPCTSTR)players.GetAt(0)->GetPlayerName(), (LPCTSTR)pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.empty())
	{
		CIncubateSupport::Incubate(this, pController, 3);
		return false;
	}
	SelectionEntry entry;
	entry.dwContext = 0;
	entry.strText = _T("Don't choose a card (incubate 3)");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return false;
}

void CTraumaticRevelationCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Hand)
				CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pSelectionPlayer).ApplyTo(pCard);
			else
				CIncubateSupport::Incubate(this, pSelectionPlayer, 3);
			return;
		}
}

//____________________________________________________________________________
//
CAerialBoostCard::CAerialBoostCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Aerial Boost"), CardType::Instant, nID)
{
	// Convoke (partial: the creatures only pay generic mana, as Guilds of Ravnica)
	// Target creature gets +2/+2 and gains flying until end of turn.
	AddConvokeSpells(this, 1, WHITE_MANA_TEXT, &CAerialBoostCard::AddConvokeSpell);
}

void CAerialBoostCard::AddConvokeSpell(LPCTSTR strCost, int nTapped)
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, strCost, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	SetConvoke(cpSpell.GetPointer(), nTapped);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAerialBoostCard::BeforePump));
	AddSpell(cpSpell.GetPointer());
}

bool CAerialBoostCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(GetFirstCardTarget(pAction), 2, 2, CreatureKeyword::Flying);
	return false;
}

//____________________________________________________________________________
//
CAngelicInterventionCard::CAngelicInterventionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Angelic Intervention"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CAngelicInterventionCard::OnSelected))
	, m_ColorlessFilter(_T("a colorless card"), _T("colorless cards"), new ColorlessComparer)
{
	// Target creature or planeswalker you control gains protection from colorless or from the color of your choice until end of turn.
	// If it's a creature, put a +1/+1 counter on it.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") WHITE_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), FALSE));
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAngelicInterventionCard::BeforeProtect));
	AddSpell(cpSpell.GetPointer());
}

bool CAngelicInterventionCard::BeforeProtect(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (!pTarget)
		return false;

	LPCTSTR texts[] = { _T("Protection from white"), _T("Protection from blue"), _T("Protection from black"), _T("Protection from red"),
		_T("Protection from green"), _T("Protection from colorless") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 6; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = i;
		entry.strText = texts[i];
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), (DWORD)pTarget);
	return false;
}

void CAngelicInterventionCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pTarget = (CCard*)dwContext1;
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			switch (it->dwContext)
			{
			case 0: pTarget->GetCardKeyword()->AddProtection(CardKeyword::ProtectionFromWhite, TRUE); break;
			case 1: pTarget->GetCardKeyword()->AddProtection(CardKeyword::ProtectionFromBlue, TRUE); break;
			case 2: pTarget->GetCardKeyword()->AddProtection(CardKeyword::ProtectionFromBlack, TRUE); break;
			case 3: pTarget->GetCardKeyword()->AddProtection(CardKeyword::ProtectionFromRed, TRUE); break;
			case 4: pTarget->GetCardKeyword()->AddProtection(CardKeyword::ProtectionFromGreen, TRUE); break;
			default: pTarget->GetCardKeyword()->AddSpecialProtection(TRUE, &m_ColorlessFilter); break;
			}
			if (pTarget->GetCardType().IsCreature())
				CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pTarget);
			return;
		}
}

//____________________________________________________________________________
//
CArachnoidAdaptationCard::CArachnoidAdaptationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Arachnoid Adaptation"), CardType::Instant, nID)
{
	// Target creature gets +2/+2 and gains reach until end of turn. Untap it.
	AddCreatureInstant(this, GREEN_MANA_TEXT, Characteristic::Positive, &CArachnoidAdaptationCard::BeforePump);
}

bool CArachnoidAdaptationCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (!pTarget)
		return false;
	PumpCreature(pTarget, 2, 2, CreatureKeyword::Reach);
	if (pTarget->GetOrientation()->IsTapped())
		CCardOrientationModifier(FALSE).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CArtisticRefusalCard::CArtisticRefusalCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Artistic Refusal"), CardType::Instant, nID)
{
	// Convoke (partial: the creatures only pay generic mana, as Guilds of Ravnica)
	// Choose one or both - Counter target spell. / Draw two cards, then discard a card. (a spell for each mode and for both)
	AddConvokeSpells(this, 4, BLUE_MANA_TEXT BLUE_MANA_TEXT, &CArtisticRefusalCard::AddModeSpells);
}

void CArtisticRefusalCard::AddModeSpells(LPCTSTR strCost, int nTapped)
{
	{
		counted_ptr<CCounterSpell> cpSpell(::CreateObject<CCounterSpell>(this, AbilityType::Instant, strCost, new TrueCardComparer));
		SetConvoke(cpSpell.GetPointer(), nTapped);
		cpSpell->SetAbilityText(_T("Counter target spell. Casts"));
		AddSpell(cpSpell.GetPointer());
	}
	{
		counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(this, AbilityType::Instant, strCost));
		SetConvoke(cpSpell.GetPointer(), nTapped);
		cpSpell->SetMainSpell(FALSE);
		cpSpell->SetAbilityText(_T("Draw two cards, then discard a card. Casts"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CArtisticRefusalCard::BeforeLoot));
		AddSpell(cpSpell.GetPointer());
	}
	{
		counted_ptr<CCounterSpell> cpSpell(::CreateObject<CCounterSpell>(this, AbilityType::Instant, strCost, new TrueCardComparer));
		SetConvoke(cpSpell.GetPointer(), nTapped);
		cpSpell->SetMainSpell(FALSE);
		cpSpell->SetAbilityText(_T("Counter target spell; draw two cards, then discard a card. Casts"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CArtisticRefusalCard::BeforeLoot));
		AddSpell(cpSpell.GetPointer());
	}
}

bool CArtisticRefusalCard::BeforeLoot(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	DiscardCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CAssimilateEssenceCard::CAssimilateEssenceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Assimilate Essence"), CardType::Instant, nID)
{
	// Counter target creature or battle spell unless its controller pays {4}. If they do, you incubate 2. (as Mana Leak; partial:
	// without the incubate when the cost is paid)
	counted_ptr<CCounterSpell> cpSpell(
		::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT,
			new CardTypeComparer(CardType::Creature | CardType::Battle, false)));
	cpSpell->SetCanBeDenied();
	cpSpell->GetDenialCost().SetManaCost(_T("4"));
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CBurningSunsFuryCard::CBurningSunsFuryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Burning Sun's Fury"), CardType::Instant, nID)
{
	// Convoke (partial: the creatures only pay generic mana, as Guilds of Ravnica)
	// Up to two target creatures each get +2/+0 and gain haste until end of turn.
	AddConvokeSpells(this, 1, RED_MANA_TEXT, &CBurningSunsFuryCard::AddConvokeSpell);
}

void CBurningSunsFuryCard::AddConvokeSpell(LPCTSTR strCost, int nTapped)
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, strCost, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetSubjectCount(0, 2);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	SetConvoke(cpSpell.GetPointer(), nTapped);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBurningSunsFuryCard::BeforePump));
	AddSpell(cpSpell.GetPointer());
}

bool CBurningSunsFuryCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		PumpCreature(targets.GetAt(i), 2, 0, CreatureKeyword::Haste);
	return false;
}

//____________________________________________________________________________
//
CChangeTheEquationCard::CChangeTheEquationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Change the Equation"), CardType::Instant, nID)
{
	// Choose one -
	// - Counter target spell with mana value 2 or less.
	{
		counted_ptr<CCounterSpell> cpSpell(
			::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT,
				new ConvertedManaCostComparer<std::less_equal<int>>(2)));
		cpSpell->SetAbilityText(_T("Counter target spell with mana value 2 or less. Casts"));
		AddSpell(cpSpell.GetPointer());
	}
	// - Counter target red or green spell with mana value 6 or less.
	{
		counted_ptr<CCounterSpell> cpSpell(
			::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT,
				new AndCardComparer(new CardTypeComparer(CardType::Red | CardType::Green, false),
					new ConvertedManaCostComparer<std::less_equal<int>>(6))));
		cpSpell->SetAbilityText(_T("Counter target red or green spell with mana value 6 or less. Casts"));
		AddSpell(cpSpell.GetPointer());
	}
}

//____________________________________________________________________________
//
CCollectiveNightmareCard::CCollectiveNightmareCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Collective Nightmare"), CardType::Instant, nID)
{
	// Convoke (partial: the creatures only pay generic mana, as Guilds of Ravnica)
	// Target creature gets -3/-3 until end of turn.
	AddConvokeSpells(this, 2, BLACK_MANA_TEXT, &CCollectiveNightmareCard::AddConvokeSpell);
}

void CCollectiveNightmareCard::AddConvokeSpell(LPCTSTR strCost, int nTapped)
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, strCost, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	SetConvoke(cpSpell.GetPointer(), nTapped);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCollectiveNightmareCard::BeforeShrink));
	AddSpell(cpSpell.GetPointer());
}

bool CCollectiveNightmareCard::BeforeShrink(CAbilityAction* pAction)
{
	PumpCreature(GetFirstCardTarget(pAction), -3, -3);
	return false;
}

//____________________________________________________________________________
//
CComingInHotCard::CComingInHotCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Coming In Hot"), CardType::Instant, nID)
{
	// Target creature gets +1/+0 and gains first strike until end of turn. Scry 1.
	AddCreatureInstant(this, RED_MANA_TEXT, Characteristic::Positive, &CComingInHotCard::BeforePump);
}

bool CComingInHotCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(GetFirstCardTarget(pAction), 1, 0, CreatureKeyword::FirstStrike);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CCorruptedConvictionCard::CCorruptedConvictionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Corrupted Conviction"), CardType::Instant, nID)
{
	// As an additional cost to cast this spell, sacrifice a creature. Draw two cards.
	counted_ptr<CDrawCardSpell> cpSpell(::CreateObject<CDrawCardSpell>(this, AbilityType::Instant, BLACK_MANA_TEXT, 2));
	cpSpell->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CCosmicHungerCard::CCosmicHungerCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cosmic Hunger"), CardType::Instant, nID)
{
	// Target creature you control deals damage equal to its power to another target creature, planeswalker, or battle.
	counted_ptr<CDoubleTargetSpell> cpSpell(::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant, _T("1") GREEN_MANA_TEXT,
		new AnyCreatureComparer, FALSE, NewAnyTargetComparer(), FALSE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCosmicHungerCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CCosmicHungerCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCreature;
	CCard* pTarget;
	GetDoubleTargets(pAction, pCreature, pTarget);
	CCreatureCard* pSource = dynamic_cast<CCreatureCard*>(pCreature);
	if (pSource && pTarget && pTarget != pCreature)
		DealDamageToCreatureOrPlaneswalker(pSource, pTarget, GET_INTEGER(pSource->GetPower()));
	return false;
}

//____________________________________________________________________________
//
CCutShortCard::CCutShortCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cut Short"), CardType::Instant, nID)
{
	// Convoke (partial: the creatures only pay generic mana, as Guilds of Ravnica)
	// Destroy target planeswalker that was activated this turn or tapped creature. (partial: any planeswalker)
	AddConvokeSpells(this, 2, WHITE_MANA_TEXT, &CCutShortCard::AddConvokeSpell);
}

void CCutShortCard::AddConvokeSpell(LPCTSTR strCost, int nTapped)
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, strCost,
			new OrCardComparer(new CardTypeComparer(CardType::Planeswalker, false),
				new AndCardComparer(new AnyCreatureComparer, new TappedComparer)), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	SetConvoke(cpSpell.GetPointer(), nTapped);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCutShortCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());
}

bool CCutShortCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		DestroyPermanent(pTarget, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CDeadlyDerisionCard::CDeadlyDerisionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Deadly Derision"), CardType::Instant, nID)
{
	// Destroy target creature or planeswalker. Create a Treasure token.
	AddCreatureOrPlaneswalkerInstant(this, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CDeadlyDerisionCard::BeforeDestroy);
}

bool CDeadlyDerisionCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		DestroyPermanent(pTarget, pAction->GetController());
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CElspethsSmiteCard::CElspethsSmiteCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Elspeth's Smite"), CardType::Instant, nID)
{
	// Elspeth's Smite deals 3 damage to target attacking or blocking creature. If that creature would die this turn, exile it instead.
	// (as Lava Coil)
	CTargetChgLifeSpell* pSpell = AddDamageInstant(this, WHITE_MANA_TEXT, 3, new AttackingBlockingCreatureComparer, FALSE);

	CReplacementKeywordModifier* pModifier = new CReplacementKeywordModifier();
	pModifier->GetModifier().SetOneTurnOnly(TRUE);
	pModifier->GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
	pSpell->GetTargetModifier().CCardModifiers::push_back(pModifier);
}

//____________________________________________________________________________
//
CEpharasDispersalCard::CEpharasDispersalCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ephara's Dispersal"), CardType::Instant, nID)
{
	// Return target creature to its owner's hand. Surveil 2.
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") BLUE_MANA_TEXT, new AnyCreatureComparer, FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEpharasDispersalCard::BeforeBounce));
		AddSpell(cpSpell.GetPointer());
	}

	// This spell costs {2} less to cast if it targets an attacking creature. (a second version with an attacking target)
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant, BLUE_MANA_TEXT, new AttackingCreatureComparer, FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpSpell->SetMainSpell(FALSE);
		cpSpell->SetAbilityText(_T("Return target attacking creature to its owner's hand. Surveil 2. Casts"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEpharasDispersalCard::BeforeBounce));
		AddSpell(cpSpell.GetPointer());
	}
}

bool CEpharasDispersalCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CFertilidsFavorCard::CFertilidsFavorCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fertilid's Favor"), CardType::Instant, nID)
{
	// Target player searches their library for a basic land card, puts it onto the battlefield tapped, then shuffles. Put two +1/+1
	// counters on up to one target artifact or creature.
	counted_ptr<CDoubleTargetSpell> cpSpell(::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant, _T("3") GREEN_MANA_TEXT,
		FALSE_CARD_COMPARER, TRUE, new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)), FALSE,
		_T("")));
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFertilidsFavorCard::BeforeResolve));
	AddSpell(cpSpell.GetPointer());
}

bool CFertilidsFavorCard::BeforeResolve(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return false;

	CPlayerContainer players;
	pDoubleAction->GetTargetGroup1().GetPlayerSubjects(players);
	for (int i = 0; i < players.GetSize(); ++i)
		SearchToBattlefield(GetGame(), players.GetAt(i), 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);

	CCountedCardContainer cards;
	pDoubleAction->GetTargetGroup2().GetCardSubjects(cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(cards.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CFinalFlourishCard::CFinalFlourishCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Final Flourish"), CardType::Instant, nID)
	, m_SacrificeFilter(_T("an artifact or creature"), _T("artifacts or creatures"),
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)))
{
	// Target creature gets -2/-2 until end of turn.
	AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Negative, &CFinalFlourishCard::BeforeShrink);

	// Kicker-Sacrifice an artifact or creature. If this spell was kicked, that creature gets -6/-6 until end of turn instead. (a
	// second spell, as Zendikar)
	CTargetSpell* pKicked = AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Negative, &CFinalFlourishCard::BeforeKicked);
	pKicked->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	pKicked->SetAbilityText(_T("Casts kicked"));
	pKicked->SetMainSpell(FALSE);
}

bool CFinalFlourishCard::BeforeShrink(CAbilityAction* pAction)
{
	PumpCreature(GetFirstCardTarget(pAction), -2, -2);
	return false;
}

bool CFinalFlourishCard::BeforeKicked(CAbilityAction* pAction)
{
	PumpCreature(GetFirstCardTarget(pAction), -6, -6);
	return false;
}

//____________________________________________________________________________
//
CMeetingOfMindsCard::CMeetingOfMindsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Meeting of Minds"), CardType::Instant, nID)
{
	// Convoke (partial: the creatures only pay generic mana, as Guilds of Ravnica). Draw two cards.
	AddConvokeSpells(this, 3, BLUE_MANA_TEXT, &CMeetingOfMindsCard::AddConvokeSpell);
}

void CMeetingOfMindsCard::AddConvokeSpell(LPCTSTR strCost, int nTapped)
{
	counted_ptr<CGenericSpell> cpSpell(::CreateObject<CGenericSpell>(this, AbilityType::Instant, strCost));
	SetConvoke(cpSpell.GetPointer(), nTapped);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMeetingOfMindsCard::BeforeDraw));
	AddSpell(cpSpell.GetPointer());
}

bool CMeetingOfMindsCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CMercilessRepurposingCard::CMercilessRepurposingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Merciless Repurposing"), CardType::Instant, nID)
{
	// Exile target creature. Incubate 3.
	AddCreatureInstant(this, _T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Characteristic::Negative, &CMercilessRepurposingCard::BeforeExile);
}

bool CMercilessRepurposingCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	CIncubateSupport::Incubate(this, pAction->GetController(), 3);
	return false;
}

//____________________________________________________________________________
//
CMirrodinAvengedCard::CMirrodinAvengedCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mirrodin Avenged"), CardType::Instant, nID)
{
	// Destroy target creature that was dealt damage this turn. Draw a card.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, BLACK_MANA_TEXT,
			new AndCardComparer(new AnyCreatureComparer, new DamagedThisTurnComparer), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMirrodinAvengedCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());
}

bool CMirrodinAvengedCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		DestroyPermanent(pTarget, pAction->GetController());
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CMomentOfTruthCard::CMomentOfTruthCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Moment of Truth"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CMomentOfTruthCard::OnSelected))
{
	// Look at the top three cards of your library. Put one of those cards into your hand, one into your graveyard, and one on the bottom
	// of your library. (the cards that remain are always the top cards of the library)
	AddInstant(this, _T("1") BLUE_MANA_TEXT, &CMomentOfTruthCard::BeforeLook);
}

bool CMomentOfTruthCard::BeforeLook(CAbilityAction* pAction)
{
	int nCount = pAction->GetController()->GetZoneById(ZoneId::Library)->GetSize();
	AskCard(pAction->GetController(), 0, nCount < 3 ? nCount : 3);
	return true;
}

void CMomentOfTruthCard::AskCard(CPlayer* pPlayer, int nStage, int nRemaining)
{
	CZone* pLibrary = pPlayer->GetZoneById(ZoneId::Library);
	int nSize = pLibrary->GetSize();
	if (nRemaining > nSize)
		nRemaining = nSize;
	if (nRemaining <= 0)
		return;

	if (nStage == 2)
	{
		// The last one on the bottom of the library
		CCountedCardContainer last;
		last.AddCard(pLibrary->GetAt(nSize - 1), CardPlacement::Top);
		pLibrary->ReorderCards(last, CardPlacement::Bottom);
		return;
	}

	std::vector<SelectionEntry> entries;
	for (int i = nSize - 1; i >= nSize - nRemaining; --i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(nStage == 0 ? _T("Put %s into your hand") : _T("Put %s into your graveyard"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pPlayer, (DWORD)nStage, (DWORD)nRemaining);
}

void CMomentOfTruthCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int nStage = (int)dwContext1;
	int nRemaining = (int)dwContext2;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Library)
			{
				CMoveCardModifier(ZoneId::Library, nStage == 0 ? ZoneId::Hand : ZoneId::Graveyard, TRUE, MoveType::Others,
					pSelectionPlayer).ApplyTo(pCard);
				--nRemaining;
			}
			break;
		}
	AskCard(pSelectionPlayer, nStage + 1, nRemaining);
}

//____________________________________________________________________________
//
CPileOnCard::CPileOnCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Pile On"), CardType::Instant, nID)
{
	// Convoke (partial: the creatures only pay generic mana, as Guilds of Ravnica)
	// Destroy target creature or planeswalker. Surveil 2.
	AddConvokeSpells(this, 3, BLACK_MANA_TEXT, &CPileOnCard::AddConvokeSpell);
}

void CPileOnCard::AddConvokeSpell(LPCTSTR strCost, int nTapped)
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, strCost, NewCreatureOrPlaneswalkerComparer(), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	SetConvoke(cpSpell.GetPointer(), nTapped);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPileOnCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());
}

bool CPileOnCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		DestroyPermanent(pTarget, pAction->GetController());
	CSurveilModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CScrollshiftCard::CScrollshiftCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Scrollshift"), CardType::Instant, nID)
{
	// Exile up to one target artifact, creature, or enchantment you control, then return it to the battlefield under its owner's
	// control. Draw a card.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") WHITE_MANA_TEXT,
			new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false)), FALSE));
	cpSpell->GetTargeting()->SetSubjectCount(0, 1);
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CScrollshiftCard::BeforeFlicker));
	AddSpell(cpSpell.GetPointer());
}

bool CScrollshiftCard::BeforeFlicker(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
	{
		CPlayer* pOwner = pTarget->GetOwner();
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
		if (pTarget->GetZoneId() == ZoneId::Exile)
			CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pOwner).ApplyTo(pTarget);
	}
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CSeedOfHopeCard::CSeedOfHopeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Seed of Hope"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSeedOfHopeCard::OnSelected))
{
	// Mill two cards. You may put a permanent card from among the milled cards into your hand. You gain 2 life.
	AddInstant(this, GREEN_MANA_TEXT, &CSeedOfHopeCard::BeforeMill);
}

bool CSeedOfHopeCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	std::vector<CCard*> milled;
	for (int i = pLibrary->GetSize() - 1; i >= 0 && (int)milled.size() < 2; --i)
		milled.push_back(pLibrary->GetAt(i));
	Mill(pController, 2);
	GainLife(this, pController, 2);

	std::vector<SelectionEntry> entries;
	for (size_t i = 0; i < milled.size(); ++i)
	{
		CCard* pCard = milled[i];
		if (pCard->GetZoneId() != ZoneId::Graveyard || !(pCard->GetCardType() & CardType::_Permanent).Any())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into your hand"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return true;
}

void CSeedOfHopeCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
				CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		}
}

//____________________________________________________________________________
//
CSeeDoubleCard::CSeeDoubleCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("See Double"), CardType::Instant, nID)
{
	// Choose one. If an opponent has eight or more cards in their graveyard, you may choose both instead.
	// Partial: without both modes, and only instant and sorcery spells are copied (as Twincast).
	// - Copy target spell. You may choose new targets for the copy.
	{
		counted_ptr<CTargetCopyCastSpell> cpSpell(
			::CreateObject<CTargetCopyCastSpell>(this, AbilityType::Instant, _T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT,
				new CardTypeComparer(CardType::Instant | CardType::Sorcery, false), ZoneId::Stack));
		cpSpell->SetAbilityText(_T("Copy target instant or sorcery spell. Casts"));
		AddSpell(cpSpell.GetPointer());
	}
	// - Create a token that's a copy of target creature.
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, new AnyCreatureComparer, FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpSpell->SetAbilityText(_T("Create a token that's a copy of target creature. Casts"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSeeDoubleCard::BeforeCopyCreature));
		AddSpell(cpSpell.GetPointer());
	}
}

bool CSeeDoubleCard::BeforeCopyCreature(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		CCardCopyModifier(GetGame(), this).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CShatterTheSourceCard::CShatterTheSourceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Shatter the Source"), CardType::Instant, nID)
{
	// Convoke (partial: the creatures only pay generic mana, as Guilds of Ravnica)
	// Choose one - Shatter the Source deals 6 damage to target creature, planeswalker, or battle. / Destroy target artifact.
	AddConvokeSpells(this, 5, RED_MANA_TEXT, &CShatterTheSourceCard::AddModeSpells);
}

void CShatterTheSourceCard::AddModeSpells(LPCTSTR strCost, int nTapped)
{
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant, strCost, NewAnyTargetComparer(), FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		SetConvoke(cpSpell.GetPointer(), nTapped);
		cpSpell->SetAbilityText(_T("Shatter the Source deals 6 damage to target creature, planeswalker, or battle. Casts"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CShatterTheSourceCard::BeforeDamage));
		AddSpell(cpSpell.GetPointer());
	}
	{
		counted_ptr<CTargetSpell> cpSpell(
			::CreateObject<CTargetSpell>(this, AbilityType::Instant, strCost, new CardTypeComparer(CardType::Artifact, false), FALSE));
		cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		SetConvoke(cpSpell.GetPointer(), nTapped);
		cpSpell->SetMainSpell(FALSE);
		cpSpell->SetAbilityText(_T("Destroy target artifact. Casts"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CShatterTheSourceCard::BeforeDestroy));
		AddSpell(cpSpell.GetPointer());
	}
}

bool CShatterTheSourceCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, GetFirstCardTarget(pAction), 6);
	return false;
}

bool CShatterTheSourceCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		DestroyPermanent(pTarget, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CStokeTheFlamesCard::CStokeTheFlamesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Stoke the Flames"), CardType::Instant, nID)
{
	// Convoke (partial: the creatures only pay generic mana, as Guilds of Ravnica)
	// Stoke the Flames deals 4 damage to any target.
	AddConvokeSpells(this, 2, RED_MANA_TEXT RED_MANA_TEXT, &CStokeTheFlamesCard::AddConvokeSpell);
}

void CStokeTheFlamesCard::AddConvokeSpell(LPCTSTR strCost, int nTapped)
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, strCost, NewAnyTargetComparer(), TRUE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	SetConvoke(cpSpell.GetPointer(), nTapped);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStokeTheFlamesCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CStokeTheFlamesCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		DealDamageToCreatureOrPlaneswalker(this, pTarget, 4);
	CTargetSpellAction* pTargetAction = dynamic_cast<CTargetSpellAction*>(pAction);
	if (pTargetAction)
	{
		CPlayerContainer players;
		pTargetAction->GetTargetGroup().GetPlayerSubjects(players);
		for (int i = 0; i < players.GetSize(); ++i)
			DealDamageToPlayer(this, players.GetAt(i), 4);
	}
	return false;
}

//____________________________________________________________________________
//
CSurgeOfSalvationCard::CSurgeOfSalvationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Surge of Salvation"), CardType::Instant, nID)
{
	// You and permanents you control gain hexproof until end of turn. Prevent all damage that black and/or red sources would deal to
	// creatures you control this turn.
	// Partial: only the hexproof of your permanents.
	AddInstant(this, WHITE_MANA_TEXT, &CSurgeOfSalvationCard::BeforeHexproof);
}

bool CSurgeOfSalvationCard::BeforeHexproof(CAbilityAction* pAction)
{
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		GainCardKeyword(pBattlefield->GetAt(i), CardKeyword::Hexproof);
	return true;
}

//____________________________________________________________________________
//
CTandemTakedownCard::CTandemTakedownCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Tandem Takedown"), CardType::Instant, nID)
{
	// Up to two target creatures you control each get +1/+0 until end of turn. They each deal damage equal to their power to another
	// target creature, planeswalker, or battle.
	counted_ptr<CDoubleTargetSpell> cpSpell(::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant, _T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT,
		new AnyCreatureComparer, FALSE, NewAnyTargetComparer(), FALSE, _T("")));
	cpSpell->GetTargeting1()->SetSubjectCount(0, 2);
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTandemTakedownCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CTandemTakedownCard::BeforeDamage(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDoubleAction)
		return false;
	CCountedCardContainer creatures, targets;
	pDoubleAction->GetTargetGroup1().GetCardSubjects(creatures);
	pDoubleAction->GetTargetGroup2().GetCardSubjects(targets);
	CCard* pTarget = targets.GetSize() > 0 ? targets.GetAt(0) : NULL;

	for (int i = 0; i < creatures.GetSize(); ++i)
		PumpCreature(creatures.GetAt(i), 1, 0);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield && pTarget && pTarget != (CCard*)pCreature)
			DealDamageToCreatureOrPlaneswalker(pCreature, pTarget, GET_INTEGER(pCreature->GetPower()));
	}
	return false;
}

//____________________________________________________________________________
//
CTranscendentMessageCard::CTranscendentMessageCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Transcendent Message"), CardType::Instant, nID)
{
	// Convoke. Draw X cards.
	// Partial: without Convoke (X can't be combined with its versions).
	CGenericSpell* pSpell = AddInstant(this, BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT, &CTranscendentMessageCard::BeforeDraw);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
}

bool CTranscendentMessageCard::BeforeDraw(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (nX > 0)
		DrawCards(GetGame(), pAction->GetController(), nX);
	return true;
}

//____________________________________________________________________________
//
CUnsealTheNecropolisCard::CUnsealTheNecropolisCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Unseal the Necropolis"), CardType::Instant, nID)
{
	// Each player mills three cards. Then you return up to two creature cards from your graveyard to your hand.
	AddInstant(this, _T("2") BLACK_MANA_TEXT, &CUnsealTheNecropolisCard::BeforeMill);
}

bool CUnsealTheNecropolisCard::BeforeMill(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		Mill(GetGame()->GetPlayer(ip), 3);
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Graveyard, 0, 2, CCardFilter::GetFilter(_T("creatures")),
		ZoneId::Hand, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CVengeantEarthCard::CVengeantEarthCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Vengeant Earth"), CardType::Instant, nID)
{
	// Target creature or land you control becomes a 4/4 Elemental creature with haste in addition to its other types until end of turn.
	// It must be blocked this turn if able. (partial: without the "must be blocked")
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") GREEN_MANA_TEXT,
			new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::_Land, false)), FALSE));
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVengeantEarthCard::BeforeAnimate));
	AddSpell(cpSpell.GetPointer());
}

bool CVengeantEarthCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (!pTarget)
		return false;

	if (pTarget->GetCardType().IsCreature())
	{
		// A creature: base power and toughness 4/4, Elemental and haste until end of turn
		SetBasePowerToughness(pTarget, 4, 4, TRUE);
		PumpCreature(pTarget, 0, 0, CreatureKeyword::Haste);
		return false;
	}
	if (pTarget->GetIsAlsoA())
		return false;

	// A land: the 4/4 Elemental with haste (Elemental (BI), as Reptilian Reflection)
	CCardIsAlsoAModifier* pAnimate = new CCardIsAlsoAModifier(_T("Elemental (BI)"), 64212, pAction->GetController());
	CScheduledCardModifier pRemove = CScheduledCardModifier(GetGame(), pAnimate,
		TurnNumberDelta(-1), NodeId::CleanupStep2, true, CScheduledCardModifier::Operation::RemoveFromLater);
	pAnimate->ApplyTo(pTarget);
	pRemove.ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CVolcanicSpiteCard::CVolcanicSpiteCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Volcanic Spite"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CVolcanicSpiteCard::OnSelected))
{
	// Volcanic Spite deals 3 damage to target creature, planeswalker, or battle. You may put a card from your hand on the bottom of your
	// library. If you do, draw a card.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("1") RED_MANA_TEXT, NewAnyTargetComparer(), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVolcanicSpiteCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CVolcanicSpiteCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, GetFirstCardTarget(pAction), 3);

	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		if (pCard == this)
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s on the bottom of your library and draw a card"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return false;
}

void CVolcanicSpiteCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Hand)
			{
				CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Hand, ZoneId::Library, TRUE, MoveType::Others, pSelectionPlayer);
				pModifier.SetToTop(FALSE);
				pModifier.ApplyTo(pCard);
				DrawCards(GetGame(), pSelectionPlayer, 1);
			}
			return;
		}
}

//____________________________________________________________________________
//
CWickedSlumberCard::CWickedSlumberCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Wicked Slumber"), CardType::Instant, nID)
{
	// Convoke (partial: the creatures only pay generic mana, as Guilds of Ravnica)
	// Tap up to two target creatures. Put a stun counter on either of them. Then put a stun counter on either of them. (one on each
	// target, or two on a single one)
	AddConvokeSpells(this, 3, BLUE_MANA_TEXT, &CWickedSlumberCard::AddConvokeSpell);
}

void CWickedSlumberCard::AddConvokeSpell(LPCTSTR strCost, int nTapped)
{
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Instant, strCost, new AnyCreatureComparer, FALSE));
	cpSpell->GetTargeting()->SetSubjectCount(0, 2);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	SetConvoke(cpSpell.GetPointer(), nTapped);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWickedSlumberCard::BeforeTap));
	AddSpell(cpSpell.GetPointer());
}

bool CWickedSlumberCard::BeforeTap(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	std::vector<CCard*> legal;
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			legal.push_back(targets.GetAt(i));
	for (size_t i = 0; i < legal.size(); ++i)
	{
		if (!legal[i]->GetOrientation()->IsTapped())
			CCardOrientationModifier(TRUE).ApplyTo(legal[i]);
		CCardCounterModifier(STUN_COUNTER, legal.size() == 1 ? +2 : +1).ApplyTo(legal[i]);
	}
	return false;
}

//____________________________________________________________________________
//
CZhalfirinShapecraftCard::CZhalfirinShapecraftCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Zhalfirin Shapecraft"), CardType::Instant, nID)
{
	// Target creature has base power and toughness 4/3 until end of turn. Draw a card.
	AddCreatureInstant(this, _T("1") BLUE_MANA_TEXT, Characteristic::Positive, &CZhalfirinShapecraftCard::BeforeShape);
}

bool CZhalfirinShapecraftCard::BeforeShape(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		SetBasePowerToughness(pTarget, 4, 3, TRUE);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CInvasionOfAmonkhetCard::CInvasionOfAmonkhetCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Amonkhet"), nID, _T("1") BLUE_MANA_TEXT BLACK_MANA_TEXT, 4, _T("Lazotep Convert"))
{
	// When this Siege enters, each player mills three cards, then each opponent discards a card and you draw a card.
	AddEnterTrigger(this, &CInvasionOfAmonkhetCard::BeforeMill);
}

bool CInvasionOfAmonkhetCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		Mill(GetGame()->GetPlayer(ip), 3);
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pController)
			DiscardCards(GetGame(), GetGame()->GetPlayer(ip), 1);
	DrawCards(GetGame(), pController, 1);
	return true;
}

CLazotepConvertCard::CLazotepConvertCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Lazotep Convert"), CardType::Creature, CREATURE_TYPE(Zombie), nID, Power(4), Life(4),
		CardType::Black | CardType::Blue)
{
	// You may have this creature enter as a copy of any creature card in a graveyard, except it's a 4/4 black Zombie in addition to
	// its other colors and types.
	// Not implemented: a permanent can't enter as a copy of a card.
}

//____________________________________________________________________________
//
CInvasionOfArcaviosCard::CInvasionOfArcaviosCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Arcavios"), nID, _T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, 7, _T("Invocation of the Founders"))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CInvasionOfArcaviosCard::OnSelected))
{
	// When this Siege enters, search your library, graveyard, and/or outside the game for an instant or sorcery card you own, reveal
	// it, and put it into your hand. If you search your library this way, shuffle. (partial: not outside the game)
	AddEnterTrigger(this, &CInvasionOfArcaviosCard::BeforeSearch);
}

bool CInvasionOfArcaviosCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	ZoneId zones[] = { ZoneId::Library, ZoneId::Graveyard };
	std::vector<SelectionEntry> entries;
	for (int z = 0; z < 2; ++z)
	{
		CZone* pZone = pController->GetZoneById(zones[z]);
		for (int i = 0; i < pZone->GetSize(); ++i)
		{
			CCard* pCard = pZone->GetAt(i);
			if (!(pCard->GetCardType() & (CardType::Instant | CardType::Sorcery)).Any())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(z == 0 ? _T("Put %s from your library into your hand") : _T("Put %s from your graveyard into your hand"),
				pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (entries.empty())
	{
		pController->GetZoneById(ZoneId::Library)->Shuffle();
		return true;
	}
	m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return true;
}

void CInvasionOfArcaviosCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && (pCard->GetZoneId() == ZoneId::Library || pCard->GetZoneId() == ZoneId::Graveyard))
				CMoveCardModifier(pCard->GetZoneId(), ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		}
	pSelectionPlayer->GetZoneById(ZoneId::Library)->Shuffle();
}

CInvocationOfTheFoundersCard::CInvocationOfTheFoundersCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("Invocation of the Founders"), CardType::GlobalEnchantment, nID, CardType::Blue)
{
	// Whenever you cast an instant or sorcery spell from your hand, you may copy that spell. You may choose new targets for the copy.
	// (as Cloven Casting; partial: also the spells not cast from your hand)
	typedef
		TTriggeredAbility< CTriggeredCopyCastAbility1, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CInvocationOfTheFoundersCard::SetCopyContext));
	AddAbility(cpAbility.GetPointer());
}

bool CInvocationOfTheFoundersCard::SetCopyContext(CTriggeredCopyCastAbility1::TriggerContextType& triggerContext, CCard* pCard) const
{
	triggerContext.m_pCard = pCard;
	triggerContext.m_pStackAction = NULL;
	const CStack& stack = GetGame()->GetStack();
	for (int l = 0; l < stack.GetStackSize(); ++l)
	{
		CStackAbilityAction* pStackAction = const_cast<CStackAbilityAction*>(stack.GetStackAction(l).GetPointer());
		if (pStackAction->IsSpell() && pStackAction->GetAbility()->GetCard() == pCard)
		{
			triggerContext.m_pStackAction = pStackAction;
			break;
		}
	}
	return triggerContext.m_pStackAction != NULL;
}

//____________________________________________________________________________
//
CInvasionOfAzgolCard::CInvasionOfAzgolCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Azgol"), nID, BLACK_MANA_TEXT RED_MANA_TEXT, 4, _T("Ashen Reaper"))
	, m_SacrificeFilter(_T("a creature or planeswalker"), _T("creatures or planeswalkers"), NewCreatureOrPlaneswalkerComparer())
{
	// When this Siege enters, target player sacrifices a creature or planeswalker of their choice and loses 1 life.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CInvasionOfAzgolCard::BeforeSacrifice, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	pTargeting->SetIncludePlayers(TRUE);
}

bool CInvasionOfAzgolCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;
	ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, 1, 1, &m_SacrificeFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	LoseLife(this, pPlayer, 1);
	return false;
}

CAshenReaperCard::CAshenReaperCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Ashen Reaper"), CardType::Creature, CREATURE_TYPE2(Zombie, Elemental), nID, Power(2), Life(1),
		CardType::Black | CardType::Red)
	, m_nDiedTurn(-1)
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// (remembers the turn a permanent was put into a graveyard from the battlefield, without triggering)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAshenReaperCard::SetDiesContext));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, put a +1/+1 counter on this creature if a permanent was put into a graveyard from the
	// battlefield this turn.
	AddStepTrigger(this, NodeId::EndStep, false, &CAshenReaperCard::SetEndStepContext, &CAshenReaperCard::BeforeCounter);
}

bool CAshenReaperCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nDiedTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CAshenReaperCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nDiedTurn == GetGame()->GetGameTurnNumber();
}

bool CAshenReaperCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CInvasionOfBelenonCard::CInvasionOfBelenonCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Belenon"), nID, _T("2") WHITE_MANA_TEXT, 5, _T("Belenon War Anthem"))
{
	// When this Siege enters, create a 2/2 white and blue Knight creature token with vigilance.
	AddEnterTrigger(this, &CInvasionOfBelenonCard::BeforeKnight);
}

bool CInvasionOfBelenonCard::BeforeKnight(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Knight (F)"), 55272, 1).ApplyTo(pAction->GetController());
	return true;
}

CBelenonWarAnthemCard::CBelenonWarAnthemCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("Belenon War Anthem"), CardType::GlobalEnchantment, nID, CardType::White)
{
	// Creatures you control get +1/+1.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this, new AnyCreatureComparer, Power(+1), Life(+1)));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CInvasionOfDominariaCard::CInvasionOfDominariaCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Dominaria"), nID, _T("2") WHITE_MANA_TEXT, 5, _T("Serra Faithkeeper"))
{
	// When this Siege enters, you gain 4 life and draw a card.
	AddEnterTrigger(this, &CInvasionOfDominariaCard::BeforeDraw);
}

bool CInvasionOfDominariaCard::BeforeDraw(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 4);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

CSerraFaithkeeperCard::CSerraFaithkeeperCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Serra Faithkeeper"), CardType::Creature, CREATURE_TYPE(Angel), nID, Power(4), Life(4),
		CardType::White)
{
	// Flying, vigilance
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);
}

//____________________________________________________________________________
//
CInvasionOfEldraineCard::CInvasionOfEldraineCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Eldraine"), nID, _T("3") BLACK_MANA_TEXT, 4, _T("Prickle Faeries"))
{
	// When this Siege enters, target opponent discards two cards.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CInvasionOfEldraineCard::BeforeDiscard, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	pTargeting->SetIncludePlayers(TRUE);
	pTargeting->SetIncludeOpponentPlayersOnly();
}

bool CInvasionOfEldraineCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		DiscardCards(GetGame(), pPlayer, 2);
	return false;
}

CPrickleFaeriesCard::CPrickleFaeriesCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Prickle Faeries"), CardType::Creature, CREATURE_TYPE(Faerie), nID, Power(2), Life(2),
		CardType::Black)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// At the beginning of each opponent's upkeep, if that player has two or fewer cards in hand, this creature deals 2 damage to them.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::UpkeepStep));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPrickleFaeriesCard::SetUpkeepContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPrickleFaeriesCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CPrickleFaeriesCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CPlayer* pActive = GetGame()->GetActivePlayer();
	if (!pActive || pActive == GetController() || pActive->GetZoneById(ZoneId::Hand)->GetSize() > 2)
		return false;
	triggerContext.nValue1 = (DWORD)pActive;
	return true;
}

bool CPrickleFaeriesCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)GetTriggerValue1(pAction);
	if (pPlayer && pPlayer->GetZoneById(ZoneId::Hand)->GetSize() <= 2)
		DealDamageToPlayer(this, pPlayer, 2);
	return true;
}

//____________________________________________________________________________
//
CInvasionOfErgamonCard::CInvasionOfErgamonCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Ergamon"), nID, RED_MANA_TEXT GREEN_MANA_TEXT, 5, _T("Truga Cliffcharger"))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CInvasionOfErgamonCard::OnSelected))
{
	// When this Siege enters, create a Treasure token. Then you may discard a card. If you do, draw a card.
	AddEnterTrigger(this, &CInvasionOfErgamonCard::BeforeTreasure);
}

bool CInvasionOfErgamonCard::BeforeTreasure(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CreateTreasure(GetGame(), pController, 1);

	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Discard %s and draw a card"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return true;
}

void CInvasionOfErgamonCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Hand)
			{
				CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pSelectionPlayer).ApplyTo(pCard);
				DrawCards(GetGame(), pSelectionPlayer, 1);
			}
			return;
		}
}

CTrugaCliffchargerCard::CTrugaCliffchargerCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Truga Cliffcharger"), CardType::Creature, CREATURE_TYPE(Rhino), nID, Power(3), Life(4),
		CardType::Red | CardType::Green)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTrugaCliffchargerCard::OnSelected))
	, m_SearchFilter(_T("a land or battle card"), _T("land or battle cards"), new CardTypeComparer(CardType::_Land | CardType::Battle, false))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, you may discard a card. If you do, search your library for a land or battle card, reveal it, put it
	// into your hand, then shuffle.
	AddEnterTrigger(this, &CTrugaCliffchargerCard::BeforeDiscard);
}

bool CTrugaCliffchargerCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Discard %s and search for a land or battle card"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return true;
}

void CTrugaCliffchargerCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Hand)
			{
				CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pSelectionPlayer).ApplyTo(pCard);
				SearchToHand(GetGame(), pSelectionPlayer, 1, &m_SearchFilter);
			}
			return;
		}
}

//____________________________________________________________________________
//
CInvasionOfFioraCard::CInvasionOfFioraCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Fiora"), nID, _T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, 4, _T("Marchesa, Resolute Monarch"))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CInvasionOfFioraCard::OnSelected))
{
	// When this Siege enters, choose one or both - Destroy all legendary creatures. / Destroy all nonlegendary creatures.
	AddEnterTrigger(this, &CInvasionOfFioraCard::BeforeChoose);
}

bool CInvasionOfFioraCard::BeforeChoose(CAbilityAction* pAction)
{
	LPCTSTR texts[] = { _T("Destroy all legendary creatures"), _T("Destroy all nonlegendary creatures"), _T("Destroy all creatures (both)") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 3; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = i + 1;
		entry.strText = texts[i];
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CInvasionOfFioraCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			int nMode = (int)it->dwContext;	// 1: legendary, 2: nonlegendary, 3: both
			std::vector<CCard*> creatures;
			for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
			{
				CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
				for (int i = 0; i < pBattlefield->GetSize(); ++i)
				{
					CCard* pCard = pBattlefield->GetAt(i);
					if (!pCard->GetCardType().IsCreature())
						continue;
					BOOL bLegendary = (pCard->GetCardType() & CardType::Legendary).Any();
					if (nMode == 3 || (nMode == 1 && bLegendary) || (nMode == 2 && !bLegendary))
						creatures.push_back(pCard);
				}
			}
			for (size_t i = 0; i < creatures.size(); ++i)
				if (creatures[i]->GetZoneId() == ZoneId::Battlefield)
					DestroyPermanent(creatures[i], pSelectionPlayer);
			return;
		}
}

CMarchesaResoluteMonarchCard::CMarchesaResoluteMonarchCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Marchesa, Resolute Monarch"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Noble),
		nID, Power(3), Life(6), CardType::Black)
	, m_bDamaged(FALSE)
{
	// Menace, deathtouch
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Whenever Marchesa attacks, remove all counters from up to one target permanent.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CMarchesaResoluteMonarchCard::BeforeRemove, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
	pTargeting->SetSubjectCount(0, 1);

	// (remembers the combat damage dealt to you since your last turn, without triggering)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMarchesaResoluteMonarchCard::SetDamageContext));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your upkeep, if you haven't been dealt combat damage since your last turn, you draw a card and you lose 1 life.
	AddStepTrigger(this, NodeId::UpkeepStep, false, &CMarchesaResoluteMonarchCard::SetUpkeepContext, &CMarchesaResoluteMonarchCard::BeforeDraw);
}

bool CMarchesaResoluteMonarchCard::BeforeRemove(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	std::vector<std::pair<CString, int> > counters;
	pTarget->GetCounterContainer()->ForEachCounter([&counters](Counter* pCounter)
	{
		if (pCounter->GetCount() > 0)
			counters.push_back(std::make_pair(pCounter->GetName(), pCounter->GetCount()));
	});
	for (size_t i = 0; i < counters.size(); ++i)
		CCardCounterModifier(counters[i].first, -counters[i].second).ApplyTo(pTarget);
	return false;
}

bool CMarchesaResoluteMonarchCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CPlayer* pToPlayer, Damage damage) const
{
	if (pToPlayer == GetController())
		m_bDamaged = TRUE;
	return false;
}

bool CMarchesaResoluteMonarchCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	BOOL bDamaged = m_bDamaged;
	m_bDamaged = FALSE;	// (a new period starts with this turn)
	return !bDamaged;
}

bool CMarchesaResoluteMonarchCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	LoseLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CInvasionOfIkoriaCard::CInvasionOfIkoriaCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Ikoria"), nID, GREEN_MANA_TEXT GREEN_MANA_TEXT, 6, _T("Zilortha, Apex of Ikoria"))
{
	// {X}{G}{G}
	GetSpells().GetAt(0)->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);

	// When this Siege enters, search your library and/or graveyard for a non-Human creature card with mana value X or less and put it
	// onto the battlefield. If you search your library this way, shuffle. (partial: only the library)
	AddEnterIfTrigger(this, &CInvasionOfIkoriaCard::SetCastContext, &CInvasionOfIkoriaCard::BeforeSearch);
}

bool CInvasionOfIkoriaCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	triggerContext.nValue1 = moveType == MoveType::Cast ? (DWORD)GetLastCastingCostConfigEntry().GetExtraValue() : 0;
	return true;
}

bool CInvasionOfIkoriaCard::BeforeSearch(CAbilityAction* pAction)
{
	int nX = GetTriggerValue1(pAction);
	CCardFilter filter(_T("a non-Human creature card"), _T("non-Human creature cards"),
		new AndCardComparer(new AnyCreatureComparer,
			new AndCardComparer(new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Human), false)),
				new ConvertedManaCostComparer<std::less_equal<int>>(nX))));
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &filter, FALSE);
	return true;
}

CZilorthaApexOfIkoriaCard::CZilorthaApexOfIkoriaCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Zilortha, Apex of Ikoria"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Dinosaur),
		nID, Power(8), Life(8), CardType::Green)
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// For each non-Human creature you control, you may have that creature assign its combat damage as though it weren't blocked.
	// Not implemented: the combat damage assignment can't be changed.
}

//____________________________________________________________________________
//
CInvasionOfInnistradCard::CInvasionOfInnistradCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Innistrad"), nID, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, 5, _T("Deluge of the Dead"))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this Siege enters, target creature an opponent controls gets -13/-13 until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CInvasionOfInnistradCard::BeforeShrink, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CInvasionOfInnistradCard::BeforeShrink(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), -13, -13);
	return false;
}

CDelugeOfTheDeadCard::CDelugeOfTheDeadCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("Deluge of the Dead"), CardType::GlobalEnchantment, nID, CardType::Black)
{
	// When this enchantment enters, create two 2/2 black Zombie creature tokens.
	AddEnterTrigger(this, &CDelugeOfTheDeadCard::BeforeZombies);

	// {2}{B}: Exile target card from a graveyard. If it was a creature card, create a 2/2 black Zombie creature token.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") BLACK_MANA_TEXT, new TrueCardComparer, FALSE));
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("Exile target card from a graveyard. If it was a creature card, create a 2/2 black Zombie. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDelugeOfTheDeadCard::BeforeExile));
	AddAbility(cpAbility.GetPointer());
}

bool CDelugeOfTheDeadCard::BeforeZombies(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Zombie (P)"), 55009, 2).ApplyTo(pAction->GetController());
	return true;
}

bool CDelugeOfTheDeadCard::BeforeExile(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	if (targets.GetSize() == 0 || targets.GetAt(0)->GetZoneId() != ZoneId::Graveyard)
		return false;
	CCard* pCard = targets.GetAt(0);
	BOOL bCreature = pCard->GetCardType().IsCreature();
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (bCreature)
		CTokenCreationModifier(GetGame(), _T("Zombie (P)"), 55009, 1).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CInvasionOfIxalanCard::CInvasionOfIxalanCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Ixalan"), nID, _T("1") GREEN_MANA_TEXT, 4, _T("Belligerent Regisaur"))
	, m_PermanentFilter(_T("a permanent card"), _T("permanent cards"), new CardTypeComparer(CardType::_Permanent, false))
{
	// When this Siege enters, look at the top five cards of your library. You may reveal a permanent card from among them and put it
	// into your hand. Put the rest on the bottom of your library in a random order.
	AddEnterTrigger(this, &CInvasionOfIxalanCard::BeforeLook);
}

bool CInvasionOfIxalanCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHand(GetGame(), pAction->GetController(), 5, &m_PermanentFilter);
	return true;
}

CBelligerentRegisaurCard::CBelligerentRegisaurCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Belligerent Regisaur"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID, Power(4), Life(3),
		CardType::Green)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever you cast a spell, this creature gains indestructible until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBelligerentRegisaurCard::BeforeIndestructible));
	AddAbility(cpAbility.GetPointer());
}

bool CBelligerentRegisaurCard::BeforeIndestructible(CAbilityAction* pAction)
{
	GainCardKeyword(this, CardKeyword::Indestructible);
	return true;
}

//____________________________________________________________________________
//
CInvasionOfKaladeshCard::CInvasionOfKaladeshCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Kaladesh"), nID, BLUE_MANA_TEXT RED_MANA_TEXT, 4, _T("Aetherwing, Golden-Scale Flagship"))
{
	// When this Siege enters, create a 1/1 colorless Thopter artifact creature token with flying.
	AddEnterTrigger(this, &CInvasionOfKaladeshCard::BeforeThopter);
}

bool CInvasionOfKaladeshCard::BeforeThopter(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Thopter (D)"), 55053, 1).ApplyTo(pAction->GetController());
	return true;
}

CAetherwingGoldenScaleFlagshipCard::CAetherwingGoldenScaleFlagshipCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("Aetherwing, Golden-Scale Flagship"), CardType::_LegendaryArtifact, nID,
		CardType::Blue | CardType::Red)
	, m_Crew(this)
{
	// Flying. Aetherwing's power is equal to the number of artifacts you control. (the creature it becomes) Crew 1
	m_Crew.AddCrewAbility(1, _T("Aetherwing, Golden-Scale Flagship (Vehicle)"), 64213);
}

//____________________________________________________________________________
//
CInvasionOfKamigawaCard::CInvasionOfKamigawaCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Kamigawa"), nID, _T("3") BLUE_MANA_TEXT, 4, _T("Rooftop Saboteurs"))
{
	// When this Siege enters, tap target artifact or creature an opponent controls and put a stun counter on it.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CInvasionOfKamigawaCard::BeforeStun, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CInvasionOfKamigawaCard::BeforeStun(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (!pTarget->GetOrientation()->IsTapped())
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
	CCardCounterModifier(STUN_COUNTER, +1).ApplyTo(pTarget);
	return false;
}

CRooftopSaboteursCard::CRooftopSaboteursCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Rooftop Saboteurs"), CardType::Creature, CREATURE_TYPE2(Moonfolk, Ninja), nID, Power(2), Life(3),
		CardType::Blue)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever this creature deals combat damage to a player or battle, draw a card. (partial: only to a player)
	AddCombatDamagePlayerTrigger(this, &CRooftopSaboteursCard::BeforeDraw);
}

bool CRooftopSaboteursCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CInvasionOfKarsusCard::CInvasionOfKarsusCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Karsus"), nID, _T("2") RED_MANA_TEXT RED_MANA_TEXT, 4, _T("Refraction Elemental"))
{
	// When this Siege enters, it deals 3 damage to each creature and each planeswalker.
	AddEnterTrigger(this, &CInvasionOfKarsusCard::BeforeDamage);
}

bool CInvasionOfKarsusCard::BeforeDamage(CAbilityAction* pAction)
{
	std::vector<CCard*> permanents;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard->GetCardType().IsCreature() || (pCard->GetCardType() & CardType::Planeswalker).Any())
				permanents.push_back(pCard);
		}
	}
	for (size_t i = 0; i < permanents.size(); ++i)
		DealDamageToCreatureOrPlaneswalker(this, permanents[i], 3);
	return true;
}

CRefractionElementalCard::CRefractionElementalCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Refraction Elemental"), CardType::Creature, CREATURE_TYPE(Elemental), nID, Power(4), Life(4),
		CardType::Red)
	, m_Ward(this)
{
	// Ward-Pay 2 life.
	m_Ward.SetLifeCost(2);

	// Whenever you cast a spell, this creature deals 2 damage to each opponent.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRefractionElementalCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CRefractionElementalCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CInvasionOfKylemCard::CInvasionOfKylemCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Kylem"), nID, _T("2") RED_MANA_TEXT WHITE_MANA_TEXT, 5, _T("Valor's Reach Tag Team"))
{
	// When this Siege enters, up to two target creatures each get +2/+0 and gain vigilance and haste until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CInvasionOfKylemCard::BeforePump, false, Characteristic::Positive);
	pTargeting->SetSubjectCount(0, 2);
}

bool CInvasionOfKylemCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		PumpCreature(targets.GetAt(i), 2, 0, CreatureKeyword::Vigilance | CreatureKeyword::Haste);
	return false;
}

void CInvasionOfKylemCard::OnBackFaceSorcery(CPlayer* pController)
{
	// Valor's Reach Tag Team: Create two 3/2 red and white Warrior creature tokens with "Whenever this token and at least one other
	// creature token attack, put a +1/+1 counter on this token."
	CTokenCreationModifier(GetGame(), _T("Warrior (F)"), 55275, 2).ApplyTo(pController);
}

CValorsReachTagTeamCard::CValorsReachTagTeamCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Valor's Reach Tag Team"), CardType::Sorcery, nID)
{
	// (the back face of Invasion of Kylem, only to show it: its effect is applied by CInvasionOfKylemCard::OnBackFaceSorcery)
}

//____________________________________________________________________________
//
CInvasionOfLorwynCard::CInvasionOfLorwynCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Lorwyn"), nID, _T("4") BLACK_MANA_TEXT GREEN_MANA_TEXT, 5, _T("Winnowing Forces"))
{
	// When this Siege enters, destroy target non-Elf creature an opponent controls with power X or less, where X is the number of lands
	// you control. (the power is checked as the ability resolves)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CInvasionOfLorwynCard::BeforeDestroy, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new CreatureTypeComparer(CREATURE_TYPE(Elf), false));
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CInvasionOfLorwynCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCreatureCard* pTarget = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	int nLands = CCardFilter::GetFilter(_T("lands"))->CountIncluded(
		pAction->GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	if (GET_INTEGER(pTarget->GetPower()) <= nLands)
		DestroyPermanent(pTarget, pAction->GetController());
	return false;
}

CWinnowingForcesCard::CWinnowingForcesCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Winnowing Forces"), CardType::Creature, CREATURE_TYPE2(Elf, Warrior), nID, Power(0), Life(0),
		CardType::Black | CardType::Green)
{
	// Winnowing Forces's power and toughness are each equal to the number of lands you control.
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Battlefield, new CardTypeComparer(CardType::_Land, false)));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CInvasionOfMercadiaCard::CInvasionOfMercadiaCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Mercadia"), nID, _T("1") RED_MANA_TEXT, 4, _T("Kyren Flamewright"))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CInvasionOfMercadiaCard::OnSelected))
{
	// When this Siege enters, you may discard a card. If you do, draw two cards.
	AddEnterTrigger(this, &CInvasionOfMercadiaCard::BeforeDiscard);
}

bool CInvasionOfMercadiaCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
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
	return true;
}

void CInvasionOfMercadiaCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Hand)
			{
				CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pSelectionPlayer).ApplyTo(pCard);
				DrawCards(GetGame(), pSelectionPlayer, 2);
			}
			return;
		}
}

CKyrenFlamewrightCard::CKyrenFlamewrightCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Kyren Flamewright"), CardType::Creature, CREATURE_TYPE2(Goblin, Spellshaper), nID, Power(3), Life(3),
		CardType::Red)
{
	// {2}{R}, {T}, Discard a card: Create two 1/1 blue and red Elemental creature tokens. Creatures you control get +1/+0 and gain haste
	// until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") RED_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	cpAbility->SetAbilityText(_T("Create two 1/1 Elementals; creatures you control get +1/+0 and haste. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKyrenFlamewrightCard::BeforeTokens));
	AddAbility(cpAbility.GetPointer());
}

bool CKyrenFlamewrightCard::BeforeTokens(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CTokenCreationModifier(GetGame(), _T("Elemental (BH)"), 55273, 2).ApplyTo(pController);
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetCardType().IsCreature())
			PumpCreature(pBattlefield->GetAt(i), 1, 0, CreatureKeyword::Haste);
	return true;
}

//____________________________________________________________________________
//
CInvasionOfMoagCard::CInvasionOfMoagCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Moag"), nID, _T("2") GREEN_MANA_TEXT WHITE_MANA_TEXT, 5, _T("Bloomwielder Dryads"))
{
	// When this Siege enters, put a +1/+1 counter on each creature you control.
	AddEnterTrigger(this, &CInvasionOfMoagCard::BeforeCounters);
}

bool CInvasionOfMoagCard::BeforeCounters(CAbilityAction* pAction)
{
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	std::vector<CCard*> creatures;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetCardType().IsCreature())
			creatures.push_back(pBattlefield->GetAt(i));
	for (size_t i = 0; i < creatures.size(); ++i)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(creatures[i]);
	return true;
}

CBloomwielderDryadsCard::CBloomwielderDryadsCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Bloomwielder Dryads"), CardType::Creature, CREATURE_TYPE(Dryad), nID, Power(3), Life(3),
		CardType::Green | CardType::White)
	, m_Ward(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// At the beginning of your end step, put a +1/+1 counter on target creature you control.
	CTargeting* pTargeting = AddStepTargetTrigger<CBloomwielderDryadsCard>(this, NodeId::EndStep, NULL,
		&CBloomwielderDryadsCard::BeforeCounter, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CBloomwielderDryadsCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CInvasionOfMuragandaCard::CInvasionOfMuragandaCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Muraganda"), nID, _T("4") GREEN_MANA_TEXT, 6, _T("Primordial Plasm"))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CInvasionOfMuragandaCard::OnSelected))
{
	// When this Siege enters, put a +1/+1 counter on target creature you control. Then that creature fights up to one target creature
	// you don't control. (the second creature is chosen as the ability resolves)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CInvasionOfMuragandaCard::BeforeFight, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CInvasionOfMuragandaCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pCreature = pAction->GetAssociatedCard();
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return false;
	CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCreature);

	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pAction->GetController())
			continue;
		CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (!pCard->GetCardType().IsCreature())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Fight %s"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pAction->GetController(), (DWORD)pCreature);
	return false;
}

void CInvasionOfMuragandaCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			Fight((CCard*)dwContext1, (CCard*)it->dwContext);
			return;
		}
}

CPrimordialPlasmCard::CPrimordialPlasmCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Primordial Plasm"), CardType::Creature, CREATURE_TYPE(Ooze), nID, Power(4), Life(4),
		CardType::Green)
{
	// At the beginning of combat on your turn, another target creature gets +2/+2 and loses all abilities until end of turn.
	// (partial: it doesn't lose its abilities)
	CTargeting* pTargeting = AddStepTargetTrigger<CPrimordialPlasmCard>(this, NodeId::BeginningOfCombatStep, NULL,
		&CPrimordialPlasmCard::BeforePump, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
}

bool CPrimordialPlasmCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 2, 2);
	return false;
}

//____________________________________________________________________________
//
CInvasionOfNewCapennaCard::CInvasionOfNewCapennaCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of New Capenna"), nID, WHITE_MANA_TEXT BLACK_MANA_TEXT, 4, _T("Holy Frazzle-Cannon"))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CInvasionOfNewCapennaCard::OnSelected))
{
	// When this Siege enters, you may sacrifice an artifact or creature. When you do, exile target artifact or creature an opponent
	// controls. (the target is chosen when the ability triggers)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CInvasionOfNewCapennaCard::BeforeSacrifice, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CInvasionOfNewCapennaCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget)
		return false;
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!pCard->GetCardType().IsCreature() && !(pCard->GetCardType() & CardType::Artifact).Any())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Sacrifice %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController, (DWORD)pTarget);
	return false;
}

void CInvasionOfNewCapennaCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pSacrificed = (CCard*)it->dwContext;
			if (!pSacrificed || pSacrificed->GetZoneId() != ZoneId::Battlefield)
				return;
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pSelectionPlayer).ApplyTo(pSacrificed);
			CCard* pTarget = (CCard*)dwContext1;
			if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
				CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pTarget);
			return;
		}
}

CHolyFrazzleCannonCard::CHolyFrazzleCannonCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("Holy Frazzle-Cannon"), CardType::Artifact | CardType::Equipment, nID,
		CardType::White | CardType::Black)
{
	// Equip {1}
	AddSimpleEquip(this, _T("1"), 0, 0, CreatureKeyword::Null);

	// Whenever equipped creature attacks, put a +1/+1 counter on that creature and each other creature you control that shares a
	// creature type with it. (as Infested Fleshcutter)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHolyFrazzleCannonCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHolyFrazzleCannonCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CHolyFrazzleCannonCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	if (!EquippedByComparer(const_cast<CHolyFrazzleCannonCard*>(this))(pCreature))
		return false;
	triggerContext.nValue1 = (DWORD)(CCard*)pCreature;
	return true;
}

bool CHolyFrazzleCannonCard::BeforeCounters(CAbilityAction* pAction)
{
	CCreatureCard* pEquipped = dynamic_cast<CCreatureCard*>((CCard*)GetTriggerValue1(pAction));
	if (!pEquipped || pEquipped->GetZoneId() != ZoneId::Battlefield)
		return true;
	CreatureTypeComparer sharesType(pEquipped->GetCreatureType(), false);
	std::vector<CCard*> creatures;
	creatures.push_back(pEquipped);
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard != (CCard*)pEquipped && pCard->GetCardType().IsCreature() && sharesType(pCard))
			creatures.push_back(pCard);
	}
	for (size_t i = 0; i < creatures.size(); ++i)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(creatures[i]);
	return true;
}

//____________________________________________________________________________
//
CInvasionOfPyruleaCard::CInvasionOfPyruleaCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Pyrulea"), nID, GREEN_MANA_TEXT BLUE_MANA_TEXT, 4, _T("Gargantuan Slabhorn"))
{
	// When this Siege enters, scry 3, then reveal the top card of your library. If it's a land or double-faced card, draw a card.
	AddEnterTrigger(this, &CInvasionOfPyruleaCard::BeforeScry);
}

bool CInvasionOfPyruleaCard::BeforeScry(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CScryModifier(GetGame(), 3, this).ApplyTo(pController);
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;
	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);
	if ((pTop->GetCardType() & CardType::_Land).Any() || dynamic_cast<CDoubleFacedCreatureCard*>(pTop) || dynamic_cast<CMomSiegeBase*>(pTop))
		DrawCards(GetGame(), pController, 1);
	return true;
}

CGargantuanSlabhornCard::CGargantuanSlabhornCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Gargantuan Slabhorn"), CardType::Creature, CREATURE_TYPE(Beast), nID, Power(4), Life(4),
		CardType::Green | CardType::Blue)
	, m_Ward(this)
{
	// Trample, ward {2}
	GetCreatureKeyword()->AddTrample(FALSE);
	m_Ward.SetManaCost(_T("2"));

	// Other transformed permanents you control have trample and ward {2}.
	// Not implemented: the engine doesn't know which permanents are transformed, and ward can't be granted.
}

//____________________________________________________________________________
//
CInvasionOfRavnicaCard::CInvasionOfRavnicaCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Ravnica"), nID, _T("5"), 4, _T("Guildpact Paragon"))
{
	// When this Siege enters, exile target nonland permanent an opponent controls that isn't exactly two colors.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CInvasionOfRavnicaCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new AndCardComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
		new NegateCardComparer(new MomExactlyTwoColorsComparer)));
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CInvasionOfRavnicaCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	return false;
}

CGuildpactParagonCard::CGuildpactParagonCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Guildpact Paragon"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID, Power(5), Life(5),
		CardType::Null)
	, m_TwoColorsFilter(_T("a card that's exactly two colors"), _T("cards that are exactly two colors"), new MomExactlyTwoColorsComparer)
{
	// Whenever you cast a spell that's exactly two colors, look at the top six cards of your library. You may reveal a card that's
	// exactly two colors from among them and put it into your hand. Put the rest on the bottom of your library in a random order.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new MomExactlyTwoColorsComparer);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGuildpactParagonCard::BeforeLook));
	AddAbility(cpAbility.GetPointer());
}

bool CGuildpactParagonCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHand(GetGame(), pAction->GetController(), 6, &m_TwoColorsFilter);
	return true;
}

//____________________________________________________________________________
//
CInvasionOfRegathaCard::CInvasionOfRegathaCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Regatha"), nID, _T("2") RED_MANA_TEXT, 5, _T("Disciples of the Inferno"))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CInvasionOfRegathaCard::OnSelected))
{
	// When this Siege enters, it deals 4 damage to another target battle or opponent and 1 damage to up to one target creature. (the
	// creature is chosen as the ability resolves)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CInvasionOfRegathaCard::BeforeDamage, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new AndCardComparer(new CardTypeComparer(CardType::Battle, false),
		new NegateCardComparer(new SpecificCardComparer(this))));
	pTargeting->SetIncludePlayers(TRUE);
	pTargeting->SetIncludeOpponentPlayersOnly();
}

bool CInvasionOfRegathaCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		DealDamageToPlayer(this, pPlayer, 4);
	else
		DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), 4);

	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (!pCard->GetCardType().IsCreature())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Deal 1 damage to %s"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pAction->GetController());
	return false;
}

void CInvasionOfRegathaCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			DealDamageToCreatureOrPlaneswalker(this, (CCard*)it->dwContext, 1);
			return;
		}
}

CDisciplesOfTheInfernoCard::CDisciplesOfTheInfernoCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Disciples of the Inferno"), CardType::Creature, CREATURE_TYPE2(Human, Monk), nID, Power(4), Life(4),
		CardType::Red)
{
	// Prowess
	AddProwess(this);

	// If a noncreature source you control would deal damage to a creature, battle, or opponent, it deals that much damage plus 2
	// instead.
	// Not implemented: there are no replacement effects on damage.
}

//____________________________________________________________________________
//
CInvasionOfSegoviaCard::CInvasionOfSegoviaCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Segovia"), nID, _T("2") BLUE_MANA_TEXT, 4, _T("Caetus, Sea Tyrant of Segovia"))
{
	// When this Siege enters, create two 1/1 blue Kraken creature tokens with trample.
	AddEnterTrigger(this, &CInvasionOfSegoviaCard::BeforeKrakens);
}

bool CInvasionOfSegoviaCard::BeforeKrakens(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Kraken (D)"), 55274, 2).ApplyTo(pAction->GetController());
	return true;
}

CCaetusSeaTyrantOfSegoviaCard::CCaetusSeaTyrantOfSegoviaCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Caetus, Sea Tyrant of Segovia"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Serpent),
		nID, Power(3), Life(3), CardType::Blue)
{
	// Noncreature spells you cast have convoke.
	// Not implemented: convoke can't be granted to other spells.

	// At the beginning of your end step, untap up to four target creatures.
	CTargeting* pTargeting = AddStepTargetTrigger<CCaetusSeaTyrantOfSegoviaCard>(this, NodeId::EndStep, NULL,
		&CCaetusSeaTyrantOfSegoviaCard::BeforeUntap, Characteristic::Positive);
	pTargeting->SetSubjectCount(0, 4);
}

bool CCaetusSeaTyrantOfSegoviaCard::BeforeUntap(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield && targets.GetAt(i)->GetOrientation()->IsTapped())
			CCardOrientationModifier(FALSE).ApplyTo(targets.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CInvasionOfShandalarCard::CInvasionOfShandalarCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Shandalar"), nID, _T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, 4, _T("Leyline Surge"))
{
	// When this Siege enters, return up to three target permanent cards from your graveyard to your hand.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CInvasionOfShandalarCard::BeforeReturn, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::_Permanent, false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 3);
}

bool CInvasionOfShandalarCard::BeforeReturn(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(targets.GetAt(i));
	return false;
}

CLeylineSurgeCard::CLeylineSurgeCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("Leyline Surge"), CardType::GlobalEnchantment, nID, CardType::Green)
	, m_PermanentFilter(_T("a permanent card"), _T("permanent cards"), new CardTypeComparer(CardType::_Permanent, false))
{
	// At the beginning of your upkeep, you may put a permanent card from your hand onto the battlefield.
	AddStepTrigger<CLeylineSurgeCard>(this, NodeId::UpkeepStep, true, NULL, &CLeylineSurgeCard::BeforePut);
}

bool CLeylineSurgeCard::BeforePut(CAbilityAction* pAction)
{
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Hand, 0, 1, &m_PermanentFilter, ZoneId::Battlefield, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CInvasionOfTarkirCard::CInvasionOfTarkirCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Tarkir"), nID, _T("1") RED_MANA_TEXT, 5, _T("Defiant Thundermaw"))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CInvasionOfTarkirCard::OnSelected))
{
	// When this Siege enters, reveal any number of Dragon cards from your hand. When you do, this Siege deals X plus 2 damage to any
	// other target, where X is the number of cards revealed this way. (the target is chosen when the ability triggers)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CInvasionOfTarkirCard::BeforeReveal, false, Characteristic::Negative);
	SetAnyTarget(pTargeting);
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
}

bool CInvasionOfTarkirCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	CCard* pCard = pPlayer ? NULL : pAction->GetAssociatedCard();
	if (!pPlayer && !pCard)
		return false;

	CZone* pHand = pAction->GetController()->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pDragon = pHand->GetAt(i);
		if (!CreatureTypeComparer(CREATURE_TYPE(Dragon), false)(pDragon))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pDragon;
		entry.cpAssociatedCard = pDragon;
		entry.strText.Format(_T("Reveal %s"), pDragon->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.empty())
	{
		DealDamage(pCard, pPlayer, 2);
		return false;
	}
	m_Selection.AddSelectionRequest(entries, 0, (int)entries.size(), this, pAction->GetController(), (DWORD)pCard, (DWORD)pPlayer);
	return false;
}

void CInvasionOfTarkirCard::DealDamage(CCard* pCard, CPlayer* pPlayer, int nDamage)
{
	if (pPlayer)
		DealDamageToPlayer(this, pPlayer, nDamage);
	else
		DealDamageToCreatureOrPlaneswalker(this, pCard, nDamage);
}

void CInvasionOfTarkirCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int nRevealed = 0;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			++nRevealed;
	DealDamage((CCard*)dwContext1, (CPlayer*)dwContext2, nRevealed + 2);
}

CDefiantThundermawCard::CDefiantThundermawCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Defiant Thundermaw"), CardType::Creature, CREATURE_TYPE(Dragon), nID, Power(4), Life(4),
		CardType::Red)
{
	// Flying, trample
	GetCreatureKeyword()->AddFlying(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever a Dragon you control attacks, it deals 2 damage to any target. (the damage is dealt by this creature)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
								 CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	SetAnyTarget(&cpAbility->GetTargeting());
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDefiantThundermawCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDefiantThundermawCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CDefiantThundermawCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	return pCreature->GetController() == GetController() && CreatureTypeComparer(CREATURE_TYPE(Dragon), false)(pCreature);
}

bool CDefiantThundermawCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 2);
	return false;
}

//____________________________________________________________________________
//
CInvasionOfTherosCard::CInvasionOfTherosCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Theros"), nID, _T("2") WHITE_MANA_TEXT, 4, _T("Ephara, Ever-Sheltering"))
	, m_SearchFilter(_T("an Aura, God, or Demigod card"), _T("Aura, God, or Demigod cards"),
		new OrCardComparer(new CardTypeComparer(CardType::_Aura, false), new CreatureTypeComparer(CREATURE_TYPE2(God, Demigod), false)))
{
	// When this Siege enters, search your library for an Aura, God, or Demigod card, reveal it, put it into your hand, then shuffle.
	AddEnterTrigger(this, &CInvasionOfTherosCard::BeforeSearch);
}

bool CInvasionOfTherosCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_SearchFilter);
	return true;
}

CEpharaEverShelteringCard::CEpharaEverShelteringCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Ephara, Ever-Sheltering"), CardType::Creature | CardType::GlobalEnchantment | CardType::Legendary,
		CREATURE_TYPE(God), nID, Power(4), Life(4), CardType::White | CardType::Blue)
{
	// Ephara has lifelink and indestructible as long as you control at least three other enchantments.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new MomOtherEnchantmentsComparer(this, 3)),
				Power(+0), Life(+0), CreatureKeyword::Null));
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Lifelink | CardKeyword::Indestructible);
		cpAbility->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever another enchantment you control enters, draw a card.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Enchantment, false));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEpharaEverShelteringCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CEpharaEverShelteringCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CInvasionOfTolvadaCard::CInvasionOfTolvadaCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Tolvada"), nID, _T("3") WHITE_MANA_TEXT BLACK_MANA_TEXT, 5, _T("The Broken Sky"))
{
	// When this Siege enters, return target nonbattle permanent card from your graveyard to the battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CInvasionOfTolvadaCard::BeforeReturn, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new AndCardComparer(new CardTypeComparer(CardType::_Permanent, false),
		new NegateCardComparer(new CardTypeComparer(CardType::Battle, false))));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CInvasionOfTolvadaCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

CTheBrokenSkyCard::CTheBrokenSkyCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("The Broken Sky"), CardType::GlobalEnchantment, nID, CardType::White | CardType::Black)
{
	// Creature tokens you control get +1/+0 and have lifelink.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Token, false)),
				Power(+1), Life(+0), CreatureKeyword::Null));
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Lifelink);
		cpAbility->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, create a 1/1 white and black Spirit creature token with flying.
	AddStepTrigger<CTheBrokenSkyCard>(this, NodeId::EndStep, false, NULL, &CTheBrokenSkyCard::BeforeSpirit);
}

bool CTheBrokenSkyCard::BeforeSpirit(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Spirit (C)"), 2815, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CInvasionOfUlgrothaCard::CInvasionOfUlgrothaCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Ulgrotha"), nID, _T("4") BLACK_MANA_TEXT, 5, _T("Grandmother Ravi Sengir"))
{
	// When this Siege enters, it deals 3 damage to any other target and you gain 3 life.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CInvasionOfUlgrothaCard::BeforeDamage, false, Characteristic::Negative);
	SetAnyTarget(pTargeting);
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
}

bool CInvasionOfUlgrothaCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 3);
	GainLife(this, pAction->GetController(), 3);
	return false;
}

CGrandmotherRaviSengirCard::CGrandmotherRaviSengirCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Grandmother Ravi Sengir"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard),
		nID, Power(3), Life(3), CardType::Black)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Whenever a creature an opponent controls dies, put a +1/+1 counter on Grandmother Ravi Sengir and you gain 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromOpponentsOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGrandmotherRaviSengirCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CGrandmotherRaviSengirCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	GainLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CInvasionOfVrynCard::CInvasionOfVrynCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Vryn"), nID, _T("3") BLUE_MANA_TEXT, 4, _T("Overloaded Mage-Ring"))
{
	// When this Siege enters, draw three cards, then discard a card.
	AddEnterTrigger(this, &CInvasionOfVrynCard::BeforeDraw);
}

bool CInvasionOfVrynCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 3);
	DiscardCards(GetGame(), pAction->GetController(), 1);
	return true;
}

COverloadedMageRingCard::COverloadedMageRingCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("Overloaded Mage-Ring"), CardType::Artifact, nID, CardType::Blue)
{
	// {1}, {T}, Sacrifice this artifact: Copy target spell you control. You may choose new targets for the copy. (as Dual Casting;
	// partial: only instant and sorcery spells)
	counted_ptr<CActivatedAbility<CTargetCopyCastSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetCopyCastSpell>>(this, _T("1"),
			new CardTypeComparer(CardType::Instant | CardType::Sorcery, false), ZoneId::Stack));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CInvasionOfXerexCard::CInvasionOfXerexCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Xerex"), nID, _T("2") WHITE_MANA_TEXT BLUE_MANA_TEXT, 4, _T("Vertex Paladin"))
{
	// When this Siege enters, return up to one target creature to its owner's hand.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CInvasionOfXerexCard::BeforeBounce, false, Characteristic::Negative);
	pTargeting->SetSubjectCount(0, 1);
}

bool CInvasionOfXerexCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	return false;
}

CVertexPaladinCard::CVertexPaladinCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Vertex Paladin"), CardType::Creature, CREATURE_TYPE2(Angel, Knight), nID, Power(0), Life(0),
		CardType::White | CardType::Blue)
{
	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// Vertex Paladin's power and toughness are each equal to the number of creatures you control.
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Battlefield, new AnyCreatureComparer));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CInvasionOfZendikarCard::CInvasionOfZendikarCard(CGame* pGame, UINT nID)
	: CMomSiegeBase(pGame, _T("Invasion of Zendikar"), nID, _T("3") GREEN_MANA_TEXT, 3, _T("Awakened Skyclave"))
{
	// When this Siege enters, search your library for up to two basic land cards, put them onto the battlefield tapped, then shuffle.
	AddEnterTrigger(this, &CInvasionOfZendikarCard::BeforeSearch);
}

bool CInvasionOfZendikarCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 2, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	return true;
}

CAwakenedSkyclaveCard::CAwakenedSkyclaveCard(CGame* pGame, UINT nID)
	: CMdfcBackFaceCreatureCard(pGame, _T("Awakened Skyclave"), CardType::Creature | CardType::NonbasicLand, CREATURE_TYPE(Elemental), nID,
		Power(4), Life(4), CardType::Green)
{
	// Vigilance, haste. As long as this creature is on the battlefield, it's a land in addition to its other types.
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// {T}: Add one mana of any color.
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, colors[i]));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CAlabasterHostIntercessorCard::CAlabasterHostIntercessorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Alabaster Host Intercessor"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Samurai), nID,
		_T("5") WHITE_MANA_TEXT, Power(3), Life(4))
{
	// When this creature enters, exile target creature an opponent controls until this creature leaves the battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CAlabasterHostIntercessorCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
	AddLeaveTrigger(this, &CAlabasterHostIntercessorCard::BeforeReturn);

	// Plainscycling {2}
	AddTypeCycling(this, _T("2"), _T("Plains"));
}

bool CAlabasterHostIntercessorCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CAlabasterHostIntercessorCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CAlabasterHostSanctifierCard::CAlabasterHostSanctifierCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Alabaster Host Sanctifier"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Cleric), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);
}

//____________________________________________________________________________
//
CAttentiveSkywardenCard::CAttentiveSkywardenCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Attentive Skywarden"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Kor), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CAttentiveSkywardenCard::OnSelected))
{
	// Whenever this creature deals combat damage to a player or battle, transform up to one target Incubator token you control.
	// (partial: only to a player; the Incubator is chosen as the ability resolves)
	AddCombatDamagePlayerTrigger(this, &CAttentiveSkywardenCard::BeforeTransform);
}

bool CAttentiveSkywardenCard::BeforeTransform(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	GetTransformableIncubators(pAction->GetController(), entries);
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pAction->GetController());
	return true;
}

void CAttentiveSkywardenCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			CIncubateSupport::Transform((CCard*)it->dwContext);
}

//____________________________________________________________________________
//
CBolaSlingerCard::CBolaSlingerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bola Slinger"), CardType::Creature, CREATURE_TYPE2(Cat, Soldier), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Backup 1 (partial: the other creature doesn't gain the attack ability)
	AddEnterTargetTrigger(this, &CBolaSlingerCard::BeforeBackup, false, Characteristic::Positive);

	// Whenever this creature attacks, tap target artifact or creature an opponent controls.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CBolaSlingerCard::BeforeTap, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CBolaSlingerCard::BeforeBackup(CAbilityAction* pAction)
{
	ApplyBackup(this, pAction, 1, CreatureKeyword::Null);
	return false;
}

bool CBolaSlingerCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield && !pTarget->GetOrientation()->IsTapped())
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CBoonBringerValkyrieCard::CBoonBringerValkyrieCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Boon-Bringer Valkyrie"), CardType::Creature, CREATURE_TYPE2(Angel, Warrior), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
{
	// Backup 1. Flying, first strike, lifelink
	GetCreatureKeyword()->AddFirstStrike(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);
	AddEnterTargetTrigger(this, &CBoonBringerValkyrieCard::BeforeBackup, false, Characteristic::Positive);
}

bool CBoonBringerValkyrieCard::BeforeBackup(CAbilityAction* pAction)
{
	ApplyBackup(this, pAction, 1, CreatureKeyword::Flying | CreatureKeyword::FirstStrike, CardKeyword::Lifelink);
	return false;
}

//____________________________________________________________________________
//
CDuskLegionDuelistCard::CDuskLegionDuelistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dusk Legion Duelist"), CardType::Creature, CREATURE_TYPE2(Vampire, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_nTurn(-1)
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever one or more +1/+1 counters are put on this creature, draw a card. This ability triggers only once each turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetOnIncreaseOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDuskLegionDuelistCard::SetCounterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDuskLegionDuelistCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CDuskLegionDuelistCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name,
	int old, int n_value)
{
	if (pFromCard != this || n_value <= old || _tcscmp(name, _T("+1/+1")) != 0 || GetZoneId() != ZoneId::Battlefield)
		return false;
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nTurn == nTurn)
		return false;
	m_nTurn = nTurn;
	return true;
}

bool CDuskLegionDuelistCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CEleshNornCard::CEleshNornCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Elesh Norn"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Phyrexian, Praetor), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(5))
	, m_SacrificeFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever a source an opponent controls deals damage to you or a permanent you control, that source's controller loses 2 life
	// unless they pay {1}. (as Smothering Tithe: any player may pay; partial: the damage to planeswalkers isn't counted)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetCanBeDenied();
		cpAbility->GetDenialCost().SetManaCost(_T("1"));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CEleshNornCard::SetPlayerDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEleshNornCard::BeforeLoseLife));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::CreatureEventCallback, &CWhenDamageDealt::SetCreatureEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetCanBeDenied();
		cpAbility->GetDenialCost().SetManaCost(_T("1"));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CEleshNornCard::SetCreatureDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEleshNornCard::BeforeLoseLife));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}{W}, Sacrifice three other creatures: Exile Elesh Norn, then return it to the battlefield transformed under its owner's
	// control. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") WHITE_MANA_TEXT));
	cpAbility->GetCost().AddSacrificeCardCost(3, &m_SacrificeFilter);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Exile Elesh Norn, then return it to the battlefield transformed. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEleshNornCard::BeforeTransform));
	AddAbility(cpAbility.GetPointer());
}

bool CEleshNornCard::SetPlayerDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer,
	Damage damage) const
{
	if (!pFromCard || pToPlayer != GetController() || pFromCard->GetController() == GetController())
		return false;
	triggerContext.nValue1 = (DWORD)pFromCard->GetController();
	return true;
}

bool CEleshNornCard::SetCreatureDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CCreatureCard* pToCreature, Damage damage) const
{
	if (!pFromCard || !pToCreature || pToCreature->GetController() != GetController() || pFromCard->GetController() == GetController())
		return false;
	triggerContext.nValue1 = (DWORD)pFromCard->GetController();
	return true;
}

bool CEleshNornCard::BeforeLoseLife(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)GetTriggerValue1(pAction);
	if (pPlayer)
		LoseLife(this, pPlayer, 2);
	return true;
}

bool CEleshNornCard::BeforeTransform(CAbilityAction* pAction)
{
	ExileAndReturnPermanentBackFace(this, _T("The Argent Etchings"), GetOwner());
	return true;
}

CTheArgentEtchingsCard::CTheArgentEtchingsCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("The Argent Etchings"), CardType::GlobalEnchantment, nID, CardType::White)
	, m_Saga(this, 3)
{
	// I - Incubate 2 five times, then transform all Incubator tokens you control.
	SAGA_CHAPTER(1, CTheArgentEtchingsCard, BeforeChapter1);
	// II - Creatures you control get +1/+1 and gain double strike until end of turn.
	SAGA_CHAPTER(2, CTheArgentEtchingsCard, BeforeChapter2);
	// III - Destroy all other permanents except for artifacts, lands, and Phyrexians. Exile this Saga, then return it to the battlefield
	// (front face up).
	SAGA_CHAPTER(3, CTheArgentEtchingsCard, BeforeChapter3);
}

bool CTheArgentEtchingsCard::BeforeChapter1(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	for (int i = 0; i < 5; ++i)
		CIncubateSupport::Incubate(this, pController, 2);
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	std::vector<CCard*> incubators;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (CIncubateSupport::CanTransform(pBattlefield->GetAt(i)))
			incubators.push_back(pBattlefield->GetAt(i));
	for (size_t i = 0; i < incubators.size(); ++i)
		CIncubateSupport::Transform(incubators[i]);
	return true;
}

bool CTheArgentEtchingsCard::BeforeChapter2(CAbilityAction* pAction)
{
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetCardType().IsCreature())
			PumpCreature(pBattlefield->GetAt(i), 1, 1, CreatureKeyword::DoubleStrike);
	return true;
}

bool CTheArgentEtchingsCard::BeforeChapter3(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	std::vector<CCard*> permanents;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard == this || (pCard->GetCardType() & (CardType::Artifact | CardType::_Land)).Any() ||
				CreatureTypeComparer(CREATURE_TYPE(Phyrexian), false)(pCard))
				continue;
			permanents.push_back(pCard);
		}
	}
	for (size_t i = 0; i < permanents.size(); ++i)
		if (permanents[i]->GetZoneId() == ZoneId::Battlefield)
			DestroyPermanent(permanents[i], pController);

	// Exile this Saga, then return it to the battlefield (front face up): the Elesh Norn card in exile
	CCard* pFront = GetFrontFace();
	if (GetZoneId() == ZoneId::Battlefield)
		Move(GetOwner()->GetZoneById(ZoneId::Exile), pController, MoveType::Others);
	if (pFront && pFront->GetZoneId() == ZoneId::Exile)
		CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pFront->GetOwner()).ApplyTo(pFront);
	return true;
}

//____________________________________________________________________________
//
CEnduringBondwardenCard::CEnduringBondwardenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Enduring Bondwarden"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		WHITE_MANA_TEXT, Power(0), Life(1))
	, m_nCounters(0)
{
	// Backup 1 (partial: the other creature doesn't gain the dies ability)
	AddEnterTargetTrigger(this, &CEnduringBondwardenCard::BeforeBackup, false, Characteristic::Positive);

	// (remembers its +1/+1 counters as they change: the engine removes the counters before the move events, as The Ozolith)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CEnduringBondwardenCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature dies, put its counters on target creature you control. (partial: only its +1/+1 counters)
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CEnduringBondwardenCard::BeforeMove, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CEnduringBondwardenCard::BeforeBackup(CAbilityAction* pAction)
{
	ApplyBackup(this, pAction, 1, CreatureKeyword::Null);
	return false;
}

bool CEnduringBondwardenCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name,
	int old, int n_value)
{
	if (pFromCard == this && _tcscmp(name, _T("+1/+1")) == 0 && GetZoneId() == ZoneId::Battlefield)
		m_nCounters = n_value;
	return false;
}

bool CEnduringBondwardenCard::BeforeMove(CAbilityAction* pAction)
{
	int nCount = m_nCounters;
	m_nCounters = 0;
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield && nCount > 0)
		CCardCounterModifier(_T("+1/+1"), +nCount).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CEssenceOfOrthodoxyCard::CEssenceOfOrthodoxyCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Essence of Orthodoxy"), CardType::Creature, CREATURE_TYPE(Phyrexian), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Whenever this creature or another Phyrexian you control enters, incubate 2.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Phyrexian), false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEssenceOfOrthodoxyCard::BeforeIncubate));
	AddAbility(cpAbility.GetPointer());
}

bool CEssenceOfOrthodoxyCard::BeforeIncubate(CAbilityAction* pAction)
{
	CIncubateSupport::Incubate(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CGoldenScaleAeronautCard::CGoldenScaleAeronautCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Golden-Scale Aeronaut"), CardType::Creature, CREATURE_TYPE2(Dwarf, Pilot), nID,
		_T("4") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// Backup 1. Flying
	AddEnterTargetTrigger(this, &CGoldenScaleAeronautCard::BeforeBackup, false, Characteristic::Positive);
}

bool CGoldenScaleAeronautCard::BeforeBackup(CAbilityAction* pAction)
{
	ApplyBackup(this, pAction, 1, CreatureKeyword::Flying);
	return false;
}

//____________________________________________________________________________
//
CGuardianOfGhirapurCard::CGuardianOfGhirapurCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Guardian of Ghirapur"), CardType::Creature, CREATURE_TYPE(Angel), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, exile up to one other target creature or artifact you control. Return it to the battlefield under its
	// owner's control at the beginning of the next end step.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CGuardianOfGhirapurCard::BeforeExile, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new AndCardComparer(
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)),
		new NegateCardComparer(new SpecificCardComparer(this))));
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CGuardianOfGhirapurCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	if (pTarget->GetZoneId() != ZoneId::Exile)
		return false;

	// (as Long Road Home)
	CScheduledCardModifier pReturn = CScheduledCardModifier(GetGame(),
		new CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pTarget->GetOwner()),
		TurnNumberDelta(-1), NodeId::EndStep, false, CScheduledCardModifier::Operation::ApplyToLater);
	pReturn.ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CHeliodTheRadiantDawnCard::CHeliodTheRadiantDawnCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Heliod, the Radiant Dawn"), CardType::Creature | CardType::GlobalEnchantment | CardType::Legendary,
		CREATURE_TYPE(God), nID, _T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4), Power(4), Life(6),
		_T("Heliod, the Warped Eclipse"))
{
	// Heliod, the Warped Eclipse is a Phyrexian God. (You may cast spells as though they had flash. Spells you cast cost {1} less for
	// each card your opponents have drawn this turn: not implemented)
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Null);

	// When Heliod enters, return target enchantment card that isn't a God from your graveyard to your hand.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CHeliodTheRadiantDawnCard::BeforeReturn, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new AndCardComparer(new CardTypeComparer(CardType::_Enchantment, false),
		new NegateCardComparer(new CreatureTypeComparer(CREATURE_TYPE(God), false))));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();

	// {3}{U/P}: Transform Heliod. Activate only as a sorcery. (a version paying 2 life for {U/P})
	LPCTSTR costs[] = { _T("3") BLUE_MANA_TEXT, _T("3") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform Heliod. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHeliodTheRadiantDawnCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CHeliodTheRadiantDawnCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

bool CHeliodTheRadiantDawnCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		Transform();
	return true;
}

CHeliodTheWarpedEclipseCard::CHeliodTheWarpedEclipseCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Heliod, the Warped Eclipse"), CardType::Creature | CardType::GlobalEnchantment | CardType::Legendary,
		CREATURE_TYPE2(Phyrexian, God), nID, _T(""), Power(4), Life(6))
{
	// (the back face of Heliod, the Radiant Dawn, only to show it)
}

//____________________________________________________________________________
//
CInfectedDefectorCard::CInfectedDefectorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Infected Defector"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Knight), nID,
		_T("4") WHITE_MANA_TEXT, Power(4), Life(3))
{
	// When this creature dies, incubate 3.
	AddDiesTrigger(this, &CInfectedDefectorCard::BeforeIncubate);
}

bool CInfectedDefectorCard::BeforeIncubate(CAbilityAction* pAction)
{
	CIncubateSupport::Incubate(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CKithkinBillyriderCard::CKithkinBillyriderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kithkin Billyrider"), CardType::Creature, CREATURE_TYPE2(Kithkin, Knight), nID,
		_T("2") WHITE_MANA_TEXT, Power(1), Life(3))
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);
}

//____________________________________________________________________________
//
CKnightErrantOfEosCard::CKnightErrantOfEosCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Knight-Errant of Eos"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("4") WHITE_MANA_TEXT, Power(4), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CKnightErrantOfEosCard::OnSelected))
	, m_nConvoked(0)
{
	// Convoke (partial: the creatures only pay generic mana, as Guilds of Ravnica; the versions remember how many creatures convoked)
	GetSpells().GetAt(0)->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKnightErrantOfEosCard::BeforeCast));
	AddPermanentConvoke(this, 4, WHITE_MANA_TEXT, &CKnightErrantOfEosCard::BeforeConvoked);

	// When this creature enters, look at the top six cards of your library. You may reveal up to two creature cards with mana value X
	// or less from among them, where X is the number of creatures that convoked this creature. Put the revealed cards into your hand,
	// then shuffle.
	AddEnterIfTrigger(this, &CKnightErrantOfEosCard::SetCastContext, &CKnightErrantOfEosCard::BeforeLook);
}

bool CKnightErrantOfEosCard::BeforeCast(CAbilityAction* pAction)
{
	m_nConvoked = 0;
	return true;
}

bool CKnightErrantOfEosCard::BeforeConvoked(CAbilityAction* pAction)
{
	const CCountedCardContainer* pTapped = pAction->GetCostConfigEntry().GetTapCards();
	m_nConvoked = pTapped ? pTapped->GetSize() : 0;
	return true;
}

bool CKnightErrantOfEosCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	triggerContext.nValue1 = moveType == MoveType::Cast ? (DWORD)m_nConvoked : 0;
	return true;
}

bool CKnightErrantOfEosCard::BeforeLook(CAbilityAction* pAction)
{
	int nX = GetTriggerValue1(pAction);
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	std::vector<SelectionEntry> entries;
	for (int i = pLibrary->GetSize() - 1; i >= 0 && i >= pLibrary->GetSize() - 6; --i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		if (!pCard->GetCardType().IsCreature() || (int)pCard->GetConvertedManaCost() > nX)
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into your hand"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.empty())
	{
		pLibrary->Shuffle();
		return true;
	}
	m_Selection.AddSelectionRequest(entries, 0, entries.size() < 2 ? (int)entries.size() : 2, this, pController);
	return true;
}

void CKnightErrantOfEosCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Library)
				CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		}
	pSelectionPlayer->GetZoneById(ZoneId::Library)->Shuffle();
}

//____________________________________________________________________________
//
CKnightOfTheNewCoalitionCard::CKnightOfTheNewCoalitionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Knight of the New Coalition"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When this creature enters, create a 2/2 white and blue Knight creature token with vigilance.
	AddEnterTrigger(this, &CKnightOfTheNewCoalitionCard::BeforeKnight);
}

bool CKnightOfTheNewCoalitionCard::BeforeKnight(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Knight (F)"), 55272, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMonasteryMentorCard::CMonasteryMentorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Monastery Mentor"), CardType::Creature, CREATURE_TYPE2(Human, Monk), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Prowess
	AddProwess(this);

	// Whenever you cast a noncreature spell, create a 1/1 white Monk creature token with prowess.
	AddNoncreatureCastTrigger(this, &CMonasteryMentorCard::BeforeMonk);
}

bool CMonasteryMentorCard::BeforeMonk(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Monk (A)"), 55024, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CNornsInquisitorCard::CNornsInquisitorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Norn's Inquisitor"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Knight), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, incubate 2.
	AddEnterTrigger(this, &CNornsInquisitorCard::BeforeIncubate);

	// Whenever a permanent you control transforms into a Phyrexian, put a +1/+1 counter on it.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(TRANSFORM_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardControllerComparer(this));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CNornsInquisitorCard::SetTransformContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNornsInquisitorCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CNornsInquisitorCard::BeforeIncubate(CAbilityAction* pAction)
{
	CIncubateSupport::Incubate(this, pAction->GetController(), 2);
	return true;
}

bool CNornsInquisitorCard::SetTransformContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, int nValue) const
{
	if (!pCard || !CreatureTypeComparer(CREATURE_TYPE(Phyrexian), false)(pCard))
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CNornsInquisitorCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
CPhyrexianCensorCard::CPhyrexianCensorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Phyrexian Censor"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Wizard), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Each player can't cast more than one non-Phyrexian spell each turn.
	// Not implemented: the number of spells of a kind can't be limited.

	// Non-Phyrexian creatures enter tapped. (they're tapped as they enter, without the stack)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetSkipStack(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPhyrexianCensorCard::SetEnterContext));
	AddAbility(cpAbility.GetPointer());
}

bool CPhyrexianCensorCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard && pCard != (const CCard*)this && pCard->GetZoneId() == ZoneId::Battlefield &&
		!CreatureTypeComparer(CREATURE_TYPE(Phyrexian), false)(pCard) && !pCard->GetOrientation()->IsTapped())
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CPhyrexianPegasusCard::CPhyrexianPegasusCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Phyrexian Pegasus"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Pegasus), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Whenever this creature attacks, another target attacking creature without flying gains flying until end of turn.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CPhyrexianPegasusCard::BeforeFlying, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new CreatureKeywordComparer(CreatureKeyword::Flying, false));
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
}

bool CPhyrexianPegasusCard::BeforeFlying(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 0, 0, CreatureKeyword::Flying);
	return false;
}

//____________________________________________________________________________
//
CProgenitorExarchCard::CProgenitorExarchCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Progenitor Exarch"), CardType::Creature, CREATURE_TYPE3(Phyrexian, Cat, Cleric), nID,
		WHITE_MANA_TEXT, Power(1), Life(2))
{
	// {X}{X}{W}
	GetSpells().GetAt(0)->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, TRUE);

	// When this creature enters, incubate 3 X times.
	AddEnterIfTrigger(this, &CProgenitorExarchCard::SetCastContext, &CProgenitorExarchCard::BeforeIncubate);

	// {T}: Transform target Incubator token you control.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new CardTypeComparer(CardType::Incubator, false), FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityText(_T("Transform target Incubator token you control. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CProgenitorExarchCard::BeforeTransform));
	AddAbility(cpAbility.GetPointer());
}

bool CProgenitorExarchCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	triggerContext.nValue1 = moveType == MoveType::Cast ? (DWORD)GetLastCastingCostConfigEntry().GetExtraValue() : 0;
	return triggerContext.nValue1 > 0;
}

bool CProgenitorExarchCard::BeforeIncubate(CAbilityAction* pAction)
{
	int nX = GetTriggerValue1(pAction);
	for (int i = 0; i < nX; ++i)
		CIncubateSupport::Incubate(this, pAction->GetController(), 3);
	return true;
}

bool CProgenitorExarchCard::BeforeTransform(CAbilityAction* pAction)
{
	CIncubateSupport::Transform(GetFirstCardTarget(pAction));
	return false;
}

//____________________________________________________________________________
//
CSeedpodCaretakerCard::CSeedpodCaretakerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Seedpod Caretaker"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSeedpodCaretakerCard::OnSelected))
{
	// When this creature enters, choose one - Put a +1/+1 counter on target artifact or creature you control. / Transform target
	// Incubator token you control. (one target, an artifact or creature you control; the mode is chosen as the ability resolves)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSeedpodCaretakerCard::BeforeChoose, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CSeedpodCaretakerCard::BeforeChoose(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (!CIncubateSupport::CanTransform(pTarget))
	{
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pTarget);
		return false;
	}
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Put a +1/+1 counter on it");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("Transform it");
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), (DWORD)pTarget);
	return false;
}

void CSeedpodCaretakerCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pTarget = (CCard*)dwContext1;
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			if (it->dwContext == 1)
				CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pTarget);
			else
				CIncubateSupport::Transform(pTarget);
			return;
		}
}

//____________________________________________________________________________
//
CSeraphOfNewCapennaCard::CSeraphOfNewCapennaCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Seraph of New Capenna"), CardType::Creature, CREATURE_TYPE2(Angel, Soldier), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2), Power(3), Life(3), _T("Seraph of New Phyrexia"))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSeraphOfNewCapennaCard::OnSelected))
{
	// Flying (both faces). Seraph of New Phyrexia is a Phyrexian Angel.
	GetCreatureKeyword()->AddFlying(FALSE);
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Soldier);

	// {4}{B/P}: Transform this creature. Activate only as a sorcery. (a version paying 2 life for {B/P})
	LPCTSTR costs[] = { _T("4") BLACK_MANA_TEXT, _T("4") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform this creature. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSeraphOfNewCapennaCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}

	// (back face) Whenever this creature attacks, you may sacrifice another creature or artifact. If you do, this creature gets +2/+1
	// until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback, &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSeraphOfNewCapennaCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSeraphOfNewCapennaCard::BeforeSacrifice));
	AddAbility(cpAbility.GetPointer());
}

bool CSeraphOfNewCapennaCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		Transform();
	return true;
}

bool CSeraphOfNewCapennaCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return GetOrientation()->IsSecondFaced() == TRUE;
}

bool CSeraphOfNewCapennaCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard == this || (!pCard->GetCardType().IsCreature() && !(pCard->GetCardType() & CardType::Artifact).Any()))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Sacrifice %s (+2/+1)"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return true;
}

void CSeraphOfNewCapennaCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
			{
				CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pSelectionPlayer).ApplyTo(pCard);
				PumpCreature(this, 2, 1);
			}
			return;
		}
}

CSeraphOfNewPhyrexiaCard::CSeraphOfNewPhyrexiaCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Seraph of New Phyrexia"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Angel), nID,
		_T(""), Power(3), Life(3))
{
	// (the back face of Seraph of New Capenna, only to show it)
}

//____________________________________________________________________________
//
CSigiledSentinelCard::CSigiledSentinelCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sigiled Sentinel"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// Backup 1. Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);
	AddEnterTargetTrigger(this, &CSigiledSentinelCard::BeforeBackup, false, Characteristic::Positive);
}

bool CSigiledSentinelCard::BeforeBackup(CAbilityAction* pAction)
{
	ApplyBackup(this, pAction, 1, CreatureKeyword::Vigilance);
	return false;
}

//____________________________________________________________________________
//
CSunBlessedGuardianCard::CSunBlessedGuardianCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Sun-Blessed Guardian"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2), Power(3), Life(3), _T("Furnace-Blessed Conqueror"))
{
	// Furnace-Blessed Conqueror is a Phyrexian Cleric.
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Human);

	// {5}{R/P}: Transform this creature. Activate only as a sorcery. (a version paying 2 life for {R/P})
	LPCTSTR costs[] = { _T("5") RED_MANA_TEXT, _T("5") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform this creature. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSunBlessedGuardianCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}

	// (back face) Whenever this creature attacks, create a tapped and attacking token that's a copy of it. ...
	// Not implemented: a token can't enter the battlefield attacking.
}

bool CSunBlessedGuardianCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		Transform();
	return true;
}

CFurnaceBlessedConquerorCard::CFurnaceBlessedConquerorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Furnace-Blessed Conqueror"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Cleric), nID,
		_T(""), Power(3), Life(3))
{
	// (the back face of Sun-Blessed Guardian, only to show it)
}

//____________________________________________________________________________
//
CSwordswornCavalierCard::CSwordswornCavalierCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Swordsworn Cavalier"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(1))
{
	// This creature has first strike as long as another Knight entered the battlefield under your control this turn. (it gains first
	// strike until end of turn when another Knight enters under your control, without the stack)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetSkipStack(TRUE);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Knight), false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSwordswornCavalierCard::SetKnightContext));
	AddAbility(cpAbility.GetPointer());
}

bool CSwordswornCavalierCard::SetKnightContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard && pCard != (const CCard*)this && GetZoneId() == ZoneId::Battlefield)
		PumpCreature(const_cast<CSwordswornCavalierCard*>(this), 0, 0, CreatureKeyword::FirstStrike);
	return false;
}

//____________________________________________________________________________
//
CTarkirDuneshaperCard::CTarkirDuneshaperCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Tarkir Duneshaper"), CardType::Creature, CREATURE_TYPE2(Dog, Warrior), nID,
		WHITE_MANA_TEXT, Power(1), Life(2), Power(4), Life(3), _T("Burnished Dunestomper"))
{
	// Burnished Dunestomper is a Phyrexian Dog Warrior with trample.
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Null);
	SetSecondFaceKeywords(this, CreatureKeyword::Trample);

	// {4}{G/P}: Transform this creature. Activate only as a sorcery. (a version paying 2 life for {G/P})
	LPCTSTR costs[] = { _T("4") GREEN_MANA_TEXT, _T("4") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform this creature. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTarkirDuneshaperCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CTarkirDuneshaperCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		Transform();
	return true;
}

CBurnishedDunestomperCard::CBurnishedDunestomperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Burnished Dunestomper"), CardType::Creature, CREATURE_TYPE3(Phyrexian, Dog, Warrior), nID,
		_T(""), Power(4), Life(3))
{
	// (the back face of Tarkir Duneshaper, only to show it)
	GetCreatureKeyword()->AddTrample(FALSE);
}

//____________________________________________________________________________
//
CTillerOfFleshCard::CTillerOfFleshCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tiller of Flesh"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Knight), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(4))
	, m_pLastSpell(NULL)
{
	// Whenever you cast a spell that targets one or more permanents, incubate 2. (as Season of Growth: a permanent becomes the target of
	// your spell on the top of the stack; once for each spell)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
						   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, TRUE, FALSE));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new TrueCardComparer);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTillerOfFleshCard::SetTargetedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTillerOfFleshCard::BeforeIncubate));
	AddAbility(cpAbility.GetPointer());
}

bool CTillerOfFleshCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pByPlayer) const
{
	if (!IsYourSpellOnTop(GetGame(), pByPlayer, GetController()))
		return false;
	const CStackAbilityAction* pTop = GetGame()->GetStack().GetTopAction();
	if (pTop == m_pLastSpell)
		return false;
	m_pLastSpell = pTop;
	return true;
}

bool CTillerOfFleshCard::BeforeIncubate(CAbilityAction* pAction)
{
	CIncubateSupport::Incubate(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CZhalfirinLancerCard::CZhalfirinLancerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Zhalfirin Lancer"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Whenever another Knight you control enters, this creature gets +1/+1 and gains vigilance until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Knight), false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CZhalfirinLancerCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CZhalfirinLancerCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 1, CreatureKeyword::Vigilance);
	return true;
}

//____________________________________________________________________________
//
CAncientImperiosaurCard::CAncientImperiosaurCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ancient Imperiosaur"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(6))
	, m_Ward(this)
	, m_nConvoked(0)
{
	// Trample, ward {2}
	GetCreatureKeyword()->AddTrample(FALSE);
	m_Ward.SetManaCost(_T("2"));

	// Convoke (partial: the creatures only pay generic mana, as Guilds of Ravnica; the versions remember how many creatures convoked)
	GetSpells().GetAt(0)->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAncientImperiosaurCard::BeforeCast));
	AddPermanentConvoke(this, 5, GREEN_MANA_TEXT GREEN_MANA_TEXT, &CAncientImperiosaurCard::BeforeConvoked);

	// This creature enters with two +1/+1 counters on it for each creature that convoked it. (the counters are put as it enters,
	// without the stack)
	AddEnterIfTrigger(this, &CAncientImperiosaurCard::SetCastContext, &CAncientImperiosaurCard::BeforeNothing);
}

bool CAncientImperiosaurCard::BeforeCast(CAbilityAction* pAction)
{
	m_nConvoked = 0;
	return true;
}

bool CAncientImperiosaurCard::BeforeConvoked(CAbilityAction* pAction)
{
	const CCountedCardContainer* pTapped = pAction->GetCostConfigEntry().GetTapCards();
	m_nConvoked = pTapped ? pTapped->GetSize() : 0;
	return true;
}

bool CAncientImperiosaurCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType == MoveType::Cast && m_nConvoked > 0)
		CCardCounterModifier(_T("+1/+1"), +2 * m_nConvoked).ApplyTo(const_cast<CAncientImperiosaurCard*>(this));
	return false;
}

bool CAncientImperiosaurCard::BeforeNothing(CAbilityAction* pAction)
{
	return true;
}

//____________________________________________________________________________
//
CBondedHerdbeastCard::CBondedHerdbeastCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Bonded Herdbeast"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("4") GREEN_MANA_TEXT, Power(4), Life(5), Power(7), Life(5), _T("Plated Kilnbeast"))
{
	// Plated Kilnbeast is a Phyrexian Beast with menace.
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Null);
	SetSecondFaceKeywords(this, CreatureKeyword::CantBeBlockedBy1);

	// {4}{R/P}: Transform this creature. Activate only as a sorcery. (a version paying 2 life for {R/P})
	LPCTSTR costs[] = { _T("4") RED_MANA_TEXT, _T("4") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform this creature. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBondedHerdbeastCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CBondedHerdbeastCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		Transform();
	return true;
}

CPlatedKilnbeastCard::CPlatedKilnbeastCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Plated Kilnbeast"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Beast), nID, _T(""), Power(7), Life(5))
{
	// (the back face of Bonded Herdbeast, only to show it)
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
}

//____________________________________________________________________________
//
CChompingKavuCard::CChompingKavuCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Chomping Kavu"), CardType::Creature, CREATURE_TYPE(Kavu), nID,
		_T("3") GREEN_MANA_TEXT, Power(3), Life(3))
	, m_BlockerFilter(_T("a creature with power 3 or greater"), _T("creatures with power 3 or greater"),
		new CreaturePowerComparer<std::greater_equal<int>>(3))
{
	// Backup 1 (partial: the other creature doesn't gain the evasion)
	AddEnterTargetTrigger(this, &CChompingKavuCard::BeforeBackup, false, Characteristic::Positive);

	// This creature can't be blocked by creatures with power 2 or less.
	GetCreatureKeyword()->AddUnblockable(FALSE, &m_BlockerFilter);
}

bool CChompingKavuCard::BeforeBackup(CAbilityAction* pAction)
{
	ApplyBackup(this, pAction, 1, CreatureKeyword::Null);
	return false;
}

//____________________________________________________________________________
//
CConverterBeastCard::CConverterBeastCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Converter Beast"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Beast), nID,
		_T("3") GREEN_MANA_TEXT, Power(0), Life(1))
{
	// When this creature enters, incubate 5.
	AddEnterTrigger(this, &CConverterBeastCard::BeforeIncubate);
}

bool CConverterBeastCard::BeforeIncubate(CAbilityAction* pAction)
{
	CIncubateSupport::Incubate(this, pAction->GetController(), 5);
	return true;
}

//____________________________________________________________________________
//
CCopperHostCrusherCard::CCopperHostCrusherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Copper Host Crusher"), CardType::Creature, CREATURE_TYPE3(Phyrexian, Bear, Rhino), nID,
		_T("6") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(8), Life(8))
{
	// Trample, hexproof
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCardKeyword()->AddHexproof(FALSE);
}

//____________________________________________________________________________
//
CDeeprootWayfinderCard::CDeeprootWayfinderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Deeproot Wayfinder"), CardType::Creature, CREATURE_TYPE2(Merfolk, Scout), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CDeeprootWayfinderCard::OnSelected))
{
	// Whenever this creature deals combat damage to a player or battle, surveil 1, then you may return a land card from your graveyard
	// to the battlefield tapped. (partial: only to a player)
	AddCombatDamagePlayerTrigger(this, &CDeeprootWayfinderCard::BeforeSurveil);
}

bool CDeeprootWayfinderCard::BeforeSurveil(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pController);

	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCard* pCard = pGraveyard->GetAt(i);
		if (!(pCard->GetCardType() & CardType::_Land).Any())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Return %s to the battlefield tapped"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return true;
}

void CDeeprootWayfinderCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
			{
				CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer);
				pModifier.SetTapped(TRUE);
				pModifier.ApplyTo(pCard);
			}
			return;
		}
}

//____________________________________________________________________________
//
CDoomskarWarriorCard::CDoomskarWarriorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Doomskar Warrior"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(3))
	, m_LookFilter(_T("a creature or land card"), _T("creature or land cards"), new CardTypeComparer(CardType::Creature | CardType::_Land, false))
{
	// Backup 1 (the other creature gains trample; partial: not the damage ability). Trample
	GetCreatureKeyword()->AddTrample(FALSE);
	AddEnterTargetTrigger(this, &CDoomskarWarriorCard::BeforeBackup, false, Characteristic::Positive);

	// Whenever this creature deals combat damage to a player or battle, look at that many cards from the top of your library. You may
	// reveal a creature or land card from among them and put it into your hand. Put the rest on the bottom of your library in a random
	// order. (as Gishath; partial: only to a player)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::PlayerEventCallback, &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDoomskarWarriorCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDoomskarWarriorCard::BeforeLook));
	AddAbility(cpAbility.GetPointer());
}

bool CDoomskarWarriorCard::BeforeBackup(CAbilityAction* pAction)
{
	ApplyBackup(this, pAction, 1, CreatureKeyword::Trample);
	return false;
}

bool CDoomskarWarriorCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	triggerContext.nValue1 = (DWORD)(-(int)damage.m_nLifeDelta);
	return true;
}

bool CDoomskarWarriorCard::BeforeLook(CAbilityAction* pAction)
{
	int nCount = GetTriggerValue1(pAction);
	if (nCount > 0)
		LookTopToHand(GetGame(), pAction->GetController(), nCount, &m_LookFilter);
	return true;
}

//____________________________________________________________________________
//
CFairgroundsTrumpeterCard::CFairgroundsTrumpeterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fairgrounds Trumpeter"), CardType::Creature, CREATURE_TYPE(Elephant), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_nCounterTurn(-1)
{
	// (remembers the turn a +1/+1 counter was put on a permanent you control, without triggering)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().SetOnIncreaseOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFairgroundsTrumpeterCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of each end step, if a +1/+1 counter was put on a permanent under your control this turn, put a +1/+1 counter on
	// this creature.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFairgroundsTrumpeterCard::SetEndStepContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFairgroundsTrumpeterCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CFairgroundsTrumpeterCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name,
	int old, int n_value)
{
	if (pFromCard && n_value > old && _tcscmp(name, _T("+1/+1")) == 0 && pFromCard->GetZoneId() == ZoneId::Battlefield)
		m_nCounterTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CFairgroundsTrumpeterCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nCounterTurn == GetGame()->GetGameTurnNumber();
}

bool CFairgroundsTrumpeterCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CGnottvoldHermitCard::CGnottvoldHermitCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Gnottvold Hermit"), CardType::Creature, CREATURE_TYPE(Troll), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(4), Power(5), Life(5), _T("Chrome Host Hulk"))
{
	// Chrome Host Hulk is a Phyrexian Troll.
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Null);

	// {5}{U/P}: Transform this creature. Activate only as a sorcery. (a version paying 2 life for {U/P})
	LPCTSTR costs[] = { _T("5") BLUE_MANA_TEXT, _T("5") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform this creature. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGnottvoldHermitCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}

	// (back face) Whenever this creature attacks, up to one other target creature has base power and toughness 5/5 until end of turn.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
								 CWhenSelfAttackedBlocked::AttackEventCallback,
								 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	cpAbility->GetTargeting().SetSubjectCount(0, 1);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGnottvoldHermitCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGnottvoldHermitCard::BeforeBase));
	AddAbility(cpAbility.GetPointer());
}

bool CGnottvoldHermitCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		Transform();
	return true;
}

bool CGnottvoldHermitCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	return GetOrientation()->IsSecondFaced() == TRUE;
}

bool CGnottvoldHermitCard::BeforeBase(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		SetBasePowerToughness(pTarget, 5, 5, TRUE);
	return false;
}

CChromeHostHulkCard::CChromeHostHulkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Chrome Host Hulk"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Troll), nID, _T(""), Power(5), Life(5))
{
	// (the back face of Gnottvold Hermit, only to show it)
}

//____________________________________________________________________________
//
CHerbologyInstructorCard::CHerbologyInstructorCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Herbology Instructor"), CardType::Creature, CREATURE_TYPE2(Treefolk, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(3), Power(3), Life(3), _T("Malady Invoker"))
{
	// Malady Invoker is a Phyrexian Treefolk.
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Druid);

	// When this creature enters, you gain 3 life.
	AddEnterTrigger(this, &CHerbologyInstructorCard::BeforeLife);

	// {6}{B/P}: Transform this creature. Activate only as a sorcery. (a version paying 2 life for {B/P})
	LPCTSTR costs[] = { _T("6") BLACK_MANA_TEXT, _T("6") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform this creature. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHerbologyInstructorCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}

	// (back face) When this creature transforms into Malady Invoker, target creature an opponent controls gets -0/-X until end of turn,
	// where X is this creature's power.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(TRANSFORM_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHerbologyInstructorCard::BeforeShrink));
	AddAbility(cpAbility.GetPointer());
}

bool CHerbologyInstructorCard::BeforeLife(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	return true;
}

bool CHerbologyInstructorCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		Transform();
	return true;
}

bool CHerbologyInstructorCard::BeforeShrink(CAbilityAction* pAction)
{
	int nX = GET_INTEGER(GetPower());
	if (nX > 0)
		PumpCreature(pAction->GetAssociatedCard(), 0, -nX);
	return false;
}

CMaladyInvokerCard::CMaladyInvokerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Malady Invoker"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Treefolk), nID, _T(""), Power(3), Life(3))
{
	// (the back face of Herbology Instructor, only to show it)
}

//____________________________________________________________________________
//
CIridescentBlademasterCard::CIridescentBlademasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Iridescent Blademaster"), CardType::Creature, CREATURE_TYPE2(Elf, Warrior), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// {3}{G}: This creature gets +2/+2 until end of turn.
	AddSelfAbility(this, _T("3") GREEN_MANA_TEXT, _T("This creature gets +2/+2 until end of turn. Activates"),
		&CIridescentBlademasterCard::BeforePump);
}

bool CIridescentBlademasterCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 2, 2);
	return true;
}

//____________________________________________________________________________
//
bool CKamiOfWhisperedHopesCard::s_bAdding = false;

CKamiOfWhisperedHopesCard::CKamiOfWhisperedHopesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kami of Whispered Hopes"), CardType::Creature, CREATURE_TYPE(Spirit), nID,
		_T("2") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// If one or more +1/+1 counters would be put on a permanent you control, that many plus one +1/+1 counters are put on that
	// permanent instead. (as Hardened Scales: one more is put on it, without the stack)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().SetOnIncreaseOnly(TRUE);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKamiOfWhisperedHopesCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}: Add X mana of any one color, where X is this creature's power. (one mana ability for each color, as Nyx Lotus)
	typedef bool (CKamiOfWhisperedHopesCard::*Callback)(CAbilityAction*);
	Callback callbacks[] = { &CKamiOfWhisperedHopesCard::BeforeWhite, &CKamiOfWhisperedHopesCard::BeforeBlue,
		&CKamiOfWhisperedHopesCard::BeforeBlack, &CKamiOfWhisperedHopesCard::BeforeRed, &CKamiOfWhisperedHopesCard::BeforeGreen };
	LPCTSTR texts[] = { _T("Add {W} for each point of power"), _T("Add {U} for each point of power"), _T("Add {B} for each point of power"),
		_T("Add {R} for each point of power"), _T("Add {G} for each point of power") };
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

bool CKamiOfWhisperedHopesCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name,
	int old, int n_value)
{
	if (s_bAdding || !pFromCard || n_value <= old || _tcscmp(name, _T("+1/+1")) != 0)
		return false;
	if (pFromCard->GetZoneId() != ZoneId::Battlefield || GetZoneId() != ZoneId::Battlefield)
		return false;
	s_bAdding = true;
	CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pFromCard);
	s_bAdding = false;
	return false;
}

void CKamiOfWhisperedHopesCard::AddMana(CAbilityAction* pAction, LPCTSTR strMana)
{
	int nX = GET_INTEGER(GetPower());
	CString strPool;
	for (int i = 0; i < nX; ++i)
		strPool += strMana;
	if (!strPool.IsEmpty())
	{
		CManaPoolModifier pModifier = CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(strPool));
		pModifier.ApplyTo(pAction->GetController());
	}
}

bool CKamiOfWhisperedHopesCard::BeforeWhite(CAbilityAction* pAction) { AddMana(pAction, WHITE_MANA_TEXT); return true; }
bool CKamiOfWhisperedHopesCard::BeforeBlue(CAbilityAction* pAction) { AddMana(pAction, BLUE_MANA_TEXT); return true; }
bool CKamiOfWhisperedHopesCard::BeforeBlack(CAbilityAction* pAction) { AddMana(pAction, BLACK_MANA_TEXT); return true; }
bool CKamiOfWhisperedHopesCard::BeforeRed(CAbilityAction* pAction) { AddMana(pAction, RED_MANA_TEXT); return true; }
bool CKamiOfWhisperedHopesCard::BeforeGreen(CAbilityAction* pAction) { AddMana(pAction, GREEN_MANA_TEXT); return true; }

//____________________________________________________________________________
//
COvergrownPestCard::COvergrownPestCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Overgrown Pest"), CardType::Creature, CREATURE_TYPE(Pest), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_LookFilter(_T("a land or double-faced card"), _T("land or double-faced cards"), new MomLandOrDoubleFacedComparer)
{
	// When this creature enters, look at the top five cards of your library. You may reveal a land or double-faced card from among them
	// and put that card into your hand. Put the rest on the bottom of your library in a random order.
	AddEnterTrigger(this, &COvergrownPestCard::BeforeLook);
}

bool COvergrownPestCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHand(GetGame(), pAction->GetController(), 5, &m_LookFilter);
	return true;
}

//____________________________________________________________________________
//
CPlacidRottentailCard::CPlacidRottentailCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Placid Rottentail"), CardType::Creature, CREATURE_TYPE2(Fungus, Rabbit), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
	, m_SelfFilter(_T("this card"), _T("this card"), new SpecificCardComparer(this))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// {2}{G}, Exile this card from your graveyard: Put two +1/+1 counters on target creature. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") GREEN_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_SelfFilter);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Put two +1/+1 counters on target creature. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPlacidRottentailCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CPlacidRottentailCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget)
		CCardCounterModifier(_T("+1/+1"), +2).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CPolukranosRebornCard::CPolukranosRebornCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Polukranos Reborn"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Hydra), nID,
		GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(5), Power(6), Life(6), _T("Polukranos, Engine of Ruin"))
	, m_bTransformed(FALSE)
{
	// Reach (both faces). Polukranos, Engine of Ruin is a Phyrexian Hydra with lifelink.
	GetCreatureKeyword()->AddReach(FALSE);
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Null);
	AddCardModifier(new CCardKeywordModifier(CardKeyword::Lifelink, TRUE, FALSE));

	// {6}{W/P}: Transform Polukranos Reborn. Activate only as a sorcery. (a version paying 2 life for {W/P})
	LPCTSTR costs[] = { _T("6") WHITE_MANA_TEXT, _T("6") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform Polukranos Reborn. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPolukranosRebornCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}

	// (back face) Whenever Polukranos or another nontoken Hydra you control dies, create a 3/3 green and white Phyrexian Hydra creature
	// token with reach and a 3/3 green and white Phyrexian Hydra creature token with lifelink.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Hydra), false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPolukranosRebornCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPolukranosRebornCard::BeforeHydras));
	AddAbility(cpAbility.GetPointer());
}

bool CPolukranosRebornCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
	{
		Transform();
		m_bTransformed = TRUE;
	}
	return true;
}

bool CPolukranosRebornCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard == (const CCard*)this)
	{
		// (the back face was up as it died)
		BOOL bTransformed = m_bTransformed;
		m_bTransformed = FALSE;
		return bTransformed == TRUE;
	}
	return GetZoneId() == ZoneId::Battlefield && GetOrientation()->IsSecondFaced() && !pCard->GetCardType().IsToken();
}

bool CPolukranosRebornCard::BeforeHydras(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Phyrexian Hydra (A)"), 55276, 1).ApplyTo(pAction->GetController());
	CTokenCreationModifier(GetGame(), _T("Phyrexian Hydra (B)"), 55277, 1).ApplyTo(pAction->GetController());
	return true;
}

CPolukranosEngineOfRuinCard::CPolukranosEngineOfRuinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Polukranos, Engine of Ruin"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Phyrexian, Hydra), nID,
		_T(""), Power(6), Life(6))
{
	// (the back face of Polukranos Reborn, only to show it)
	GetCreatureKeyword()->AddReach(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);
}

//____________________________________________________________________________
//
CPortentTrackerCard::CPortentTrackerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Portent Tracker"), CardType::Creature, CREATURE_TYPE2(Satyr, Scout), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// {T}: Untap target land.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new CardTypeComparer(CardType::_Land, false), FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetAbilityText(_T("Untap target land. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPortentTrackerCard::BeforeUntap));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}: Choose target battle. If an opponent protects it, remove a defense counter from it. Otherwise, put a defense counter on it.
	// Activate only as a sorcery.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new CardTypeComparer(CardType::Battle, false), FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetAbilityText(_T("Choose target battle: remove or put a defense counter. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPortentTrackerCard::BeforeBattle));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CPortentTrackerCard::BeforeUntap(CAbilityAction* pAction)
{
	CCard* pTarget = GetFirstCardTarget(pAction);
	if (pTarget && pTarget->GetOrientation()->IsTapped())
		CCardOrientationModifier(FALSE).ApplyTo(pTarget);
	return false;
}

bool CPortentTrackerCard::BeforeBattle(CAbilityAction* pAction)
{
	CBattleCard* pBattle = dynamic_cast<CBattleCard*>(GetFirstCardTarget(pAction));
	if (!pBattle)
		return false;
	CPlayer* pProtector = pBattle->GetProtector();
	BOOL bOpponent = pProtector && pProtector != pAction->GetController();
	CCardCounterModifier(DEFENSE_COUNTER, bOpponent ? -1 : +1).ApplyTo(pBattle);
	return false;
}

//____________________________________________________________________________
//
CRavenousSailbackCard::CRavenousSailbackCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ravenous Sailback"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("4") GREEN_MANA_TEXT, Power(3), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CRavenousSailbackCard::OnSelected))
{
	// When this creature enters, choose one - This creature gains haste until end of turn. / Destroy target artifact or enchantment.
	// (up to one target, chosen when it triggers; the mode is chosen as it resolves)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CRavenousSailbackCard::BeforeChoose, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false));
	pTargeting->SetSubjectCount(0, 1);
}

bool CRavenousSailbackCard::BeforeChoose(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
	{
		PumpCreature(this, 0, 0, CreatureKeyword::Haste);
		return false;
	}
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("This creature gains haste until end of turn");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText.Format(_T("Destroy %s"), pTarget->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), (DWORD)pTarget);
	return false;
}

void CRavenousSailbackCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pTarget = (CCard*)dwContext1;
			if (it->dwContext == 1)
				PumpCreature(this, 0, 0, CreatureKeyword::Haste);
			else if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
				DestroyPermanent(pTarget, pSelectionPlayer);
			return;
		}
}

//____________________________________________________________________________
//
CRuinsRecluseCard::CRuinsRecluseCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ruins Recluse"), CardType::Creature, CREATURE_TYPE(Spider), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(1))
{
	// Reach, deathtouch
	GetCreatureKeyword()->AddReach(FALSE);
	GetCardKeyword()->AddDeathtouch(FALSE);

	// {3}{G}: Put a +1/+1 counter on this creature.
	AddSelfAbility(this, _T("3") GREEN_MANA_TEXT, _T("Put a +1/+1 counter on this creature. Activates"), &CRuinsRecluseCard::BeforeCounter);
}

bool CRuinsRecluseCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CSandstalkerMolochCard::CSandstalkerMolochCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sandstalker Moloch"), CardType::Creature, CREATURE_TYPE(Lizard), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(2))
	, m_nSpellTurn(-1)
	, m_PermanentFilter(_T("a permanent card"), _T("permanent cards"), new CardTypeComparer(CardType::_Permanent, false))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// (remembers the turn an opponent cast a blue and/or black spell, in any zone, without triggering)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCastAny > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Blue | CardType::Black, false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSandstalkerMolochCard::SetSpellContext));
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature enters, if an opponent cast a blue and/or black spell this turn, look at the top four cards of your library.
	// You may reveal a permanent card from among them and put it into your hand. Put the rest on the bottom of your library in a random
	// order.
	AddEnterIfTrigger(this, &CSandstalkerMolochCard::SetEnterContext, &CSandstalkerMolochCard::BeforeLook);
}

bool CSandstalkerMolochCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (pCard && pCard->GetController() != GetController())
		m_nSpellTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CSandstalkerMolochCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return m_nSpellTurn == GetGame()->GetGameTurnNumber();
}

bool CSandstalkerMolochCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHand(GetGame(), pAction->GetController(), 4, &m_PermanentFilter);
	return true;
}

//____________________________________________________________________________
//
CSerpentBladeAssailantCard::CSerpentBladeAssailantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Serpent-Blade Assailant"), CardType::Creature, CREATURE_TYPE2(Elf, Warrior), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(1))
{
	// Backup 1. Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);
	AddEnterTargetTrigger(this, &CSerpentBladeAssailantCard::BeforeBackup, false, Characteristic::Positive);
}

bool CSerpentBladeAssailantCard::BeforeBackup(CAbilityAction* pAction)
{
	ApplyBackup(this, pAction, 1, CreatureKeyword::Null, CardKeyword::Deathtouch);
	return false;
}

//____________________________________________________________________________
//
CStreetwiseNegotiatorCard::CStreetwiseNegotiatorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Streetwise Negotiator"), CardType::Creature, CREATURE_TYPE2(Cat, Citizen), nID,
		_T("1") GREEN_MANA_TEXT, Power(0), Life(2))
{
	// Backup 1
	AddEnterTargetTrigger(this, &CStreetwiseNegotiatorCard::BeforeBackup, false, Characteristic::Positive);

	// This creature assigns combat damage equal to its toughness rather than its power.
	// Not implemented: only all the creatures of a player can assign combat damage by their toughness (Assault Formation).
}

bool CStreetwiseNegotiatorCard::BeforeBackup(CAbilityAction* pAction)
{
	ApplyBackup(this, pAction, 1, CreatureKeyword::Null);
	return false;
}

//____________________________________________________________________________
//
CSurrakAndGoreclawCard::CSurrakAndGoreclawCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Surrak and Goreclaw"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Bear), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(5))
{
	// Trample. Other creatures you control have trample.
	GetCreatureKeyword()->AddTrample(FALSE);
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new AnyCreatureComparer, Power(+0), Life(+0), CreatureKeyword::Trample));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever another nontoken creature you control enters, put a +1/+1 counter on it. It gains haste until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSurrakAndGoreclawCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSurrakAndGoreclawCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CSurrakAndGoreclawCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (!pCard || pCard->GetCardType().IsToken())
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CSurrakAndGoreclawCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCard);
		PumpCreature(pCard, 0, 0, CreatureKeyword::Haste);
	}
	return true;
}

//____________________________________________________________________________
//
CTimberlandAncientCard::CTimberlandAncientCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Timberland Ancient"), CardType::Creature, CREATURE_TYPE(Treefolk), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(5))
{
	// Reach, trample. Forestcycling {2}
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);
	AddTypeCycling(this, _T("2"), _T("Forests"));
}

//____________________________________________________________________________
//
CVorinclexCard::CVorinclexCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vorinclex"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Phyrexian, Praetor), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(6))
{
	// Reach, trample
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);

	// When Vorinclex enters, search your library for up to two Forest cards, reveal them, put them into your hand, then shuffle.
	AddEnterTrigger(this, &CVorinclexCard::BeforeSearch);

	// {6}{G}{G}: Exile Vorinclex, then return it to the battlefield transformed under its owner's control. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("6") GREEN_MANA_TEXT GREEN_MANA_TEXT));
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Exile Vorinclex, then return it to the battlefield transformed. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVorinclexCard::BeforeTransform));
	AddAbility(cpAbility.GetPointer());
}

bool CVorinclexCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 2, CCardFilter::GetFilter(_T("Forests")));
	return true;
}

bool CVorinclexCard::BeforeTransform(CAbilityAction* pAction)
{
	ExileAndReturnPermanentBackFace(this, _T("The Grand Evolution"), GetOwner());
	return true;
}

CTheGrandEvolutionCard::CTheGrandEvolutionCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("The Grand Evolution"), CardType::GlobalEnchantment, nID, CardType::Green)
	, m_Saga(this, 3)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTheGrandEvolutionCard::OnSelected))
{
	// I - Mill ten cards. Put up to two creature cards from among the milled cards onto the battlefield.
	SAGA_CHAPTER(1, CTheGrandEvolutionCard, BeforeChapter1);

	// II - Distribute seven +1/+1 counters among any number of target creatures you control. (partial: split as evenly as possible)
	CTargeting* pTargeting = m_Saga.AddChapterTarget(2, CAbility::ResolutionStartedCallback(this, &CTheGrandEvolutionCard::BeforeChapter2),
		Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 7);

	// III - Until end of turn, creatures you control gain "{1}: This creature fights target creature you don't control." Exile this
	// Saga, then return it to the battlefield (front face up). (partial: without the fight ability)
	SAGA_CHAPTER(3, CTheGrandEvolutionCard, BeforeChapter3);
}

bool CTheGrandEvolutionCard::BeforeChapter1(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	std::vector<CCard*> milled;
	for (int i = pLibrary->GetSize() - 1; i >= 0 && (int)milled.size() < 10; --i)
		milled.push_back(pLibrary->GetAt(i));
	Mill(pController, 10);

	std::vector<SelectionEntry> entries;
	for (size_t i = 0; i < milled.size(); ++i)
	{
		CCard* pCard = milled[i];
		if (pCard->GetZoneId() != ZoneId::Graveyard || !pCard->GetCardType().IsCreature())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s onto the battlefield"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, entries.size() < 2 ? (int)entries.size() : 2, this, pController);
	return true;
}

void CTheGrandEvolutionCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
				CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		}
}

bool CTheGrandEvolutionCard::BeforeChapter2(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	std::vector<CCard*> legal;
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			legal.push_back(targets.GetAt(i));
	int nCount = (int)legal.size();
	for (int i = 0; i < nCount; ++i)
	{
		int nCounters = 7 / nCount + (i < 7 % nCount ? 1 : 0);
		if (nCounters > 0)
			CCardCounterModifier(_T("+1/+1"), +nCounters).ApplyTo(legal[i]);
	}
	return false;
}

bool CTheGrandEvolutionCard::BeforeChapter3(CAbilityAction* pAction)
{
	// Exile this Saga, then return it to the battlefield (front face up): the Vorinclex card in exile
	CCard* pFront = GetFrontFace();
	if (GetZoneId() == ZoneId::Battlefield)
		Move(GetOwner()->GetZoneById(ZoneId::Exile), pAction->GetController(), MoveType::Others);
	if (pFront && pFront->GetZoneId() == ZoneId::Exile)
		CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pFront->GetOwner()).ApplyTo(pFront);
	return true;
}

//____________________________________________________________________________
//
CWarHistorianCard::CWarHistorianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("War Historian"), CardType::Creature, CREATURE_TYPE2(Human, Monk), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// This creature has indestructible as long as it attacked a battle this turn. (it gains indestructible until end of turn when it
	// attacks a battle, without the stack)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback, &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetSkipStack(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWarHistorianCard::SetAttackContext));
	AddAbility(cpAbility.GetPointer());
}

bool CWarHistorianCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	CPlaneswalkerCard* pAttacked = attacked.cpPlaneswalker.GetPointer();
	if (pAttacked && (pAttacked->GetCardType() & CardType::Battle).Any())
		GainCardKeyword(const_cast<CWarHistorianCard*>(this), CardKeyword::Indestructible);
	return false;
}

//____________________________________________________________________________
//
CWaryThespianCard::CWaryThespianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wary Thespian"), CardType::Creature, CREATURE_TYPE2(Cat, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(3), Life(1))
{
	// When this creature enters or dies, surveil 1.
	AddEnterTrigger(this, &CWaryThespianCard::BeforeSurveil);
	AddDiesTrigger(this, &CWaryThespianCard::BeforeSurveil);
}

bool CWaryThespianCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CWildwoodEscortCard::CWildwoodEscortCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wildwood Escort"), CardType::Creature, CREATURE_TYPE2(Elf, Warrior), nID,
		_T("4") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, return target creature or battle card from your graveyard to your hand.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CWildwoodEscortCard::BeforeReturn, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Creature | CardType::Battle, false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CWildwoodEscortCard::BeforeReturn(CAbilityAction* pAction)
{
	// If this creature would die, exile it instead. (as Lava Coil, given as the enter ability resolves)
	if (GetZoneId() == ZoneId::Battlefield)
	{
		CReplacementKeywordModifier pExile;
		pExile.GetModifier().SetOneTurnOnly(FALSE);
		pExile.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
		pExile.ApplyTo(this);
	}

	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CAkkiScrapchomperCard::CAkkiScrapchomperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Akki Scrapchomper"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Goblin), nID,
		RED_MANA_TEXT, Power(1), Life(1))
	, m_SacrificeFilter(_T("an artifact or land"), _T("artifacts or lands"), new CardTypeComparer(CardType::Artifact | CardType::_Land, false))
{
	// {1}{R}, {T}, Sacrifice an artifact or land: Draw a card.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("1") RED_MANA_TEXT, 1));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CAxgardArtisanCard::CAxgardArtisanCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Axgard Artisan"), CardType::Creature, CREATURE_TYPE2(Dwarf, Artificer), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1))
	, m_nTurn(-1)
{
	// Whenever one or more +1/+1 counters are put on this creature for the first time each turn, create a Treasure token.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetOnIncreaseOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAxgardArtisanCard::SetCounterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAxgardArtisanCard::BeforeTreasure));
	AddAbility(cpAbility.GetPointer());
}

bool CAxgardArtisanCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name,
	int old, int n_value)
{
	if (pFromCard != this || n_value <= old || _tcscmp(name, _T("+1/+1")) != 0 || GetZoneId() != ZoneId::Battlefield)
		return false;
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nTurn == nTurn)
		return false;
	m_nTurn = nTurn;
	return true;
}

bool CAxgardArtisanCard::BeforeTreasure(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBloodfeatherPhoenixCard::CBloodfeatherPhoenixCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Bloodfeather Phoenix"), CardType::Creature, CREATURE_TYPE(Phoenix), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// This creature can't block.
	GetCreatureKeyword()->AddCantBlock(FALSE);

	// Whenever an instant or sorcery spell you control deals damage to an opponent or battle, you may pay {R}. If you do, return this
	// card from your graveyard to the battlefield. It gains haste until end of turn. (listening in the graveyard; partial: only the
	// damage to an opponent)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealtAny,
						   CWhenDamageDealtAny::PlayerEventCallback, &CWhenDamageDealtAny::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(RED_MANA_TEXT);
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBloodfeatherPhoenixCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBloodfeatherPhoenixCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CBloodfeatherPhoenixCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, CPlayer* pToPlayer,
	Damage damage) const
{
	return GetZoneId() == ZoneId::Graveyard && pFromCard && pFromCard->GetController() == GetController() && pToPlayer &&
		pToPlayer != GetController() && (pFromCard->GetCardType() & (CardType::Instant | CardType::Sorcery)).Any();
}

bool CBloodfeatherPhoenixCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Graveyard)
		return true;
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 0, 0, CreatureKeyword::Haste);
	return true;
}

//____________________________________________________________________________
//
CCragsmasherYetiCard::CCragsmasherYetiCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cragsmasher Yeti"), CardType::Creature, CREATURE_TYPE(Yeti), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(2))
{
	// Mountaincycling {2}
	AddTypeCycling(this, _T("2"), _T("Mountains"));

	// Backup 2. Trample
	GetCreatureKeyword()->AddTrample(FALSE);
	AddEnterTargetTrigger(this, &CCragsmasherYetiCard::BeforeBackup, false, Characteristic::Positive);
}

bool CCragsmasherYetiCard::BeforeBackup(CAbilityAction* pAction)
{
	ApplyBackup(this, pAction, 2, CreatureKeyword::Trample);
	return false;
}

//____________________________________________________________________________
//
CEtaliPrimalConquerorCard::CEtaliPrimalConquerorCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Etali, Primal Conqueror"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elder, Dinosaur),
		nID, _T("5") RED_MANA_TEXT RED_MANA_TEXT, Power(7), Life(7), Power(11), Life(11), _T("Etali, Primal Sickness"))
{
	// Trample (both faces). Etali, Primal Sickness is a Phyrexian Elder Dinosaur with indestructible.
	GetCreatureKeyword()->AddTrample(FALSE);
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Null);
	AddCardModifier(new CCardKeywordModifier(CardKeyword::Indestructible, TRUE, FALSE));

	// When Etali enters, each player exiles cards from the top of their library until they exile a nonland card. You may cast any
	// number of spells from among the nonland cards exiled this way without paying their mana costs.
	// Not implemented: cards can't be cast without paying their costs during a resolution.

	// {9}{G/P}: Transform Etali. Activate only as a sorcery. (a version paying 2 life for {G/P})
	LPCTSTR costs[] = { _T("9") GREEN_MANA_TEXT, _T("9") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform Etali. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEtaliPrimalConquerorCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}

	// (back face) Whenever Etali deals combat damage to a player, they get that many poison counters.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::PlayerEventCallback, &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CEtaliPrimalConquerorCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEtaliPrimalConquerorCard::BeforePoison));
	AddAbility(cpAbility.GetPointer());
}

bool CEtaliPrimalConquerorCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		Transform();
	return true;
}

bool CEtaliPrimalConquerorCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	if (!GetOrientation()->IsSecondFaced() || !pPlayer)
		return false;
	triggerContext.nValue1 = (DWORD)pPlayer;
	triggerContext.nValue2 = (DWORD)(-(int)damage.m_nLifeDelta);
	return true;
}

bool CEtaliPrimalConquerorCard::BeforePoison(CAbilityAction* pAction)
{
	CTriggeredAbility<>::TriggeredActionType* pTriggered = dynamic_cast<CTriggeredAbility<>::TriggeredActionType*>(pAction);
	if (!pTriggered)
		return true;
	CPlayer* pPlayer = (CPlayer*)pTriggered->GetTriggerContext().nValue1;
	int nCount = (int)pTriggered->GetTriggerContext().nValue2;
	if (pPlayer && nCount > 0)
		CPoisonModifier(GetGame(), nCount).ApplyTo(pPlayer);
	return true;
}

CEtaliPrimalSicknessCard::CEtaliPrimalSicknessCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Etali, Primal Sickness"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Phyrexian, Elder, Dinosaur),
		nID, _T(""), Power(11), Life(11))
{
	// (the back face of Etali, Primal Conqueror, only to show it)
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCardKeyword()->AddIndestructible(FALSE);
}

//____________________________________________________________________________
//
CFearlessSkaldCard::CFearlessSkaldCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fearless Skald"), CardType::Creature, CREATURE_TYPE2(Dwarf, Berserker), nID,
		_T("4") RED_MANA_TEXT, Power(3), Life(2))
{
	// Backup 1. Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);
	AddEnterTargetTrigger(this, &CFearlessSkaldCard::BeforeBackup, false, Characteristic::Positive);
}

bool CFearlessSkaldCard::BeforeBackup(CAbilityAction* pAction)
{
	ApplyBackup(this, pAction, 1, CreatureKeyword::DoubleStrike);
	return false;
}

//____________________________________________________________________________
//
CFurnaceGremlinCard::CFurnaceGremlinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Furnace Gremlin"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Gremlin), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(2))
{
	// {1}{R}: This creature gets +1/+0 until end of turn.
	AddSelfAbility(this, _T("1") RED_MANA_TEXT, _T("This creature gets +1/+0 until end of turn. Activates"), &CFurnaceGremlinCard::BeforePump);

	// When this creature dies, incubate X, where X is its power.
	AddDiesTrigger(this, &CFurnaceGremlinCard::BeforeIncubate);
}

bool CFurnaceGremlinCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 0);
	return true;
}

bool CFurnaceGremlinCard::BeforeIncubate(CAbilityAction* pAction)
{
	int nX = GET_INTEGER(GetLastKnownPower());
	CIncubateSupport::Incubate(this, pAction->GetController(), nX > 0 ? nX : 0);
	return true;
}

//____________________________________________________________________________
//
CFurnaceHostChargerCard::CFurnaceHostChargerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Furnace Host Charger"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Giant), nID,
		_T("5") RED_MANA_TEXT, Power(5), Life(5))
{
	// Haste. Mountaincycling {2}
	GetCreatureKeyword()->AddHaste(FALSE);
	AddTypeCycling(this, _T("2"), _T("Mountains"));
}

//____________________________________________________________________________
//
CHangarScroungerCard::CHangarScroungerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hangar Scrounger"), CardType::Creature, CREATURE_TYPE2(Dwarf, Pilot), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(1))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CHangarScroungerCard::OnSelected))
{
	// Backup 1 (partial: the other creature doesn't gain the tap ability)
	AddEnterTargetTrigger(this, &CHangarScroungerCard::BeforeBackup, false, Characteristic::Positive);

	// Whenever this creature becomes tapped, you may discard a card. If you do, draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfOrientationChanged,
						   CWhenSelfOrientationChanged::EventCallback, &CWhenSelfOrientationChanged::SetTapEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHangarScroungerCard::BeforeLoot));
	AddAbility(cpAbility.GetPointer());
}

bool CHangarScroungerCard::BeforeBackup(CAbilityAction* pAction)
{
	ApplyBackup(this, pAction, 1, CreatureKeyword::Null);
	return false;
}

bool CHangarScroungerCard::BeforeLoot(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Discard %s and draw a card"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return true;
}

void CHangarScroungerCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Hand)
			{
				CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pSelectionPlayer).ApplyTo(pCard);
				DrawCards(GetGame(), pSelectionPlayer, 1);
			}
			return;
		}
}

//____________________________________________________________________________
//
CHarriedArtisanCard::CHarriedArtisanCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Harried Artisan"), CardType::Creature, CREATURE_TYPE2(Human, Artificer), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3), Power(3), Life(4), _T("Phyrexian Skyflayer"))
{
	// Haste (both faces). Phyrexian Skyflayer is a Phyrexian Artificer with flying.
	GetCreatureKeyword()->AddHaste(FALSE);
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Human);
	SetSecondFaceKeywords(this, CreatureKeyword::Flying);

	// {3}{W/P}: Transform this creature. Activate only as a sorcery. (a version paying 2 life for {W/P})
	LPCTSTR costs[] = { _T("3") WHITE_MANA_TEXT, _T("3") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform this creature. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHarriedArtisanCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CHarriedArtisanCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		Transform();
	return true;
}

CPhyrexianSkyflayerCard::CPhyrexianSkyflayerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Phyrexian Skyflayer"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Artificer), nID,
		_T(""), Power(3), Life(4))
{
	// (the back face of Harried Artisan, only to show it)
	GetCreatureKeyword()->AddHaste(FALSE);
}

//____________________________________________________________________________
//
CKarsusDepthguardCard::CKarsusDepthguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Karsus Depthguard"), CardType::Creature, CREATURE_TYPE2(Lizard, Warrior), nID,
		_T("2") RED_MANA_TEXT, Power(4), Life(3))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// As long as this creature's power is 5 or greater, it can attack as though it didn't have defender.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new SpecificCardComparer(this), new CreaturePowerComparer<std::greater_equal<int>>(5)),
			Power(+0), Life(+0), CreatureKeyword::DefenderMayAttack));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CKhenraSpellspearCard::CKhenraSpellspearCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Khenra Spellspear"), CardType::Creature, CREATURE_TYPE2(Jackal, Warrior), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2), Power(3), Life(3), _T("Gitaxian Spellstalker"))
{
	// Trample, prowess (both faces). Gitaxian Spellstalker is a Phyrexian Jackal. (partial: without its ward {2} and its second prowess)
	GetCreatureKeyword()->AddTrample(FALSE);
	AddProwess(this);
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Warrior);

	// {3}{U/P}: Transform this creature. Activate only as a sorcery. (a version paying 2 life for {U/P})
	LPCTSTR costs[] = { _T("3") BLUE_MANA_TEXT, _T("3") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform this creature. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKhenraSpellspearCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CKhenraSpellspearCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		Transform();
	return true;
}

CGitaxianSpellstalkerCard::CGitaxianSpellstalkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gitaxian Spellstalker"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Jackal), nID,
		_T(""), Power(3), Life(3))
{
	// (the back face of Khenra Spellspear, only to show it)
	GetCreatureKeyword()->AddTrample(FALSE);
}

//____________________________________________________________________________
//
COnakkeJavelineerCard::COnakkeJavelineerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Onakke Javelineer"), CardType::Creature, CREATURE_TYPE2(Ogre, Spirit), nID,
		_T("4") RED_MANA_TEXT, Power(5), Life(4))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// {T}: This creature deals 2 damage to target player or battle.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new CardTypeComparer(CardType::Battle, false), TRUE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("This creature deals 2 damage to target player or battle. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COnakkeJavelineerCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool COnakkeJavelineerCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToSpellTargets(this, pAction, 2);
	return false;
}

//____________________________________________________________________________
//
COrthionHeroOfLavabrinkCard::COrthionHeroOfLavabrinkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Orthion, Hero of Lavabrink"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Soldier), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(3))
{
	// {1}{R}, {T}: Create a token that's a copy of another target creature you control. It gains haste. Sacrifice it at the beginning of
	// the next end step. Activate only as a sorcery. (as Kiki-Jiki, Mirror Breaker)
	// {6}{R}{R}{R}, {T}: Create five tokens that are copies of another target creature you control. They gain haste. Sacrifice them at
	// the beginning of the next end step. Activate only as a sorcery.
	LPCTSTR costs[] = { _T("1") RED_MANA_TEXT, _T("6") RED_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT };
	LPCTSTR texts[] = { _T("Create a token copy of another target creature you control with haste. Activates"),
		_T("Create five token copies of another target creature you control with haste. Activates") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, costs[i], new AnyCreatureComparer, FALSE));
		cpAbility->AddTapCost();
		cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
		cpAbility->GetTargeting()->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetAbilityText(texts[i]);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this,
			i == 0 ? &COrthionHeroOfLavabrinkCard::BeforeCopy : &COrthionHeroOfLavabrinkCard::BeforeFiveCopies));
		AddAbility(cpAbility.GetPointer());
	}
}

void COrthionHeroOfLavabrinkCard::CreateCopies(CAbilityAction* pAction, int nCount)
{
	CCard* pCreature = GetFirstCardTarget(pAction);
	if (!pCreature)
		return;
	CCountedCardContainer tokens;
	for (int i = 0; i < nCount; ++i)
	{
		CCreatureKeywordModifier* pHaste = new CCreatureKeywordModifier();
		pHaste->GetModifier().SetOneTurnOnly(FALSE);
		pHaste->GetModifier().SetToAdd(CreatureKeyword::Haste);
		CCardCopyModifier pCopy = CCardCopyModifier(GetGame(), pCreature, NULL, pHaste, &tokens);
		pCopy.ApplyTo(pCreature);
	}
	if (tokens.GetSize() > 0)
		CContainerEffectModifier(GetGame(), _T("End Step Sacrifice Effect"), 61058, &tokens).ApplyTo(pAction->GetController());
}

bool COrthionHeroOfLavabrinkCard::BeforeCopy(CAbilityAction* pAction)
{
	CreateCopies(pAction, 1);
	return false;
}

bool COrthionHeroOfLavabrinkCard::BeforeFiveCopies(CAbilityAction* pAction)
{
	CreateCopies(pAction, 5);
	return false;
}

//____________________________________________________________________________
//
CPyreticPranksterCard::CPyreticPranksterCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Pyretic Prankster"), CardType::Creature, CREATURE_TYPE(Devil), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(1), Power(3), Life(2), _T("Glistening Goremonger"))
	, m_bTransformed(FALSE)
	, m_SacrificeFilter(_T("an artifact or creature"), _T("artifacts or creatures"),
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)))
{
	// Glistening Goremonger is a Phyrexian Devil.
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Null);

	// {3}{B/P}: Transform this creature. Activate only as a sorcery. (a version paying 2 life for {B/P})
	LPCTSTR costs[] = { _T("3") BLACK_MANA_TEXT, _T("3") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform this creature. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPyreticPranksterCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}

	// (back face) When this creature dies, each opponent sacrifices an artifact or creature of their choice.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPyreticPranksterCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPyreticPranksterCard::BeforeSacrifice));
	AddAbility(cpAbility.GetPointer());
}

bool CPyreticPranksterCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
	{
		Transform();
		m_bTransformed = TRUE;
	}
	return true;
}

bool CPyreticPranksterCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	// (the back face was up as it died)
	BOOL bTransformed = m_bTransformed;
	m_bTransformed = FALSE;
	return pCard == (const CCard*)this && bTransformed == TRUE;
}

bool CPyreticPranksterCard::BeforeSacrifice(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer != pAction->GetController())
			ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, 1, 1, &m_SacrificeFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	}
	return true;
}

CGlisteningGoremongerCard::CGlisteningGoremongerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Glistening Goremonger"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Devil), nID, _T(""), Power(3), Life(2))
{
	// (the back face of Pyretic Prankster, only to show it)
}

//____________________________________________________________________________
//
CRampagingRaptorCard::CRampagingRaptorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rampaging Raptor"), CardType::Creature, CREATURE_TYPE(Dinosaur), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
{
	// Trample, haste
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// {2}{R}: This creature gets +2/+0 until end of turn.
	AddSelfAbility(this, _T("2") RED_MANA_TEXT, _T("This creature gets +2/+0 until end of turn. Activates"), &CRampagingRaptorCard::BeforePump);

	// Whenever this creature deals combat damage to an opponent, it deals that much damage to target planeswalker that player controls
	// or battle that player protects. (partial: any planeswalker or battle an opponent controls or protects)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
								 CWhenSelfDamageDealt::PlayerEventCallback, &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Planeswalker | CardType::Battle, false));
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRampagingRaptorCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRampagingRaptorCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CRampagingRaptorCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 2, 0);
	return true;
}

bool CRampagingRaptorCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	if (!pPlayer || pPlayer == GetController())
		return false;
	triggerContext.nValue1 = (DWORD)(-(int)damage.m_nLifeDelta);
	return true;
}

bool CRampagingRaptorCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), GetTriggerValue1(pAction));
	return false;
}

//____________________________________________________________________________
//
CRedcapHeelslasherCard::CRedcapHeelslasherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Redcap Heelslasher"), CardType::Creature, CREATURE_TYPE2(Goblin, Rogue), nID,
		_T("3") RED_MANA_TEXT, Power(2), Life(3))
{
	// Backup 1. First strike
	GetCreatureKeyword()->AddFirstStrike(FALSE);
	AddEnterTargetTrigger(this, &CRedcapHeelslasherCard::BeforeBackup, false, Characteristic::Positive);
}

bool CRedcapHeelslasherCard::BeforeBackup(CAbilityAction* pAction)
{
	ApplyBackup(this, pAction, 1, CreatureKeyword::FirstStrike);
	return false;
}

//____________________________________________________________________________
//
CScrappyBruiserCard::CScrappyBruiserCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scrappy Bruiser"), CardType::Creature, CREATURE_TYPE2(Raccoon, Warrior), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(4))
{
	// Whenever this creature attacks, up to one target attacking creature gets +2/+0 and gains trample until end of turn. Return that
	// creature to its owner's hand at end of combat.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CScrappyBruiserCard::BeforePump, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
	pTargeting->SetSubjectCount(0, 1);
}

bool CScrappyBruiserCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	PumpCreature(pTarget, 2, 0, CreatureKeyword::Trample);
	CScheduledCardModifier pReturn = CScheduledCardModifier(GetGame(),
		new CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()),
		TurnNumberDelta(-1), NodeId::EndOfCombatStep, false, CScheduledCardModifier::Operation::ApplyToLater);
	pReturn.ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CShivanBranchBurnerCard::CShivanBranchBurnerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Shivan Branch-Burner"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("5") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
{
	// Convoke (partial: the creatures only pay generic mana, as Guilds of Ravnica). Flying, haste
	GetCreatureKeyword()->AddHaste(FALSE);
	AddPermanentConvoke<CShivanBranchBurnerCard>(this, 5, RED_MANA_TEXT RED_MANA_TEXT);
}

//____________________________________________________________________________
//
CThrashingFrontlinerCard::CThrashingFrontlinerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Thrashing Frontliner"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Lizard), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever this creature attacks a battle, it gets +1/+1 until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback, &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CThrashingFrontlinerCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThrashingFrontlinerCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CThrashingFrontlinerCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	CPlaneswalkerCard* pAttacked = attacked.cpPlaneswalker.GetPointer();
	return pAttacked && (pAttacked->GetCardType() & CardType::Battle).Any();
}

bool CThrashingFrontlinerCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 1);
	return true;
}

//____________________________________________________________________________
//
CTrailblazingHistorianCard::CTrailblazingHistorianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Trailblazing Historian"), CardType::Creature, CREATURE_TYPE2(Human, Shaman), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(3))
{
	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// {T}: Another target creature gains haste until end of turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityText(_T("Another target creature gains haste until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTrailblazingHistorianCard::BeforeHaste));
	AddAbility(cpAbility.GetPointer());
}

bool CTrailblazingHistorianCard::BeforeHaste(CAbilityAction* pAction)
{
	PumpCreature(GetFirstCardTarget(pAction), 0, 0, CreatureKeyword::Haste);
	return false;
}

//____________________________________________________________________________
//
CUrabraskCard::CUrabraskCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Urabrask"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Phyrexian, Praetor), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
	, m_nTurn(-1)
	, m_nSpells(0)
{
	// First strike
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// (counts the instant and sorcery spells you cast this turn, in any zone, without triggering)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCastAny > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CUrabraskCard::SetSpellContext));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you cast an instant or sorcery spell, Urabrask deals 1 damage to target opponent. Add {R}.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false));
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
		cpAbility->GetTargeting().SetIncludePlayers(TRUE);
		cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUrabraskCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}

	// {R}: Exile Urabrask, then return it to the battlefield transformed under its owner's control. Activate only as a sorcery and only
	// if you've cast three or more instant and/or sorcery spells this turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, RED_MANA_TEXT));
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Exile Urabrask, then return it to the battlefield transformed. Activates"));
	AddPlayableIf(this, cpAbility.GetPointer(), &CUrabraskCard::CanTransform);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUrabraskCard::BeforeTransform));
	AddAbility(cpAbility.GetPointer());
}

bool CUrabraskCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (!pCard || pCard->GetController() != GetController())
		return false;
	int nTurn = GetGame()->GetGameTurnNumber();
	if (m_nTurn != nTurn)
	{
		m_nTurn = nTurn;
		m_nSpells = 0;
	}
	++m_nSpells;
	return false;
}

bool CUrabraskCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		DealDamageToPlayer(this, pPlayer, 1);
	CManaPoolModifier pModifier = CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(RED_MANA_TEXT));
	pModifier.ApplyTo(pAction->GetController());
	return false;
}

BOOL CUrabraskCard::CanTransform(BOOL bIncludeTricks)
{
	return m_nTurn == GetGame()->GetGameTurnNumber() && m_nSpells >= 3;
}

bool CUrabraskCard::BeforeTransform(CAbilityAction* pAction)
{
	ExileAndReturnPermanentBackFace(this, _T("The Great Work"), GetOwner());
	return true;
}

CTheGreatWorkCard::CTheGreatWorkCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("The Great Work"), CardType::GlobalEnchantment, nID, CardType::Red)
	, m_Saga(this, 3)
{
	// I - This Saga deals 3 damage to target opponent and each creature they control.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(1, CAbility::ResolutionStartedCallback(this, &CTheGreatWorkCard::BeforeChapter1),
		Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	pTargeting->SetIncludePlayers(TRUE);
	pTargeting->SetIncludeOpponentPlayersOnly();

	// II - Create three Treasure tokens.
	SAGA_CHAPTER(2, CTheGreatWorkCard, BeforeChapter2);

	// III - Until end of turn, you may cast instant and sorcery spells from any graveyard. If a spell cast this way would be put into a
	// graveyard, exile it instead. Exile this Saga, then return it to the battlefield (front face up).
	// (partial: without casting the spells from the graveyards)
	SAGA_CHAPTER(3, CTheGreatWorkCard, BeforeChapter3);
}

bool CTheGreatWorkCard::BeforeChapter1(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;
	DealDamageToPlayer(this, pPlayer, 3);
	CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
	std::vector<CCard*> creatures;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetCardType().IsCreature())
			creatures.push_back(pBattlefield->GetAt(i));
	for (size_t i = 0; i < creatures.size(); ++i)
		DealDamageToCreatureOrPlaneswalker(this, creatures[i], 3);
	return false;
}

bool CTheGreatWorkCard::BeforeChapter2(CAbilityAction* pAction)
{
	CreateTreasure(GetGame(), pAction->GetController(), 3);
	return true;
}

bool CTheGreatWorkCard::BeforeChapter3(CAbilityAction* pAction)
{
	CCard* pFront = GetFrontFace();
	if (GetZoneId() == ZoneId::Battlefield)
		Move(GetOwner()->GetZoneById(ZoneId::Exile), pAction->GetController(), MoveType::Others);
	if (pFront && pFront->GetZoneId() == ZoneId::Exile)
		CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pFront->GetOwner()).ApplyTo(pFront);
	return true;
}

//____________________________________________________________________________
//
CVoldarenThrillseekerCard::CVoldarenThrillseekerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Voldaren Thrillseeker"), CardType::Creature, CREATURE_TYPE2(Vampire, Warrior), nID,
		_T("2") RED_MANA_TEXT, Power(1), Life(1))
{
	// Backup 2 (partial: the other creature doesn't gain the sacrifice ability)
	AddEnterTargetTrigger(this, &CVoldarenThrillseekerCard::BeforeBackup, false, Characteristic::Positive);

	// {1}, Sacrifice this creature: It deals damage equal to its power to any target.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"), NewAnyTargetComparer(), TRUE));
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("It deals damage equal to its power to any target. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVoldarenThrillseekerCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CVoldarenThrillseekerCard::BeforeBackup(CAbilityAction* pAction)
{
	ApplyBackup(this, pAction, 2, CreatureKeyword::Null);
	return false;
}

bool CVoldarenThrillseekerCard::BeforeDamage(CAbilityAction* pAction)
{
	int nPower = GET_INTEGER(GetLastKnownPower());
	if (nPower > 0)
		DealDamageToSpellTargets(this, pAction, nPower);
	return false;
}

//____________________________________________________________________________
//
CWarTrainedSlasherCard::CWarTrainedSlasherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("War-Trained Slasher"), CardType::Creature, CREATURE_TYPE2(Wolverine, Dinosaur), nID,
		_T("3") RED_MANA_TEXT, Power(4), Life(3))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever this creature attacks a battle, double its power until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::AttackEventCallback, &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWarTrainedSlasherCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWarTrainedSlasherCard::BeforeDouble));
	AddAbility(cpAbility.GetPointer());
}

bool CWarTrainedSlasherCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, AttackSubject attacked) const
{
	CPlaneswalkerCard* pAttacked = attacked.cpPlaneswalker.GetPointer();
	return pAttacked && (pAttacked->GetCardType() & CardType::Battle).Any();
}

bool CWarTrainedSlasherCard::BeforeDouble(CAbilityAction* pAction)
{
	int nPower = GET_INTEGER(GetPower());
	if (nPower > 0)
		PumpCreature(this, nPower, 0);
	return true;
}

//____________________________________________________________________________
//
CAetherbladeAgentCard::CAetherbladeAgentCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Aetherblade Agent"), CardType::Creature, CREATURE_TYPE2(Human, Rogue), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(1), Power(3), Life(3), _T("Gitaxian Mindstinger"))
{
	// Deathtouch (both faces). Gitaxian Mindstinger is a Phyrexian Rogue.
	GetCardKeyword()->AddDeathtouch(FALSE);
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Human);

	// {4}{U/P}: Transform this creature. Activate only as a sorcery. (a version paying 2 life for {U/P})
	LPCTSTR costs[] = { _T("4") BLUE_MANA_TEXT, _T("4") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform this creature. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAetherbladeAgentCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}

	// (back face) Whenever this creature deals combat damage to a player or battle, draw a card. (partial: only to a player)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::PlayerEventCallback, &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAetherbladeAgentCard::SetDamageContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAetherbladeAgentCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CAetherbladeAgentCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		Transform();
	return true;
}

bool CAetherbladeAgentCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, Damage damage) const
{
	return GetOrientation()->IsSecondFaced() == TRUE;
}

bool CAetherbladeAgentCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

CGitaxianMindstingerCard::CGitaxianMindstingerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gitaxian Mindstinger"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Rogue), nID, _T(""), Power(3), Life(3))
{
	// (the back face of Aetherblade Agent, only to show it)
	GetCardKeyword()->AddDeathtouch(FALSE);
}

//____________________________________________________________________________
//
CArchpriestOfShadowsCard::CArchpriestOfShadowsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Archpriest of Shadows"), CardType::Creature, CREATURE_TYPE2(Human, Warlock), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
{
	// Backup 1 (the other creature gains deathtouch; partial: not the damage ability). Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);
	AddEnterTargetTrigger(this, &CArchpriestOfShadowsCard::BeforeBackup, false, Characteristic::Positive);

	// Whenever this creature deals combat damage to a player or battle, return target creature card from your graveyard to the
	// battlefield. (partial: only to a player)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
								 CWhenSelfDamageDealt::PlayerEventCallback, &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CArchpriestOfShadowsCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CArchpriestOfShadowsCard::BeforeBackup(CAbilityAction* pAction)
{
	ApplyBackup(this, pAction, 1, CreatureKeyword::Null, CardKeyword::Deathtouch);
	return false;
}

bool CArchpriestOfShadowsCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CAyaraWidowOfTheRealmCard::CAyaraWidowOfTheRealmCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Ayara, Widow of the Realm"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elf, Noble), nID,
		_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3), Power(4), Life(4), _T("Ayara, Furnace Queen"))
	, m_SacrificeFilter(_T("another creature or artifact"), _T("other creatures or artifacts"),
		new AndCardComparer(new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)),
			new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Ayara, Furnace Queen is a Phyrexian Elf Noble.
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Null);

	// {T}, Sacrifice another creature or artifact: Ayara deals X damage to target opponent or battle and you gain X life, where X is the
	// sacrificed permanent's mana value.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new CardTypeComparer(CardType::Battle, false), TRUE));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
		cpAbility->GetTargeting()->SetIncludeOpponentPlayersOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetAbilityText(_T("Ayara deals X damage to target opponent or battle and you gain X life. Activates"));
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAyaraWidowOfTheRealmCard::BeforeDamage));
		AddAbility(cpAbility.GetPointer());
	}

	// {5}{R/P}: Transform Ayara. Activate only as a sorcery. (a version paying 2 life for {R/P})
	LPCTSTR costs[] = { _T("5") RED_MANA_TEXT, _T("5") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform Ayara. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAyaraWidowOfTheRealmCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}

	// (back face) At the beginning of combat on your turn, return up to one target artifact or creature card from your graveyard to the
	// battlefield. It gains haste. Exile it at the beginning of the next end step.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::BeginningOfCombatStep, &CAyaraWidowOfTheRealmCard::SetCombatContext,
		&CAyaraWidowOfTheRealmCard::BeforeReturn, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Creature | CardType::Artifact, false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CAyaraWidowOfTheRealmCard::BeforeDamage(CAbilityAction* pAction)
{
	const CCountedCardContainer* pSacrificed = pAction->GetCostConfigEntry().GetSacrificeCards();
	int nX = (pSacrificed && pSacrificed->GetSize() > 0) ? (int)pSacrificed->GetAt(0)->GetConvertedManaCost() : 0;
	if (nX <= 0)
		return false;
	DealDamageToSpellTargets(this, pAction, nX);
	GainLife(this, pAction->GetController(), nX);
	return false;
}

bool CAyaraWidowOfTheRealmCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		Transform();
	return true;
}

bool CAyaraWidowOfTheRealmCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetOrientation()->IsSecondFaced() == TRUE;
}

bool CAyaraWidowOfTheRealmCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	CPlayer* pController = pAction->GetController();
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	if (pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (pCard->GetCardType().IsCreature())
		PumpCreature(pCard, 0, 0, CreatureKeyword::Haste);
	CCountedCardContainer cards;
	cards.AddCard(pCard, CardPlacement::Top);
	CContainerEffectModifier(GetGame(), _T("End Step Exile Effect"), 61061, &cards).ApplyTo(pController);
	return false;
}

CAyaraFurnaceQueenCard::CAyaraFurnaceQueenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ayara, Furnace Queen"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Phyrexian, Elf, Noble), nID,
		_T(""), Power(4), Life(4))
{
	// (the back face of Ayara, Widow of the Realm, only to show it)
}

//____________________________________________________________________________
//
CBlightreaperThallidCard::CBlightreaperThallidCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Blightreaper Thallid"), CardType::Creature, CREATURE_TYPE(Fungus), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2), Power(3), Life(3), _T("Blightsower Thallid"))
	, m_bTransformed(FALSE)
{
	// Blightsower Thallid is a Phyrexian Fungus.
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Null);

	// {3}{G/P}: Transform this creature. Activate only as a sorcery. (a version paying 2 life for {G/P})
	LPCTSTR costs[] = { _T("3") GREEN_MANA_TEXT, _T("3") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform this creature. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBlightreaperThallidCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}

	// (back face) When this creature transforms into Blightsower Thallid or dies, create a 1/1 green Phyrexian Saproling creature token.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetTriggerIndex(TRANSFORM_TRIGGER_ID);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
		cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBlightreaperThallidCard::BeforeSaproling));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBlightreaperThallidCard::SetDiesContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBlightreaperThallidCard::BeforeSaproling));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CBlightreaperThallidCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
	{
		Transform();
		m_bTransformed = TRUE;
	}
	return true;
}

bool CBlightreaperThallidCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	// (the back face was up as it died)
	BOOL bTransformed = m_bTransformed;
	m_bTransformed = FALSE;
	return pCard == (const CCard*)this && bTransformed == TRUE;
}

bool CBlightreaperThallidCard::BeforeSaproling(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Phyrexian Saproling (A)"), 55278, 1).ApplyTo(pAction->GetController());
	return true;
}

CBlightsowerThallidCard::CBlightsowerThallidCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blightsower Thallid"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Fungus), nID, _T(""), Power(3), Life(3))
{
	// (the back face of Blightreaper Thallid, only to show it)
}

//____________________________________________________________________________
//
CBloatedProcessorCard::CBloatedProcessorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bloated Processor"), CardType::Creature, CREATURE_TYPE(Phyrexian), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
	, m_SacrificeFilter(_T("another Phyrexian"), _T("other Phyrexians"),
		new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Phyrexian), false), new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Sacrifice another Phyrexian: Put a +1/+1 counter on this creature.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on this creature. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBloatedProcessorCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());

	// When this creature dies, incubate X, where X is its power.
	AddDiesTrigger(this, &CBloatedProcessorCard::BeforeIncubate);
}

bool CBloatedProcessorCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

bool CBloatedProcessorCard::BeforeIncubate(CAbilityAction* pAction)
{
	int nX = GET_INTEGER(GetLastKnownPower());
	CIncubateSupport::Incubate(this, pAction->GetController(), nX > 0 ? nX : 0);
	return true;
}

//____________________________________________________________________________
//
CCompleatedHuntmasterCard::CCompleatedHuntmasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Compleated Huntmaster"), CardType::Creature, CREATURE_TYPE3(Phyrexian, Elf, Warrior), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
	, m_SacrificeFilter(_T("another creature or artifact"), _T("other creatures or artifacts"),
		new AndCardComparer(new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)),
			new NegateCardComparer(new SpecificCardComparer(this))))
{
	// {1}, {T}, Sacrifice another creature or artifact: Incubate 3.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpAbility->SetAbilityText(_T("Incubate 3. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCompleatedHuntmasterCard::BeforeIncubate));
	AddAbility(cpAbility.GetPointer());
}

bool CCompleatedHuntmasterCard::BeforeIncubate(CAbilityAction* pAction)
{
	CIncubateSupport::Incubate(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CConsumingAetherbornCard::CConsumingAetherbornCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Consuming Aetherborn"), CardType::Creature, CREATURE_TYPE2(Aetherborn, Vampire), nID,
		_T("3") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Backup 1. Lifelink
	GetCardKeyword()->AddLifelink(FALSE);
	AddEnterTargetTrigger(this, &CConsumingAetherbornCard::BeforeBackup, false, Characteristic::Positive);
}

bool CConsumingAetherbornCard::BeforeBackup(CAbilityAction* pAction)
{
	ApplyBackup(this, pAction, 1, CreatureKeyword::Null, CardKeyword::Lifelink);
	return false;
}

//____________________________________________________________________________
//
CDregRecyclerCard::CDregRecyclerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dreg Recycler"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Beast), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
	, m_SacrificeFilter(_T("an artifact or creature"), _T("artifacts or creatures"),
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)))
{
	// {T}, Sacrifice an artifact or creature: Each opponent loses 1 life and you gain 1 life.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpAbility->SetAbilityText(_T("Each opponent loses 1 life and you gain 1 life. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDregRecyclerCard::BeforeDrain));
	AddAbility(cpAbility.GetPointer());
}

bool CDregRecyclerCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 1, TRUE);
	return true;
}

//____________________________________________________________________________
//
CEtchedFamiliarCard::CEtchedFamiliarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Etched Familiar"), CardType::_ArtifactCreature, CREATURE_TYPE2(Phyrexian, Fox), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
{
	// When this creature dies, each opponent loses 2 life and you gain 2 life.
	AddDiesTrigger(this, &CEtchedFamiliarCard::BeforeDrain);
}

bool CEtchedFamiliarCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponents(this, pAction->GetController(), 2, TRUE);
	return true;
}

//____________________________________________________________________________
//
CEtchedHostDoombringerCard::CEtchedHostDoombringerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Etched Host Doombringer"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Demon), nID,
		_T("4") BLACK_MANA_TEXT, Power(3), Life(5))
{
	// When this creature enters, choose one - Target opponent loses 2 life and you gain 2 life. / Choose target battle. If an opponent
	// protects it, remove three defense counters from it. Otherwise, put three defense counters on it. (the mode is the kind of target)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CEtchedHostDoombringerCard::BeforeChoose, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Battle, false));
	pTargeting->SetIncludePlayers(TRUE);
	pTargeting->SetIncludeOpponentPlayersOnly();
}

bool CEtchedHostDoombringerCard::BeforeChoose(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
	{
		LoseLife(this, pPlayer, 2);
		GainLife(this, pAction->GetController(), 2);
		return false;
	}
	CBattleCard* pBattle = dynamic_cast<CBattleCard*>(pAction->GetAssociatedCard());
	if (!pBattle || pBattle->GetZoneId() != ZoneId::Battlefield)
		return false;
	CPlayer* pProtector = pBattle->GetProtector();
	BOOL bOpponent = pProtector && pProtector != pAction->GetController();
	CCardCounterModifier(DEFENSE_COUNTER, bOpponent ? -3 : +3).ApplyTo(pBattle);
	return false;
}

//____________________________________________________________________________
//
CFlittingGuerrillaCard::CFlittingGuerrillaCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Flitting Guerrilla"), CardType::Creature, CREATURE_TYPE2(Faerie, Rogue), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(2))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CFlittingGuerrillaCard::OnSelected))
{
	// When this creature dies, each player mills two cards. Then you may exile this card. When you do, put target creature or battle
	// card from your graveyard on top of your library. (the card is chosen as the ability resolves)
	AddDiesTrigger(this, &CFlittingGuerrillaCard::BeforeMill);
}

bool CFlittingGuerrillaCard::BeforeMill(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		Mill(GetGame()->GetPlayer(ip), 2);
	if (GetZoneId() != ZoneId::Graveyard)
		return true;

	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCard* pCard = pGraveyard->GetAt(i);
		if (pCard == this || (!pCard->GetCardType().IsCreature() && !(pCard->GetCardType() & CardType::Battle).Any()))
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Exile Flitting Guerrilla and put %s on top of your library"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return true;
}

void CFlittingGuerrillaCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (GetZoneId() != ZoneId::Graveyard || !pCard || pCard->GetZoneId() != ZoneId::Graveyard)
				return;
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(this);
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
			return;
		}
}

//____________________________________________________________________________
//
CGloomfangMaulerCard::CGloomfangMaulerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gloomfang Mauler"), CardType::Creature, CREATURE_TYPE(Nightmare), nID,
		_T("5") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(5))
{
	// Swampcycling {2}
	AddTypeCycling(this, _T("2"), _T("Swamps"));

	// Backup 2. Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
	AddEnterTargetTrigger(this, &CGloomfangMaulerCard::BeforeBackup, false, Characteristic::Positive);
}

bool CGloomfangMaulerCard::BeforeBackup(CAbilityAction* pAction)
{
	ApplyBackup(this, pAction, 2, CreatureKeyword::CantBeBlockedBy1);
	return false;
}

//____________________________________________________________________________
//
CGraftedButcherCard::CGraftedButcherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Grafted Butcher"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Samurai), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
	, m_SacrificeFilter(_T("an artifact or creature"), _T("artifacts or creatures"),
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)))
{
	// When this creature enters, Phyrexians you control gain menace until end of turn.
	AddEnterTrigger(this, &CGraftedButcherCard::BeforeMenace);

	// Other Phyrexians you control get +1/+1.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new CreatureTypeComparer(CREATURE_TYPE(Phyrexian), false), Power(+1), Life(+1)));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		AddAbility(cpAbility.GetPointer());
	}

	// {3}{B}, Sacrifice an artifact or creature: Return this card from your graveyard to the battlefield. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") BLACK_MANA_TEXT));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Return this card from your graveyard to the battlefield. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGraftedButcherCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CGraftedButcherCard::BeforeMenace(CAbilityAction* pAction)
{
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (CreatureTypeComparer(CREATURE_TYPE(Phyrexian), false)(pBattlefield->GetAt(i)))
			PumpCreature(pBattlefield->GetAt(i), 0, 0, CreatureKeyword::CantBeBlockedBy1);
	return true;
}

bool CGraftedButcherCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CIchorDrinkerCard::CIchorDrinkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ichor Drinker"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Vampire), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
	, m_SelfFilter(_T("this card"), _T("this card"), new SpecificCardComparer(this))
{
	// Lifelink
	GetCardKeyword()->AddLifelink(FALSE);

	// {B}, Exile this card from your graveyard: Incubate 2. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, BLACK_MANA_TEXT));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_SelfFilter);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Incubate 2. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIchorDrinkerCard::BeforeIncubate));
	AddAbility(cpAbility.GetPointer());
}

bool CIchorDrinkerCard::BeforeIncubate(CAbilityAction* pAction)
{
	CIncubateSupport::Incubate(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CIchorShadeCard::CIchorShadeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ichor Shade"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Shade), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
	, m_nDiedTurn(-1)
{
	// (remembers the turn an artifact or creature was put into a graveyard from the battlefield, without triggering)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
			new CardTypeComparer(CardType::Creature | CardType::Artifact, false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CIchorShadeCard::SetDiesContext));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, if an artifact or creature was put into a graveyard from the battlefield this turn, put a +1/+1
	// counter on this creature.
	AddStepTrigger(this, NodeId::EndStep, false, &CIchorShadeCard::SetEndStepContext, &CIchorShadeCard::BeforeCounter);
}

bool CIchorShadeCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nDiedTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CIchorShadeCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nDiedTurn == GetGame()->GetGameTurnNumber();
}

bool CIchorShadeCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CInjectorCrocodileCard::CInjectorCrocodileCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Injector Crocodile"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Crocodile), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(5))
{
	// When this creature dies, incubate 3.
	AddDiesTrigger(this, &CInjectorCrocodileCard::BeforeIncubate);

	// Swampcycling {2}
	AddTypeCycling(this, _T("2"), _T("Swamps"));
}

bool CInjectorCrocodileCard::BeforeIncubate(CAbilityAction* pAction)
{
	CIncubateSupport::Incubate(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CNezumiFreewheelerCard::CNezumiFreewheelerCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Nezumi Freewheeler"), CardType::Creature, CREATURE_TYPE2(Rat, Samurai), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(3), Power(4), Life(5), _T("Hideous Fleshwheeler"))
{
	// Menace (both faces). Hideous Fleshwheeler is a Phyrexian Rat.
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Samurai);

	// When this creature enters, each player mills three cards.
	AddEnterTrigger(this, &CNezumiFreewheelerCard::BeforeMill);

	// {5}{W/P}: Transform this creature. Activate only as a sorcery. (a version paying 2 life for {W/P})
	LPCTSTR costs[] = { _T("5") WHITE_MANA_TEXT, _T("5") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform this creature. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNezumiFreewheelerCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}

	// (back face) When this creature transforms into Hideous Fleshwheeler, put target permanent card with mana value 2 or less from a
	// graveyard onto the battlefield under your control.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(TRANSFORM_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AndCardComparer(new CardTypeComparer(CardType::_Permanent, false),
		new ConvertedManaCostComparer<std::less_equal<int>>(2)));
	cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNezumiFreewheelerCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CNezumiFreewheelerCard::BeforeMill(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		Mill(GetGame()->GetPlayer(ip), 3);
	return true;
}

bool CNezumiFreewheelerCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		Transform();
	return true;
}

bool CNezumiFreewheelerCard::BeforeReturn(CAbilityAction* pAction)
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

CHideousFleshwheelerCard::CHideousFleshwheelerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hideous Fleshwheeler"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Rat), nID, _T(""), Power(4), Life(5))
{
	// (the back face of Nezumi Freewheeler, only to show it)
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
}

//____________________________________________________________________________
//
CNezumiInformantCard::CNezumiInformantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nezumi Informant"), CardType::Creature, CREATURE_TYPE2(Rat, Rogue), nID,
		_T("1") BLACK_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, each opponent discards a card.
	AddEnterTrigger(this, &CNezumiInformantCard::BeforeDiscard);
}

bool CNezumiInformantCard::BeforeDiscard(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pAction->GetController())
			DiscardCards(GetGame(), GetGame()->GetPlayer(ip), 1);
	return true;
}

//____________________________________________________________________________
//
CPhyrexianGargantuaCard::CPhyrexianGargantuaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Phyrexian Gargantua"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Horror), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
{
	// When this creature enters, you draw two cards and you lose 2 life.
	AddEnterTrigger(this, &CPhyrexianGargantuaCard::BeforeDraw);
}

bool CPhyrexianGargantuaCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	LoseLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CScornBladeBerserkerCard::CScornBladeBerserkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scorn-Blade Berserker"), CardType::Creature, CREATURE_TYPE2(Human, Berserker), nID,
		BLACK_MANA_TEXT, Power(0), Life(1))
{
	// Backup 1 (partial: the other creature doesn't gain the sacrifice ability)
	AddEnterTargetTrigger(this, &CScornBladeBerserkerCard::BeforeBackup, false, Characteristic::Positive);

	// {1}, Sacrifice this creature: Draw a card.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("1"), 1));
	cpAbility->AddSacrificeCost();
	AddAbility(cpAbility.GetPointer());
}

bool CScornBladeBerserkerCard::BeforeBackup(CAbilityAction* pAction)
{
	ApplyBackup(this, pAction, 1, CreatureKeyword::Null);
	return false;
}

//____________________________________________________________________________
//
CSeerOfStolenSightCard::CSeerOfStolenSightCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Seer of Stolen Sight"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Warlock), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever one or more artifacts and/or creatures you control are put into a graveyard from the battlefield, surveil 1. (partial:
	// once for each permanent)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Creature | CardType::Artifact, false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSeerOfStolenSightCard::BeforeSurveil));
	AddAbility(cpAbility.GetPointer());
}

bool CSeerOfStolenSightCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSheoldredCard::CSheoldredCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sheoldred"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Phyrexian, Praetor), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(5))
	, m_SacrificeFilter(_T("a nontoken creature or planeswalker"), _T("nontoken creatures or planeswalkers"),
		new AndCardComparer(NewCreatureOrPlaneswalkerComparer(), new NegateCardComparer(new CardTypeComparer(CardType::Token, false))))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// When Sheoldred enters, each opponent sacrifices a nontoken creature or planeswalker of their choice.
	AddEnterTrigger(this, &CSheoldredCard::BeforeSacrifice);

	// {4}{B}: Exile Sheoldred, then return it to the battlefield transformed under its owner's control. Activate only as a sorcery and
	// only if an opponent has eight or more cards in their graveyard.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4") BLACK_MANA_TEXT));
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Exile Sheoldred, then return it to the battlefield transformed. Activates"));
	AddPlayableIf(this, cpAbility.GetPointer(), &CSheoldredCard::CanTransform);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSheoldredCard::BeforeTransform));
	AddAbility(cpAbility.GetPointer());
}

bool CSheoldredCard::BeforeSacrifice(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer != pAction->GetController())
			ChooseAndMove(GetGame(), pPlayer, ZoneId::Battlefield, 1, 1, &m_SacrificeFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	}
	return true;
}

BOOL CSheoldredCard::CanTransform(BOOL bIncludeTricks)
{
	return MomOpponentGraveyardAtLeastComparer(this, 8)(this) ? TRUE : FALSE;
}

bool CSheoldredCard::BeforeTransform(CAbilityAction* pAction)
{
	ExileAndReturnPermanentBackFace(this, _T("The True Scriptures"), GetOwner());
	return true;
}

CTheTrueScripturesCard::CTheTrueScripturesCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("The True Scriptures"), CardType::GlobalEnchantment, nID, CardType::Black)
	, m_Saga(this, 3)
{
	// I - For each opponent, destroy up to one target creature or planeswalker that player controls.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(1, CAbility::ResolutionStartedCallback(this, &CTheTrueScripturesCard::BeforeChapter1),
		Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	pTargeting->SetIncludeNonControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);

	// II - Each opponent discards three cards, then mills three cards.
	SAGA_CHAPTER(2, CTheTrueScripturesCard, BeforeChapter2);

	// III - Put all creature cards from all graveyards onto the battlefield under your control. Exile this Saga, then return it to the
	// battlefield (front face up).
	SAGA_CHAPTER(3, CTheTrueScripturesCard, BeforeChapter3);
}

bool CTheTrueScripturesCard::BeforeChapter1(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			DestroyPermanent(targets.GetAt(i), pAction->GetController());
	return false;
}

bool CTheTrueScripturesCard::BeforeChapter2(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == pAction->GetController())
			continue;
		DiscardCards(GetGame(), pPlayer, 3);
		Mill(pPlayer, 3);
	}
	return true;
}

bool CTheTrueScripturesCard::BeforeChapter3(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	std::vector<CCard*> creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pGraveyard = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
			if (pGraveyard->GetAt(i)->GetCardType().IsCreature())
				creatures.push_back(pGraveyard->GetAt(i));
	}
	for (size_t i = 0; i < creatures.size(); ++i)
		if (creatures[i]->GetZoneId() == ZoneId::Graveyard)
		{
			CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController);
			pModifier.SetToPlayer(pController);
			pModifier.ApplyTo(creatures[i]);
		}

	CCard* pFront = GetFrontFace();
	if (GetZoneId() == ZoneId::Battlefield)
		Move(GetOwner()->GetZoneById(ZoneId::Exile), pController, MoveType::Others);
	if (pFront && pFront->GetZoneId() == ZoneId::Exile)
		CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pFront->GetOwner()).ApplyTo(pFront);
	return true;
}

//____________________________________________________________________________
//
CTenuredOilcasterCard::CTenuredOilcasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tenured Oilcaster"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Wizard), nID,
		_T("3") BLACK_MANA_TEXT, Power(2), Life(4))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// This creature gets +3/+0 as long as an opponent has eight or more cards in their graveyard.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new MomOpponentGraveyardAtLeastComparer(this, 8)),
				Power(+3), Life(+0)));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever this creature attacks or blocks, each player mills a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::EventCallback, &CWhenSelfAttackedBlocked::SetAttackingOrBlockingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTenuredOilcasterCard::BeforeMill));
	AddAbility(cpAbility.GetPointer());
}

bool CTenuredOilcasterCard::BeforeMill(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		Mill(GetGame()->GetPlayer(ip), 1);
	return true;
}

//____________________________________________________________________________
//
CTerrorOfTowashiCard::CTerrorOfTowashiCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Terror of Towashi"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Ogre), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(3))
{
	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Whenever this creature attacks, you may pay {3}{B}. When you do, return target creature card from your graveyard to the
	// battlefield. It's a Phyrexian in addition to its other types. (the target is chosen when it triggers)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
								 CWhenSelfAttackedBlocked::AttackEventCallback,
								 &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("3") BLACK_MANA_TEXT);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTerrorOfTowashiCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CTerrorOfTowashiCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		CCreatureTypeModifier(SingleCreatureType::Phyrexian, TRUE).ApplyTo(pCreature);
	return false;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CCaptiveWeirdCard::CCaptiveWeirdCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Captive Weird"), CardType::Creature, CREATURE_TYPE(Weird), nID,
		BLUE_MANA_TEXT, Power(1), Life(3), Power(3), Life(3), _T("Compleated Conjurer"))
{
	// Defender (front face only). Compleated Conjurer is a Phyrexian Weird.
	GetCreatureKeyword()->AddDefender(FALSE);
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Null);
	SetSecondFaceKeywords(this, CreatureKeyword::Null, CreatureKeyword::Defender);

	// {3}{R/P}: Transform this creature. Activate only as a sorcery. (a version paying 2 life for {R/P})
	LPCTSTR costs[] = { _T("3") RED_MANA_TEXT, _T("3") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform this creature. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCaptiveWeirdCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}

	// Not implemented (back face): When this creature transforms into Compleated Conjurer, exile the top card of your library. Until the
	// end of your next turn, you may play that card. (cards can't be played from exile)
}

bool CCaptiveWeirdCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		Transform();
	return true;
}

CCompleatedConjurerCard::CCompleatedConjurerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Compleated Conjurer"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Weird), nID, _T(""), Power(3), Life(3))
{
	// (the back face of Captive Weird, only to show it)
}

//____________________________________________________________________________
//
CChromeHostSeedsharkCard::CChromeHostSeedsharkCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Chrome Host Seedshark"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Shark), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(4))
{
	// Whenever you cast a noncreature spell, incubate X, where X is that spell's mana value.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("non-creatures")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CChromeHostSeedsharkCard::SetSpellContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CChromeHostSeedsharkCard::BeforeIncubate));
	AddAbility(cpAbility.GetPointer());
}

bool CChromeHostSeedsharkCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	triggerContext.nValue1 = (DWORD)(int)pCard->GetConvertedManaCost();
	return true;
}

bool CChromeHostSeedsharkCard::BeforeIncubate(CAbilityAction* pAction)
{
	int nX = GetTriggerValue1(pAction);
	CIncubateSupport::Incubate(this, pAction->GetController(), nX > 0 ? nX : 0);
	return true;
}

//____________________________________________________________________________
//
CExpeditionLookoutCard::CExpeditionLookoutCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Expedition Lookout"), CardType::Creature, CREATURE_TYPE2(Merfolk, Rogue), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(3))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// As long as an opponent has eight or more cards in their graveyard, this creature can attack as though it didn't have defender and
	// it can't be blocked.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new MomOpponentGraveyardAtLeastComparer(this, 8)),
				Power(+0), Life(+0), CreatureKeyword::DefenderMayAttack));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new MomOpponentGraveyardAtLeastComparer(this, 8)),
				Power(+0), Life(+0), CreatureKeyword::Unblockable));
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CFaerieMastermindCard::CFaerieMastermindCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Faerie Mastermind"), CardType::Creature, CREATURE_TYPE2(Faerie, Rogue), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
	, m_nTurn(-1)
	, m_nDraws(0)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Whenever an opponent draws their second card each turn, you draw a card.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorOpponentsOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CFaerieMastermindCard::SetDrawContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFaerieMastermindCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// {3}{U}: Each player draws a card.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") BLUE_MANA_TEXT));
		cpAbility->SetAbilityText(_T("Each player draws a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFaerieMastermindCard::BeforeEachDraws));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CFaerieMastermindCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const
{
	// (the draws of the opponent in a two-player game)
	return IsSecondDrawThisTurn(GetGame(), m_nTurn, m_nDraws);
}

bool CFaerieMastermindCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CFaerieMastermindCard::BeforeEachDraws(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		DrawCards(GetGame(), GetGame()->GetPlayer(ip), 1);
	return true;
}

//____________________________________________________________________________
//
CFurtiveAnalystCard::CFurtiveAnalystCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Furtive Analyst"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(1), Life(4))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// {2}, {T}: Draw a card, then discard a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Draw a card, then discard a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFurtiveAnalystCard::BeforeLoot));
	AddAbility(cpAbility.GetPointer());
}

bool CFurtiveAnalystCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CHaloChargedSkaabCard::CHaloChargedSkaabCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Halo-Charged Skaab"), CardType::Creature, CREATURE_TYPE(Zombie), nID,
		_T("4") BLUE_MANA_TEXT, Power(4), Life(4))
	, m_Filter(_T("an instant, sorcery, or battle card"), _T("instant, sorcery, or battle cards"),
		new CardTypeComparer(CardType::Instant | CardType::Sorcery | CardType::Battle, false))
{
	// When this creature enters, each player mills two cards. Then you may put an instant, sorcery, or battle card from your graveyard on
	// top of your library.
	AddEnterTrigger(this, &CHaloChargedSkaabCard::BeforeMill);
}

bool CHaloChargedSkaabCard::BeforeMill(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		Mill(GetGame()->GetPlayer(ip), 2);
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Graveyard, 0, 1, &m_Filter, ZoneId::Library, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CInterdisciplinaryMascotCard::CInterdisciplinaryMascotCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Interdisciplinary Mascot"), CardType::Creature, CREATURE_TYPE2(Elemental, Fractal), nID,
		_T("6") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(5))
	, m_Ward(this)
{
	// Convoke (partial: the creatures only pay generic mana, as Guilds of Ravnica)
	AddPermanentConvoke(this, 6, BLUE_MANA_TEXT BLUE_MANA_TEXT);

	// Ward {3}
	m_Ward.SetManaCost(_T("3"));

	// When this creature enters, look at the top four cards of your library. Put one of them into your hand and the rest on the bottom
	// of your library in a random order. (partial: in the order chosen by the engine)
	AddEnterTrigger(this, &CInterdisciplinaryMascotCard::BeforeLook);
}

bool CInterdisciplinaryMascotCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 4, 1, 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CJinGitaxiasCard::CJinGitaxiasCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jin-Gitaxias"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Phyrexian, Praetor), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(5))
	, m_Ward(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// Whenever you cast a noncreature spell with mana value 3 or greater, draw a card.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("non-creatures")));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CJinGitaxiasCard::SetSpellContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJinGitaxiasCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}

	// {3}{U}: Exile Jin-Gitaxias, then return it to the battlefield transformed under its owner's control. Activate only as a sorcery and
	// only if you have seven or more cards in hand.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") BLUE_MANA_TEXT));
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Exile Jin-Gitaxias, then return it to the battlefield transformed. Activates"));
	AddPlayableIf(this, cpAbility.GetPointer(), &CJinGitaxiasCard::CanTransform);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJinGitaxiasCard::BeforeTransform));
	AddAbility(cpAbility.GetPointer());
}

bool CJinGitaxiasCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return (int)pCard->GetConvertedManaCost() >= 3;
}

bool CJinGitaxiasCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

BOOL CJinGitaxiasCard::CanTransform(BOOL bIncludeTricks)
{
	return GetController()->GetZoneById(ZoneId::Hand)->GetSize() >= 7 ? TRUE : FALSE;
}

bool CJinGitaxiasCard::BeforeTransform(CAbilityAction* pAction)
{
	ExileAndReturnPermanentBackFace(this, _T("The Great Synthesis"), GetOwner());
	return true;
}

CTheGreatSynthesisCard::CTheGreatSynthesisCard(CGame* pGame, UINT nID)
	: CMdfcBackFacePermanentCard(pGame, _T("The Great Synthesis"), CardType::GlobalEnchantment, nID, CardType::Blue)
	, m_Saga(this, 3)
{
	// I - Draw cards equal to the number of cards in your hand. You have no maximum hand size for as long as you control this Saga.
	SAGA_CHAPTER(1, CTheGreatSynthesisCard, BeforeChapter1);
	{
		counted_ptr<CPlayerEffectEnchantment> cpEffect(
			::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::NoMaximumHandSize));
		cpEffect->SetAffectControllerOnly();
		AddAbility(cpEffect.GetPointer());
	}

	// II - Return all non-Phyrexian creatures to their owners' hands.
	SAGA_CHAPTER(2, CTheGreatSynthesisCard, BeforeChapter2);

	// III - You may cast any number of spells from your hand without paying their mana costs. Exile this Saga, then return it to the
	// battlefield (front face up). (partial: spells can't be cast without paying their costs; it only returns Jin-Gitaxias)
	SAGA_CHAPTER(3, CTheGreatSynthesisCard, BeforeChapter3);
}

bool CTheGreatSynthesisCard::BeforeChapter1(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, pController->GetZoneById(ZoneId::Hand)->GetSize());
	return true;
}

bool CTheGreatSynthesisCard::BeforeChapter2(CAbilityAction* pAction)
{
	std::vector<CCard*> creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard->GetCardType().IsCreature() && !CreatureTypeComparer(CREATURE_TYPE(Phyrexian), false)(pCard))
				creatures.push_back(pCard);
		}
	}
	for (size_t i = 0; i < creatures.size(); ++i)
		if (creatures[i]->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(creatures[i]);
	return true;
}

bool CTheGreatSynthesisCard::BeforeChapter3(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pFront = GetFrontFace();
	if (GetZoneId() == ZoneId::Battlefield)
		Move(GetOwner()->GetZoneById(ZoneId::Exile), pController, MoveType::Others);
	if (pFront && pFront->GetZoneId() == ZoneId::Exile)
		CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pFront->GetOwner()).ApplyTo(pFront);
	return true;
}

//____________________________________________________________________________
//
COculusWhelpCard::COculusWhelpCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Oculus Whelp"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Dragon), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(2))
{
	// As long as you control a transformed permanent, this creature has "When this creature dies, draw a card." (checked as it dies)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &COculusWhelpCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COculusWhelpCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool COculusWhelpCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return MomControlsTransformedPermanent(GetController()) == TRUE;
}

bool COculusWhelpCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
COmenHawkerCard::COmenHawkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Omen Hawker"), CardType::Creature, CREATURE_TYPE2(Octopus, Advisor), nID,
		BLUE_MANA_TEXT, Power(1), Life(1))
{
	// {T}: Add {C}{U}. Spend this mana only to activate abilities. (partial: the mana has no restriction, as Powerstone in The
	// Brothers' War)
	AddTapManaAbility(this, _T("1") BLUE_MANA_TEXT);
}

//____________________________________________________________________________
//
COracleOfTragedyCard::COracleOfTragedyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Oracle of Tragedy"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// When this creature enters or dies, choose one -
	// - Draw a card, then discard a card.
	// - Shuffle up to four target cards with mana value 3 or greater from your graveyard into your library.
	// (partial: the second mode is chosen by choosing at least one target; without targets, the first mode)
	CTargeting* pTargetings[2];
	pTargetings[0] = AddEnterTargetTrigger(this, &COracleOfTragedyCard::BeforeMode, false, Characteristic::Positive);
	pTargetings[1] = AddDiesTargetTrigger(this, &COracleOfTragedyCard::BeforeMode, Characteristic::Positive);
	for (int i = 0; i < 2; ++i)
	{
		pTargetings[i]->GetSubjectCardFilter().RemoveAllComparers();
		pTargetings[i]->GetSubjectCardFilter().AddComparer(new ConvertedManaCostComparer<std::greater_equal<int>>(3));
		pTargetings[i]->SetSubjectZoneId(ZoneId::Graveyard);
		pTargetings[i]->SetIncludeControllerCardsOnly();
		pTargetings[i]->SetSubjectCount(0, 4);
	}
}

bool COracleOfTragedyCard::BeforeMode(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	if (targets.GetSize() == 0)
	{
		Loot(GetGame(), pController);
		return false;
	}

	BOOL bMoved = FALSE;
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCard* pCard = targets.GetAt(i);
		if (pCard->GetZoneId() == ZoneId::Graveyard && pCard->GetOwner() == pController)
		{
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others, pController).ApplyTo(pCard);
			bMoved = TRUE;
		}
	}
	if (bMoved)
		pController->GetZoneById(ZoneId::Library)->Shuffle();
	return false;
}

//____________________________________________________________________________
//
COrderOfTheMirrorCard::COrderOfTheMirrorCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Order of the Mirror"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1), Power(3), Life(3), _T("Order of the Alabaster Host"))
{
	// Order of the Alabaster Host is a Phyrexian Knight.
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Human);

	// {3}{W/P}: Transform this creature. Activate only as a sorcery. (a version paying 2 life for {W/P})
	LPCTSTR costs[] = { _T("3") WHITE_MANA_TEXT, _T("3") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform this creature. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COrderOfTheMirrorCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}

	// (back face) Whenever this creature becomes blocked by a creature, the blocking creature gets -1/-1 until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
						   CWhenSelfAttackedBlocked::BlockEventCallback,
						   &CWhenSelfAttackedBlocked::SetBlockedEachTimeEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &COrderOfTheMirrorCard::SetBlockedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &COrderOfTheMirrorCard::BeforeShrink));
	AddAbility(cpAbility.GetPointer());
}

bool COrderOfTheMirrorCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		Transform();
	return true;
}

bool COrderOfTheMirrorCard::SetBlockedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCreatureCard* pCreature, CCreatureCard* pBlocker, int nCount, int nIndex) const
{
	if (!GetOrientation()->IsSecondFaced() || !pBlocker)
		return false;
	triggerContext.nValue1 = (DWORD)(CCard*)pBlocker;
	return true;
}

bool COrderOfTheMirrorCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pBlocker = (CCard*)GetTriggerValue1(pAction);
	if (pBlocker && pBlocker->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pBlocker, -1, -1);
	return true;
}

COrderOfTheAlabasterHostCard::COrderOfTheAlabasterHostCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Order of the Alabaster Host"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Knight), nID,
		_T(""), Power(3), Life(3))
{
	// (the back face of Order of the Mirror, only to show it)
}

//____________________________________________________________________________
//
CPreeningChampionCard::CPreeningChampionCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Preening Champion"), CardType::Creature, CREATURE_TYPE2(Bird, Knight), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// When this creature enters, create a 1/1 blue and red Elemental creature token.
	AddEnterTrigger(this, &CPreeningChampionCard::BeforeToken);
}

bool CPreeningChampionCard::BeforeToken(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Elemental (BH)"), 55273, 1).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CProtocolKnightCard::CProtocolKnightCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Protocol Knight"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(4))
{
	// When this creature enters, tap target creature an opponent controls. Put a stun counter on that creature if you control another
	// Knight.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CProtocolKnightCard::BeforeTap, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CProtocolKnightCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;
	CCardOrientationModifier(TRUE).ApplyTo(pTarget);
	if (ControlsAnotherKnight(pAction->GetController(), this))
		CCardCounterModifier(STUN_COUNTER, +1).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CRefereeSquadCard::CRefereeSquadCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Referee Squad"), CardType::Creature, CREATURE_TYPE(Homunculus), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Convoke (partial: the creatures only pay generic mana, as Guilds of Ravnica)
	AddPermanentConvoke(this, 2, BLUE_MANA_TEXT);

	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When this creature enters, tap target creature an opponent controls and put a stun counter on it.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CRefereeSquadCard::BeforeTap, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CRefereeSquadCard::BeforeTap(CAbilityAction* pAction)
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
CRonaHeraldOfInvasionCard::CRonaHeraldOfInvasionCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Rona, Herald of Invasion"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3), Power(5), Life(5), _T("Rona, Tolarian Obliterator"))
{
	// Rona, Tolarian Obliterator is a Phyrexian Wizard with trample.
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Human);
	SetSecondFaceKeywords(this, CreatureKeyword::Trample);

	// Whenever you cast a legendary spell, untap Rona.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Legendary, false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRonaHeraldOfInvasionCard::SetSpellContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRonaHeraldOfInvasionCard::BeforeUntap));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}: Draw a card, then discard a card.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Draw a card, then discard a card. Activates"));
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRonaHeraldOfInvasionCard::BeforeLoot));
		AddAbility(cpAbility.GetPointer());
	}

	// {5}{B/P}: Transform Rona. Activate only as a sorcery. (a version paying 2 life for {B/P})
	LPCTSTR costs[] = { _T("5") BLACK_MANA_TEXT, _T("5") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform Rona. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRonaHeraldOfInvasionCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}

	// (back face) Whenever a source deals damage to Rona, that source's controller exiles a card from their hand at random. If it's a land
	// card, you may put it onto the battlefield under your control. Otherwise, you may cast it without paying its mana cost. (partial: a
	// nonland card stays exiled, since cards can't be cast without paying their costs)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::CreatureEventCallback, &CWhenDamageDealt::SetCreatureEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRonaHeraldOfInvasionCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRonaHeraldOfInvasionCard::BeforeExile));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CRonaHeraldOfInvasionCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return !GetOrientation()->IsSecondFaced();
}

bool CRonaHeraldOfInvasionCard::BeforeUntap(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(FALSE).ApplyTo(this);
	return true;
}

bool CRonaHeraldOfInvasionCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

bool CRonaHeraldOfInvasionCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		Transform();
	return true;
}

bool CRonaHeraldOfInvasionCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pFromCard, CCreatureCard* pToCreature, Damage damage) const
{
	if ((const CCard*)pToCreature != (const CCard*)this || !GetOrientation()->IsSecondFaced() || !pFromCard || !pFromCard->GetController())
		return false;
	triggerContext.nValue1 = (DWORD)pFromCard->GetController();
	return true;
}

bool CRonaHeraldOfInvasionCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)GetTriggerValue1(pAction);
	if (!pPlayer)
		return true;
	CZone* pHand = pPlayer->GetZoneById(ZoneId::Hand);
	if (pHand->GetSize() == 0)
		return true;

	int nIndex = GetGame()->IsThinking() ? 0 : (int)(pPlayer->GetRand() % pHand->GetSize());
	CCard* pCard = pHand->GetAt(nIndex);
	CMoveCardModifier(ZoneId::Hand, ZoneId::Exile, TRUE, MoveType::Others, pPlayer).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Exile && pCard->GetCardType().IsLand())
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController());
		pModifier.SetToPlayer(pAction->GetController());
		pModifier.ApplyTo(pCard);
	}
	return true;
}

CRonaTolarianObliteratorCard::CRonaTolarianObliteratorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rona, Tolarian Obliterator"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Phyrexian, Wizard), nID,
		_T(""), Power(5), Life(5))
{
	// (the back face of Rona, Herald of Invasion, only to show it)
	GetCreatureKeyword()->AddTrample(FALSE);
}

//____________________________________________________________________________
//
CSaibaCryptomancerCard::CSaibaCryptomancerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Saiba Cryptomancer"), CardType::Creature, CREATURE_TYPE2(Moonfolk, Ninja), nID,
		_T("1") BLUE_MANA_TEXT, Power(0), Life(1))
{
	// Flash. Backup 1. Hexproof
	GetCardKeyword()->AddFlash(FALSE);
	GetCardKeyword()->AddHexproof(FALSE);
	AddEnterTargetTrigger(this, &CSaibaCryptomancerCard::BeforeBackup, false, Characteristic::Positive);
}

bool CSaibaCryptomancerCard::BeforeBackup(CAbilityAction* pAction)
{
	ApplyBackup(this, pAction, 1, CreatureKeyword::Null, CardKeyword::Hexproof);
	return false;
}

//____________________________________________________________________________
//
CSkyclaveAerialistCard::CSkyclaveAerialistCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Skyclave Aerialist"), CardType::Creature, CREATURE_TYPE2(Merfolk, Scout), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1), Power(2), Life(4), _T("Skyclave Invader"))
{
	// Flying (both faces). Skyclave Invader is a Phyrexian Merfolk Scout.
	GetCreatureKeyword()->AddFlying(FALSE);
	SetSecondFaceTypes(this, SingleCreatureType::Phyrexian, SingleCreatureType::Null);

	// {4}{G/P}: Transform this creature. Activate only as a sorcery. (a version paying 2 life for {G/P})
	LPCTSTR costs[] = { _T("4") GREEN_MANA_TEXT, _T("4") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		if (i == 1)
			cpAbility->AddPayLifeDeltaCost(Life(-2));
		cpAbility->SetAbilityText(_T("Transform this creature. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddFaceTrait(cpAbility.GetPointer(), this, FirstFaceCallback(this));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSkyclaveAerialistCard::BeforeTransform));
		AddAbility(cpAbility.GetPointer());
	}

	// (back face) When this creature transforms into Skyclave Invader, look at the top card of your library. If it's a land card, you may
	// put it onto the battlefield. If you don't put the card onto the battlefield, put it into your hand. (a land is always put onto the
	// battlefield)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CSpecialTrigger > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetTriggerIndex(TRANSFORM_TRIGGER_ID);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new SpecificCardComparer(this));
	cpAbility->GetTrigger().SetTriggerinZone(ZoneId::Battlefield);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSkyclaveAerialistCard::BeforeLook));
	AddAbility(cpAbility.GetPointer());
}

bool CSkyclaveAerialistCard::BeforeTransform(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsSecondFaced())
		Transform();
	return true;
}

bool CSkyclaveAerialistCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;
	CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1);
	if (pCard->GetCardType().IsLand())
		CMoveCardModifier(ZoneId::Library, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	else
		CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	return true;
}

CSkyclaveInvaderCard::CSkyclaveInvaderCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Skyclave Invader"), CardType::Creature, CREATURE_TYPE3(Phyrexian, Merfolk, Scout), nID,
		_T(""), Power(2), Life(4))
{
	// (the back face of Skyclave Aerialist, only to show it)
}

//____________________________________________________________________________
//
CThunderheadSquadronCard::CThunderheadSquadronCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Thunderhead Squadron"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("5") BLUE_MANA_TEXT, Power(3), Life(4))
{
	// Convoke (partial: the creatures only pay generic mana, as Guilds of Ravnica). Flying
	AddPermanentConvoke(this, 5, BLUE_MANA_TEXT);
}

//____________________________________________________________________________
//
CTidalTerrorCard::CTidalTerrorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tidal Terror"), CardType::Creature, CREATURE_TYPE(Octopus), nID,
		_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(6))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTidalTerrorCard::OnSelected))
{
	// Whenever this creature attacks, you may tap two other untapped creatures you control. If you do, this creature can't be blocked
	// this turn. (the creatures are chosen as the ability resolves; choosing fewer than two taps none)
	AddSelfAttackTrigger(this, &CTidalTerrorCard::BeforeTap);

	// Islandcycling {2}
	AddTypeCycling(this, _T("2"), _T("Islands"));
}

bool CTidalTerrorCard::BeforeTap(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard == this || !pCard->GetCardType().IsCreature() || pCard->GetOrientation()->IsTapped())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Tap %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.size() >= 2)
		m_Selection.AddSelectionRequest(entries, 0, 2, this, pController);
	return true;
}

void CTidalTerrorCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	std::vector<CCard*> chosen;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && !pCard->GetOrientation()->IsTapped())
				chosen.push_back(pCard);
		}
	if (chosen.size() != 2 || GetZoneId() != ZoneId::Battlefield)
		return;
	for (size_t i = 0; i < chosen.size(); ++i)
		CCardOrientationModifier(TRUE).ApplyTo(chosen[i]);
	PumpCreature(this, 0, 0, CreatureKeyword::Unblockable);
}

//____________________________________________________________________________
//
CXerexStrobeKnightCard::CXerexStrobeKnightCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Xerex Strobe-Knight"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// {T}: Create a 2/2 white and blue Knight creature token with vigilance. Activate only if you've cast two or more spells this turn.
	counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this, _T(""), _T("Knight (F)"), 55272, 1));
	cpAbility->AddTapCost();
	AddPlayableIf(this, cpAbility.GetPointer(), &CXerexStrobeKnightCard::CastTwoSpells);
	AddAbility(cpAbility.GetPointer());
}

BOOL CXerexStrobeKnightCard::CastTwoSpells(BOOL bIncludeTricks)
{
	return GetController()->GetTurnCastedSpellCount() >= 2 ? TRUE : FALSE;
}

//____________________________________________________________________________
//
CZephyrSingerCard::CZephyrSingerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Zephyr Singer"), CardType::Creature, CREATURE_TYPE2(Siren, Pirate), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(4))
{
	// Flying, vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Convoke (partial: the creatures only pay generic mana, as Guilds of Ravnica)
	// When this creature enters, put a flying counter on each creature that convoked it.
	// (the convoke spells remember the tapped creatures when they resolve; the main spell forgets them, as Venerated Loxodon)
	GetSpells().GetAt(0)->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CZephyrSingerCard::BeforeMainResolution));
	AddPermanentConvoke(this, 2, BLUE_MANA_TEXT BLUE_MANA_TEXT, &CZephyrSingerCard::BeforeConvokedResolution);

	AddEnterIfTrigger(this, &CZephyrSingerCard::SetEnterContext, &CZephyrSingerCard::BeforeCounters);
}

bool CZephyrSingerCard::BeforeMainResolution(CAbilityAction* pAction)
{
	while (m_Convoked.GetSize() > 0)
		m_Convoked.RemoveCard(m_Convoked.GetAt(0));
	return true;
}

bool CZephyrSingerCard::BeforeConvokedResolution(CAbilityAction* pAction)
{
	BeforeMainResolution(pAction);

	const CCountedCardContainer* pTapped = pAction->GetCostConfigEntry().GetTapCards();
	if (pTapped)
		for (int i = 0; i < pTapped->GetSize(); ++i)
			m_Convoked.AddCard(pTapped->GetAt(i), CardPlacement::Top);
	return true;
}

bool CZephyrSingerCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && m_Convoked.GetSize() > 0;
}

bool CZephyrSingerCard::BeforeCounters(CAbilityAction* pAction)
{
	while (m_Convoked.GetSize() > 0)
	{
		CCard* pCard = m_Convoked.GetAt(0);
		m_Convoked.RemoveCard(pCard);
		if (pCard->GetZoneId() == ZoneId::Battlefield && pCard->GetCardType().IsCreature())
			CCardCounterModifier(FLYING_COUNTER, +1).ApplyTo(pCard);
	}
	return true;
}

//____________________________________________________________________________
//
CZephyrWinderCard::CZephyrWinderCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Zephyr Winder"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// Whenever this creature deals combat damage to a player, untap up to one target creature.
	CTargeting* pTargeting = AddCombatDamagePlayerTargetTrigger(this, &CZephyrWinderCard::BeforeUntap, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetSubjectCount(0, 1);
}

bool CZephyrWinderCard::BeforeUntap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(FALSE).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CBaralAndKariZevCard::CBaralAndKariZevCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Baral and Kari Zev"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Human), nID,
		_T("1") BLUE_MANA_TEXT RED_MANA_TEXT, Power(2), Life(4))
	, m_nTurn(-1)
{
	// First strike, menace
	GetCreatureKeyword()->AddFirstStrike(FALSE);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever you cast your first instant or sorcery spell each turn, you may cast a spell with lesser mana value that shares a card
	// type with it from your hand without paying its mana cost. If you don't, create First Mate Ragavan, a legendary 2/1 red Monkey
	// Pirate creature token. It gains haste until end of turn. (partial: spells can't be cast without paying their costs, so it always
	// creates First Mate Ragavan)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBaralAndKariZevCard::SetSpellContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBaralAndKariZevCard::BeforeRagavan));
	AddAbility(cpAbility.GetPointer());
}

bool CBaralAndKariZevCard::SetSpellContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	// (the first instant or sorcery spell of the turn while Baral and Kari Zev is on the battlefield)
	if (GetGame()->GetGameTurnNumber() == m_nTurn)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CBaralAndKariZevCard::BeforeRagavan(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), _T("First Mate Ragavan"), 55279, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		PumpCreature(tokens.GetAt(i), 0, 0, CreatureKeyword::Haste);
	return true;
}

//____________________________________________________________________________
//
CBorborygmosAndFblthpCard::CBorborygmosAndFblthpCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Borborygmos and Fblthp"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Cyclops, Homunculus), nID,
		_T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT, Power(6), Life(5))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CBorborygmosAndFblthpCard::OnSelected))
{
	// Whenever Borborygmos and Fblthp enters or attacks, draw a card, then you may discard any number of land cards. When you discard
	// one or more cards this way, Borborygmos and Fblthp deals twice that much damage to target creature. (partial: up to one target
	// creature is chosen when it triggers)
	CTargeting* pTargetings[2];
	pTargetings[0] = AddEnterTargetTrigger(this, &CBorborygmosAndFblthpCard::BeforeDraw, false, Characteristic::Negative);
	pTargetings[1] = AddSelfAttackTargetTrigger(this, &CBorborygmosAndFblthpCard::BeforeDraw, Characteristic::Negative);
	pTargetings[1]->GetSubjectCardFilter().RemoveAllComparers();
	pTargetings[1]->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	for (int i = 0; i < 2; ++i)
		pTargetings[i]->SetSubjectCount(0, 1);

	// {1}{U}: Put Borborygmos and Fblthp into its owner's library third from the top.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLUE_MANA_TEXT));
	cpAbility->SetAbilityText(_T("Put Borborygmos and Fblthp into its owner's library third from the top. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBorborygmosAndFblthpCard::BeforeLibrary));
	AddAbility(cpAbility.GetPointer());
}

bool CBorborygmosAndFblthpCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);

	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		if (!pCard->GetCardType().IsLand())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Discard %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, (int)entries.size(), this, pController, (DWORD)pAction->GetAssociatedCard());
	return false;
}

void CBorborygmosAndFblthpCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int nDiscarded = 0;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Hand)
			{
				CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pSelectionPlayer).ApplyTo(pCard);
				++nDiscarded;
			}
		}
	CCard* pTarget = (CCard*)dwContext1;
	if (nDiscarded > 0 && pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreature(this, pTarget, 2 * nDiscarded);
}

bool CBorborygmosAndFblthpCard::BeforeLibrary(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PutThirdFromTop(this, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CBotanicalBrawlerCard::CBotanicalBrawlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Botanical Brawler"), CardType::Creature, CREATURE_TYPE2(Elemental, Warrior), nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(0), Life(0))
	, m_nTurn(-1)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// This creature enters with two +1/+1 counters on it.
	GetCounterContainer()->ScheduleCounter(_T("+1/+1"), 2, true, ZoneId::_AllZones, ZoneId::Battlefield, true);

	// Whenever one or more +1/+1 counters are put on another permanent you control, if it's the first time +1/+1 counters have been put
	// on that permanent this turn, put a +1/+1 counter on this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().SetOnIncreaseOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CBotanicalBrawlerCard::SetCounterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBotanicalBrawlerCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CBotanicalBrawlerCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name,
	int old, int n_value)
{
	if (!pFromCard || pFromCard == this || _tcscmp(name, _T("+1/+1")) != 0 || n_value <= old ||
		pFromCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (GetGame()->GetGameTurnNumber() != m_nTurn)
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_Countered.clear();
	}
	if (std::find(m_Countered.begin(), m_Countered.end(), (const CCard*)pFromCard) != m_Countered.end())
		return false;
	m_Countered.push_back(pFromCard);
	return true;
}

bool CBotanicalBrawlerCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CDjeruAndHazoretCard::CDjeruAndHazoretCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Djeru and Hazoret"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, God), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT, Power(5), Life(4))
{
	// As long as you have one or fewer cards in hand, Djeru and Hazoret has vigilance and haste.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new MomHandAtMostComparer(this, 1)),
				Power(+0), Life(+0), CreatureKeyword::Vigilance));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new MomHandAtMostComparer(this, 1)),
				Power(+0), Life(+0), CreatureKeyword::Haste));
		AddAbility(cpAbility.GetPointer());
	}

	// Not implemented: Whenever Djeru and Hazoret attacks, look at the top six cards of your library. You may exile a legendary creature
	// card from among them. ... Until end of turn, you may cast the exiled card without paying its mana cost. (cards can't be cast from
	// exile without paying their costs)
}

//____________________________________________________________________________
//
CDranaAndLinvalaCard::CDranaAndLinvalaCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Drana and Linvala"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Vampire, Angel), nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(4))
{
	// Flying, vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Activated abilities of creatures your opponents control can't be activated. (as Linvala, Keeper of Silence)
	counted_ptr<CPlayerEffectEnchantment> cpAbility(
		::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::CantPlayActivatedAbilities,
			(int)CCardFilter::GetFilter(_T("creatures"))));
	cpAbility->SetAffectOpponentsOnly();
	AddAbility(cpAbility.GetPointer());

	// Not implemented: Drana and Linvala has all activated abilities of all creatures your opponents control. ... (abilities can't be
	// copied from other cards)
}

//____________________________________________________________________________
//
CElvishVatkeeperCard::CElvishVatkeeperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Elvish Vatkeeper"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Elf), nID,
		_T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
{
	// When this creature enters, incubate 2.
	AddEnterTrigger(this, &CElvishVatkeeperCard::BeforeIncubate);

	// {5}: Transform target Incubator token you control. Double the number of +1/+1 counters on it.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("5"), new CardTypeComparer(CardType::Token, false), FALSE));
	cpAbility->GetTargeting()->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Incubator, false));
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityText(_T("Transform target Incubator token you control and double the +1/+1 counters on it. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CElvishVatkeeperCard::BeforeTransform));
	AddAbility(cpAbility.GetPointer());
}

bool CElvishVatkeeperCard::BeforeIncubate(CAbilityAction* pAction)
{
	CIncubateSupport::Incubate(this, pAction->GetController(), 2);
	return true;
}

bool CElvishVatkeeperCard::BeforeTransform(CAbilityAction* pAction)
{
	CCard* pToken = pAction->GetAssociatedCard();
	if (!pToken || pToken->GetZoneId() != ZoneId::Battlefield || !CIncubateSupport::IsIncubatorToken(pToken))
		return false;
	if (CIncubateSupport::CanTransform(pToken))
		CIncubateSupport::Transform(pToken);
	int nCounters = CountCounters(pToken, _T("+1/+1"));
	if (nCounters > 0)
		CCardCounterModifier(_T("+1/+1"), +nCounters).ApplyTo(pToken);
	return false;
}

//____________________________________________________________________________
//
CGhaltaAndMavrenCard::CGhaltaAndMavrenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ghalta and Mavren"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Dinosaur, Vampire), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(12), Life(12))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGhaltaAndMavrenCard::OnSelected))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever you attack, choose one -
	// - Create a tapped and attacking X/X green Dinosaur creature token with trample, where X is the greatest power among other attacking
	//   creatures. (partial: the token is created tapped, not attacking)
	// - Create X 1/1 white Vampire creature tokens with lifelink, where X is the number of other attacking creatures.
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CGhaltaAndMavrenCard::SetAttackContext, &CGhaltaAndMavrenCard::BeforeChoose);
}

bool CGhaltaAndMavrenCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CCountedCardContainer attackers;
	GetYourAttackers(GetController(), attackers);
	return attackers.GetSize() > 0;
}

bool CGhaltaAndMavrenCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Create an X/X green Dinosaur token with trample (X is the greatest power among other attacking creatures)");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("Create X 1/1 white Vampire tokens with lifelink (X is the number of other attacking creatures)");
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CGhaltaAndMavrenCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCountedCardContainer attackers;
	GetYourAttackers(pSelectionPlayer, attackers);
	int nOthers = 0;
	int nGreatest = 0;
	for (int i = 0; i < attackers.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(attackers.GetAt(i));
		if (!pCreature || (const CCard*)pCreature == (const CCard*)this)
			continue;
		++nOthers;
		int nPower = GET_INTEGER(pCreature->GetPower());
		if (nPower > nGreatest)
			nGreatest = nPower;
	}

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			if (it->dwContext == 1)
			{
				CCountedCardContainer tokens;
				CTokenCreationModifier(GetGame(), DINOSAUR_A_TOKEN_NAME, DINOSAUR_A_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pSelectionPlayer);
				for (int i = 0; i < tokens.GetSize(); ++i)
				{
					SetBasePowerToughness(tokens.GetAt(i), nGreatest, nGreatest, FALSE);
					CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
				}
			}
			else if (nOthers > 0)
				CTokenCreationModifier(GetGame(), VAMPIRE_E_TOKEN_NAME, VAMPIRE_E_TOKEN_ID, nOthers).ApplyTo(pSelectionPlayer);
			return;
		}
}

//____________________________________________________________________________
//
CGlissaHeraldOfPredationCard::CGlissaHeraldOfPredationCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Glissa, Herald of Predation"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Phyrexian, Zombie, Elf), nID,
		_T("3") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(5))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CGlissaHeraldOfPredationCard::OnSelected))
{
	// At the beginning of combat on your turn, choose one -
	// - Incubate 2 twice.
	// - Transform all Incubator tokens you control.
	// - Phyrexians you control gain first strike and deathtouch until end of turn.
	AddStepTrigger<CGlissaHeraldOfPredationCard>(this, NodeId::BeginningOfCombatStep, false, NULL, &CGlissaHeraldOfPredationCard::BeforeChoose);
}

bool CGlissaHeraldOfPredationCard::BeforeChoose(CAbilityAction* pAction)
{
	static LPCTSTR texts[] = {
		_T("Incubate 2 twice"),
		_T("Transform all Incubator tokens you control"),
		_T("Phyrexians you control gain first strike and deathtouch until end of turn") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 3; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = i + 1;
		entry.strText = texts[i];
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CGlissaHeraldOfPredationCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			if (it->dwContext == 1)
			{
				CIncubateSupport::Incubate(this, pSelectionPlayer, 2);
				CIncubateSupport::Incubate(this, pSelectionPlayer, 2);
				return;
			}

			std::vector<CCard*> cards;
			CZone* pBattlefield = pSelectionPlayer->GetZoneById(ZoneId::Battlefield);
			for (int i = 0; i < pBattlefield->GetSize(); ++i)
				cards.push_back(pBattlefield->GetAt(i));
			for (size_t i = 0; i < cards.size(); ++i)
			{
				CCard* pCard = cards[i];
				if (pCard->GetZoneId() != ZoneId::Battlefield)
					continue;
				if (it->dwContext == 2)
				{
					if (CIncubateSupport::CanTransform(pCard))
						CIncubateSupport::Transform(pCard);
				}
				else if (pCard->GetCardType().IsCreature() && CreatureTypeComparer(CREATURE_TYPE(Phyrexian), false)(pCard))
				{
					PumpCreature(pCard, 0, 0, CreatureKeyword::FirstStrike);
					pCard->GetCardKeyword()->AddDeathtouch(TRUE);
				}
			}
			return;
		}
}

//____________________________________________________________________________
//
CHaloHopperCard::CHaloHopperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Halo Hopper"), CardType::_ArtifactCreature, CREATURE_TYPE(Frog), nID,
		_T("3"), Power(3), Life(2))
{
	// Convoke (as Guilds of Ravnica)
	AddPermanentConvoke(this, 3, _T(""));
}

//____________________________________________________________________________
//
CHidetsuguAndKairiCard::CHidetsuguAndKairiCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Hidetsugu and Kairi"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Ogre, Demon, Dragon), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(5), Life(4))
{
	// When Hidetsugu and Kairi enters, draw three cards, then put two cards from your hand on top of your library in any order.
	AddEnterTrigger(this, &CHidetsuguAndKairiCard::BeforeDraw);

	// When Hidetsugu and Kairi dies, exile the top card of your library. Target opponent loses life equal to its mana value. If it's an
	// instant or sorcery card, you may cast it without paying its mana cost. (partial: the card can't be cast)
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CHidetsuguAndKairiCard::BeforeExile, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new FalseCardComparer);
	pTargeting->SetIncludePlayers(TRUE);
	pTargeting->SetIncludeOpponentPlayersOnly();
}

bool CHidetsuguAndKairiCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 3);
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 2, 2, CCardFilter::GetFilter(_T("cards")), ZoneId::Library, MoveType::Others);
	return true;
}

bool CHidetsuguAndKairiCard::BeforeExile(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return false;
	CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1);
	CMoveCardModifier(ZoneId::Library, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pCard);

	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	int nLoss = (int)pCard->GetConvertedManaCost();
	if (pOpponent && nLoss > 0)
		LoseLife(this, pOpponent, nLoss);
	return false;
}

//____________________________________________________________________________
//
CJoyfulStormsculptorCard::CJoyfulStormsculptorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Joyful Stormsculptor"), CardType::Creature, CREATURE_TYPE2(Human, Shaman), nID,
		_T("3") BLUE_MANA_TEXT RED_MANA_TEXT, Power(2), Life(3))
{
	// When this creature enters, create two 1/1 blue and red Elemental creature tokens.
	AddEnterTrigger(this, &CJoyfulStormsculptorCard::BeforeTokens);

	// Whenever you cast a spell that has convoke, this creature deals 1 damage to each opponent and each battle they protect. (partial:
	// only to each opponent; the spells with convoke are recognized by name)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new MomConvokeSpellComparer);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJoyfulStormsculptorCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CJoyfulStormsculptorCard::BeforeTokens(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Elemental (BH)"), 55273, 2).ApplyTo(pAction->GetController());
	return true;
}

bool CJoyfulStormsculptorCard::BeforeDamage(CAbilityAction* pAction)
{
	DamageEachOpponent(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CKoglaAndYidaroCard::CKoglaAndYidaroCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kogla and Yidaro"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Ape, Dinosaur, Turtle), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(7), Life(7))
{
	// When Kogla and Yidaro enters, choose one -
	// - It gains trample and haste until end of turn.
	// - It fights target creature you don't control.
	// (partial: the second mode is chosen by choosing a target; without a target, the first mode)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CKoglaAndYidaroCard::BeforeMode, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);

	// {2}{R}{G}, Discard this card: Destroy up to one target artifact or enchantment. Shuffle this card into your library from your
	// graveyard, then draw a card.
	CActivatedAbility<CTargetSpell>* pChannel = AddTargetChannelAbility(this, _T("2") RED_MANA_TEXT GREEN_MANA_TEXT,
		new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false), Characteristic::Negative,
		_T("Destroy up to one target artifact or enchantment, shuffle this card into your library and draw a card. Activates"),
		&CKoglaAndYidaroCard::BeforeChannel);
	pChannel->GetTargeting()->SetSubjectCount(0, 1);
}

bool CKoglaAndYidaroCard::BeforeMode(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return false;
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget)
	{
		if (pTarget->GetZoneId() == ZoneId::Battlefield)
			Fight(this, pTarget);
	}
	else
	{
		PumpCreature(this, 0, 0, CreatureKeyword::Trample);
		PumpCreature(this, 0, 0, CreatureKeyword::Haste);
	}
	return false;
}

bool CKoglaAndYidaroCard::BeforeChannel(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			DestroyPermanent(targets.GetAt(i), pController);

	if (GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others, pController).ApplyTo(this);
		GetOwner()->GetZoneById(ZoneId::Library)->Shuffle();
	}
	DrawCards(GetGame(), pController, 1);
	return false;
}

//____________________________________________________________________________
//
CKroxaAndKunorosCard::CKroxaAndKunorosCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kroxa and Kunoros"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Elder, Giant, Dog), nID,
		_T("3") RED_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(6), Life(6))
{
	// Vigilance, menace, lifelink
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);

	// Whenever Kroxa and Kunoros enters or attacks, you may exile five cards from your graveyard. When you do, return target creature
	// card from your graveyard to the battlefield. (partial: the target is chosen when it triggers; the five cards are exiled as it
	// resolves, only if there are five other cards)
	CTargeting* pTargetings[2];
	pTargetings[0] = AddEnterTargetTrigger(this, &CKroxaAndKunorosCard::BeforeReturn, true, Characteristic::Positive);
	pTargetings[1] = AddSelfAttackTargetTrigger(this, &CKroxaAndKunorosCard::BeforeReturn, Characteristic::Positive);
	for (int i = 0; i < 2; ++i)
	{
		pTargetings[i]->GetSubjectCardFilter().RemoveAllComparers();
		pTargetings[i]->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		pTargetings[i]->SetSubjectZoneId(ZoneId::Graveyard);
		pTargetings[i]->SetIncludeControllerCardsOnly();
	}
}

bool CKroxaAndKunorosCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Graveyard)
		return false;

	// The five cards: the other cards of the graveyard, from the top
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	std::vector<CCard*> others;
	for (int i = pGraveyard->GetSize() - 1; i >= 0 && others.size() < 5; --i)
		if (pGraveyard->GetAt(i) != pTarget)
			others.push_back(pGraveyard->GetAt(i));
	if (others.size() < 5)
		return false;
	for (size_t i = 0; i < others.size(); ++i)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(others[i]);

	if (pTarget->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CMarshalOfZhalfirCard::CMarshalOfZhalfirCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Marshal of Zhalfir"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Other Knights you control get +1/+1.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new CreatureTypeComparer(CREATURE_TYPE(Knight), false),
				Power(+1), Life(+1)));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		AddAbility(cpAbility.GetPointer());
	}

	// {W}{U}, {T}: Tap another target creature.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, WHITE_MANA_TEXT BLUE_MANA_TEXT,
			new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))), FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("Tap another target creature. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMarshalOfZhalfirCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

bool CMarshalOfZhalfirCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		CCardOrientationModifier(TRUE).ApplyTo(pTarget);
	return false;
}

//____________________________________________________________________________
//
CMutagenConnoisseurCard::CMutagenConnoisseurCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Mutagen Connoisseur"), CardType::Creature, CREATURE_TYPE2(Vedalken, Mutant), nID,
		_T("1") GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(0), Life(5))
{
	// Flying, vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// This creature gets +1/+0 for each transformed permanent you control. (one bonus for each number of transformed permanents, as
	// Toxrill)
	for (int n = 1; n <= 20; ++n)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new SpecificCardComparer(this), new MomTransformedAtLeastComparer(this, n)),
				Power(+1), Life(+0)));
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
COmnathLocusOfAllCard::COmnathLocusOfAllCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Omnath, Locus of All"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Phyrexian, Elemental), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
{
	// {B/P}: a version paying 2 life
	AddPhyrexianVersion(this, WHITE_MANA_TEXT BLUE_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, 1);

	// Not implemented: If you would lose unspent mana, that mana becomes black instead.

	// At the beginning of your first main phase, look at the top card of your library. You may reveal that card if it has three or more
	// colored mana symbols in its mana cost. If you do, add three mana in any combination of its colors and put it into your hand. If
	// you don't reveal it, put it into your hand. (partial: it's always revealed, and the mana is its first three colored symbols)
	AddStepTrigger(this, NodeId::MainPhaseStep, false, &COmnathLocusOfAllCard::SetMainContext, &COmnathLocusOfAllCard::BeforeLook);
}

bool COmnathLocusOfAllCard::SetMainContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->IsFirstMainPhase();
}

bool COmnathLocusOfAllCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;
	CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1);

	CString strMana;
	if (pCard->GetSpells().GetSize() > 0)
	{
		const CManaCost& manaCost = pCard->GetSpells().GetAt(0)->GetCost().GetManaCost();
		struct { CManaCost::Color color; LPCTSTR text; } colors[] = {
			{ CManaCost::Color::White, WHITE_MANA_TEXT }, { CManaCost::Color::Blue, BLUE_MANA_TEXT },
			{ CManaCost::Color::Black, BLACK_MANA_TEXT }, { CManaCost::Color::Red, RED_MANA_TEXT },
			{ CManaCost::Color::Green, GREEN_MANA_TEXT } };
		int nSymbols = 0;
		for (int i = 0; i < 5; ++i)
			nSymbols += (int)manaCost.GetCost(colors[i].color);
		if (nSymbols >= 3)
			for (int i = 0; i < 5 && strMana.GetLength() < 3; ++i)
				for (int n = (int)manaCost.GetCost(colors[i].color); n > 0 && strMana.GetLength() < 3; --n)
					strMana += colors[i].text;
	}

	CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	if (!strMana.IsEmpty())
		CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool((LPCTSTR)strMana)).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CPhyrexianArchivistCard::CPhyrexianArchivistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Phyrexian Archivist"), CardType::_ArtifactCreature, CREATURE_TYPE2(Phyrexian, Construct), nID,
		_T("6"), Power(4), Life(5))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// {2}, {T}: Put target card from a graveyard on the bottom of its owner's library.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"), new TrueCardComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetAbilityText(_T("Put target card from a graveyard on the bottom of its owner's library. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPhyrexianArchivistCard::BeforeBottom));
	AddAbility(cpAbility.GetPointer());
}

bool CPhyrexianArchivistCard::BeforeBottom(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (pTarget && pTarget->GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others, pAction->GetController());
		pModifier.SetToTop(FALSE);
		pModifier.ApplyTo(pTarget);
	}
	return false;
}

//____________________________________________________________________________
//
CQuintoriusLoremasterCard::CQuintoriusLoremasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Quintorius, Loremaster"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elephant, Cleric), nID,
		_T("3") RED_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(5))
{
	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// At the beginning of your end step, exile target noncreature, nonland card from your graveyard. Create a 3/2 red and white Spirit
	// creature token.
	CTargeting* pTargeting = AddStepTargetTrigger<CQuintoriusLoremasterCard>(this, NodeId::EndStep, NULL,
		&CQuintoriusLoremasterCard::BeforeExile, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::Creature | CardType::_Land, false)));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();

	// Not implemented: {1}{R}{W}, {T}, Sacrifice a Spirit: Choose target card exiled with Quintorius. You may cast that card this turn
	// without paying its mana cost. ... (cards can't be cast from exile without paying their costs)
}

bool CQuintoriusLoremasterCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Graveyard)
		return false;
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pTarget);
	CTokenCreationModifier(GetGame(), _T("Spirit (U)"), 55199, 1).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CRampagingGeodermCard::CRampagingGeodermCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rampaging Geoderm"), CardType::Creature, CREATURE_TYPE2(Dinosaur, Beast), nID,
		_T("2") RED_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Trample, haste
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever you attack, target attacking creature gets +1/+1 until end of turn. If it's attacking a battle, put a +1/+1 counter on
	// it instead.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::DeclareAttackersStep2, &CRampagingGeodermCard::SetAttackContext,
		&CRampagingGeodermCard::BeforePump, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
}

bool CRampagingGeodermCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CCountedCardContainer attackers;
	GetYourAttackers(GetController(), attackers);
	return attackers.GetSize() > 0;
}

bool CRampagingGeodermCard::BeforePump(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return false;
	CPlaneswalkerCard* pAttacked = pCreature->GetAttackedPlaneswalker();
	if (pAttacked && pAttacked->GetCardType().IsBattle())
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(pCreature);
	else
		PumpCreature(pCreature, 1, 1);
	return false;
}

//____________________________________________________________________________
//
CRankleAndTorbranCard::CRankleAndTorbranCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Rankle and Torbran"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Faerie, Dwarf), nID,
		_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT, Power(3), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CRankleAndTorbranCard::OnSelected))
{
	// Flying, first strike, haste
	GetCreatureKeyword()->AddFirstStrike(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever Rankle and Torbran deals combat damage to a player or battle, choose any number -
	// - Each player creates a Treasure token.
	// - Each player sacrifices a creature of their choice.
	// - If a source would deal damage to a player or battle this turn, it deals that much damage plus 2 instead.
	// (partial: only damage to a player; the third mode isn't implemented, there are no damage replacement effects)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfDamageDealt,
						   CWhenSelfDamageDealt::PlayerEventCallback, &CWhenSelfDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetCombatDamageOnly();
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRankleAndTorbranCard::BeforeChoose));
	AddAbility(cpAbility.GetPointer());
}

bool CRankleAndTorbranCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		entry.strText = _T("Each player creates a Treasure token");
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText = _T("Each player sacrifices a creature");
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 0, 2, this, pAction->GetController());
	return true;
}

void CRankleAndTorbranCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	BOOL bTreasure = FALSE, bSacrifice = FALSE;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
		{
			if (it->dwContext == 1)
				bTreasure = TRUE;
			else
				bSacrifice = TRUE;
		}
	if (bTreasure)
		for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
			CreateTreasure(GetGame(), GetGame()->GetPlayer(ip), 1);
	if (bSacrifice)
		EachPlayerSacrificesCreature(GetGame(), pSelectionPlayer, FALSE);
}

//____________________________________________________________________________
//
CStormclawRagerCard::CStormclawRagerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stormclaw Rager"), CardType::Creature, CREATURE_TYPE2(Ogre, Warrior), nID,
		_T("1") BLACK_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
	, m_SacrificeFilter(_T("another creature or artifact"), _T("other creatures or artifacts"),
		new AndCardComparer(new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Artifact, false)),
			new NegateCardComparer(new SpecificCardComparer(this))))
{
	// {1}, Sacrifice another creature or artifact: Put a +1/+1 counter on this creature and draw a card. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on this creature and draw a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStormclawRagerCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CStormclawRagerCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(_T("+1/+1"), +1).ApplyTo(this);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CThaliaAndTheGitrogMonsterCard::CThaliaAndTheGitrogMonsterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Thalia and The Gitrog Monster"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Human, Frog, Horror), nID,
		_T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
	, m_EnterTappedFilter(_T("a creature or nonbasic land"), _T("creatures and nonbasic lands"),
		new OrCardComparer(new AnyCreatureComparer,
			new AndCardComparer(new CardTypeComparer(CardType::_Land, false), new NegateCardComparer(new CardTypeComparer(CardType::BasicLand, false)))))
	, m_SacrificeFilter(_T("a creature or land"), _T("creatures or lands"),
		new OrCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::_Land, false)))
{
	// First strike, deathtouch
	GetCreatureKeyword()->AddFirstStrike(FALSE);
	GetCardKeyword()->AddDeathtouch(FALSE);

	// You may play an additional land on each of your turns.
	{
		counted_ptr<CPlayExtraLandEnchantment> cpAbility(::CreateObject<CPlayExtraLandEnchantment>(this, +1));
		cpAbility->SetAffectControllerOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Creatures and nonbasic lands your opponents control enter tapped. (as Thalia, Heretic Cathar)
	{
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::InPlayTapped, (int)&m_EnterTappedFilter));
		cpAbility->SetAffectOpponentsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever Thalia and The Gitrog Monster attacks, sacrifice a creature or land, then draw a card.
	AddSelfAttackTrigger(this, &CThaliaAndTheGitrogMonsterCard::BeforeSacrifice);
}

bool CThaliaAndTheGitrogMonsterCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 1, 1, &m_SacrificeFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CYargleAndMultaniCard::CYargleAndMultaniCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Yargle and Multani"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Frog, Spirit, Elemental), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(18), Life(6))
{
}

//____________________________________________________________________________
//
CZimoneAndDinaCard::CZimoneAndDinaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Zimone and Dina"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Dryad), nID,
		BLACK_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(4))
	, m_SacrificeFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
	, m_nTurn(-1)
	, m_nDraws(0)
{
	// Whenever you draw your second card each turn, target opponent loses 2 life and you gain 2 life.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
		cpAbility->GetTargeting().SetIncludePlayers(TRUE);
		cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CZimoneAndDinaCard::SetDrawContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CZimoneAndDinaCard::BeforeDrain));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}, Sacrifice another creature: Draw a card. You may put a land card from your hand onto the battlefield tapped. If you control
	// eight or more lands, repeat this process once.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpAbility->SetAbilityText(_T("Draw a card and put a land card from your hand onto the battlefield tapped. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CZimoneAndDinaCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CZimoneAndDinaCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CPlayer* pPlayer, CCard* pCard, CPlayer* pByPlayer) const
{
	return IsSecondDrawThisTurn(GetGame(), m_nTurn, m_nDraws);
}

bool CZimoneAndDinaCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (pOpponent)
		LoseLife(this, pOpponent, 2);
	GainLife(this, pAction->GetController(), 2);
	return false;
}

void CZimoneAndDinaCard::DrawAndPutLand(CPlayer* pController)
{
	DrawCards(GetGame(), pController, 1);

	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	std::vector<CCard*> before;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		before.push_back(pBattlefield->GetAt(i));
	ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 1, CCardFilter::GetFilter(_T("lands")), ZoneId::Battlefield, MoveType::Others);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (std::find(before.begin(), before.end(), pCard) == before.end())
			CCardOrientationModifier(TRUE).ApplyTo(pCard);
	}
}

bool CZimoneAndDinaCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawAndPutLand(pController);
	if (CCardFilter::GetFilter(_T("lands"))->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) >= 8)
		DrawAndPutLand(pController);
	return true;
}

//____________________________________________________________________________
//
CZurgoAndOjutaiCard::CZurgoAndOjutaiCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Zurgo and Ojutai"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Orc, Dragon), nID,
		_T("2") BLUE_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
{
	// Flying, haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// Zurgo and Ojutai has hexproof as long as it entered this turn. (hexproof until end of turn, given as it enters without the stack)
	AddEnterIfTrigger(this, &CZurgoAndOjutaiCard::SetEnterContext, &CZurgoAndOjutaiCard::BeforeNothing);

	// Whenever one or more Dragons you control deal combat damage to a player or battle, look at the top three cards of your library.
	// Put one of them into your hand and the rest on the bottom of your library in any order. You may return one of those Dragons to its
	// owner's hand. (partial: once for each Dragon that deals combat damage to a player; the Dragon isn't returned)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Dragon), false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CZurgoAndOjutaiCard::BeforeLook));
	AddAbility(cpAbility.GetPointer());
}

bool CZurgoAndOjutaiCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	const_cast<CZurgoAndOjutaiCard*>(this)->GetCardKeyword()->AddHexproof(TRUE);
	return false;
}

bool CZurgoAndOjutaiCard::BeforeNothing(CAbilityAction* pAction)
{
	return true;
}

bool CZurgoAndOjutaiCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 3, 1, 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
