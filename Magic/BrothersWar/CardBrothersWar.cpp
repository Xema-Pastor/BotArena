#include "stdafx.h"
#include "CardBrothersWar.h"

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
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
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

//____________________________________________________________________________
//
counted_ptr<CCard> CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID)
{
	counted_ptr<CCard> cpCard;
	do
	{
		DEFINE_CARD(CArgothSanctumofNatureCard);
		DEFINE_CARD(CDemolitionFieldCard);
		DEFINE_CARD(CFortifiedBeachheadCard);
		DEFINE_CARD(CHallofTagsinCard);
		DEFINE_CARD(CMishrasFoundryCard);
		DEFINE_CARD(CTocasiasDigSiteCard);
		DEFINE_CARD(CSaheeliFiligreeMasterCard);
		DEFINE_CARD(CTeferiTemporalPilgrimCard);
		DEFINE_CARD(CArmsRaceCard);
		DEFINE_CARD(CAudacityCard);
		DEFINE_CARD(CBitterReunionCard);
		DEFINE_CARD(CDraconicDestinyCard);
		DEFINE_CARD(CIntheTrenchesCard);
		DEFINE_CARD(CMeticulousExcavationCard);
		DEFINE_CARD(CMightstonesAnimationCard);
		DEFINE_CARD(CMilitaryDisciplineCard);
		DEFINE_CARD(CMishrasDominationCard);
		DEFINE_CARD(CPrisonSentenceCard);
		DEFINE_CARD(CStaticNetCard);
		DEFINE_CARD(CTakeFlightCard);
		DEFINE_CARD(CThranVigilCard);
		DEFINE_CARD(CTocasiasWelcomeCard);
		DEFINE_CARD(CWeakstonesSubjugationCard);
		DEFINE_CARD(CAeronautsWingsCard);
		DEFINE_CARD(CDredgingClawCard);
		DEFINE_CARD(CEnergyRefractorCard);
		DEFINE_CARD(CGoblinFirebombCard);
		DEFINE_CARD(CLevitatingStatueCard);
		DEFINE_CARD(CMaskoftheJadecrafterCard);
		DEFINE_CARD(CPortaltoPhyrexiaCard);
		DEFINE_CARD(CSlagstoneRefineryCard);
		DEFINE_CARD(CSupplyDropCard);
		DEFINE_CARD(CSymmetryMatrixCard);
		DEFINE_CARD(CTheMightstoneandWeakstoneCard);
		DEFINE_CARD(CTransmograntAltarCard);
		DEFINE_CARD(CTransmograntsCrownCard);
		DEFINE_CARD(CUrzasSylexCard);
		DEFINE_CARD(CVeteransPowerbladeCard);
		DEFINE_CARD(CAwakentheWoodsCard);
		DEFINE_CARD(CBrotherhoodsEndCard);
		DEFINE_CARD(CBushwhackCard);
		DEFINE_CARD(CDreamsofSteelandOilCard);
		DEFINE_CARD(CEmergencyWeldCard);
		DEFINE_CARD(CEpicConfrontationCard);
		DEFINE_CARD(CExcavationExplosionCard);
		DEFINE_CARD(CFadefromHistoryCard);
		DEFINE_CARD(CFallajiExcavationCard);
		DEFINE_CARD(CFatefulHandoffCard);
		DEFINE_CARD(CForgingtheAnchorCard);
		DEFINE_CARD(CGixsCaressCard);
		DEFINE_CARD(CGixsCommandCard);
		DEFINE_CARD(CGruesomeRealizationCard);
		DEFINE_CARD(CInvoluntaryCooldownCard);
		DEFINE_CARD(CKaylasCommandCard);
		DEFINE_CARD(CKaylasReconstructionCard);
		DEFINE_CARD(CLayDownArmsCard);
		DEFINE_CARD(CLegionstoAshesCard);
		DEFINE_CARD(CMassProductionCard);
		DEFINE_CARD(CMishrasCommandCard);
		DEFINE_CARD(CNoOneLeftBehindCard);
		DEFINE_CARD(CObliteratingBoltCard);
		DEFINE_CARD(COvertheTopCard);
		DEFINE_CARD(CPowerstoneFractureCard);
		DEFINE_CARD(CRazetotheGroundCard);
		DEFINE_CARD(CRecommissionCard);
		DEFINE_CARD(CRepairandRechargeCard);
		DEFINE_CARD(CShootDownCard);
		DEFINE_CARD(CSiblingRivalryCard);
		DEFINE_CARD(CSplittingthePowerstoneCard);
		DEFINE_CARD(CTheFallofKroogCard);
		DEFINE_CARD(CTitaniasCommandCard);
		DEFINE_CARD(CAshnodsInterventionCard);
		DEFINE_CARD(CCalamitysWakeCard);
		DEFINE_CARD(CDeadlyRiposteCard);
		DEFINE_CARD(CDefabricateCard);
		DEFINE_CARD(CDesynchronizeCard);
		DEFINE_CARD(CFlowofKnowledgeCard);
		DEFINE_CARD(CFogofWarCard);
		DEFINE_CARD(CGaeasGiftCard);
		DEFINE_CARD(CGofortheThroatCard);
		DEFINE_CARD(CHostileNegotiationsCard);
		DEFINE_CARD(CHurkylsFinalMeditationCard);
		DEFINE_CARD(CLoransEscapeCard);
		DEFINE_CARD(CMachineOverMatterCard);
		DEFINE_CARD(CMishrasOnslaughtCard);
		DEFINE_CARD(CMomentofDefianceCard);
		DEFINE_CARD(COverwhelmingRemorseCard);
		DEFINE_CARD(CPyrrhicBlastCard);
		DEFINE_CARD(CScatterRayCard);
		DEFINE_CARD(CSternLessonCard);
		DEFINE_CARD(CTawnossTinkeringCard);
		DEFINE_CARD(CUnionoftheThirdPathCard);
		DEFINE_CARD(CUnleashShellCard);
		DEFINE_CARD(CUrzasCommandCard);
		DEFINE_CARD(CUrzasRebuffCard);
		DEFINE_CARD(CWastefulHarvestCard);
		DEFINE_CARD(CWhirlingStrikeCard);
		DEFINE_CARD(CAeronautCavalryCard);
		DEFINE_CARD(CAirliftChaplainCard);
		DEFINE_CARD(CAmbushParatrooperCard);
		DEFINE_CARD(CGreatDesertProspectorCard);
		DEFINE_CARD(CLoranDiscipleofHistoryCard);
		DEFINE_CARD(CLoranoftheThirdPathCard);
		DEFINE_CARD(CMyrelShieldofArgiveCard);
		DEFINE_CARD(CPhalanxVanguardCard);
		DEFINE_CARD(CPowerstoneEngineerCard);
		DEFINE_CARD(CRecruitmentOfficerCard);
		DEFINE_CARD(CRescueRetrieverCard);
		DEFINE_CARD(CSiegeVeteranCard);
		DEFINE_CARD(CSurvivorofKorlisCard);
		DEFINE_CARD(CThopterArchitectCard);
		DEFINE_CARD(CWarlordsEliteCard);
		DEFINE_CARD(CYotianMedicCard);
		DEFINE_CARD(CAlloyAnimistCard);
		DEFINE_CARD(CArgothianOpportunistCard);
		DEFINE_CARD(CArgothianSpriteCard);
		DEFINE_CARD(CBlanchwoodProwlerCard);
		DEFINE_CARD(CBurrowingRazormawCard);
		DEFINE_CARD(CCitanulStalwartCard);
		DEFINE_CARD(CGaeasCourserCard);
		DEFINE_CARD(CGnarlrootPallbearerCard);
		DEFINE_CARD(CGwennaEyesofGaeaCard);
		DEFINE_CARD(CHoardingRecluseCard);
		DEFINE_CARD(CPerimeterPatrolCard);
		DEFINE_CARD(CSarinthSteelseekerCard);
		DEFINE_CARD(CTeethingWurmletCard);
		DEFINE_CARD(CTitaniaVoiceofGaeaCard);
		DEFINE_CARD(CTitaniaGaeaIncarnateCard);
		DEFINE_CARD(CTomakulHonorGuardCard);
		DEFINE_CARD(CConscriptedInfantryCard);
		DEFINE_CARD(CDwarvenForgeChanterCard);
		DEFINE_CARD(CFallajiChaindancerCard);
		DEFINE_CARD(CGiantCindermawCard);
		DEFINE_CARD(CGoblinBlastRunnerCard);
		DEFINE_CARD(CHornedStoneseekerCard);
		DEFINE_CARD(CMishraExcavationProdigyCard);
		DEFINE_CARD(CPenregonStrongbullCard);
		DEFINE_CARD(CRocHunterCard);
		DEFINE_CARD(CSardianCliffstomperCard);
		DEFINE_CARD(CTomakulScrapsmithCard);
		DEFINE_CARD(CTyrantofKherRidgesCard);
		DEFINE_CARD(CAshnodFleshMechanistCard);
		DEFINE_CARD(CBattlefieldButcherCard);
		DEFINE_CARD(CCarrionLocustCard);
		DEFINE_CARD(CDisciplesofGixCard);
		DEFINE_CARD(CGixianInfiltratorCard);
		DEFINE_CARD(CGixianPuppeteerCard);
		DEFINE_CARD(CGixianSkullflayerCard);
		DEFINE_CARD(CGixYawgmothPraetorCard);
		DEFINE_CARD(CGnawingVerminCard);
		DEFINE_CARD(CGurglingAnointerCard);
		DEFINE_CARD(CKillZoneAcrobatCard);
		DEFINE_CARD(CMiserysShadowCard);
		DEFINE_CARD(CRavenousGigamoleCard);
		DEFINE_CARD(CThraxodemonCard);
		DEFINE_CARD(CTrenchStalkerCard);
		DEFINE_CARD(CAirMarshalCard);
		DEFINE_CARD(CDrafnaFounderofLatNamCard);
		DEFINE_CARD(CFallajiArchaeologistCard);
		DEFINE_CARD(CGeologyEnthusiastCard);
		DEFINE_CARD(CHurkylMasterWizardCard);
		DEFINE_CARD(CKeeperoftheCadenceCard);
		DEFINE_CARD(CKoilosRocCard);
		DEFINE_CARD(CLatNamAdeptCard);
		DEFINE_CARD(CRetrievalAgentCard);
		DEFINE_CARD(CSkystrikeOfficerCard);
		DEFINE_CARD(CThirdPathSavantCard);
		DEFINE_CARD(CThopterMechanicCard);
		DEFINE_CARD(CUrzaPowerstoneProdigyCard);
		DEFINE_CARD(CWingCommandoCard);
		DEFINE_CARD(CZephyrSentinelCard);
		DEFINE_CARD(CArbalestEngineersCard);
		DEFINE_CARD(CArgivianAvengerCard);
		DEFINE_CARD(CArtificersDragonCard);
		DEFINE_CARD(CAshnodsHarvesterCard);
		DEFINE_CARD(CAutonomousAssemblerCard);
		DEFINE_CARD(CBatteryBearerCard);
		DEFINE_CARD(CBladecoilSerpentCard);
		DEFINE_CARD(CBlitzAutomatonCard);
		DEFINE_CARD(CBoulderbranchGolemCard);
		DEFINE_CARD(CCityscapeLevelerCard);
		DEFINE_CARD(CClayChampionCard);
		DEFINE_CARD(CClayRevenantCard);
		DEFINE_CARD(CCoastalBulwarkCard);
		DEFINE_CARD(CCombatCourierCard);
		DEFINE_CARD(CCombatThresherCard);
		DEFINE_CARD(CCradleClearcutterCard);
		DEFINE_CARD(CDeathbloomRitualistCard);
		DEFINE_CARD(CDepthChargeColossusCard);
		DEFINE_CARD(CEvangelofSynthesisCard);
		DEFINE_CARD(CFallajiDragonEngineCard);
		DEFINE_CARD(CFallajiVanguardCard);
		DEFINE_CARD(CGoringWarplowCard);
		DEFINE_CARD(CHajarLoyalBodyguardCard);
		DEFINE_CARD(CHarbinVanguardAviatorCard);
		DEFINE_CARD(CHaywireMiteCard);
		DEFINE_CARD(CHeavyweightDemolisherCard);
		DEFINE_CARD(CHerooftheDunesCard);
		DEFINE_CARD(CIronCrawCrusherCard);
		DEFINE_CARD(CJunkyardGeniusCard);
		DEFINE_CARD(CLiberatorUrzasBattlethopterCard);
		DEFINE_CARD(CMineWorkerCard);
		DEFINE_CARD(CMishraClaimedbyGixCard);
		DEFINE_CARD(CMishraLosttoPhyrexiaCard);
		DEFINE_CARD(CMishrasJuggernautCard);
		DEFINE_CARD(CPerennialBehemothCard);
		DEFINE_CARD(CPhyrexianDragonEngineCard);
		DEFINE_CARD(CPhyrexianFleshgorgerCard);
		DEFINE_CARD(CPlatoonDispenserCard);
		DEFINE_CARD(CPowerPlantWorkerCard);
		DEFINE_CARD(CQueenKaylabinKroogCard);
		DEFINE_CARD(CRazorlashTransmograntCard);
		DEFINE_CARD(CReconstructedThopterCard);
		DEFINE_CARD(CRootwireAmalgamCard);
		DEFINE_CARD(CRustGoliathCard);
		DEFINE_CARD(CSarinthGreatwurmCard);
		DEFINE_CARD(CScrapworkCohortCard);
		DEFINE_CARD(CScrapworkMuttCard);
		DEFINE_CARD(CScrapworkRagerCard);
		DEFINE_CARD(CSimianSimulacrumCard);
		DEFINE_CARD(CSkitterbeamBattalionCard);
		DEFINE_CARD(CSkyfisherSpiderCard);
		DEFINE_CARD(CSpectrumSentinelCard);
		DEFINE_CARD(CSpotterThopterCard);
		DEFINE_CARD(CSteelExemplarCard);
		DEFINE_CARD(CSteelSeraphCard);
		DEFINE_CARD(CStoneRetrievalUnitCard);
		DEFINE_CARD(CSuChiCaveGuardCard);
		DEFINE_CARD(CSurgeEngineCard);
		DEFINE_CARD(CSwiftgearDrakeCard);
		DEFINE_CARD(CTerisianMindbreakerCard);
		DEFINE_CARD(CTerrorBallistaCard);
		DEFINE_CARD(CThirdPathIconoclastCard);
		DEFINE_CARD(CThranSpiderCard);
		DEFINE_CARD(CTocasiaDigSiteMentorCard);
		DEFINE_CARD(CTocasiasOnuletCard);
		DEFINE_CARD(CTowerWorkerCard);
		DEFINE_CARD(CUrzaLordProtectorCard);
		DEFINE_CARD(CUrzaPrinceofKroogCard);
		DEFINE_CARD(CWoodcallerAutomatonCard);
		DEFINE_CARD(CYotianDissidentCard);
		DEFINE_CARD(CYotianFrontlinerCard);
		DEFINE_CARD(CYotianTacticianCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
// Lands of The Brothers' War

#define BEAR_A_TOKEN_NAME_BRO			_T("Bear (A)")
#define BEAR_A_TOKEN_ID_BRO				2830
#define ASSEMBLY_WORKER_AA_NAME_BRO		_T("Assembly-Worker (AA)")
#define ASSEMBLY_WORKER_AA_ID_BRO		64013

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

//____________________________________________________________________________
//
CArgothSanctumofNatureCard::CArgothSanctumofNatureCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Argoth, Sanctum of Nature"), nID)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CArgothSanctumofNatureCard::OnZoneChanged))
{
	// This land enters tapped unless you control a legendary green creature. (as Clifftop Retreat in Innistrad)
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// {T}: Add {G}.
	AddTapManaAbility(this, GREEN_MANA_TEXT);

	// {2}{G}{G}, {T}: Create a 2/2 green Bear creature token, then mill three cards. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Create a 2/2 green Bear creature token, then mill three cards. Activates"));
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CArgothSanctumofNatureCard::BeforeBear));
	AddAbility(cpAbility.GetPointer());

	// (Melds with Titania, Voice of Gaea: the meld is done by Titania)
}

void CArgothSanctumofNatureCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pCard != this)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield)
		return;

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CardType cardType = creatures.GetAt(i)->GetCardType();
		if ((cardType & CardType::Legendary).Any() && (cardType & CardType::Green).Any())
			return;
	}
	GetOrientation()->Tap();
}

bool CArgothSanctumofNatureCard::BeforeBear(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), BEAR_A_TOKEN_NAME_BRO, BEAR_A_TOKEN_ID_BRO, 1);
	Mill(pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CDemolitionFieldCard::CDemolitionFieldCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Demolition Field"), nID)
{
	// {T}: Add {C}.
	AddTapManaAbility(this, _T("1"));

	// {2}, {T}, Sacrifice this land: Destroy target nonbasic land an opponent controls. That land's controller may search their
	// library for a basic land card, put it onto the battlefield, then shuffle. You may search your library for a basic land card,
	// put it onto the battlefield, then shuffle.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"),
			new AndCardComparer(new CardTypeComparer(CardType::_Land, false),
				new NegateCardComparer(new CardTypeComparer(CardType::BasicLand, false))), FALSE));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetIncludeNonControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDemolitionFieldCard::BeforeDestroy));
	AddAbility(cpAbility.GetPointer());
}

bool CDemolitionFieldCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pLand = GetFirstCardTarget(pAction);
	if (!pLand || pLand->GetZoneId() != ZoneId::Battlefield)
		return false;

	CPlayer* pController = pAction->GetController();
	CPlayer* pLandController = pLand->GetController();
	DestroyPermanent(pLand, pController);
	SearchToBattlefield(GetGame(), pLandController, 1, CCardFilter::GetFilter(_T("basic lands")), FALSE);
	SearchToBattlefield(GetGame(), pController, 1, CCardFilter::GetFilter(_T("basic lands")), FALSE);
	return false;
}

//____________________________________________________________________________
//
CFortifiedBeachheadCard::CFortifiedBeachheadCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Fortified Beachhead"), nID)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CFortifiedBeachheadCard::OnZoneChanged))
{
	// As this land enters, you may reveal a Soldier card from your hand. This land enters tapped unless you revealed a Soldier card
	// this way or you control a Soldier. (as Clifftop Retreat; partial: a Soldier card in your hand is revealed automatically)
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// {T}: Add {W} or {U}.
	AddTapManaAbility(this, WHITE_MANA_TEXT);
	AddTapManaAbility(this, BLUE_MANA_TEXT);

	// {5}, {T}: Soldiers you control get +1/+1 until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("5")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Soldiers you control get +1/+1 until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFortifiedBeachheadCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

void CFortifiedBeachheadCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pCard != this)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield)
		return;

	CreatureTypeComparer soldier(CREATURE_TYPE(Soldier), false);
	ZoneId zones[] = { ZoneId::Battlefield, ZoneId::Hand };
	for (int z = 0; z < 2; ++z)
	{
		CZone* pZone = GetController()->GetZoneById(zones[z]);
		for (int i = 0; i < pZone->GetSize(); ++i)
			if (pZone->GetAt(i) != this && soldier(pZone->GetAt(i)))
				return;
	}
	GetOrientation()->Tap();
}

bool CFortifiedBeachheadCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer soldiers;
	GetCreaturesOfType(GetGame(), pAction->GetController(), CREATURE_TYPE(Soldier), soldiers);
	for (int i = 0; i < soldiers.GetSize(); ++i)
		PumpCreature(soldiers.GetAt(i), 1, 1);
	return true;
}

//____________________________________________________________________________
//
CHallofTagsinCard::CHallofTagsinCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Hall of Tagsin"), nID)
{
	// {T}: Add {C}.
	AddTapManaAbility(this, _T("1"));

	// {1}, {T}: Add one mana of any color.
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T("1"), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}

	// {4}, {T}: Create a tapped Powerstone token.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Create a tapped Powerstone token. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHallofTagsinCard::BeforePowerstone));
	AddAbility(cpAbility.GetPointer());
}

bool CHallofTagsinCard::BeforePowerstone(CAbilityAction* pAction)
{
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CMishrasFoundryCard::CMishrasFoundryCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Mishra's Foundry"), nID)
{
	// {T}: Add {C}.
	AddTapManaAbility(this, _T("1"));

	// {2}: This land becomes a 2/2 Assembly-Worker artifact creature until end of turn. It's still a land. (as Mishra's Factory)
	{
		counted_ptr<CIsAlsoAAbility> cpAbility(
			::CreateObject<CIsAlsoAAbility>(this, _T("2"), ASSEMBLY_WORKER_AA_NAME_BRO, ASSEMBLY_WORKER_AA_ID_BRO));
		AddAbility(cpAbility.GetPointer());
	}

	// {1}, {T}: Target attacking Assembly-Worker gets +2/+2 until end of turn.
	{
		counted_ptr<CActivatedAbility<CTargetChgPwrTghAttrSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetChgPwrTghAttrSpell>>(this,
				_T("1"),
				Power(+2), Life(+2),
				CreatureKeyword::Null, CreatureKeyword::Null,
				TRUE, PreventableType::NotPreventable,
				new CreatureTypeComparer(CREATURE_TYPE(AssemblyWorker), false)));
		cpAbility->GetTargeting()->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTargeting()->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CTocasiasDigSiteCard::CTocasiasDigSiteCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Tocasia's Dig Site"), nID)
{
	// {T}: Add {C}.
	AddTapManaAbility(this, _T("1"));

	// {3}, {T}: Surveil 1.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Surveil 1. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTocasiasDigSiteCard::BeforeSurveil));
	AddAbility(cpAbility.GetPointer());
}

bool CTocasiasDigSiteCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
// Planeswalkers of The Brothers' War

#define SAHEELI_FILIGREE_MASTER_EMBLEM_NAME		_T("Saheeli, Filigree Master Emblem")
#define SAHEELI_FILIGREE_MASTER_EMBLEM_ID		61191
#define SPIRIT_AM_TOKEN_NAME_BRO				_T("Spirit (AM)")
#define SPIRIT_AM_TOKEN_ID_BRO					55255

CSaheeliFiligreeMasterCard::CSaheeliFiligreeMasterCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Saheeli, Filigree Master"), nID,
		_T("2") BLUE_MANA_TEXT RED_MANA_TEXT, PlaneswalkerType::Saheeli, 3)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSaheeliFiligreeMasterCard::OnSelected))
{
	// +1: Scry 1. You may tap an untapped artifact you control. If you do, draw a card.
	AddLoyaltyAbility(this, +1, _T("+1: Scry 1. You may tap an untapped artifact you control. If you do, draw a card."),
		&CSaheeliFiligreeMasterCard::BeforeScry);

	// -2: Create two 1/1 colorless Thopter artifact creature tokens with flying. They gain haste until end of turn.
	AddLoyaltyAbility(this, -2, _T("-2: Create two 1/1 colorless Thopter artifact creature tokens with flying. They gain haste until end of turn."),
		&CSaheeliFiligreeMasterCard::BeforeThopters);

	// -4: You get an emblem with "Artifact creatures you control get +1/+1" and "Artifact spells you cast cost {1} less to cast."
	AddEmblemLoyaltyAbility(this, -4, SAHEELI_FILIGREE_MASTER_EMBLEM_NAME, SAHEELI_FILIGREE_MASTER_EMBLEM_ID,
		_T("-4: You get an emblem with \"Artifact creatures you control get +1/+1\" and \"Artifact spells you cast cost {1} less to cast.\" Activates"));
}

bool CSaheeliFiligreeMasterCard::BeforeScry(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CScryModifier(GetGame(), 1, this).ApplyTo(pController);

	// (the artifact to tap is chosen with a selection)
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!pCard->GetCardType().IsArtifact() || pCard->GetOrientation()->IsTapped())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Tap %s and draw a card"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return true;
}

void CSaheeliFiligreeMasterCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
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
		DrawCards(GetGame(), pSelectionPlayer, 1);
	}
}

bool CSaheeliFiligreeMasterCard::BeforeThopters(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), THOPTER_D_TOKEN_NAME, THOPTER_D_TOKEN_ID, 2, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
	{
		CCreatureCard* pToken = dynamic_cast<CCreatureCard*>(tokens.GetAt(i));
		if (pToken && pToken->GetZoneId() == ZoneId::Battlefield)
			pToken->GetCreatureKeyword()->AddHaste(TRUE);
	}
	return true;
}

//____________________________________________________________________________
//
CTeferiTemporalPilgrimCard::CTeferiTemporalPilgrimCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Teferi, Temporal Pilgrim"), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, PlaneswalkerType::Teferi, 4)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTeferiTemporalPilgrimCard::OnSelected))
{
	// Whenever you draw a card, put a loyalty counter on Teferi.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTeferiTemporalPilgrimCard::BeforeLoyalty));
		AddAbility(cpAbility.GetPointer());
	}

	// 0: Draw a card.
	AddLoyaltyAbility(this, 0, _T("0: Draw a card."), &CTeferiTemporalPilgrimCard::BeforeDraw);

	// -2: Create a 2/2 blue Spirit creature token with vigilance and "Whenever you draw a card, put a +1/+1 counter on this token."
	AddLoyaltyAbility(this, -2,
		_T("-2: Create a 2/2 blue Spirit creature token with vigilance and \"Whenever you draw a card, put a +1/+1 counter on this token.\""),
		&CTeferiTemporalPilgrimCard::BeforeSpirit);

	// -12: Target opponent chooses a permanent they control and returns it to its owner's hand. Then they shuffle each nonland
	// permanent they control into its owner's library.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), FALSE_CARD_COMPARER, TRUE));
		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), -12);
		cpAbility->GetTargeting()->SetIncludeOpponentPlayersOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetAbilityText(_T("-12: Target opponent returns a permanent to its owner's hand and shuffles each nonland permanent they control into its owner's library."));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTeferiTemporalPilgrimCard::BeforeUltimate));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CTeferiTemporalPilgrimCard::BeforeLoyalty(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		CCardCounterModifier(LOYALTY_COUNTER, +1).ApplyTo(this);
	return true;
}

bool CTeferiTemporalPilgrimCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CTeferiTemporalPilgrimCard::BeforeSpirit(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SPIRIT_AM_TOKEN_NAME_BRO, SPIRIT_AM_TOKEN_ID_BRO, 1);
	return true;
}

bool CTeferiTemporalPilgrimCard::BeforeUltimate(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (!pOpponent)
		return false;

	// The opponent chooses a permanent they control (the rest of the effect is done after the choice)
	CZone* pBattlefield = pOpponent->GetZoneById(ZoneId::Battlefield);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Return %s to its owner's hand"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.empty())
		return false;
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pOpponent);
	return false;
}

void CTeferiTemporalPilgrimCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}

	// Then they shuffle each nonland permanent they control into its owner's library
	CZone* pBattlefield = pSelectionPlayer->GetZoneById(ZoneId::Battlefield);
	CCountedCardContainer permanents;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (!pBattlefield->GetAt(i)->GetCardType().IsLand())
			permanents.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
	std::vector<CPlayer*> owners;
	for (int i = 0; i < permanents.GetSize(); ++i)
	{
		CCard* pCard = permanents.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		CPlayer* pOwner = pCard->GetOwner();
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		bool bKnown = false;
		for (size_t o = 0; o < owners.size(); ++o)
			if (owners[o] == pOwner)
				bKnown = true;
		if (!bKnown)
			owners.push_back(pOwner);
	}
	for (size_t o = 0; o < owners.size(); ++o)
		owners[o]->GetZoneById(ZoneId::Library)->Shuffle();
}

//____________________________________________________________________________
//
// Enchantments of The Brothers' War

CArmsRaceCard::CArmsRaceCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Arms Race"), CardType::GlobalEnchantment, nID,
		_T("3") RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CArmsRaceCard::OnSelected))
{
	// {3}{R}: You may put an artifact card from your hand onto the battlefield. That artifact gains haste. Sacrifice it at the
	// beginning of the next end step.
	AddSelfAbility(this, _T("3") RED_MANA_TEXT, _T("You may put an artifact card from your hand onto the battlefield. Activates"),
		&CArmsRaceCard::BeforePut);
}

bool CArmsRaceCard::BeforePut(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		if (!pCard->GetCardType().IsArtifact())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s onto the battlefield"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return true;
}

void CArmsRaceCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Hand)
			continue;
		CMoveCardModifier(ZoneId::Hand, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;

		// (haste for good, it's sacrificed at the next end step as the Elementals of M20)
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
		if (pCreature)
			pCreature->GetCreatureKeyword()->AddHaste(FALSE);
		CCountedCardContainer subjects;
		subjects.AddCard(pCard, CardPlacement::Top);
		CContainerEffectModifier(GetGame(), _T("End Step Sacrifice Effect"), 61058, &subjects).ApplyTo(pSelectionPlayer);
	}
}

//____________________________________________________________________________
//
CAudacityCard::CAudacityCard(CGame* pGame, UINT nID)
	: CSncAuraBase(pGame, _T("Audacity"), nID, GREEN_MANA_TEXT, 2, 0, CreatureKeyword::Trample)
{
	// When this Aura is put into a graveyard from the battlefield, draw a card.
	AddDiesTrigger(this, &CAudacityCard::BeforeDraw);
}

bool CAudacityCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBitterReunionCard::CBitterReunionCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Bitter Reunion"), CardType::GlobalEnchantment, nID,
		_T("1") RED_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, you may discard a card. If you do, draw two cards.
	AddEnterTrigger(this, &CBitterReunionCard::BeforeDraw, true);

	// {1}, Sacrifice this enchantment: Creatures you control gain haste until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Creatures you control gain haste until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBitterReunionCard::BeforeHaste));
	AddAbility(cpAbility.GetPointer());
}

bool CBitterReunionCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (pController->GetZoneById(ZoneId::Hand)->GetSize() == 0)
		return true;
	DiscardCards(GetGame(), pController, 1);
	DrawCards(GetGame(), pController, 2);
	return true;
}

bool CBitterReunionCard::BeforeHaste(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 0, 0, CreatureKeyword::Haste);
	return true;
}

//____________________________________________________________________________
//
CDraconicDestinyCard::CDraconicDestinyCard(CGame* pGame, UINT nID)
	: CSncAuraBase(pGame, _T("Draconic Destiny"), nID, _T("1") RED_MANA_TEXT RED_MANA_TEXT, 1, 1,
		CreatureKeyword::Flying | CreatureKeyword::Haste)
{
	// It's a Dragon in addition to its other types. (as the Angels of Avacyn Restored)
	m_pChgPwrTghAttrEnchant->AddCreatureModifier(new CCreatureTypeModifier(SingleCreatureType::Dragon));

	// Enchanted creature has "{1}: This creature gets +1/+0 until end of turn." (as Hard Cover in M20)
	m_pChgPwrTghAttrEnchant->GetCardKeywordMod().LinkCardModifier(
		new CCardAbilityModifier(CCardAbilityModifier::CreateAbilityCallback(this, &CDraconicDestinyCard::CreatePumpAbility)));

	// When enchanted creature dies, return this card to its owner's hand.
	AddEnchantedDiesTrigger(CAbility::ResolutionStartedCallback(this, &CDraconicDestinyCard::BeforeReturn));
}

counted_ptr<CAbility> CDraconicDestinyCard::CreatePumpAbility(CCard* pCard)
{
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(pCard, _T("1")));
	cpAbility->SetAbilityText(_T("This creature gets +1/+0 until end of turn (Draconic Destiny). Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDraconicDestinyCard::BeforePump));
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

bool CDraconicDestinyCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAbility()->GetCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 1, 0);
	return true;
}

bool CDraconicDestinyCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CIntheTrenchesCard::CIntheTrenchesCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("In the Trenches"), CardType::GlobalEnchantment, nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_bUsed(FALSE)
{
	// Creatures you control get +1/+1.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new AnyCreatureComparer, Power(+1), Life(+1)));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// {5}{W}: Exile target nonland permanent you don't control until this enchantment leaves the battlefield. Activate only as a
	// sorcery and only once.
	{
		counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("5") WHITE_MANA_TEXT,
				new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE));
		cpAbility->GetTargeting()->SetIncludeNonControllerCardsOnly();
		cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CIntheTrenchesCard::BeforeExile));
		AddPlayableIf(this, cpAbility.GetPointer(), &CIntheTrenchesCard::CanExile);
		AddAbility(cpAbility.GetPointer());
	}

	AddLeaveTrigger(this, &CIntheTrenchesCard::BeforeReturn);
}

BOOL CIntheTrenchesCard::CanExile(BOOL bIncludeTricks)
{
	return !m_bUsed;
}

bool CIntheTrenchesCard::BeforeExile(CAbilityAction* pAction)
{
	m_bUsed = TRUE;
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pCard, pAction->GetController());
	return false;
}

bool CIntheTrenchesCard::BeforeReturn(CAbilityAction* pAction)
{
	m_bUsed = FALSE;
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CMeticulousExcavationCard::CMeticulousExcavationCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Meticulous Excavation"), CardType::GlobalEnchantment, nID,
		WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// {2}{W}: Return target permanent you control to its owner's hand. If it has unearth, instead exile it, then return that card
	// to its owner's hand. Activate only during your turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") WHITE_MANA_TEXT, new TrueCardComparer, FALSE));
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMeticulousExcavationCard::BeforeReturn));
	AddPlayableIf(this, cpAbility.GetPointer(), &CMeticulousExcavationCard::IsYourTurn);
	AddAbility(cpAbility.GetPointer());
}

BOOL CMeticulousExcavationCard::IsYourTurn(BOOL bIncludeTricks)
{
	return GetGame()->GetActivePlayer() == GetController();
}

bool CMeticulousExcavationCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	CPlayer* pController = pAction->GetController();
	if (pCard->GetReplacementKeyword()->HasUnearth())
	{
		// (an unearthed permanent would be exiled anyway: exile it, then return it to the hand)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Exile)
			CMoveCardModifier(ZoneId::Exile, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	}
	else
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CMightstonesAnimationCard::CMightstonesAnimationCard(CGame* pGame, UINT nID)
	: CEnchantCard(pGame, _T("Mightstone's Animation"), CardType::EnchantPermanent, nID, _T("3") BLUE_MANA_TEXT,
		new CardTypeComparer(CardType::Artifact, false))
	, m_pAnimated(NULL)
{
	// Enchant artifact
	m_pEnchantSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);

	// When this Aura enters, draw a card. Enchanted artifact is a creature with base power and toughness 4/4 in addition to its
	// other types. (an IsAlsoA with base power and toughness 4/4, applied as the Aura enters and removed as it leaves, as the
	// Emergences of Kamigawa: Neon Dynasty; partial: an artifact creature gets base power and toughness 4/4 for good)
	AddEnterTrigger(this, &CMightstonesAnimationCard::BeforeAnimate);
	AddLeaveTrigger(this, &CMightstonesAnimationCard::BeforeRemove);
}

bool CMightstonesAnimationCard::BeforeAnimate(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);

	CCard* pArtifact = GetEnchantedOn();
	if (!pArtifact || pArtifact->GetZoneId() != ZoneId::Battlefield || GetZoneId() != ZoneId::Battlefield || m_apAnimate.get())
		return true;
	if (pArtifact->GetCardType().IsCreature())
	{
		SetBasePowerToughness(pArtifact, 4, 4, FALSE);
		return true;
	}
	if (pArtifact->GetIsAlsoA())
		return true;

	m_apAnimate.reset(new CCardIsAlsoAModifier(ANIMATED_ARTIFACT_B_TOKEN_NAME, ANIMATED_ARTIFACT_B_TOKEN_ID, pAction->GetController()));
	m_apAnimate->ApplyTo(pArtifact);
	m_pAnimated = pArtifact;
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pArtifact->GetIsAlsoA());
	if (pCreature)
	{
		pCreature->SetPrintedPower(Power(4));
		pCreature->SetPrintedToughness(Life(4));
	}
	return true;
}

bool CMightstonesAnimationCard::BeforeRemove(CAbilityAction* pAction)
{
	if (m_apAnimate.get() && m_pAnimated && m_pAnimated->GetZoneId() == ZoneId::Battlefield)
		m_apAnimate->RemoveFrom(m_pAnimated);
	m_apAnimate.reset();
	m_pAnimated = NULL;
	return true;
}

//____________________________________________________________________________
//
CMilitaryDisciplineCard::CMilitaryDisciplineCard(CGame* pGame, UINT nID)
	: CSncAuraBase(pGame, _T("Military Discipline"), nID, WHITE_MANA_TEXT, 1, 0, CreatureKeyword::Null)
{
	GetCardKeyword()->AddFlash(FALSE);

	// When this Aura enters, enchanted creature gains first strike until end of turn.
	AddEnterTrigger(this, &CMilitaryDisciplineCard::BeforeFirstStrike);
}

bool CMilitaryDisciplineCard::BeforeFirstStrike(CAbilityAction* pAction)
{
	CCard* pCreature = GetEnchantedOn();
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCreature, 0, 0, CreatureKeyword::FirstStrike);
	return true;
}

//____________________________________________________________________________
//
CMishrasDominationCard::CMishrasDominationCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Mishra's Domination"), nID, _T("1") RED_MANA_TEXT, Power(+0), Life(+0))
{
	// As long as you control enchanted creature, it gets +2/+2. Otherwise, it can't block.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new EnchantedByComparer(this), new BroSameControllerComparer(this)),
				Power(+2), Life(+2)));
		AddAbility(cpAbility.GetPointer());
	}
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new EnchantedByComparer(this), new NegateCardComparer(new BroSameControllerComparer(this))),
				Power(+0), Life(+0), CreatureKeyword::CantBlock));
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CPrisonSentenceCard::CPrisonSentenceCard(CGame* pGame, UINT nID)
	: CChgPwrTghAttrEnchantCard(pGame, _T("Prison Sentence"), nID,
		_T("2") WHITE_MANA_TEXT,
		Power(+0), Life(+0),
		CreatureKeyword::CantAttack | CreatureKeyword::CantBlock)
	, m_CardFilter(_T("enchanted by this"), _T("enchanted by this"), new EnchantedByComparer(this))
{
	m_pChgPwrTghAttrEnchant->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);

	// Enchanted creature can't attack or block, and its activated abilities can't be activated. (as Arrest in Mercadian Masques)
	CCantActivateAbilitiesModifier* pModifier = new CCantActivateAbilitiesModifier(GetGame(), &m_CardFilter);
	m_pChgPwrTghAttrEnchant->GetCreatureKeywordMod().LinkCardModifier(pModifier);

	// When this Aura enters, scry 2.
	AddEnterTrigger(this, &CPrisonSentenceCard::BeforeScry);
}

bool CPrisonSentenceCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CStaticNetCard::CStaticNetCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Static Net"), CardType::GlobalEnchantment, nID,
		_T("3") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, exile target nonland permanent an opponent controls until this enchantment leaves the
	// battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CStaticNetCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();
	AddLeaveTrigger(this, &CStaticNetCard::BeforeReturn);

	// When this enchantment enters, you gain 2 life and create a tapped Powerstone token.
	AddEnterTrigger(this, &CStaticNetCard::BeforeGain);
}

bool CStaticNetCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pCard, pAction->GetController());
	return false;
}

bool CStaticNetCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CStaticNetCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTakeFlightCard::CTakeFlightCard(CGame* pGame, UINT nID)
	: CSncAuraBase(pGame, _T("Take Flight"), nID, _T("3") BLUE_MANA_TEXT, 1, 0, CreatureKeyword::Flying)
{
	// Enchanted creature has "Whenever this creature attacks, draw a card." (the trigger is the Aura's, as Heart-Piercer Bow)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback,
						   &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTakeFlightCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTakeFlightCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CTakeFlightCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	return pCreature && static_cast<CCard*>(pCreature) == GetEnchantedOn();
}

bool CTakeFlightCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CThranVigilCard::CThranVigilCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Thran Vigil"), CardType::GlobalEnchantment, nID,
		_T("1") BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_nTurn(-1)
	, m_nStackSize(-1)
	, m_nTopActionID(-1)
	, m_nNode(-1)
{
	// Whenever one or more artifact and/or creature cards leave your graveyard during your turn, put a +1/+1 counter on target
	// creature you control. (the cards that leave together trigger it once, as Fuming Effigy)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Graveyard, ZoneId::_AllZones));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
		new CardTypeComparer(CardType::Artifact | CardType::Creature, false));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CThranVigilCard::SetLeaveContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThranVigilCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CThranVigilCard::SetLeaveContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (GetGame()->GetActivePlayer() != GetController())
		return false;
	return IsNewGraveyardLeave(GetGame(), m_nTurn, m_nStackSize, m_nTopActionID, m_nNode);
}

bool CThranVigilCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
CTocasiasWelcomeCard::CTocasiasWelcomeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Tocasia's Welcome"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_nTurn(-1)
{
	// Whenever one or more creatures you control with mana value 3 or less enter, draw a card. This ability triggers only once each
	// turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new ConvertedManaCostComparer<std::less_equal<int>>(3));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTocasiasWelcomeCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTocasiasWelcomeCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CTocasiasWelcomeCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (m_nTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CTocasiasWelcomeCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CWeakstonesSubjugationCard::CWeakstonesSubjugationCard(CGame* pGame, UINT nID)
	: CNeoAuraBase(pGame, _T("Weakstone's Subjugation"), nID, BLUE_MANA_TEXT, 0, 0, CreatureKeyword::Null, Characteristic::Negative)
	, m_pSubjugated(NULL)
{
	// Enchanted permanent doesn't untap during its controller's untap step. (a card keyword given as the Aura enters and removed as
	// it leaves, as Time of Ice in Dominaria)
	AddEnterTrigger(this, &CWeakstonesSubjugationCard::BeforeNoUntap);
	AddLeaveTrigger(this, &CWeakstonesSubjugationCard::BeforeRemove);

	// When this Aura enters, you may pay {3}. If you do, tap enchanted permanent.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("3"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWeakstonesSubjugationCard::BeforeTap));
	AddAbility(cpAbility.GetPointer());
}

bool CWeakstonesSubjugationCard::BeforeNoUntap(CAbilityAction* pAction)
{
	CCard* pCard = GetEnchantedOn();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield || GetZoneId() != ZoneId::Battlefield || m_pSubjugated)
		return true;
	CCardKeywordModifier(CardKeyword::NoUntapInUntapPhase, TRUE, FALSE).ApplyTo(pCard);
	m_pSubjugated = pCard;
	return true;
}

bool CWeakstonesSubjugationCard::BeforeTap(CAbilityAction* pAction)
{
	CCard* pCard = GetEnchantedOn();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && !pCard->GetOrientation()->IsTapped())
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	return true;
}

bool CWeakstonesSubjugationCard::BeforeRemove(CAbilityAction* pAction)
{
	if (m_pSubjugated && m_pSubjugated->GetZoneId() == ZoneId::Battlefield)
		CCardKeywordModifier(CardKeyword::NoUntapInUntapPhase, TRUE, FALSE).RemoveFrom(m_pSubjugated);
	m_pSubjugated = NULL;
	return true;
}

//____________________________________________________________________________
//
// Artifacts of The Brothers' War

#define GOLEM_G_TOKEN_NAME_BRO			_T("Golem (G)")
#define GOLEM_G_TOKEN_ID_BRO			55256
#define ZOMBIE_Z_TOKEN_NAME_BRO			_T("Zombie (Z)")
#define ZOMBIE_Z_TOKEN_ID_BRO			55257
#define CONSTRUCT_AG_NAME_BRO			_T("Construct (AG)")
#define CONSTRUCT_AG_ID_BRO				64205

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

//____________________________________________________________________________
//
CAeronautsWingsCard::CAeronautsWingsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Aeronaut's Wings"), CardType::Artifact | CardType::Equipment, nID,
		_T("2"), AbilityType::Artifact)
{
	// Equipped creature gets +1/+0 and has flying. Equip {2}
	AddSimpleEquip(this, _T("2"), 1, 0, CreatureKeyword::Flying);
}

//____________________________________________________________________________
//
CDredgingClawCard::CDredgingClawCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Dredging Claw"), CardType::Artifact | CardType::Equipment, nID,
		_T("2"), AbilityType::Artifact)
{
	// Equipped creature gets +1/+0 and has menace. Equip {1}{B}
	AddSimpleEquip(this, _T("1") BLACK_MANA_TEXT, 1, 0, CreatureKeyword::CantBeBlockedBy1);

	// Whenever a creature enters from your graveyard, you may attach this Equipment to it. (the creature in nValue1)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Graveyard, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CDredgingClawCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDredgingClawCard::BeforeAttach));
	AddAbility(cpAbility.GetPointer());
}

bool CDredgingClawCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	triggerContext.nValue1 = (DWORD)pCard;
	return pCard != NULL;
}

bool CDredgingClawCard::BeforeAttach(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)(DWORD)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && GetZoneId() == ZoneId::Battlefield)
		AttachEquipment(this, pCard);
	return true;
}

//____________________________________________________________________________
//
CEnergyRefractorCard::CEnergyRefractorCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Energy Refractor"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
{
	// When this artifact enters, draw a card.
	AddEnterTrigger(this, &CEnergyRefractorCard::BeforeDraw);

	// {2}: Add one mana of any color.
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T("2"), AbilityType::Activated, mana[i]));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CEnergyRefractorCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CGoblinFirebombCard::CGoblinFirebombCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Goblin Firebomb"), CardType::Artifact, nID,
		_T("1"), AbilityType::Artifact)
{
	GetCardKeyword()->AddFlash(FALSE);

	// {7}, {T}, Sacrifice this artifact: Destroy target permanent.
	counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(this, _T("7"),
			new TrueCardComparer, ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CLevitatingStatueCard::CLevitatingStatueCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Levitating Statue"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
{
	// Flying (the creature it becomes has it)

	// Whenever you cast a noncreature spell, put a +1/+1 counter on this artifact.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("non-creatures")));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLevitatingStatueCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());

	// {2}: This artifact becomes a 1/1 Construct artifact creature until end of turn. (as Mishra's Factory; partial: the +1/+1
	// counters stay on the artifact card)
	counted_ptr<CIsAlsoAAbility> cpAnimate(
		::CreateObject<CIsAlsoAAbility>(this, _T("2"), CONSTRUCT_AG_NAME_BRO, CONSTRUCT_AG_ID_BRO));
	AddAbility(cpAnimate.GetPointer());
}

bool CLevitatingStatueCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CMaskoftheJadecrafterCard::CMaskoftheJadecrafterCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Mask of the Jadecrafter"), CardType::Artifact, nID,
		_T("2"), AbilityType::Artifact)
	, m_Unearth(this)
{
	// {X}, {T}, Sacrifice this artifact: Create an X/X colorless Golem artifact creature token. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Create an X/X colorless Golem artifact creature token. Activates"));
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMaskoftheJadecrafterCard::BeforeGolem));
	AddAbility(cpAbility.GetPointer());

	// Unearth {2}{G}
	m_Unearth.AddUnearth(_T("2") GREEN_MANA_TEXT);
}

bool CMaskoftheJadecrafterCard::BeforeGolem(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), GOLEM_G_TOKEN_NAME_BRO, GOLEM_G_TOKEN_ID_BRO, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		SetBasePowerToughness(tokens.GetAt(i), nX, nX, FALSE);
	return true;
}

//____________________________________________________________________________
//
CPortaltoPhyrexiaCard::CPortaltoPhyrexiaCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Portal to Phyrexia"), CardType::Artifact, nID,
		_T("9"), AbilityType::Artifact)
{
	// When this artifact enters, each opponent sacrifices three creatures of their choice.
	AddEnterTrigger(this, &CPortaltoPhyrexiaCard::BeforeSacrifice);

	// At the beginning of your upkeep, put target creature card from a graveyard onto the battlefield under your control. It's a
	// Phyrexian in addition to its other types.
	CTargeting* pTargeting = AddStepTargetTrigger<CPortaltoPhyrexiaCard>(this, NodeId::UpkeepStep, NULL,
		&CPortaltoPhyrexiaCard::BeforeReanimate, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
}

bool CPortaltoPhyrexiaCard::BeforeSacrifice(CAbilityAction* pAction)
{
	std::vector<CPlayer*> opponents;
	GetOpponents(GetGame(), pAction->GetController(), opponents);
	for (size_t i = 0; i < opponents.size(); ++i)
		ChooseAndMove(GetGame(), opponents[i], ZoneId::Battlefield, 3, 3, CCardFilter::GetFilter(_T("creatures")),
			ZoneId::Graveyard, MoveType::Sacrifice);
	return true;
}

bool CPortaltoPhyrexiaCard::BeforeReanimate(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	// (under your control, as Zareth San in Zendikar Rising)
	CPlayer* pController = pAction->GetController();
	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, FALSE, MoveType::Others, pController);
	pModifier.SetToPlayer(pController);
	pModifier.ApplyTo(pCard);

	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield && !CreatureTypeComparer(CREATURE_TYPE(Phyrexian), false)(pCreature))
		CCreatureTypeModifier(SingleCreatureType::Phyrexian).ApplyTo(pCreature);
	return false;
}

//____________________________________________________________________________
//
CSlagstoneRefineryCard::CSlagstoneRefineryCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Slagstone Refinery"), CardType::Artifact, nID,
		_T("4"), AbilityType::Artifact)
{
	// Whenever this artifact or another nontoken artifact you control is put into a graveyard from the battlefield or is put into
	// exile from the battlefield, create a tapped Powerstone token.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	ZoneId to[] = { ZoneId::Graveyard, ZoneId::Exile };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, to[i]));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddNegateComparer(new CardTypeComparer(CardType::Token, false));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSlagstoneRefineryCard::BeforePowerstone));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSlagstoneRefineryCard::BeforePowerstone(CAbilityAction* pAction)
{
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSupplyDropCard::CSupplyDropCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Supply Drop"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
{
	GetCardKeyword()->AddFlash(FALSE);

	// When this artifact enters, target creature you control gets +2/+2 until end of turn.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSupplyDropCard::BeforePump, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	// {4}, {T}, Sacrifice this artifact: Draw a card.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("4"), 1));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	AddAbility(cpAbility.GetPointer());
}

bool CSupplyDropCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 2, 2);
	return false;
}

//____________________________________________________________________________
//
CSymmetryMatrixCard::CSymmetryMatrixCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Symmetry Matrix"), CardType::Artifact, nID,
		_T("4"), AbilityType::Artifact)
{
	// Whenever a creature you control with power equal to its toughness enters, you may pay {1}. If you do, draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(_T("1"));
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSymmetryMatrixCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSymmetryMatrixCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CSymmetryMatrixCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	return pCreature && GET_INTEGER(pCreature->GetPower()) == GET_INTEGER(pCreature->GetToughness());
}

bool CSymmetryMatrixCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTheMightstoneandWeakstoneCard::CTheMightstoneandWeakstoneCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Mightstone and Weakstone"), CardType::_LegendaryArtifact | CardType::Powerstone, nID,
		_T("5"), AbilityType::Artifact)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTheMightstoneandWeakstoneCard::OnSelected))
{
	// When The Mightstone and Weakstone enters, choose one - Draw two cards; or target creature gets -5/-5 until end of turn. (the
	// mode is chosen at resolution, and the creature of the second mode is chosen then too: partial, it isn't a target)
	AddEnterTrigger(this, &CTheMightstoneandWeakstoneCard::BeforeChoose);

	// {T}: Add {C}{C}. This mana can't be spent to cast nonartifact spells. (partial: the mana has no restriction)
	AddTapManaAbility(this, _T("2"));

	// (Melds with Urza, Lord Protector.) Not implemented: Urza and this artifact don't meld (decision of the user)
}

bool CTheMightstoneandWeakstoneCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.strText = _T("Draw two cards");
	entries.push_back(entry);
	entry.dwContext = 2;
	entry.strText = _T("A creature gets -5/-5 until end of turn");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController(), 0);
	return true;
}

void CTheMightstoneandWeakstoneCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (dwContext1 == 1)
		{
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard->GetZoneId() == ZoneId::Battlefield)
				PumpCreature(pCard, -5, -5);
			continue;
		}

		if (it->dwContext == 1)
			DrawCards(GetGame(), pSelectionPlayer, 2);
		else
		{
			CCountedCardContainer creatures;
			for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
				GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
			std::vector<SelectionEntry> entries;
			for (int i = 0; i < creatures.GetSize(); ++i)
			{
				CCard* pCard = creatures.GetAt(i);
				SelectionEntry entry;
				entry.dwContext = (DWORD)pCard;
				entry.cpAssociatedCard = pCard;
				entry.strText.Format(_T("%s gets -5/-5"), pCard->GetCardName(TRUE));
				entries.push_back(entry);
			}
			if (!entries.empty())
				m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pSelectionPlayer, 1);
		}
	}
}

//____________________________________________________________________________
//
CTransmograntAltarCard::CTransmograntAltarCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Transmogrant Altar"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
{
	// {B}, {T}, Sacrifice a creature: Add {C}{C}{C}.
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, BLACK_MANA_TEXT, AbilityType::Activated, _T("3")));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}, {T}, Sacrifice a creature: Create a 3/3 colorless Zombie artifact creature token. Activate only as a sorcery.
	{
		counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this, _T("2"), ZOMBIE_Z_TOKEN_NAME_BRO, ZOMBIE_Z_TOKEN_ID_BRO, 1));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CTransmograntsCrownCard::CTransmograntsCrownCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Transmogrant's Crown"), CardType::Artifact | CardType::Equipment, nID,
		_T("2"), AbilityType::Artifact)
	, m_pEquipped(NULL)
{
	// Equipped creature gets +2/+0. Equip {2} or {B}
	CEquipAbility* pEquip = AddSimpleEquip(this, _T("2"), 2, 0, CreatureKeyword::Null);
	pEquip->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTransmograntsCrownCard::BeforeEquip));
	pEquip = AddSimpleEquip(this, BLACK_MANA_TEXT, 2, 0, CreatureKeyword::Null);
	pEquip->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTransmograntsCrownCard::BeforeEquip));

	// Whenever equipped creature dies, draw a card. (as Eater of Virtue in Kamigawa: Neon Dynasty)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTransmograntsCrownCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTransmograntsCrownCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CTransmograntsCrownCard::BeforeEquip(CAbilityAction* pAction)
{
	m_pEquipped = pAction->GetAssociatedCard();
	return true;
}

bool CTransmograntsCrownCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && (pCard == GetEquippedOn() || pCard == m_pEquipped);
}

bool CTransmograntsCrownCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CUrzasSylexCard::CUrzasSylexCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Urza's Sylex"), CardType::_LegendaryArtifact, nID,
		_T("3"), AbilityType::Artifact)
	, m_pActivator(NULL)
	, m_PlaneswalkerFilter(_T("a planeswalker card"), _T("planeswalker cards"), new CardTypeComparer(CardType::Planeswalker, false))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CUrzasSylexCard::OnSelected))
{
	// {2}{W}{W}, {T}, Exile Urza's Sylex: Each player chooses six lands they control. Destroy all other permanents. Activate only
	// as a sorcery.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT));
		cpAbility->AddTapCost();
		cpAbility->AddExileCost();
		cpAbility->SetAbilityText(_T("Each player chooses six lands they control. Destroy all other permanents. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUrzasSylexCard::BeforeWipe));
		AddAbility(cpAbility.GetPointer());
	}

	// When Urza's Sylex is put into exile from the battlefield, you may pay {2}. If you do, search your library for a planeswalker
	// card, reveal it, put it into your hand, then shuffle.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Exile);
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetResolutionCost(_T("2"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUrzasSylexCard::BeforeSearch));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CUrzasSylexCard::BeforeWipe(CAbilityAction* pAction)
{
	// (each player chooses in turn; the permanents are destroyed after the last choice)
	m_Kept.clear();
	m_pActivator = pAction->GetController();
	RequestLands(0);
	return true;
}

void CUrzasSylexCard::RequestLands(int nPlayer)
{
	for (; nPlayer < GetGame()->GetPlayerCount(); ++nPlayer)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(nPlayer);
		CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
		std::vector<SelectionEntry> entries;
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (!pCard->GetCardType().IsLand())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Keep %s"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
		if (entries.size() <= 6)
		{
			// All of them are kept
			for (size_t i = 0; i < entries.size(); ++i)
				m_Kept.push_back((CCard*)entries[i].dwContext);
			continue;
		}
		m_Selection.AddSelectionRequest(entries, 6, 6, this, pPlayer, (DWORD)nPlayer);
		return;
	}
	DestroyTheRest();
}

void CUrzasSylexCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			m_Kept.push_back((CCard*)it->dwContext);
	RequestLands((int)dwContext1 + 1);
}

void CUrzasSylexCard::DestroyTheRest()
{
	CCountedCardContainer permanents;
	GetAllPermanents(GetGame(), TrueCardComparer(), permanents);
	for (int i = 0; i < permanents.GetSize(); ++i)
	{
		CCard* pCard = permanents.GetAt(i);
		bool bKept = false;
		for (size_t k = 0; k < m_Kept.size(); ++k)
			if (m_Kept[k] == pCard)
				bKept = true;
		if (!bKept && pCard->GetZoneId() == ZoneId::Battlefield)
			DestroyPermanent(pCard, m_pActivator);
	}
	m_Kept.clear();
}

bool CUrzasSylexCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_PlaneswalkerFilter);
	return true;
}

//____________________________________________________________________________
//
CVeteransPowerbladeCard::CVeteransPowerbladeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Veteran's Powerblade"), CardType::Artifact | CardType::Equipment, nID,
		_T("3"), AbilityType::Artifact)
{
	// Equipped creature gets +2/+0. Equip Soldier {W} (the third parameter of CEquipAbility, as "Equip legendary creature")
	{
		counted_ptr<CEquipAbility> cpAbility(
			::CreateObject<CEquipAbility>(this, WHITE_MANA_TEXT, new CreatureTypeComparer(CREATURE_TYPE(Soldier), false)));
		AddEquipBonus(cpAbility.GetPointer(), this, 2, 0, CreatureKeyword::Null);
		AddAbility(cpAbility.GetPointer());
	}

	// Equip {2}
	AddSimpleEquip(this, _T("2"), 2, 0, CreatureKeyword::Null);
}

//____________________________________________________________________________
//
// Sorceries of The Brothers' War

#define FOREST_DRYAD_A_TOKEN_NAME_BRO	_T("Forest Dryad (A)")
#define FOREST_DRYAD_A_TOKEN_ID_BRO		55258
#define SOLDIER_AC_TOKEN_NAME_BRO		_T("Soldier (AC)")
#define SOLDIER_AC_TOKEN_ID_BRO			55259
#define CONSTRUCT_H_TOKEN_NAME_BRO		_T("Construct (H)")
#define CONSTRUCT_H_TOKEN_ID_BRO		55260

// An artifact or creature
static CardComparer* NewArtifactOrCreatureComparer()
{
	return new CardTypeComparer(CardType::Artifact | CardType::Creature, false);
}

//____________________________________________________________________________
//
CAwakentheWoodsCard::CAwakentheWoodsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Awaken the Woods"), CardType::Sorcery, nID)
{
	// Create X 1/1 green Forest Dryad land creature tokens.
	CGenericSpell* pSpell = AddSorcery(this, GREEN_MANA_TEXT GREEN_MANA_TEXT, &CAwakentheWoodsCard::BeforeTokens);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
}

bool CAwakentheWoodsCard::BeforeTokens(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), FOREST_DRYAD_A_TOKEN_NAME_BRO, FOREST_DRYAD_A_TOKEN_ID_BRO, GetX(pAction));
	return true;
}

//____________________________________________________________________________
//
CBrotherhoodsEndCard::CBrotherhoodsEndCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Brotherhood's End"), CardType::Sorcery, nID)
{
	// Choose one - Brotherhood's End deals 3 damage to each creature and each planeswalker; or destroy all artifacts with mana
	// value 3 or less. (one spell for each mode)
	CGenericSpell* pSpell = AddSorcery(this, _T("1") RED_MANA_TEXT RED_MANA_TEXT, &CBrotherhoodsEndCard::BeforeDamage);
	pSpell->SetAbilityText(_T("3 damage to each creature and each planeswalker. Casts"));
	pSpell = AddSorcery(this, _T("1") RED_MANA_TEXT RED_MANA_TEXT, &CBrotherhoodsEndCard::BeforeDestroy);
	pSpell->SetAbilityText(_T("Destroy all artifacts with mana value 3 or less. Casts"));
	pSpell->SetMainSpell(FALSE);
}

bool CBrotherhoodsEndCard::BeforeDamage(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCreaturesAndPlaneswalkers(GetGame(), cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		DealDamageToCreatureOrPlaneswalker(this, cards.GetAt(i), 3);
	return true;
}

bool CBrotherhoodsEndCard::BeforeDestroy(CAbilityAction* pAction)
{
	DestroyAll(GetGame(), AndCardComparer(new CardTypeComparer(CardType::Artifact, false),
		new ConvertedManaCostComparer<std::less_equal<int> >(3)));
	return true;
}

//____________________________________________________________________________
//
CBushwhackCard::CBushwhackCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Bushwhack"), CardType::Sorcery, nID)
{
	// Choose one - Search your library for a basic land card, reveal it, put it into your hand, then shuffle; or target creature you
	// control fights target creature you don't control. (one spell for each mode)
	CGenericSpell* pSearch = AddSorcery(this, GREEN_MANA_TEXT, &CBushwhackCard::BeforeSearch);
	pSearch->SetAbilityText(_T("Search your library for a basic land card. Casts"));

	counted_ptr<CDoubleTargetSpell> cpSpell(::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery, GREEN_MANA_TEXT,
		new AnyCreatureComparer, FALSE, new AnyCreatureComparer, FALSE, _T("Target creature you control fights target creature you don't control. Casts")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetMainSpell(FALSE);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBushwhackCard::BeforeFight));
	AddSpell(cpSpell.GetPointer());
}

bool CBushwhackCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")));
	return true;
}

bool CBushwhackCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	if (pCard1 && pCard2 && pCard1->GetZoneId() == ZoneId::Battlefield && pCard2->GetZoneId() == ZoneId::Battlefield)
		Fight(pCard1, pCard2);
	return false;
}

//____________________________________________________________________________
//
CDreamsofSteelandOilCard::CDreamsofSteelandOilCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Dreams of Steel and Oil"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CDreamsofSteelandOilCard::OnSelected))
{
	// Target opponent reveals their hand. You choose an artifact or creature card from it, then choose an artifact or creature card
	// from their graveyard. Exile the chosen cards.
	CTargetSpell* pSpell = AddPlayerSorcery(this, BLACK_MANA_TEXT, &CDreamsofSteelandOilCard::BeforeReveal);
	pSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
}

bool CDreamsofSteelandOilCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (pOpponent)
		RequestCard(pOpponent, pAction->GetController(), ZoneId::Hand, 1);
	return false;
}

void CDreamsofSteelandOilCard::RequestCard(CPlayer* pOpponent, CPlayer* pController, ZoneId zoneId, DWORD dwStep)
{
	CZone* pZone = pOpponent->GetZoneById(zoneId);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pZone->GetSize(); ++i)
	{
		CCard* pCard = pZone->GetAt(i);
		if (!pCard->GetCardType().IsArtifact() && !pCard->GetCardType().IsCreature())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Exile %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pController, dwStep, (DWORD)pOpponent);
	else if (dwStep == 1)
		RequestCard(pOpponent, pController, ZoneId::Graveyard, 2);
}

void CDreamsofSteelandOilCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CPlayer* pOpponent = (CPlayer*)dwContext2;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		ZoneId fromZone = dwContext1 == 1 ? ZoneId::Hand : ZoneId::Graveyard;
		if (pCard->GetZoneId() == fromZone)
			CMoveCardModifier(fromZone, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
	if (dwContext1 == 1)
		RequestCard(pOpponent, pSelectionPlayer, ZoneId::Graveyard, 2);
}

//____________________________________________________________________________
//
CEmergencyWeldCard::CEmergencyWeldCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Emergency Weld"), CardType::Sorcery, nID)
{
	// Return target artifact or creature card from your graveyard to your hand. Create a 1/1 colorless Soldier artifact creature
	// token.
	AddGraveyardSorcery(this, _T("1") BLACK_MANA_TEXT, NewArtifactOrCreatureComparer(), &CEmergencyWeldCard::BeforeReturn);
}

bool CEmergencyWeldCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	CreateTokens(GetGame(), pAction->GetController(), SOLDIER_AC_TOKEN_NAME_BRO, SOLDIER_AC_TOKEN_ID_BRO, 1);
	return false;
}

//____________________________________________________________________________
//
CEpicConfrontationCard::CEpicConfrontationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Epic Confrontation"), CardType::Sorcery, nID)
{
	// Target creature you control gets +1/+2 until end of turn. It fights target creature you don't control.
	counted_ptr<CDoubleTargetSpell> cpSpell(::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery, _T("1") GREEN_MANA_TEXT,
		new AnyCreatureComparer, FALSE, new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEpicConfrontationCard::BeforeFight));
	AddSpell(cpSpell.GetPointer());
}

bool CEpicConfrontationCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	if (!pCard1 || pCard1->GetZoneId() != ZoneId::Battlefield)
		return false;
	PumpCreature(pCard1, 1, 2);
	if (pCard2 && pCard2->GetZoneId() == ZoneId::Battlefield)
		Fight(pCard1, pCard2);
	return false;
}

//____________________________________________________________________________
//
CExcavationExplosionCard::CExcavationExplosionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Excavation Explosion"), CardType::Sorcery, nID)
{
	// Excavation Explosion deals 3 damage to any target. Create a tapped Powerstone token.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("2") RED_MANA_TEXT,
		NewCreatureOrPlaneswalkerComparer(), TRUE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CExcavationExplosionCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CExcavationExplosionCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 3);
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CFadefromHistoryCard::CFadefromHistoryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fade from History"), CardType::Sorcery, nID)
{
	// Each player who controls an artifact or enchantment creates a 2/2 green Bear creature token. Then destroy all artifacts and
	// enchantments.
	AddSorcery(this, _T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, &CFadefromHistoryCard::BeforeDestroy);
}

bool CFadefromHistoryCard::BeforeDestroy(CAbilityAction* pAction)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (pBattlefield->GetAt(i)->GetCardType().IsArtifact() || pBattlefield->GetAt(i)->GetCardType().IsEnchantment())
			{
				CreateTokens(GetGame(), pPlayer, BEAR_A_TOKEN_NAME_BRO, BEAR_A_TOKEN_ID_BRO, 1);
				break;
			}
	}
	DestroyAll(GetGame(), OrCardComparer(new CardTypeComparer(CardType::Artifact, false),
		new CardTypeComparer(CardType::_Enchantment, false)));
	return true;
}

//____________________________________________________________________________
//
CFallajiExcavationCard::CFallajiExcavationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fallaji Excavation"), CardType::Sorcery, nID)
{
	// Create three tapped Powerstone tokens. You gain 3 life.
	AddSorcery(this, _T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, &CFallajiExcavationCard::BeforeTokens);
}

bool CFallajiExcavationCard::BeforeTokens(CAbilityAction* pAction)
{
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 3);
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CFatefulHandoffCard::CFatefulHandoffCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fateful Handoff"), CardType::Sorcery, nID)
{
	// Draw cards equal to the mana value of target artifact or creature you control. An opponent gains control of that permanent.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("3") BLACK_MANA_TEXT,
		NewArtifactOrCreatureComparer(), FALSE));
	cpSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFatefulHandoffCard::BeforeDraw));
	AddSpell(cpSpell.GetPointer());
}

bool CFatefulHandoffCard::BeforeDraw(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, pCard->GetConvertedManaCost());

	// (as Switcheroo in Ravnica Allegiance)
	CPlayer* pOpponent = GetFirstOpponent(GetGame(), pController);
	if (pOpponent && pCard->GetZoneId() == ZoneId::Battlefield)
		CTransferControlModifier(GetGame(), pCard, pCard).ApplyTo(pOpponent);
	return false;
}

//____________________________________________________________________________
//
CForgingtheAnchorCard::CForgingtheAnchorCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Forging the Anchor"), CardType::Sorcery, nID)
	, m_ArtifactFilter(_T("an artifact card"), _T("artifact cards"), new CardTypeComparer(CardType::Artifact, false))
{
	// Look at the top five cards of your library. You may reveal any number of artifact cards from among them and put the revealed
	// cards into your hand. Put the rest on the bottom of your library in a random order. (partial: not in a random order)
	AddSorcery(this, _T("2") BLUE_MANA_TEXT, &CForgingtheAnchorCard::BeforeLook);
}

bool CForgingtheAnchorCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 5, 0, 5, &m_ArtifactFilter);
	return true;
}

//____________________________________________________________________________
//
CGixsCaressCard::CGixsCaressCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Gix's Caress"), CardType::Sorcery, nID)
	, m_NonlandFilter(_T("a nonland card"), _T("nonland cards"), new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)))
{
	// Target opponent reveals their hand. You choose a nonland card from it. That player discards that card. Create a tapped
	// Powerstone token. (as Thought Erasure)
	counted_ptr<CTargetPlayerDiscardCardSpell> cpSpell(
		::CreateObject<CTargetPlayerDiscardCardSpell>(this, AbilityType::Sorcery, _T("2") BLACK_MANA_TEXT,
			1, MoveType::Discard, ZoneId::Graveyard, TRUE, FALSE, &m_NonlandFilter));
	cpSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGixsCaressCard::BeforePowerstone));
	AddSpell(cpSpell.GetPointer());
}

bool CGixsCaressCard::BeforePowerstone(CAbilityAction* pAction)
{
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CGixsCommandCard::CGixsCommandCard(CGame* pGame, UINT nID)
	: CStxCommandBase(pGame, _T("Gix's Command"), nID)
	, m_CreatureCardFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
	, m_GreatestPowerFilter(_T("a creature with the greatest power"), _T("creatures with the greatest power"), new BroGreatestPowerComparer)
{
	// Choose two -
	// * Put two +1/+1 counters on up to one creature. It gains lifelink until end of turn.
	// * Destroy each creature with power 2 or less.
	// * Return up to two creature cards from your graveyard to your hand.
	// * Each opponent sacrifices a creature with the greatest power among creatures they control.
	// (as the Commands of Strixhaven: one spell for each pair of modes)
	AddModeSpells(_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT);
}

CardComparer* CGixsCommandCard::NewModeComparer(int nMode) const
{
	return nMode == 0 ? (CardComparer*)new AnyCreatureComparer : FALSE_CARD_COMPARER;
}

void CGixsCommandCard::SetupModeTargeting(CTargeting* pTargeting, int nMode) const
{
	pTargeting->SetSubjectCount(0, 1);
	pTargeting->SetDefaultCharacteristic(Characteristic::Positive);
}

LPCTSTR CGixsCommandCard::GetModeText(int nMode) const
{
	switch (nMode)
	{
	case 0: return _T("Two +1/+1 counters and lifelink on up to one creature");
	case 1: return _T("Destroy each creature with power 2 or less");
	case 2: return _T("Return up to two creature cards from your graveyard");
	default: return _T("Each opponent sacrifices a creature with the greatest power");
	}
}

void CGixsCommandCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	switch (nMode)
	{
	case 0:
		{
			CCard* pCard = GetGroupCard(group);
			if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
			{
				AddPlusCounter(pCard, 2);
				pCard->GetCardKeyword()->AddLifelink(TRUE);
			}
		}
		break;
	case 1:
		DestroyAll(GetGame(), AndCardComparer(new AnyCreatureComparer, new CreaturePowerComparer<std::less_equal<int> >(2)));
		break;
	case 2:
		ChooseAndMove(GetGame(), pController, ZoneId::Graveyard, 0, 2, &m_CreatureCardFilter, ZoneId::Hand, MoveType::Others);
		break;
	default:
		{
			std::vector<CPlayer*> opponents;
			GetOpponents(GetGame(), pController, opponents);
			for (size_t i = 0; i < opponents.size(); ++i)
				ChooseAndMove(GetGame(), opponents[i], ZoneId::Battlefield, 1, 1, &m_GreatestPowerFilter, ZoneId::Graveyard, MoveType::Sacrifice);
		}
		break;
	}
}

//____________________________________________________________________________
//
CGruesomeRealizationCard::CGruesomeRealizationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Gruesome Realization"), CardType::Sorcery, nID)
{
	// Choose one - You draw two cards and you lose 2 life; or creatures your opponents control get -1/-1 until end of turn.
	CGenericSpell* pSpell = AddSorcery(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CGruesomeRealizationCard::BeforeDraw);
	pSpell->SetAbilityText(_T("You draw two cards and you lose 2 life. Casts"));
	pSpell = AddSorcery(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CGruesomeRealizationCard::BeforeShrink);
	pSpell->SetAbilityText(_T("Creatures your opponents control get -1/-1 until end of turn. Casts"));
	pSpell->SetMainSpell(FALSE);
}

bool CGruesomeRealizationCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	LoseLife(this, pAction->GetController(), 2);
	return true;
}

bool CGruesomeRealizationCard::BeforeShrink(CAbilityAction* pAction)
{
	PumpOpponentsCreatures(GetGame(), pAction->GetController(), -1, -1);
	return true;
}

//____________________________________________________________________________
//
CInvoluntaryCooldownCard::CInvoluntaryCooldownCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Involuntary Cooldown"), CardType::Sorcery, nID)
{
	// Tap up to two target artifacts and/or creatures. Put two stun counters on each of them.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("3") BLUE_MANA_TEXT,
		NewArtifactOrCreatureComparer(), FALSE));
	cpSpell->GetTargeting()->SetSubjectCount(0, 2);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CInvoluntaryCooldownCard::BeforeStun));
	AddSpell(cpSpell.GetPointer());
}

bool CInvoluntaryCooldownCard::BeforeStun(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CCard* pCard = cards.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		if (!pCard->GetOrientation()->IsTapped())
			CCardOrientationModifier(TRUE).ApplyTo(pCard);
		CCardCounterModifier(STUN_COUNTER, +2).ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CKaylasCommandCard::CKaylasCommandCard(CGame* pGame, UINT nID)
	: CStxCommandBase(pGame, _T("Kayla's Command"), nID)
	, m_PlainsFilter(_T("a basic Plains card"), _T("basic Plains cards"),
		new AndCardComparer(new CardTypeComparer(CardType::BasicLand, false), new CardTypeComparer(CardType::Plains, false)))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CKaylasCommandCard::OnSelected))
{
	// Choose two -
	// * Create a 2/2 colorless Construct artifact creature token.
	// * Put a +1/+1 counter on a creature you control. It gains double strike until end of turn.
	// * Search your library for a basic Plains card, reveal it, put it into your hand, then shuffle.
	// * You gain 2 life and scry 2.
	// (as the Commands of Strixhaven; the creature of the second mode is chosen at resolution)
	AddModeSpells(_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT);
}

LPCTSTR CKaylasCommandCard::GetModeText(int nMode) const
{
	switch (nMode)
	{
	case 0: return _T("Create a 2/2 Construct artifact token");
	case 1: return _T("+1/+1 counter and double strike on a creature you control");
	case 2: return _T("Search for a basic Plains card");
	default: return _T("Gain 2 life and scry 2");
	}
}

void CKaylasCommandCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	switch (nMode)
	{
	case 0:
		CreateTokens(GetGame(), pController, CONSTRUCT_H_TOKEN_NAME_BRO, CONSTRUCT_H_TOKEN_ID_BRO, 1);
		break;
	case 1:
		{
			CCountedCardContainer creatures;
			GetCreatures(GetGame(), pController, TRUE, creatures);
			std::vector<SelectionEntry> entries;
			for (int i = 0; i < creatures.GetSize(); ++i)
			{
				CCard* pCard = creatures.GetAt(i);
				SelectionEntry entry;
				entry.dwContext = (DWORD)pCard;
				entry.cpAssociatedCard = pCard;
				entry.strText.Format(_T("+1/+1 counter and double strike on %s"), pCard->GetCardName(TRUE));
				entries.push_back(entry);
			}
			if (!entries.empty())
				m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
		}
		break;
	case 2:
		SearchToHand(GetGame(), pController, 1, &m_PlainsFilter);
		break;
	default:
		GainLife(this, pController, 2);
		CScryModifier(GetGame(), 2, this).ApplyTo(pController);
		break;
	}
}

void CKaylasCommandCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		AddPlusCounter(pCard, 1);
		PumpCreature(pCard, 0, 0, CreatureKeyword::DoubleStrike);
	}
}

//____________________________________________________________________________
//
CKaylasReconstructionCard::CKaylasReconstructionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Kayla's Reconstruction"), CardType::Sorcery, nID)
	, m_CardFilter(_T("an artifact or creature card with mana value 3 or less"), _T("artifact and/or creature cards with mana value 3 or less"),
		new AndCardComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false),
			new ConvertedManaCostComparer<std::less_equal<int> >(3)))
{
	// Look at the top seven cards of your library. Put up to X artifact and/or creature cards with mana value 3 or less from among
	// them onto the battlefield. Put the rest on the bottom of your library in a random order. (as Gishath; partial: not in a random
	// order)
	CGenericSpell* pSpell = AddSorcery(this, WHITE_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, &CKaylasReconstructionCard::BeforeLook);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
}

bool CKaylasReconstructionCard::BeforeLook(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 7,
		CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Bottom, CZoneModifier::RoleType::PrimaryPlayer);
	if (nX > 0)
		pModifier.AddSelection(MinimumValue(0), MaximumValue(nX),
			CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::AllPlayers, &m_CardFilter,
			ZoneId::Battlefield, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
			CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CLayDownArmsCard::CLayDownArmsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Lay Down Arms"), CardType::Sorcery, nID)
{
	// Exile target creature with mana value less than or equal to the number of Plains you control. Its controller gains 3 life.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, WHITE_MANA_TEXT,
		new BroPlainsManaValueComparer(this), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLayDownArmsCard::BeforeExile));
	AddSpell(cpSpell.GetPointer());
}

bool CLayDownArmsCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	CPlayer* pController = pCard->GetController();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	GainLife(this, pController, 3);
	return false;
}

//____________________________________________________________________________
//
CLegionstoAshesCard::CLegionstoAshesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Legions to Ashes"), CardType::Sorcery, nID)
{
	// Exile target nonland permanent an opponent controls and all tokens that player controls with the same name as that permanent.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") WHITE_MANA_TEXT BLACK_MANA_TEXT,
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), FALSE));
	cpSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLegionstoAshesCard::BeforeExile));
	AddSpell(cpSpell.GetPointer());
}

bool CLegionstoAshesCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	CString strName = pCard->GetPrintedCardName();
	CPlayer* pOpponent = pCard->GetController();
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer cards;
	cards.AddCard(pCard, CardPlacement::Top);
	CZone* pBattlefield = pOpponent->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pOther = pBattlefield->GetAt(i);
		if (pOther != pCard && (pOther->GetCardType() & CardType::Token).Any() && strName == pOther->GetPrintedCardName())
			cards.AddCard(pOther, CardPlacement::Top);
	}
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(cards.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CMassProductionCard::CMassProductionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mass Production"), CardType::Sorcery, nID)
{
	// Create four 1/1 colorless Soldier artifact creature tokens.
	AddSorcery(this, _T("5") WHITE_MANA_TEXT, &CMassProductionCard::BeforeTokens);
}

bool CMassProductionCard::BeforeTokens(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SOLDIER_AC_TOKEN_NAME_BRO, SOLDIER_AC_TOKEN_ID_BRO, 4);
	return true;
}

//____________________________________________________________________________
//
CMishrasCommandCard::CMishrasCommandCard(CGame* pGame, UINT nID)
	: CStxCommandBase(pGame, _T("Mishra's Command"), nID)
{
	// Choose two -
	// * Choose target player. They may discard up to X cards. Then they draw a card for each card discarded this way.
	// * This spell deals X damage to target creature.
	// * This spell deals X damage to target planeswalker.
	// * Target creature gets +X/+0 and gains haste until end of turn.
	// (as the Commands of Strixhaven, with {X} in every spell; partial: the discard isn't limited to X cards)
	AddModeSpells(RED_MANA_TEXT);
	for (int i = 0; i < GetSpells().GetSize(); ++i)
		GetSpells().GetAt(i)->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
}

CardComparer* CMishrasCommandCard::NewModeComparer(int nMode) const
{
	switch (nMode)
	{
	case 1:
	case 3: return new AnyCreatureComparer;
	case 2: return new CardTypeComparer(CardType::Planeswalker, false);
	default: return FALSE_CARD_COMPARER;
	}
}

void CMishrasCommandCard::SetupModeTargeting(CTargeting* pTargeting, int nMode) const
{
	pTargeting->SetDefaultCharacteristic(nMode == 3 ? Characteristic::Positive : Characteristic::Negative);
}

LPCTSTR CMishrasCommandCard::GetModeText(int nMode) const
{
	switch (nMode)
	{
	case 0: return _T("Target player discards and draws");
	case 1: return _T("X damage to target creature");
	case 2: return _T("X damage to target planeswalker");
	default: return _T("Target creature gets +X/+0 and haste");
	}
}

void CMishrasCommandCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	CCard* pCard = GetGroupCard(group);
	if (pCard && pCard->GetZoneId() != ZoneId::Battlefield)
		pCard = NULL;
	switch (nMode)
	{
	case 0:
		{
			CPlayer* pPlayer = GetGroupPlayer(group);
			if (pPlayer)
				DiscardAnyThenDraw(GetGame(), pPlayer);
		}
		break;
	case 1:
	case 2:
		if (pCard && nX > 0)
			DealDamageToCreatureOrPlaneswalker(this, pCard, nX);
		break;
	default:
		if (pCard)
			PumpCreature(pCard, nX, 0, CreatureKeyword::Haste);
		break;
	}
}

//____________________________________________________________________________
//
CNoOneLeftBehindCard::CNoOneLeftBehindCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("No One Left Behind"), CardType::Sorcery, nID)
{
	// Return target creature card from your graveyard to the battlefield.
	AddGraveyardSorcery(this, _T("4") BLACK_MANA_TEXT, new CardTypeComparer(CardType::Creature, false),
		&CNoOneLeftBehindCard::BeforeReturn);

	// This spell costs {3} less to cast if it targets a creature card with mana value 3 or less. (a second spell with that target,
	// as Price of Fame)
	CTargetSpell* pSpell = AddGraveyardSorcery(this, _T("1") BLACK_MANA_TEXT,
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new ConvertedManaCostComparer<std::less_equal<int> >(3)),
		&CNoOneLeftBehindCard::BeforeReturn);
	pSpell->SetMainSpell(FALSE);
	pSpell->SetAbilityText(_T("Costs {3} less: target creature card with mana value 3 or less. Casts"));
}

bool CNoOneLeftBehindCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CObliteratingBoltCard::CObliteratingBoltCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Obliterating Bolt"), CardType::Sorcery, nID)
{
	// Obliterating Bolt deals 4 damage to target creature or planeswalker. If that creature or planeswalker would die this turn,
	// exile it instead. (as Lava Coil)
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") RED_MANA_TEXT,
		NewCreatureOrPlaneswalkerComparer(), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CObliteratingBoltCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CObliteratingBoltCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	CReplacementKeywordModifier exile;
	exile.GetModifier().SetOneTurnOnly(TRUE);
	exile.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
	exile.ApplyTo(pCard);
	DealDamageToCreatureOrPlaneswalker(this, pCard, 4);
	return false;
}

//____________________________________________________________________________
//
COvertheTopCard::COvertheTopCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Over the Top"), CardType::Sorcery, nID)
{
	// Each player reveals a number of cards from the top of their library equal to the number of nonland permanents they control,
	// puts all permanent cards they revealed this way onto the battlefield, and puts the rest into their graveyard.
	AddSorcery(this, _T("5") RED_MANA_TEXT RED_MANA_TEXT, &COvertheTopCard::BeforeReveal);
}

bool COvertheTopCard::BeforeReveal(CAbilityAction* pAction)
{
	// (the numbers first: the permanents put onto the battlefield don't count)
	std::vector<int> counts;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		int nCount = 0;
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (!pBattlefield->GetAt(i)->GetCardType().IsLand())
				++nCount;
		counts.push_back(nCount);
	}

	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		CZone* pLibrary = pPlayer->GetZoneById(ZoneId::Library);
		CCountedCardContainer revealed;
		for (int i = 0; i < counts[ip] && i < pLibrary->GetSize(); ++i)
			revealed.AddCard(pLibrary->GetAt(pLibrary->GetSize() - 1 - i), CardPlacement::Top);
		for (int i = 0; i < revealed.GetSize(); ++i)
		{
			CCard* pCard = revealed.GetAt(i);
			if (pCard->GetZoneId() != ZoneId::Library)
				continue;
			BOOL bPermanent = !(pCard->GetCardType() & (CardType::Instant | CardType::Sorcery)).Any();
			CMoveCardModifier(ZoneId::Library, bPermanent ? ZoneId::Battlefield : ZoneId::Graveyard, TRUE, MoveType::Others, pPlayer).ApplyTo(pCard);
		}
	}
	return true;
}

//____________________________________________________________________________
//
CPowerstoneFractureCard::CPowerstoneFractureCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Powerstone Fracture"), CardType::Sorcery, nID)
	, m_SacrificeFilter(_T("an artifact or creature"), _T("artifacts or creatures"), NewArtifactOrCreatureComparer())
{
	// As an additional cost to cast this spell, sacrifice an artifact or creature. Destroy target creature or planeswalker.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("1") BLACK_MANA_TEXT,
		NewCreatureOrPlaneswalkerComparer(), FALSE));
	cpSpell->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPowerstoneFractureCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());
}

bool CPowerstoneFractureCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CRazetotheGroundCard::CRazetotheGroundCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Raze to the Ground"), CardType::Sorcery, nID)
{
	// This spell can't be countered.
	GetCardKeyword()->AddCantBeCountered(FALSE);

	// Destroy target artifact. If its mana value was 1 or less, draw a card.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("2") RED_MANA_TEXT,
		new CardTypeComparer(CardType::Artifact, false), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRazetotheGroundCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());
}

bool CRazetotheGroundCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	int nManaValue = pCard->GetConvertedManaCost();
	DestroyPermanent(pCard, pAction->GetController());
	if (nManaValue <= 1)
		DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CRecommissionCard::CRecommissionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Recommission"), CardType::Sorcery, nID)
{
	// Return target artifact or creature card with mana value 3 or less from your graveyard to the battlefield. If a creature enters
	// this way, it enters with an additional +1/+1 counter on it.
	AddGraveyardSorcery(this, _T("1") WHITE_MANA_TEXT,
		new AndCardComparer(NewArtifactOrCreatureComparer(), new ConvertedManaCostComparer<std::less_equal<int> >(3)),
		&CRecommissionCard::BeforeReturn);
}

bool CRecommissionCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pCard->GetZoneId() == ZoneId::Battlefield && pCard->GetCardType().IsCreature())
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
CRepairandRechargeCard::CRepairandRechargeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Repair and Recharge"), CardType::Sorcery, nID)
{
	// Return target artifact, enchantment, or planeswalker card from your graveyard to the battlefield. Create a tapped Powerstone
	// token.
	AddGraveyardSorcery(this, _T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT,
		new OrCardComparer(new CardTypeComparer(CardType::Artifact | CardType::Planeswalker, false),
			new CardTypeComparer(CardType::_Enchantment, false)),
		&CRepairandRechargeCard::BeforeReturn);
}

bool CRepairandRechargeCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CShootDownCard::CShootDownCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Shoot Down"), CardType::Sorcery, nID)
{
	// Exile target artifact, enchantment, or creature with flying.
	CTargetMoveCardSpell* pSpell = AddMoveSorcery(this, _T("3") GREEN_MANA_TEXT,
		new OrCardComparer(
			new OrCardComparer(new CardTypeComparer(CardType::Artifact, false), new CardTypeComparer(CardType::_Enchantment, false)),
			new AndCardComparer(new AnyCreatureComparer, new CreatureKeywordComparer(CreatureKeyword::Flying, false))),
		ZoneId::Exile, MoveType::Others);
	pSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
}

//____________________________________________________________________________
//
CSiblingRivalryCard::CSiblingRivalryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sibling Rivalry"), CardType::Sorcery, nID)
{
	// Gain control of target artifact or creature until end of turn. Untap it. It gains haste until end of turn. Create a tapped
	// Powerstone token.
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("3") RED_MANA_TEXT,
		NewArtifactOrCreatureComparer(), FALSE));
	cpSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSiblingRivalryCard::BeforeControl));
	AddSpell(cpSpell.GetPointer());
}

bool CSiblingRivalryCard::BeforeControl(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		// (control until end of turn and untapped, as Threaten)
		GainControlUntilEndOfTurn(this, pCard);
		if (pCard->GetCardType().IsCreature())
			PumpCreature(pCard, 0, 0, CreatureKeyword::Haste);
	}
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CSplittingthePowerstoneCard::CSplittingthePowerstoneCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Splitting the Powerstone"), CardType::Sorcery, nID)
	, m_NonlegendaryFilter(_T("a nonlegendary artifact"), _T("nonlegendary artifacts"),
		new AndCardComparer(new CardTypeComparer(CardType::Artifact, false), new NegateCardComparer(new CardTypeComparer(CardType::Legendary, false))))
	, m_LegendaryFilter(_T("a legendary artifact"), _T("legendary artifacts"),
		new CardTypeComparer(CardType::_LegendaryArtifact, true))
	, m_pLegendarySpell(NULL)
{
	// As an additional cost to cast this spell, sacrifice an artifact. Create two tapped Powerstone tokens. If the sacrificed
	// artifact was legendary, draw a card. (one spell for a nonlegendary artifact and another for a legendary one, as Thallid
	// Omnivore)
	CGenericSpell* pSpell = AddSorcery(this, _T("2") BLUE_MANA_TEXT, &CSplittingthePowerstoneCard::BeforeTokens);
	pSpell->GetCost().AddSacrificeCardCost(1, &m_NonlegendaryFilter);
	pSpell = AddSorcery(this, _T("2") BLUE_MANA_TEXT, &CSplittingthePowerstoneCard::BeforeTokens);
	pSpell->GetCost().AddSacrificeCardCost(1, &m_LegendaryFilter);
	pSpell->SetAbilityText(_T("Sacrifice a legendary artifact. Casts"));
	pSpell->SetMainSpell(FALSE);
	m_pLegendarySpell = pSpell;
}

bool CSplittingthePowerstoneCard::BeforeTokens(CAbilityAction* pAction)
{
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 2);
	if (pAction->GetAbility() == m_pLegendarySpell)
		DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTheFallofKroogCard::CTheFallofKroogCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("The Fall of Kroog"), CardType::Sorcery, nID)
{
	// Choose target opponent. Destroy target land that player controls. The Fall of Kroog deals 3 damage to that player and 1 damage
	// to each creature they control. (partial: the land is one an opponent controls)
	counted_ptr<CDoubleTargetSpell> cpSpell(::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, FALSE_CARD_COMPARER, TRUE, new CardTypeComparer(CardType::_Land, false), FALSE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeOpponentPlayersOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheFallofKroogCard::BeforeDestroy));
	AddSpell(cpSpell.GetPointer());
}

bool CTheFallofKroogCard::BeforeDestroy(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDouble = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (!pDouble)
		return false;
	CPlayer* pOpponent = GetGroupPlayer(pDouble->GetTargetGroup1());
	CCard* pLand = GetGroupCard(pDouble->GetTargetGroup2());
	if (pLand && pLand->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pLand, pAction->GetController());
	if (!pOpponent)
		return false;
	DealDamageToPlayer(this, pOpponent, 3);
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pOpponent, TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		DealDamageToCreature(this, creatures.GetAt(i), 1);
	return false;
}

//____________________________________________________________________________
//
CTitaniasCommandCard::CTitaniasCommandCard(CGame* pGame, UINT nID)
	: CStxCommandBase(pGame, _T("Titania's Command"), nID)
{
	// Choose two -
	// * Exile target player's graveyard. You gain 1 life for each card exiled this way.
	// * Search your library for up to two land cards, put them onto the battlefield tapped, then shuffle.
	// * Create two 2/2 green Bear creature tokens.
	// * Put two +1/+1 counters on each creature you control.
	// (as the Commands of Strixhaven)
	AddModeSpells(_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT);
}

void CTitaniasCommandCard::SetupModeTargeting(CTargeting* pTargeting, int nMode) const
{
	pTargeting->SetDefaultCharacteristic(Characteristic::Negative);
}

LPCTSTR CTitaniasCommandCard::GetModeText(int nMode) const
{
	switch (nMode)
	{
	case 0: return _T("Exile target player's graveyard and gain life");
	case 1: return _T("Search for up to two land cards");
	case 2: return _T("Create two 2/2 Bears");
	default: return _T("Two +1/+1 counters on each creature you control");
	}
}

void CTitaniasCommandCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	switch (nMode)
	{
	case 0:
		{
			CPlayer* pPlayer = GetGroupPlayer(group);
			if (!pPlayer)
				break;
			CZone* pGraveyard = pPlayer->GetZoneById(ZoneId::Graveyard);
			CCountedCardContainer cards;
			for (int i = 0; i < pGraveyard->GetSize(); ++i)
				cards.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
			int nExiled = 0;
			for (int i = 0; i < cards.GetSize(); ++i)
			{
				CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(cards.GetAt(i));
				if (cards.GetAt(i)->GetZoneId() == ZoneId::Exile)
					++nExiled;
			}
			if (nExiled > 0)
				GainLife(this, pController, nExiled);
		}
		break;
	case 1:
		SearchToBattlefield(GetGame(), pController, 2, CCardFilter::GetFilter(_T("lands")), TRUE);
		break;
	case 2:
		CreateTokens(GetGame(), pController, BEAR_A_TOKEN_NAME_BRO, BEAR_A_TOKEN_ID_BRO, 2);
		break;
	default:
		{
			CCountedCardContainer creatures;
			GetCreatures(GetGame(), pController, TRUE, creatures);
			for (int i = 0; i < creatures.GetSize(); ++i)
				AddPlusCounter(creatures.GetAt(i), 2);
		}
		break;
	}
}

//____________________________________________________________________________
//
// Instants of The Brothers' War

CAshnodsInterventionCard::CAshnodsInterventionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ashnod's Intervention"), CardType::Instant, nID)
	, m_pTarget(NULL)
	, m_nTurn(-1)
{
	// Until end of turn, target creature gets +2/+0 and gains "When this creature dies or is put into exile from the battlefield,
	// return it to its owner's hand."
	AddCreatureInstant(this, BLACK_MANA_TEXT, Characteristic::Positive, &CAshnodsInterventionCard::BeforePump);

	// The granted ability: triggers of this card in the graveyard that remember the creature until end of turn (as Abnormal
	// Endurance in M19)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	ZoneId to[] = { ZoneId::Graveyard, ZoneId::Exile };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, to[i], FALSE, TRUE, FALSE));
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAshnodsInterventionCard::SetTriggerContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAshnodsInterventionCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CAshnodsInterventionCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	PumpCreature(pCard, 2, 0);
	m_pTarget = pCard;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CAshnodsInterventionCard::SetTriggerContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard && pCard == m_pTarget && GetGame()->GetGameTurnNumber() == m_nTurn;
}

bool CAshnodsInterventionCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = m_pTarget;
	m_pTarget = NULL;
	if (pCard && (pCard->GetZoneId() == ZoneId::Graveyard || pCard->GetZoneId() == ZoneId::Exile))
		CMoveCardModifier(pCard->GetZoneId(), ZoneId::Hand, TRUE, MoveType::Others).ApplyTo(pCard);
	return true;
}

//____________________________________________________________________________
//
CCalamitysWakeCard::CCalamitysWakeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Calamity's Wake"), CardType::Instant, nID)
{
	// Exile all graveyards. Players can't cast noncreature spells this turn. Exile Calamity's Wake.
	CGenericSpell* pSpell = AddInstant(this, _T("1") WHITE_MANA_TEXT, &CCalamitysWakeCard::BeforeExile);
	pSpell->SetToZoneIfSuccess(ZoneId::Exile, TRUE);
}

bool CCalamitysWakeCard::BeforeExile(CAbilityAction* pAction)
{
	ExileAllGraveyards(GetGame(), pAction->GetController());

	// (removed in the cleanup step of this turn, as Sphinx's Decree)
	CPlayer* pActive = GetGame()->GetActivePlayer();
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		CPlayerEffectModifier(PlayerEffectType::CantPlaySpells, (int)CCardFilter::GetFilter(_T("non-creatures"))).ApplyTo(pPlayer);
		CScheduledPlayerModifier pRemove = CScheduledPlayerModifier(GetGame(),
			new CPlayerEffectModifier(PlayerEffectType::CantPlaySpells, (int)CCardFilter::GetFilter(_T("non-creatures"))),
			TurnNumberDelta(-1), NodeId::CleanupStep2, CScheduledPlayerModifier::Operation::RemoveFromLater,
			CScheduledPlayerModifier::DeltaOption::CustomPlayerTurn, pActive);
		pRemove.ApplyTo(pPlayer);
	}
	return true;
}

//____________________________________________________________________________
//
CDeadlyRiposteCard::CDeadlyRiposteCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Deadly Riposte"), CardType::Instant, nID)
{
	// Deadly Riposte deals 3 damage to target tapped creature and you gain 2 life.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("1") WHITE_MANA_TEXT, Characteristic::Negative, &CDeadlyRiposteCard::BeforeDamage);
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new TappedComparer);
}

bool CDeadlyRiposteCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreature(this, pCard, 3);
	GainLife(this, pAction->GetController(), 2);
	return false;
}

//____________________________________________________________________________
//
CDefabricateCard::CDefabricateCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Defabricate"), CardType::Instant, nID)
{
	// Choose one - Counter target artifact or enchantment spell. If that spell is countered this way, exile it instead of putting it
	// into its owner's graveyard. (as Dissipate)
	{
		counted_ptr<CCounterSpell> cpSpell(
			::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT,
				new OrCardComparer(new CardTypeComparer(CardType::Artifact, false), new CardTypeComparer(CardType::_Enchantment, false))));
		cpSpell->SetToZone(ZoneId::Exile, TRUE);
		cpSpell->SetAbilityText(_T("Counter target artifact or enchantment spell. Casts"));
		AddSpell(cpSpell.GetPointer());
	}

	// - Counter target activated or triggered ability. (as Squelch)
	{
		counted_ptr<CCounterAbilitySpell> cpSpell(
			::CreateObject<CCounterAbilitySpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT, CCardFilter::GetFilter(_T("cards"))));
		cpSpell->SetAbilityText(_T("Counter target activated or triggered ability. Casts"));
		cpSpell->SetMainSpell(FALSE);
		AddSpell(cpSpell.GetPointer());
	}
}

//____________________________________________________________________________
//
CDesynchronizeCard::CDesynchronizeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Desynchronize"), CardType::Instant, nID)
	, m_TopOrBottom(this)
{
	// Target nonland permanent's owner puts it on their choice of the top or bottom of their library. Scry 2.
	AddTargetInstant(this, _T("4") BLUE_MANA_TEXT, new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
		Characteristic::Negative, &CDesynchronizeCard::BeforeLibrary);
}

bool CDesynchronizeCard::BeforeLibrary(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		m_TopOrBottom.Request(pCard);
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CFlowofKnowledgeCard::CFlowofKnowledgeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Flow of Knowledge"), CardType::Instant, nID)
{
	// Draw a card for each Island you control, then discard two cards.
	AddInstant(this, _T("4") BLUE_MANA_TEXT, &CFlowofKnowledgeCard::BeforeDraw);
}

bool CFlowofKnowledgeCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nIslands = CCardFilter::GetFilter(_T("Islands"))->CountIncluded(pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	DrawCards(GetGame(), pController, nIslands);
	DiscardCards(GetGame(), pController, 2);
	return true;
}

//____________________________________________________________________________
//
CFogofWarCard::CFogofWarCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fog of War"), CardType::Instant, nID)
{
	// You gain 1 life for each creature on the battlefield. Prevent all combat damage that would be dealt this turn by creatures
	// with power 3 or less. (partial: the creatures with power 3 or less now deal no combat damage this turn)
	AddInstant(this, _T("2") GREEN_MANA_TEXT, &CFogofWarCard::BeforeGain);
}

bool CFogofWarCard::BeforeGain(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
	GainLife(this, pAction->GetController(), creatures.GetSize());
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && GET_INTEGER(pCreature->GetPower()) <= 3)
			PumpCreature(pCreature, 0, 0, CreatureKeyword::DealNoCombatDamage);
	}
	return true;
}

//____________________________________________________________________________
//
CGaeasGiftCard::CGaeasGiftCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Gaea's Gift"), CardType::Instant, nID)
{
	// Put a +1/+1 counter on target creature you control. It gains reach, trample, hexproof, and indestructible until end of turn.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("1") GREEN_MANA_TEXT, Characteristic::Positive, &CGaeasGiftCard::BeforeCounter);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
}

bool CGaeasGiftCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	AddPlusCounter(pCard, 1);
	PumpCreature(pCard, 0, 0, CreatureKeyword::Reach | CreatureKeyword::Trample);
	pCard->GetCardKeyword()->AddHexproof(TRUE);
	pCard->GetCardKeyword()->AddIndestructible(TRUE);
	return false;
}

//____________________________________________________________________________
//
CGofortheThroatCard::CGofortheThroatCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Go for the Throat"), CardType::Instant, nID)
{
	// Destroy target nonartifact creature.
	CTargetMoveCardSpell* pSpell = AddMoveInstant(this, _T("1") BLACK_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new CardTypeComparer(CardType::Artifact, false))),
		ZoneId::Graveyard, MoveType::Destroy);
	pSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
}

//____________________________________________________________________________
//
CHostileNegotiationsCard::CHostileNegotiationsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Hostile Negotiations"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CHostileNegotiationsCard::OnSelected))
{
	// Exile the top three cards of your library in a face-down pile, then exile the top three cards of your library in another
	// face-down pile. Look at the cards in each pile, then turn a pile of your choice face up. An opponent chooses one of those
	// piles. Put that pile into your hand and the other into your graveyard. You lose 3 life. (partial: the piles stay on top of the
	// library until the opponent chooses, and the opponent sees both)
	AddInstant(this, _T("3") BLACK_MANA_TEXT, &CHostileNegotiationsCard::BeforePiles);
}

bool CHostileNegotiationsCard::BeforePiles(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	m_Piles[0].clear();
	m_Piles[1].clear();
	for (int i = 0; i < 6 && i < pLibrary->GetSize(); ++i)
		m_Piles[i / 3].push_back(pLibrary->GetAt(pLibrary->GetSize() - 1 - i));
	LoseLife(this, pController, 3);

	CPlayer* pOpponent = GetFirstOpponent(GetGame(), pController);
	if (!pOpponent || (m_Piles[0].empty() && m_Piles[1].empty()))
		return true;

	std::vector<SelectionEntry> entries;
	for (int p = 0; p < 2; ++p)
	{
		CString strNames;
		for (size_t i = 0; i < m_Piles[p].size(); ++i)
		{
			if (i > 0)
				strNames += _T(", ");
			strNames += m_Piles[p][i]->GetCardName(TRUE);
		}
		if (m_Piles[p].empty())
			strNames = _T("no cards");
		SelectionEntry entry;
		entry.dwContext = p;
		entry.strText.Format(_T("Pile %d (%s) into the hand"), p + 1, (LPCTSTR)strNames);
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pOpponent, (DWORD)pController);
	return true;
}

void CHostileNegotiationsCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CPlayer* pController = (CPlayer*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		int nHand = (int)it->dwContext;
		for (int p = 0; p < 2; ++p)
			for (size_t i = 0; i < m_Piles[p].size(); ++i)
				if (m_Piles[p][i]->GetZoneId() == ZoneId::Library)
					CMoveCardModifier(ZoneId::Library, p == nHand ? ZoneId::Hand : ZoneId::Graveyard, TRUE, MoveType::Others, pController)
						.ApplyTo(m_Piles[p][i]);
	}
	m_Piles[0].clear();
	m_Piles[1].clear();
}

//____________________________________________________________________________
//
CHurkylsFinalMeditationCard::CHurkylsFinalMeditationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Hurkyl's Final Meditation"), CardType::Instant, nID)
{
	// During turns other than yours, this spell costs {3} more to cast. Return all nonland permanents to their owners' hands. End the
	// turn. (one spell for your turns and another for the rest, as Ghalta; partial: the turn doesn't end)
	CGenericSpell* pSpell = AddInstant(this, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT, &CHurkylsFinalMeditationCard::BeforeBounce);
	AddPlayableIf(this, pSpell, &CHurkylsFinalMeditationCard::IsYourTurn);
	pSpell = AddInstant(this, _T("7") BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT, &CHurkylsFinalMeditationCard::BeforeBounce);
	pSpell->SetMainSpell(FALSE);
	AddPlayableIf(this, pSpell, &CHurkylsFinalMeditationCard::IsNotYourTurn);
}

BOOL CHurkylsFinalMeditationCard::IsYourTurn(BOOL bIncludeTricks)
{
	return GetGame()->GetActivePlayer() == GetController();
}

BOOL CHurkylsFinalMeditationCard::IsNotYourTurn(BOOL bIncludeTricks)
{
	return GetGame()->GetActivePlayer() != GetController();
}

bool CHurkylsFinalMeditationCard::BeforeBounce(CAbilityAction* pAction)
{
	CCountedCardContainer permanents;
	GetAllPermanents(GetGame(), TrueCardComparer(), permanents);
	for (int i = 0; i < permanents.GetSize(); ++i)
	{
		CCard* pCard = permanents.GetAt(i);
		if (!pCard->GetCardType().IsLand() && pCard->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	}
	return true;
}

//____________________________________________________________________________
//
CLoransEscapeCard::CLoransEscapeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Loran's Escape"), CardType::Instant, nID)
{
	// Target artifact or creature gains hexproof and indestructible until end of turn. Scry 1.
	AddTargetInstant(this, WHITE_MANA_TEXT, NewArtifactOrCreatureComparer(), Characteristic::Positive, &CLoransEscapeCard::BeforeProtect);
}

bool CLoransEscapeCard::BeforeProtect(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		pCard->GetCardKeyword()->AddHexproof(TRUE);
		pCard->GetCardKeyword()->AddIndestructible(TRUE);
	}
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CMachineOverMatterCard::CMachineOverMatterCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Machine Over Matter"), CardType::Instant, nID)
{
	// This spell costs {1} less to cast if you control an artifact creature. Return target nonland permanent to its owner's hand.
	// (a cheaper version, as Academy Journeymage)
	CTargetMoveCardSpell* pSpell = AddMoveInstant(this, _T("1") BLUE_MANA_TEXT,
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), ZoneId::Hand, MoveType::Others);
	AddPlayableIf(this, pSpell, &CMachineOverMatterCard::NoArtifactCreature);
	pSpell = AddMoveInstant(this, BLUE_MANA_TEXT,
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), ZoneId::Hand, MoveType::Others);
	pSpell->SetMainSpell(FALSE);
	AddPlayableIf(this, pSpell, &CMachineOverMatterCard::ControlsArtifactCreature);
}

BOOL CMachineOverMatterCard::ControlsArtifactCreature(BOOL bIncludeTricks)
{
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
		if (pBattlefield->GetAt(i)->GetCardType().IsArtifact() && pBattlefield->GetAt(i)->GetCardType().IsCreature())
			return TRUE;
	return FALSE;
}

BOOL CMachineOverMatterCard::NoArtifactCreature(BOOL bIncludeTricks)
{
	return !ControlsArtifactCreature(bIncludeTricks);
}

//____________________________________________________________________________
//
CMishrasOnslaughtCard::CMishrasOnslaughtCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Mishra's Onslaught"), CardType::Instant, nID)
{
	// Choose one - Create two 1/1 colorless Soldier artifact creature tokens; or creatures you control get +2/+0 until end of turn.
	CGenericSpell* pSpell = AddInstant(this, _T("3") RED_MANA_TEXT, &CMishrasOnslaughtCard::BeforeTokens);
	pSpell->SetAbilityText(_T("Create two 1/1 Soldier artifact tokens. Casts"));
	pSpell = AddInstant(this, _T("3") RED_MANA_TEXT, &CMishrasOnslaughtCard::BeforePump);
	pSpell->SetAbilityText(_T("Creatures you control get +2/+0 until end of turn. Casts"));
	pSpell->SetMainSpell(FALSE);
}

bool CMishrasOnslaughtCard::BeforeTokens(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SOLDIER_AC_TOKEN_NAME_BRO, SOLDIER_AC_TOKEN_ID_BRO, 2);
	return true;
}

bool CMishrasOnslaughtCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 2, 0);
	return true;
}

//____________________________________________________________________________
//
CMomentofDefianceCard::CMomentofDefianceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Moment of Defiance"), CardType::Instant, nID)
{
	// Target creature gets +2/+1 and gains lifelink until end of turn. Draw a card.
	AddCreatureInstant(this, _T("2") BLACK_MANA_TEXT, Characteristic::Positive, &CMomentofDefianceCard::BeforePump);
}

bool CMomentofDefianceCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		PumpCreature(pCard, 2, 1);
		pCard->GetCardKeyword()->AddLifelink(TRUE);
	}
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
COverwhelmingRemorseCard::COverwhelmingRemorseCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Overwhelming Remorse"), CardType::Instant, nID)
{
	// This spell costs {1} less to cast for each creature card in your graveyard. Exile target creature or planeswalker. (one spell
	// for each reduction, as the reductions of Throne of Eldraine)
	for (int k = 0; k <= 4; ++k)
	{
		CString strCost = MakeCost(4 - k, BLACK_MANA_TEXT);
		CTargetSpell* pSpell = AddTargetInstant(this, (LPCTSTR)strCost, NewCreatureOrPlaneswalkerComparer(), Characteristic::Negative,
			&COverwhelmingRemorseCard::BeforeExile);
		if (k > 0)
			pSpell->SetMainSpell(FALSE);

		m_Reductions.push_back(CCountReduction(this, &CountYourCreatureCardsInGraveyard, k, k == 4));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(pSpell, CPlayableIfTrait::PlayableCallback(&m_Reductions.back(), &CCountReduction::IsPlayable)));
		pSpell->Add(cpTrait.GetPointer());
	}
}

bool COverwhelmingRemorseCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CPyrrhicBlastCard::CPyrrhicBlastCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Pyrrhic Blast"), CardType::Instant, nID)
{
	// As an additional cost to cast this spell, sacrifice a creature. Pyrrhic Blast deals damage equal to the sacrificed creature's
	// power to any target. Draw a card. (the power as Severed Strands in Guilds of Ravnica)
	counted_ptr<CTargetSpell> cpSpell(::CreateObject<CTargetSpell>(this, AbilityType::Instant, _T("3") RED_MANA_TEXT,
		NewCreatureOrPlaneswalkerComparer(), TRUE));
	cpSpell->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPyrrhicBlastCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CPyrrhicBlastCard::BeforeDamage(CAbilityAction* pAction)
{
	int nPower = 0;
	const CCountedCardContainer* pSacrificed = pAction->GetCostConfigEntry().GetSacrificeCards();
	if (pSacrificed && pSacrificed->GetSize() > 0)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pSacrificed->GetAt(0));
		if (pCreature)
			nPower = GET_INTEGER(pCreature->GetLastKnownPower());
	}
	if (nPower > 0)
		DealDamageToAnyTarget(this, pAction, nPower);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CScatterRayCard::CScatterRayCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Scatter Ray"), CardType::Instant, nID)
{
	// Counter target artifact or creature spell unless its controller pays {4}. (as Mana Leak)
	counted_ptr<CCounterSpell> cpSpell(
		::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT, NewArtifactOrCreatureComparer()));
	cpSpell->SetCanBeDenied();
	cpSpell->GetDenialCost().SetManaCost(_T("4"));
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CSternLessonCard::CSternLessonCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Stern Lesson"), CardType::Instant, nID)
{
	// Draw two cards, then discard a card. Create a tapped Powerstone token.
	AddInstant(this, _T("2") BLUE_MANA_TEXT, &CSternLessonCard::BeforeDraw);
}

bool CSternLessonCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	DiscardCards(GetGame(), pAction->GetController(), 1);
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CTawnossTinkeringCard::CTawnossTinkeringCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Tawnos's Tinkering"), CardType::Instant, nID)
{
	// Put two +1/+1 counters on target artifact, creature, or land you control. Untap that permanent. If it isn't a creature, it
	// becomes a 0/0 creature in addition to its other types. (as Animating Faerie; partial: it also becomes an artifact)
	CTargetSpell* pSpell = AddTargetInstant(this, _T("3") GREEN_MANA_TEXT,
		new CardTypeComparer(CardType::Artifact | CardType::Creature | CardType::_Land, false), Characteristic::Positive,
		&CTawnossTinkeringCard::BeforeCounters);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
}

bool CTawnossTinkeringCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (pCard->GetCardType().IsCreature())
		AddPlusCounter(pCard, 2);
	else
		AnimateArtifactWithCounters(pCard, pAction->GetController(), 2);
	if (pCard->GetOrientation()->IsTapped())
		CCardOrientationModifier(FALSE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CUnionoftheThirdPathCard::CUnionoftheThirdPathCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Union of the Third Path"), CardType::Instant, nID)
{
	// Draw a card, then you gain life equal to the number of cards in your hand.
	AddInstant(this, _T("2") WHITE_MANA_TEXT, &CUnionoftheThirdPathCard::BeforeDraw);
}

bool CUnionoftheThirdPathCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);
	int nCards = pController->GetZoneById(ZoneId::Hand)->GetSize();
	if (nCards > 0)
		GainLife(this, pController, nCards);
	return true;
}

//____________________________________________________________________________
//
CUnleashShellCard::CUnleashShellCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Unleash Shell"), CardType::Instant, nID)
{
	// Unleash Shell deals 5 damage to target creature or planeswalker and 2 damage to that permanent's controller.
	AddTargetInstant(this, _T("3") RED_MANA_TEXT RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), Characteristic::Negative,
		&CUnleashShellCard::BeforeDamage);
}

bool CUnleashShellCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	CPlayer* pController = pCard->GetController();
	DealDamageToCreatureOrPlaneswalker(this, pCard, 5);
	DealDamageToPlayer(this, pController, 2);
	return false;
}

//____________________________________________________________________________
//
CUrzasCommandCard::CUrzasCommandCard(CGame* pGame, UINT nID)
	: CStxCommandBase(pGame, _T("Urza's Command"), nID, TRUE)
{
	// Choose two -
	// * Creatures you don't control get -2/-0 until end of turn.
	// * Create a tapped Powerstone token.
	// * Create a tapped 0/0 colorless Construct artifact creature token with "This token gets +1/+1 for each artifact you control."
	// * Scry 1, then draw a card.
	// (as the Commands of Strixhaven; the Construct is the token of Karn, Scion of Urza)
	AddModeSpells(_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT);
}

LPCTSTR CUrzasCommandCard::GetModeText(int nMode) const
{
	switch (nMode)
	{
	case 0: return _T("Creatures you don't control get -2/-0");
	case 1: return _T("Create a tapped Powerstone");
	case 2: return _T("Create a tapped Construct");
	default: return _T("Scry 1, then draw a card");
	}
}

void CUrzasCommandCard::ApplyMode(int nMode, const CSubjectGroup& group, CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	switch (nMode)
	{
	case 0:
		PumpOpponentsCreatures(GetGame(), pController, -2, 0);
		break;
	case 1:
		CreateTappedPowerstones(GetGame(), pController, 1);
		break;
	case 2:
		{
			CCountedCardContainer tokens;
			CTokenCreationModifier(GetGame(), CONSTRUCT_C_TOKEN_NAME, CONSTRUCT_C_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pController);
			for (int i = 0; i < tokens.GetSize(); ++i)
				if (!tokens.GetAt(i)->GetOrientation()->IsTapped())
					CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
		}
		break;
	default:
		CScryModifier(GetGame(), 1, this).ApplyTo(pController);
		DrawCards(GetGame(), pController, 1);
		break;
	}
}

//____________________________________________________________________________
//
CUrzasRebuffCard::CUrzasRebuffCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Urza's Rebuff"), CardType::Instant, nID)
{
	// Choose one - Counter target spell.
	{
		counted_ptr<CCounterSpell> cpSpell(
			::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, new TrueCardComparer));
		cpSpell->SetAbilityText(_T("Counter target spell. Casts"));
		AddSpell(cpSpell.GetPointer());
	}

	// - Tap up to two target creatures.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, Characteristic::Negative, &CUrzasRebuffCard::BeforeTap);
	pSpell->GetTargeting()->SetSubjectCount(0, 2);
	pSpell->SetAbilityText(_T("Tap up to two target creatures. Casts"));
	pSpell->SetMainSpell(FALSE);
}

bool CUrzasRebuffCard::BeforeTap(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	GetCardTargets(pAction, cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Battlefield && !cards.GetAt(i)->GetOrientation()->IsTapped())
			CCardOrientationModifier(TRUE).ApplyTo(cards.GetAt(i));
	return false;
}

//____________________________________________________________________________
//
CWastefulHarvestCard::CWastefulHarvestCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Wasteful Harvest"), CardType::Instant, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CWastefulHarvestCard::OnSelected))
{
	// Mill five cards. You may put a permanent card from among the cards milled this way into your hand.
	AddInstant(this, _T("2") GREEN_MANA_TEXT, &CWastefulHarvestCard::BeforeMill);
}

bool CWastefulHarvestCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	CCountedCardContainer milled;
	for (int i = 0; i < 5 && i < pLibrary->GetSize(); ++i)
		milled.AddCard(pLibrary->GetAt(pLibrary->GetSize() - 1 - i), CardPlacement::Top);
	Mill(pController, 5);

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < milled.GetSize(); ++i)
	{
		CCard* pCard = milled.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard || (pCard->GetCardType() & (CardType::Instant | CardType::Sorcery)).Any())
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

void CWastefulHarvestCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
CWhirlingStrikeCard::CWhirlingStrikeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Whirling Strike"), CardType::Instant, nID)
{
	// Target creature gets +2/+0 and gains first strike and trample until end of turn.
	AddPumpInstant(this, _T("1") RED_MANA_TEXT, 2, 0, CreatureKeyword::FirstStrike | CreatureKeyword::Trample);
}

//____________________________________________________________________________
//
// White creatures of The Brothers' War

CAeronautCavalryCard::CAeronautCavalryCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Aeronaut Cavalry"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("4") WHITE_MANA_TEXT, Power(3), Life(4))
{
	// When this creature enters, put a +1/+1 counter on another target Soldier you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CAeronautCavalryCard::BeforeCounter, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Soldier), false));
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CAeronautCavalryCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
CAirliftChaplainCard::CAirliftChaplainCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Airlift Chaplain"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("2") WHITE_MANA_TEXT, Power(1), Life(1))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CAirliftChaplainCard::OnSelected))
{
	// When this creature enters, mill three cards. You may put a Plains card or a creature card with mana value 3 or less from
	// among the cards milled this way into your hand. If you don't, put a +1/+1 counter on this creature.
	AddEnterTrigger(this, &CAirliftChaplainCard::BeforeMill);
}

bool CAirliftChaplainCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	CCountedCardContainer milled;
	for (int i = 0; i < 3 && i < pLibrary->GetSize(); ++i)
		milled.AddCard(pLibrary->GetAt(pLibrary->GetSize() - 1 - i), CardPlacement::Top);
	Mill(pController, 3);

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < milled.GetSize(); ++i)
	{
		CCard* pCard = milled.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		BOOL bPlains = (pCard->GetCardType() & CardType::Plains).Any();
		BOOL bCreature = pCard->GetCardType().IsCreature() && pCard->GetConvertedManaCost() <= 3;
		if (!bPlains && !bCreature)
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into your hand"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.empty())
	{
		if (GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(this, 1);
		return true;
	}
	SelectionEntry entry;
	entry.dwContext = 0;
	entry.strText = _T("Put a +1/+1 counter on this creature instead");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CAirliftChaplainCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		else if (GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(this, 1);
	}
}

//____________________________________________________________________________
//
CAmbushParatrooperCard::CAmbushParatrooperCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Ambush Paratrooper"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(2))
{
	GetCardKeyword()->AddFlash(FALSE);

	// {5}: Creatures you control get +1/+1 until end of turn.
	AddSelfAbility(this, _T("5"), _T("Creatures you control get +1/+1 until end of turn. Activates"), &CAmbushParatrooperCard::BeforePump);
}

bool CAmbushParatrooperCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 1);
	return true;
}

//____________________________________________________________________________
//
CGreatDesertProspectorCard::CGreatDesertProspectorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Great Desert Prospector"), CardType::Creature, CREATURE_TYPE2(Human, Artificer), nID,
		_T("4") WHITE_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, create a tapped Powerstone token for each other creature you control.
	AddEnterTrigger(this, &CGreatDesertProspectorCard::BeforePowerstones);
}

bool CGreatDesertProspectorCard::BeforePowerstones(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	int nOthers = 0;
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i) != this)
			++nOthers;
	CreateTappedPowerstones(GetGame(), pAction->GetController(), nOthers);
	return true;
}

//____________________________________________________________________________
//
CLoranDiscipleofHistoryCard::CLoranDiscipleofHistoryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Loran, Disciple of History"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Artificer), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(3))
{
	// Whenever Loran or another legendary creature you control enters, return target artifact card from your graveyard to your hand.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Legendary, false));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->GetTargeting().SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLoranDiscipleofHistoryCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CLoranDiscipleofHistoryCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CLoranoftheThirdPathCard::CLoranoftheThirdPathCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Loran of the Third Path"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Artificer), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(1))
{
	GetCreatureKeyword()->AddVigilance(FALSE);

	// When Loran enters, destroy up to one target artifact or enchantment.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CLoranoftheThirdPathCard::BeforeDestroy, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(
		new OrCardComparer(new CardTypeComparer(CardType::Artifact, false), new CardTypeComparer(CardType::_Enchantment, false)));
	pTargeting->SetSubjectCount(0, 1);

	// {T}: You and target opponent each draw a card.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), FALSE_CARD_COMPARER, TRUE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetIncludeOpponentPlayersOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLoranoftheThirdPathCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CLoranoftheThirdPathCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		DestroyPermanent(pCard, pAction->GetController());
	return false;
}

bool CLoranoftheThirdPathCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (pOpponent)
		DrawCards(GetGame(), pOpponent, 1);
	return false;
}

//____________________________________________________________________________
//
CMyrelShieldofArgiveCard::CMyrelShieldofArgiveCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Myrel, Shield of Argive"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Soldier), nID,
		_T("3") WHITE_MANA_TEXT, Power(3), Life(4))
	, m_PermanentFilter(_T("an artifact, creature, or enchantment"), _T("artifacts, creatures, and enchantments"),
		new OrCardComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false),
			new CardTypeComparer(CardType::_Enchantment, false)))
	, m_DuringYourTurn(this)
{
	// During your turn, your opponents can't cast spells or activate abilities of artifacts, creatures, or enchantments. (as
	// Linvala, Keeper of Silence, only during your turn as Sorin, Vengeful Bloodlord)
	{
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::CantPlaySpells, (int)CCardFilter::GetFilter(_T("cards"))));
		cpAbility->SetAffectOpponentsOnly();
		AddAbility(cpAbility.GetPointer());
		m_DuringYourTurn.Add(cpAbility.GetPointer());
	}
	{
		counted_ptr<CPlayerEffectEnchantment> cpAbility(
			::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::CantPlayActivatedAbilities, (int)&m_PermanentFilter));
		cpAbility->SetAffectOpponentsOnly();
		AddAbility(cpAbility.GetPointer());
		m_DuringYourTurn.Add(cpAbility.GetPointer());
	}
	m_DuringYourTurn.AddTurnTriggers();

	// Whenever Myrel attacks, create X 1/1 colorless Soldier artifact creature tokens, where X is the number of Soldiers you control.
	AddSelfAttackTrigger(this, &CMyrelShieldofArgiveCard::BeforeTokens);
}

bool CMyrelShieldofArgiveCard::BeforeTokens(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CreateTokens(GetGame(), pController, SOLDIER_AC_TOKEN_NAME_BRO, SOLDIER_AC_TOKEN_ID_BRO, CountType(pController, CREATURE_TYPE(Soldier)));
	return true;
}

//____________________________________________________________________________
//
CPhalanxVanguardCard::CPhalanxVanguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Phalanx Vanguard"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
{
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Whenever an artifact you control enters, this creature gets +1/+0 until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPhalanxVanguardCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CPhalanxVanguardCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 1, 0);
	return true;
}

//____________________________________________________________________________
//
CPowerstoneEngineerCard::CPowerstoneEngineerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Powerstone Engineer"), CardType::Creature, CREATURE_TYPE2(Human, Artificer), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(1))
{
	// When this creature dies, create a tapped Powerstone token.
	AddDiesTrigger(this, &CPowerstoneEngineerCard::BeforePowerstone);
}

bool CPowerstoneEngineerCard::BeforePowerstone(CAbilityAction* pAction)
{
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CRecruitmentOfficerCard::CRecruitmentOfficerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Recruitment Officer"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		WHITE_MANA_TEXT, Power(2), Life(1))
	, m_CreatureFilter(_T("a creature card with mana value 3 or less"), _T("creature cards with mana value 3 or less"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new ConvertedManaCostComparer<std::less_equal<int> >(3)))
{
	// {3}{W}: Look at the top four cards of your library. You may reveal a creature card with mana value 3 or less from among them
	// and put it into your hand. Put the rest on the bottom of your library in a random order. (partial: not in a random order)
	AddSelfAbility(this, _T("3") WHITE_MANA_TEXT, _T("Look at the top four cards of your library. Activates"),
		&CRecruitmentOfficerCard::BeforeLook);
}

bool CRecruitmentOfficerCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 4, 0, 1, &m_CreatureFilter);
	return true;
}

//____________________________________________________________________________
//
CRescueRetrieverCard::CRescueRetrieverCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rescue Retriever"), CardType::Creature, CREATURE_TYPE2(Dog, Soldier), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, put a +1/+1 counter on each other Soldier you control.
	AddEnterTrigger(this, &CRescueRetrieverCard::BeforeCounters);

	// Prevent all damage that would be dealt to other attacking Soldiers you control. (partial: only the combat damage)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(
				new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Soldier), false), new AttackingCreatureComparer),
				new NegateCardComparer(new SpecificCardComparer(this))),
			Power(+0), Life(+0), CreatureKeyword::PreventAllCombatDamage));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

bool CRescueRetrieverCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer soldiers;
	GetCreaturesOfType(GetGame(), pAction->GetController(), CREATURE_TYPE(Soldier), soldiers);
	for (int i = 0; i < soldiers.GetSize(); ++i)
		if (soldiers.GetAt(i) != this)
			AddPlusCounter(soldiers.GetAt(i), 1);
	return true;
}

//____________________________________________________________________________
//
CSiegeVeteranCard::CSiegeVeteranCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Siege Veteran"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
{
	// At the beginning of combat on your turn, put a +1/+1 counter on target creature you control.
	CTargeting* pTargeting = AddStepTargetTrigger<CSiegeVeteranCard>(this, NodeId::BeginningOfCombatStep, NULL,
		&CSiegeVeteranCard::BeforeCounter, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	// Whenever another nontoken Soldier you control dies, create a 1/1 colorless Soldier artifact creature token.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Soldier), false));
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddNegateComparer(new CardTypeComparer(CardType::Token, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSiegeVeteranCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSiegeVeteranCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool CSiegeVeteranCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

bool CSiegeVeteranCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this;
}

bool CSiegeVeteranCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SOLDIER_AC_TOKEN_NAME_BRO, SOLDIER_AC_TOKEN_ID_BRO, 1);
	return true;
}

//____________________________________________________________________________
//
CSurvivorofKorlisCard::CSurvivorofKorlisCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Survivor of Korlis"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		WHITE_MANA_TEXT, Power(1), Life(1))
	, m_SelfFilter(_T("this card"), _T("this card"), new SpecificCardComparer(this))
{
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// {1}{W}, Exile this card from your graveyard: Scry 2. (the exile cost as Bone Dragon in M19)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") WHITE_MANA_TEXT));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_SelfFilter);
	cpAbility->SetAbilityText(_T("Scry 2. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSurvivorofKorlisCard::BeforeScry));
	AddAbility(cpAbility.GetPointer());
}

bool CSurvivorofKorlisCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CThopterArchitectCard::CThopterArchitectCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Thopter Architect"), CardType::Creature, CREATURE_TYPE2(Human, Artificer), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(3))
{
	// Whenever an artifact you control enters, target creature gains flying until end of turn.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThopterArchitectCard::BeforeFlying));
	AddAbility(cpAbility.GetPointer());
}

bool CThopterArchitectCard::BeforeFlying(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 0, 0, CreatureKeyword::Flying);
	return false;
}

//____________________________________________________________________________
//
CWarlordsEliteCard::CWarlordsEliteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Warlord's Elite"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") WHITE_MANA_TEXT, Power(4), Life(4))
	, m_TapFilter(_T("an untapped artifact, creature, or land you control"), _T("untapped artifacts, creatures, and lands you control"),
		new CardTypeComparer(CardType::Artifact | CardType::Creature | CardType::_Land, false))
{
	m_TapFilter.AddNegateComparer(new TappedComparer);

	// As an additional cost to cast this spell, tap two untapped artifacts, creatures, and/or lands you control. (as Kumena)
	GetSpells().GetAt(0)->GetCost().AddTapCardCost(2, &m_TapFilter);
}

//____________________________________________________________________________
//
CYotianMedicCard::CYotianMedicCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Yotian Medic"), CardType::Creature, CREATURE_TYPE3(Human, Cleric, Soldier), nID,
		_T("2") WHITE_MANA_TEXT, Power(1), Life(4))
{
	GetCardKeyword()->AddLifelink(FALSE);
}

//____________________________________________________________________________
//
// Green creatures of The Brothers' War

#define ELEMENTAL_BB_TOKEN_NAME_BRO		_T("Elemental (BB)")
#define ELEMENTAL_BB_TOKEN_ID_BRO		64168

CAlloyAnimistCard::CAlloyAnimistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Alloy Animist"), CardType::Creature, CREATURE_TYPE2(Human, Druid), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
{
	// {2}{G}: Until end of turn, target noncreature artifact you control becomes a 4/4 artifact creature.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") GREEN_MANA_TEXT,
			new AndCardComparer(new CardTypeComparer(CardType::Artifact, false), new NegateCardComparer(new AnyCreatureComparer)), FALSE));
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAlloyAnimistCard::BeforeAnimate));
	AddAbility(cpAbility.GetPointer());
}

bool CAlloyAnimistCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield || pCard->GetIsAlsoA() || pCard->GetCardType().IsCreature())
		return false;

	// (as Tezzeret, Cruel Machinist in M19: an IsAlsoA removed in the cleanup step, with base power and toughness 4/4)
	CCardIsAlsoAModifier* pAnimate = new CCardIsAlsoAModifier(ANIMATED_ARTIFACT_B_TOKEN_NAME, ANIMATED_ARTIFACT_B_TOKEN_ID, pAction->GetController());
	CScheduledCardModifier pRemove = CScheduledCardModifier(GetGame(), pAnimate,
		TurnNumberDelta(-1), NodeId::CleanupStep2, true, CScheduledCardModifier::Operation::RemoveFromLater);
	pAnimate->ApplyTo(pCard);
	pRemove.ApplyTo(pCard);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard->GetIsAlsoA());
	if (pCreature)
	{
		pCreature->SetPrintedPower(Power(4));
		pCreature->SetPrintedToughness(Life(4));
	}
	return false;
}

//____________________________________________________________________________
//
CArgothianOpportunistCard::CArgothianOpportunistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Argothian Opportunist"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, create a tapped Powerstone token.
	AddEnterTrigger(this, &CArgothianOpportunistCard::BeforePowerstone);
}

bool CArgothianOpportunistCard::BeforePowerstone(CAbilityAction* pAction)
{
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CArgothianSpriteCard::CArgothianSpriteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Argothian Sprite"), CardType::Creature, CREATURE_TYPE(Faerie), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_BlockerFilter(_T("a nonartifact creature"), _T("nonartifact creatures"),
		new NegateCardComparer(new CardTypeComparer(CardType::Artifact, false)))
{
	// This creature can't be blocked by artifact creatures. (the filter of the creatures that can block it, as Giltgrove Stalker)
	GetCreatureKeyword()->AddUnblockable(FALSE, &m_BlockerFilter);

	// {7}: Put two +1/+1 counters on this creature.
	AddSelfAbility(this, _T("7"), _T("Put two +1/+1 counters on this creature. Activates"), &CArgothianSpriteCard::BeforeCounters);
}

bool CArgothianSpriteCard::BeforeCounters(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 2);
	return true;
}

//____________________________________________________________________________
//
CBlanchwoodProwlerCard::CBlanchwoodProwlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blanchwood Prowler"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(1))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CBlanchwoodProwlerCard::OnSelected))
{
	// When this creature enters, mill three cards. You may put a land card from among the cards milled this way into your hand. If
	// you don't, put a +1/+1 counter on this creature. (as Airlift Chaplain)
	AddEnterTrigger(this, &CBlanchwoodProwlerCard::BeforeMill);
}

bool CBlanchwoodProwlerCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	CCountedCardContainer milled;
	for (int i = 0; i < 3 && i < pLibrary->GetSize(); ++i)
		milled.AddCard(pLibrary->GetAt(pLibrary->GetSize() - 1 - i), CardPlacement::Top);
	Mill(pController, 3);

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < milled.GetSize(); ++i)
	{
		CCard* pCard = milled.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard || !pCard->GetCardType().IsLand())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into your hand"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.empty())
	{
		if (GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(this, 1);
		return true;
	}
	SelectionEntry entry;
	entry.dwContext = 0;
	entry.strText = _T("Put a +1/+1 counter on this creature instead");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CBlanchwoodProwlerCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		else if (GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(this, 1);
	}
}

//____________________________________________________________________________
//
CBurrowingRazormawCard::CBurrowingRazormawCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Burrowing Razormaw"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("2") GREEN_MANA_TEXT, Power(4), Life(2))
{
	// When this creature dies, mill four cards.
	AddDiesTrigger(this, &CBurrowingRazormawCard::BeforeMill);
}

bool CBurrowingRazormawCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 4);
	return true;
}

//____________________________________________________________________________
//
CCitanulStalwartCard::CCitanulStalwartCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Citanul Stalwart"), CardType::Creature, CREATURE_TYPE3(Elf, Druid, Soldier), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
	, m_TapFilter(_T("another untapped artifact or creature you control"), _T("other untapped artifacts or creatures you control"),
		new AndCardComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false),
			new NegateCardComparer(new SpecificCardComparer(this))))
{
	m_TapFilter.AddNegateComparer(new TappedComparer);

	// {T}, Tap an untapped artifact or creature you control: Add one mana of any color.
	LPCTSTR mana[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddTapCardCost(1, &m_TapFilter);
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CGaeasCourserCard::CGaeasCourserCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gaea's Courser"), CardType::Creature, CREATURE_TYPE2(Centaur, Soldier), nID,
		_T("4") GREEN_MANA_TEXT, Power(4), Life(5))
{
	// Whenever this creature attacks, if there are three or more creature cards in your graveyard, draw a card. (partial: the
	// condition is checked as it resolves)
	AddSelfAttackTrigger(this, &CGaeasCourserCard::BeforeDraw);
}

bool CGaeasCourserCard::BeforeDraw(CAbilityAction* pAction)
{
	if (CountCreatureCardsInGraveyard(pAction->GetController()) >= 3)
		DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CGnarlrootPallbearerCard::CGnarlrootPallbearerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gnarlroot Pallbearer"), CardType::Creature, CREATURE_TYPE2(Treefolk, Druid), nID,
		_T("4") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(5))
{
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, target creature gets +X/+X until end of turn, where X is the number of creature cards in your
	// graveyard.
	AddEnterTargetTrigger(this, &CGnarlrootPallbearerCard::BeforePump, false, Characteristic::Positive);
}

bool CGnarlrootPallbearerCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nX = CountCreatureCardsInGraveyard(pAction->GetController());
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nX > 0)
		PumpCreature(pCard, nX, nX);
	return false;
}

//____________________________________________________________________________
//
CGwennaEyesofGaeaCard::CGwennaEyesofGaeaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gwenna, Eyes of Gaea"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Elf, Druid, Scout), nID,
		_T("2") GREEN_MANA_TEXT, Power(2), Life(3))
{
	// {T}: Add two mana in any combination of colors. Spend this mana only to cast creature spells or activate abilities of creature
	// sources. (one ability for each combination; partial: the mana has no restriction)
	AddTwoColorsManaAbilities(this, _T(""), FALSE);
	LPCTSTR doubles[] = { WHITE_MANA_TEXT WHITE_MANA_TEXT, BLUE_MANA_TEXT BLUE_MANA_TEXT, BLACK_MANA_TEXT BLACK_MANA_TEXT,
		RED_MANA_TEXT RED_MANA_TEXT, GREEN_MANA_TEXT GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
		AddTapManaAbility(this, doubles[i]);

	// Whenever you cast a creature spell with power 5 or greater, put a +1/+1 counter on Gwenna and untap it.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGwennaEyesofGaeaCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGwennaEyesofGaeaCard::BeforeUntap));
	AddAbility(cpAbility.GetPointer());
}

bool CGwennaEyesofGaeaCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	return pCreature && GET_INTEGER(pCreature->GetPower()) >= 5;
}

bool CGwennaEyesofGaeaCard::BeforeUntap(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	AddPlusCounter(this, 1);
	if (GetOrientation()->IsTapped())
		CCardOrientationModifier(FALSE).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CHoardingRecluseCard::CHoardingRecluseCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hoarding Recluse"), CardType::Creature, CREATURE_TYPE(Spider), nID,
		_T("3") GREEN_MANA_TEXT, Power(2), Life(3))
{
	GetCreatureKeyword()->AddReach(FALSE);
	GetCardKeyword()->AddDeathtouch(FALSE);

	// When this creature dies, put up to one other target card from a graveyard on the bottom of its owner's library.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CHoardingRecluseCard::BeforeBottom, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetSubjectCount(0, 1);
}

bool CHoardingRecluseCard::BeforeBottom(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others, pAction->GetController());
		pModifier.SetToTop(FALSE);
		pModifier.ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CPerimeterPatrolCard::CPerimeterPatrolCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Perimeter Patrol"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Whenever an artifact you control enters, this creature gets +1/+0 until end of turn. (as Phalanx Vanguard)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPerimeterPatrolCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CPerimeterPatrolCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 1, 0);
	return true;
}

//____________________________________________________________________________
//
CSarinthSteelseekerCard::CSarinthSteelseekerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sarinth Steelseeker"), CardType::Creature, CREATURE_TYPE3(Human, Artificer, Scout), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(2))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSarinthSteelseekerCard::OnSelected))
{
	// Whenever an artifact you control enters, look at the top card of your library. If it's a land card, you may reveal it and put
	// it into your hand. If you don't put the card into your hand, you may put it into your graveyard.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSarinthSteelseekerCard::BeforeLook));
	AddAbility(cpAbility.GetPointer());
}

bool CSarinthSteelseekerCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;
	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);

	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.cpAssociatedCard = pTop;
	if (pTop->GetCardType().IsLand())
	{
		entry.dwContext = 1;
		entry.strText.Format(_T("Put %s into your hand"), pTop->GetCardName(TRUE));
		entries.push_back(entry);
	}
	entry.dwContext = 2;
	entry.strText.Format(_T("Put %s into your graveyard"), pTop->GetCardName(TRUE));
	entries.push_back(entry);
	entry.dwContext = 3;
	entry.strText.Format(_T("Leave %s on top of your library"), pTop->GetCardName(TRUE));
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController, (DWORD)pTop);
	return true;
}

void CSarinthSteelseekerCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pTop = (CCard*)dwContext1;
	if (!pTop || pTop->GetZoneId() != ZoneId::Library)
		return;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
			CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pTop);
		else if (it->dwContext == 2)
			CMoveCardModifier(ZoneId::Library, ZoneId::Graveyard, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pTop);
	}
}

//____________________________________________________________________________
//
CTeethingWurmletCard::CTeethingWurmletCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Teething Wurmlet"), CardType::Creature, CREATURE_TYPE(Wurm), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
	, m_nCounterTurn(-1)
{
	// This creature has deathtouch as long as you control three or more artifacts. (a condition as "as long as you control a
	// planeswalker Teferi")
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new SpecificCardComparer(this), Power(+0), Life(+0)));
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Deathtouch);
		cpAbility->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);
		cpAbility->SetConditionWork();
		cpAbility->GetConditionFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
		cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
		cpAbility->SetConditionValue(3);
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever an artifact you control enters, you gain 1 life. If this is the first time this ability has resolved this turn, put a
	// +1/+1 counter on this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTeethingWurmletCard::BeforeGain));
	AddAbility(cpAbility.GetPointer());
}

bool CTeethingWurmletCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	if (m_nCounterTurn != GetGame()->GetGameTurnNumber())
	{
		m_nCounterTurn = GetGame()->GetGameTurnNumber();
		if (GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(this, 1);
	}
	return true;
}

//____________________________________________________________________________
//
CTitaniaVoiceofGaeaCard::CTitaniaVoiceofGaeaCard(CGame* pGame, UINT nID)
	: CMeldCreatureCard(pGame, _T("Titania, Voice of Gaea"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Elemental), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(4), Power(0), Life(0), _T("Titania, Gaea Incarnate"))
	, m_nTurn(-1)
	, m_nStackSize(-1)
	, m_nTopActionID(-1)
	, m_nNode(-1)
	, m_bApplied(FALSE)
{
	GetCreatureKeyword()->AddReach(FALSE);

	// Titania, Gaea Incarnate: legendary Elemental Avatar with reach, vigilance, trample and haste (as Hanweir, the Writhing Township)
	AddCreatureModifier(new CCreatureTypeModifier(SingleCreatureType::Avatar, TRUE));
	SetSecondFaceKeywords(this, CreatureKeyword::Vigilance | CreatureKeyword::Trample | CreatureKeyword::Haste, CreatureKeyword::Null);

	// Whenever one or more land cards are put into your graveyard from anywhere, you gain 2 life. (the cards put together trigger it
	// once, as Fuming Effigy)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Graveyard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTitaniaVoiceofGaeaCard::SetLandsContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTitaniaVoiceofGaeaCard::BeforeGain));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your upkeep, if there are four or more land cards in your graveyard and you both own and control Titania,
	// Voice of Gaea and a land named Argoth, Sanctum of Nature, exile them, then meld them into Titania, Gaea Incarnate.
	AddStepTrigger(this, NodeId::UpkeepStep, false, &CTitaniaVoiceofGaeaCard::SetMeldContext, &CTitaniaVoiceofGaeaCard::BeforeMeld);

	// Titania, Gaea Incarnate: Titania's power and toughness are each equal to the number of lands you control. (the base power and
	// toughness, updated without the stack as a permanent enters or leaves the battlefield, as CDmuDomainStatSupport)
	m_PowerModifier.SetToBase(TRUE);
	m_PowerModifier.SetReplacement(TRUE);
	m_PowerModifier.SetOneTurnOnly(FALSE);
	m_LifeModifier.SetToBase(TRUE);
	m_LifeModifier.SetReplacement(TRUE);
	m_LifeModifier.SetOneTurnOnly(FALSE);
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		ZoneId from[] = { ZoneId::_AllZones, ZoneId::Battlefield };
		ZoneId to[] = { ZoneId::Battlefield, ZoneId::_AllZones };
		for (int i = 0; i < 2; ++i)
		{
			counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, from[i], to[i]));
			cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
			cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
			cpAbility->SetSkipStack(TRUE);
			cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTitaniaVoiceofGaeaCard::SetStatsContext));
			AddAbility(cpAbility.GetPointer());
		}
	}

	// Titania, Gaea Incarnate: When Titania enters, return all land cards from your graveyard to the battlefield tapped.
	AddEnterIfTrigger(this, &CTitaniaVoiceofGaeaCard::SetMeldedEnterContext, &CTitaniaVoiceofGaeaCard::BeforeReturnLands);

	// Titania, Gaea Incarnate: {3}{G}: Put four +1/+1 counters on target land you control. It becomes a 0/0 Elemental creature with
	// haste. It's still a land. (only with the melded face; the land is animated for good with an IsAlsoA)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAnimate(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("3") GREEN_MANA_TEXT, new CardTypeComparer(CardType::_Land, false), FALSE));
	cpAnimate->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAnimate->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAnimate->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTitaniaVoiceofGaeaCard::BeforeAnimate));
	AddFaceTrait(cpAnimate.GetPointer(), this, SecondFaceCallback(this));
	AddAbility(cpAnimate.GetPointer());
}

bool CTitaniaVoiceofGaeaCard::SetLandsContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (GetOrientation()->IsSecondFaced())
		return false;
	return IsNewGraveyardLeave(GetGame(), m_nTurn, m_nStackSize, m_nTopActionID, m_nNode);
}

bool CTitaniaVoiceofGaeaCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

bool CTitaniaVoiceofGaeaCard::SetMeldContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (GetOrientation()->IsSecondFaced())
		return false;
	CPlayer* pController = GetController();
	int nLands = CCardFilter::GetFilter(_T("lands"))->CountIncluded(pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer());
	return nLands >= 4 && FindMeldPartner(pController, _T("Argoth, Sanctum of Nature")) != NULL;
}

bool CTitaniaVoiceofGaeaCard::BeforeMeld(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nLands = CCardFilter::GetFilter(_T("lands"))->CountIncluded(pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer());
	if (nLands >= 4)
		ExileAndMeld(this, _T("Argoth, Sanctum of Nature"), pController);
	return true;
}

bool CTitaniaVoiceofGaeaCard::SetMeldedEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetOrientation()->IsSecondFaced() ? true : false;
}

bool CTitaniaVoiceofGaeaCard::BeforeReturnLands(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	CCountedCardContainer lands;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
		if (pGraveyard->GetAt(i)->GetCardType().IsLand())
			lands.AddCard(pGraveyard->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < lands.GetSize(); ++i)
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController);
		pModifier.SetTapped(TRUE);
		pModifier.ApplyTo(lands.GetAt(i));
	}
	return true;
}

bool CTitaniaVoiceofGaeaCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pLand = GetFirstCardTarget(pAction);
	if (!pLand || pLand->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (pLand->GetCardType().IsCreature())
	{
		AddPlusCounter(pLand, 4);
		return false;
	}
	if (pLand->GetIsAlsoA())
		return false;

	// (an IsAlsoA 0/0 Elemental, with the counters and haste on the creature, as Crawling Barrens and AnimateArtifactWithCounters)
	CCardIsAlsoAModifier(ELEMENTAL_BB_TOKEN_NAME_BRO, ELEMENTAL_BB_TOKEN_ID_BRO, pAction->GetController()).ApplyTo(pLand);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pLand->GetIsAlsoA());
	if (pCreature)
	{
		pCreature->GetCreatureKeyword()->AddHaste(FALSE);
		AddPlusCounter(pCreature, 4);
	}
	return false;
}

bool CTitaniaVoiceofGaeaCard::SetStatsContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	UpdateStats();
	return false;
}

void CTitaniaVoiceofGaeaCard::UpdateStats() const
{
	if (GetZoneId() != ZoneId::Battlefield)
	{
		m_bApplied = FALSE;
		return;
	}
	CCreatureCard* pThis = const_cast<CTitaniaVoiceofGaeaCard*>(this);
	if (m_bApplied)
	{
		m_PowerModifier.RemoveFrom(pThis);
		m_LifeModifier.RemoveFrom(pThis);
		m_bApplied = FALSE;
	}
	if (!GetOrientation()->IsSecondFaced())
		return;

	int nLands = CCardFilter::GetFilter(_T("lands"))->CountIncluded(GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	m_PowerModifier.SetPowerDelta(Power(nLands));
	m_PowerModifier.ApplyTo(pThis);
	m_LifeModifier.SetLifeDelta(Life(nLands));
	m_LifeModifier.ApplyTo(pThis);
	m_bApplied = TRUE;
}

// Melded face of Titania, Voice of Gaea and Argoth, Sanctum of Nature: its abilities are in CTitaniaVoiceofGaeaCard
CTitaniaGaeaIncarnateCard::CTitaniaGaeaIncarnateCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Titania, Gaea Incarnate"), CardType::_LegendaryCreature, CREATURE_TYPE2(Elemental, Avatar), nID,
		_T(""), Power(0), Life(0), Power(3), Life(4), _T("Titania, Voice of Gaea"))
{
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);
}

//____________________________________________________________________________
//
CTomakulHonorGuardCard::CTomakulHonorGuardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tomakul Honor Guard"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") GREEN_MANA_TEXT, Power(3), Life(1))
	, m_Ward(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));
}

//____________________________________________________________________________
//
// Red creatures of The Brothers' War

CConscriptedInfantryCard::CConscriptedInfantryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Conscripted Infantry"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(1))
{
	// When this creature dies, create a 1/1 colorless Soldier artifact creature token.
	AddDiesTrigger(this, &CConscriptedInfantryCard::BeforeToken);
}

bool CConscriptedInfantryCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SOLDIER_AC_TOKEN_NAME_BRO, SOLDIER_AC_TOKEN_ID_BRO, 1);
	return true;
}

//____________________________________________________________________________
//
CDwarvenForgeChanterCard::CDwarvenForgeChanterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Dwarven Forge-Chanter"), CardType::Creature, CREATURE_TYPE2(Dwarf, Wizard), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(3))
	, m_Ward(this)
{
	// Ward-Pay 2 life.
	m_Ward.SetLifeCost(2);

	// Prowess
	AddProwess(this);
}

//____________________________________________________________________________
//
CFallajiChaindancerCard::CFallajiChaindancerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fallaji Chaindancer"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("3") RED_MANA_TEXT, Power(2), Life(4))
{
	// {2}: This creature gains double strike until end of turn.
	AddSelfAbility(this, _T("2"), _T("This creature gains double strike until end of turn. Activates"),
		&CFallajiChaindancerCard::BeforeDoubleStrike);
}

bool CFallajiChaindancerCard::BeforeDoubleStrike(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 0, 0, CreatureKeyword::DoubleStrike);
	return true;
}

//____________________________________________________________________________
//
CGiantCindermawCard::CGiantCindermawCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Giant Cindermaw"), CardType::Creature, CREATURE_TYPE2(Dinosaur, Beast), nID,
		_T("2") RED_MANA_TEXT, Power(4), Life(3))
{
	GetCreatureKeyword()->AddTrample(FALSE);

	// Players can't gain life. (as Knight of Dusk's Shadow in Dominaria United, for every player)
	counted_ptr<CPlayerEffectEnchantment> cpAbility(
		::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::CantGainLife));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CGoblinBlastRunnerCard::CGoblinBlastRunnerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Goblin Blast-Runner"), CardType::Creature, CREATURE_TYPE(Goblin), nID,
		RED_MANA_TEXT, Power(1), Life(2))
	, m_nSacrificeTurn(-1)
	, m_nBonusTurn(-1)
{
	// This creature gets +2/+0 and has menace as long as you sacrificed a permanent this turn. (the bonus until end of turn when you
	// sacrifice a permanent, or when it enters if you already did; the sacrifices are remembered from any zone, without triggering)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::_AllZones, FALSE, TRUE, FALSE));
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGoblinBlastRunnerCard::SetSacrificeContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGoblinBlastRunnerCard::SetEnterContext));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CGoblinBlastRunnerCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Sacrifice)
		return false;
	m_nSacrificeTurn = GetGame()->GetGameTurnNumber();
	ApplyBonus();
	return false;
}

bool CGoblinBlastRunnerCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nBonusTurn = -1;
	if (m_nSacrificeTurn == GetGame()->GetGameTurnNumber())
		ApplyBonus();
	return false;
}

void CGoblinBlastRunnerCard::ApplyBonus() const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (GetZoneId() != ZoneId::Battlefield || m_nBonusTurn == nTurn)
		return;
	m_nBonusTurn = nTurn;
	PumpCreature(const_cast<CGoblinBlastRunnerCard*>(this), 2, 0, CreatureKeyword::CantBeBlockedBy1);
}

//____________________________________________________________________________
//
CHornedStoneseekerCard::CHornedStoneseekerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Horned Stoneseeker"), CardType::Creature, CREATURE_TYPE(Lizard), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// When this creature enters, create a tapped Powerstone token.
	AddEnterTrigger(this, &CHornedStoneseekerCard::BeforePowerstone);

	// When this creature leaves the battlefield, sacrifice a Powerstone.
	AddLeaveTrigger(this, &CHornedStoneseekerCard::BeforeSacrifice);
}

bool CHornedStoneseekerCard::BeforePowerstone(CAbilityAction* pAction)
{
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CHornedStoneseekerCard::BeforeSacrifice(CAbilityAction* pAction)
{
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Battlefield, 1, 1, CCardFilter::GetFilter(_T("Powerstones")),
		ZoneId::Graveyard, MoveType::Sacrifice);
	return true;
}

//____________________________________________________________________________
//
CMishraExcavationProdigyCard::CMishraExcavationProdigyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mishra, Excavation Prodigy"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Artificer), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(1))
	, m_nTurn(-1)
{
	GetCreatureKeyword()->AddHaste(FALSE);

	// {1}, {T}, Discard a card: Draw a card.
	{
		counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("1"), 1));
		cpAbility->AddTapCost();
		cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you discard one or more artifact cards, add {R}{R}. This ability triggers only once each turn.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardDiscarded > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMishraExcavationProdigyCard::SetDiscardContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMishraExcavationProdigyCard::BeforeMana));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CMishraExcavationProdigyCard::SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
	CPlayer* pByPlayer) const
{
	if (!pCard || !pCard->GetCardType().IsArtifact() || pPlayer != GetController() || m_nTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CMishraExcavationProdigyCard::BeforeMana(CAbilityAction* pAction)
{
	CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(RED_MANA_TEXT RED_MANA_TEXT)).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CPenregonStrongbullCard::CPenregonStrongbullCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Penregon Strongbull"), CardType::Creature, CREATURE_TYPE(Minotaur), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3))
{
	// {1}, Sacrifice an artifact: This creature gets +1/+1 until end of turn and deals 1 damage to each opponent.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("artifacts")));
	cpAbility->SetAbilityText(_T("This creature gets +1/+1 and deals 1 damage to each opponent. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPenregonStrongbullCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CPenregonStrongbullCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 1, 1);
	DamageEachOpponent(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CRocHunterCard::CRocHunterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Roc Hunter"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") RED_MANA_TEXT, Power(3), Life(1))
{
	GetCreatureKeyword()->AddReach(FALSE);
}

//____________________________________________________________________________
//
CSardianCliffstomperCard::CSardianCliffstomperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sardian Cliffstomper"), CardType::Creature, CREATURE_TYPE2(Minotaur, Barbarian), nID,
		_T("1") RED_MANA_TEXT, Power(0), Life(4))
{
	// As long as it's your turn and you control four or more Mountains, this creature gets +X/+0, where X is the number of Mountains
	// you control. (partial: the bonus is given until end of turn at the beginning of combat on your turn, without the stack)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::BeginningOfCombatStep));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetSkipStack(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSardianCliffstomperCard::SetCombatContext));
	AddAbility(cpAbility.GetPointer());
}

bool CSardianCliffstomperCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (GetZoneId() != ZoneId::Battlefield || GetGame()->GetActivePlayer() != GetController())
		return false;
	int nMountains = CCardFilter::GetFilter(_T("Mountains"))->CountIncluded(GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer());
	if (nMountains >= 4)
		PumpCreature(const_cast<CSardianCliffstomperCard*>(this), nMountains, 0);
	return false;
}

//____________________________________________________________________________
//
CTomakulScrapsmithCard::CTomakulScrapsmithCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tomakul Scrapsmith"), CardType::Creature, CREATURE_TYPE2(Human, Artificer), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(1))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTomakulScrapsmithCard::OnSelected))
{
	// When this creature enters, mill three cards. You may put an artifact card from among the cards milled this way into your hand.
	// If you don't, put a +1/+1 counter on this creature. (as Blanchwood Prowler)
	AddEnterTrigger(this, &CTomakulScrapsmithCard::BeforeMill);
}

bool CTomakulScrapsmithCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	CCountedCardContainer milled;
	for (int i = 0; i < 3 && i < pLibrary->GetSize(); ++i)
		milled.AddCard(pLibrary->GetAt(pLibrary->GetSize() - 1 - i), CardPlacement::Top);
	Mill(pController, 3);

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < milled.GetSize(); ++i)
	{
		CCard* pCard = milled.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard || !pCard->GetCardType().IsArtifact())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into your hand"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.empty())
	{
		if (GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(this, 1);
		return true;
	}
	SelectionEntry entry;
	entry.dwContext = 0;
	entry.strText = _T("Put a +1/+1 counter on this creature instead");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CTomakulScrapsmithCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		else if (GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(this, 1);
	}
}

//____________________________________________________________________________
//
CTyrantofKherRidgesCard::CTyrantofKherRidgesCard(CGame* pGame, UINT nID)
	: CPumpCreatureCard(pGame, _T("Tyrant of Kher Ridges"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(5),
		RED_MANA_TEXT,
		Power(+1), Life(+0))
{
	GetCreatureKeyword()->AddFlying(FALSE);

	// When this creature enters, it deals 4 damage to any target.
	SetAnyTarget(AddEnterTargetTrigger(this, &CTyrantofKherRidgesCard::BeforeDamage, false, Characteristic::Negative));
}

bool CTyrantofKherRidgesCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 4);
	return false;
}

//____________________________________________________________________________
//
// Black creatures of The Brothers' War

CAshnodFleshMechanistCard::CAshnodFleshMechanistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ashnod, Flesh Mechanist"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Artificer), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
	, m_CreatureCardFilter(_T("a creature card"), _T("creature cards"), new CardTypeComparer(CardType::Creature, false))
{
	GetCardKeyword()->AddDeathtouch(FALSE);

	// Whenever Ashnod attacks, you may sacrifice another creature. If you do, create a tapped Powerstone token. (as Brawl-Bash Ogre)
	AddSelfAttackTrigger(this, &CAshnodFleshMechanistCard::BeforeSacrifice, true);

	// {5}, Exile a creature card from your graveyard: Create a tapped 3/3 colorless Zombie artifact creature token.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("5")));
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_CreatureCardFilter);
	cpAbility->SetAbilityText(_T("Create a tapped 3/3 colorless Zombie artifact creature token. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAshnodFleshMechanistCard::BeforeZombie));
	AddAbility(cpAbility.GetPointer());
}

bool CAshnodFleshMechanistCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nBefore = CountCreatures(GetGame(), pController);
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 0, 1, &m_OtherCreatureFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	if (CountCreatures(GetGame(), pController) < nBefore)
		CreateTappedPowerstones(GetGame(), pController, 1);
	return true;
}

bool CAshnodFleshMechanistCard::BeforeZombie(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), ZOMBIE_Z_TOKEN_NAME_BRO, ZOMBIE_Z_TOKEN_ID_BRO, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (!tokens.GetAt(i)->GetOrientation()->IsTapped())
			CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CBattlefieldButcherCard::CBattlefieldButcherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Battlefield Butcher"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") BLACK_MANA_TEXT, Power(1), Life(4))
{
	// {5}, {T}: Each opponent loses 2 life. This ability costs {1} less to activate for each creature card in your graveyard. (one
	// ability for each reduction, as Llanowar Greenwidow)
	for (int k = 0; k <= 5; ++k)
	{
		CString strCost = MakeCost(5 - k, _T(""));
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, (LPCTSTR)strCost));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Each opponent loses 2 life. Activates"));

		m_Reductions.push_back(CCountReduction(this, &CountYourCreatureCardsInGraveyard, k, k == 5));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(cpAbility.GetPointer(), CPlayableIfTrait::PlayableCallback(&m_Reductions.back(), &CCountReduction::IsPlayable)));
		cpAbility->Add(cpTrait.GetPointer());

		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBattlefieldButcherCard::BeforeLoseLife));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CBattlefieldButcherCard::BeforeLoseLife(CAbilityAction* pAction)
{
	EachOpponentLosesLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CCarrionLocustCard::CCarrionLocustCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Carrion Locust"), CardType::Creature, CREATURE_TYPE2(Insect, Horror), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(1))
{
	// When this creature enters, exile target card from an opponent's graveyard. If it was a creature card, that player loses 1 life.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CCarrionLocustCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CCarrionLocustCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	BOOL bCreature = pCard->GetCardType().IsCreature();
	CPlayer* pOwner = pCard->GetOwner();
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (bCreature && pOwner)
		LoseLife(this, pOwner, 1);
	return false;
}

//____________________________________________________________________________
//
CDisciplesofGixCard::CDisciplesofGixCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Disciples of Gix"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Human), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
	, m_ArtifactFilter(_T("an artifact card"), _T("artifact cards"), new CardTypeComparer(CardType::Artifact, false))
{
	// When this creature enters, search your library for up to three artifact cards, put them into your graveyard, then shuffle.
	AddEnterTrigger(this, &CDisciplesofGixCard::BeforeSearch);
}

bool CDisciplesofGixCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToGraveyard(GetGame(), pAction->GetController(), 3, &m_ArtifactFilter);
	return true;
}

//____________________________________________________________________________
//
CGixianInfiltratorCard::CGixianInfiltratorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gixian Infiltrator"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Human), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1))
{
	// Whenever you sacrifice another permanent, put a +1/+1 counter on this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::_AllZones));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGixianInfiltratorCard::SetSacrificeContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGixianInfiltratorCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CGixianInfiltratorCard::SetSacrificeContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this && moveType == MoveType::Sacrifice;
}

bool CGixianInfiltratorCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CGixianPuppeteerCard::CGixianPuppeteerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gixian Puppeteer"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Warlock), nID,
		_T("3") BLACK_MANA_TEXT, Power(4), Life(3))
	, m_nTurn(-1)
	, m_nDraws(0)
{
	// Whenever you draw your second card each turn, each opponent loses 2 life and you gain 2 life. (as Throne of Eldraine)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGixianPuppeteerCard::SetDrawContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGixianPuppeteerCard::BeforeDrain));
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature dies, return another target creature card with mana value 3 or less from your graveyard to the battlefield.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CGixianPuppeteerCard::BeforeReturn, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
	pTargeting->GetSubjectCardFilter().AddComparer(new ConvertedManaCostComparer<std::less_equal<int> >(3));
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CGixianPuppeteerCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
	CPlayer* pByPlayer) const
{
	return IsSecondDrawThisTurn(GetGame(), m_nTurn, m_nDraws);
}

bool CGixianPuppeteerCard::BeforeDrain(CAbilityAction* pAction)
{
	DrainOpponentsAndGain(this, pAction->GetController(), 2);
	return true;
}

bool CGixianPuppeteerCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CGixianSkullflayerCard::CGixianSkullflayerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gixian Skullflayer"), CardType::Creature, CREATURE_TYPE3(Phyrexian, Human, Assassin), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
{
	// At the beginning of your upkeep, if there are three or more creature cards in your graveyard, put a +1/+1 counter on this
	// creature.
	AddStepTrigger(this, NodeId::UpkeepStep, false, &CGixianSkullflayerCard::SetUpkeepContext, &CGixianSkullflayerCard::BeforeCounter);
}

bool CGixianSkullflayerCard::SetUpkeepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return CountCreatureCardsInGraveyard(GetController()) >= 3;
}

bool CGixianSkullflayerCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && CountCreatureCardsInGraveyard(pAction->GetController()) >= 3)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CGixYawgmothPraetorCard::CGixYawgmothPraetorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gix, Yawgmoth Praetor"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Phyrexian, Praetor), nID,
		_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
{
	// Whenever a creature deals combat damage to one of your opponents, its controller may pay 1 life. If they do, they draw a card.
	// (as Admiral Beckett Brass; partial: only the creatures you control)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
						   CWhenDamageDealt::PlayerEventCallback,
						   &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().SetToOpponentsOnly(TRUE);
	cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
	cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGixYawgmothPraetorCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());

	// {4}{B}{B}{B}, Discard X cards: Exile the top X cards of target opponent's library. You may play lands and cast spells from
	// among cards exiled this way without paying their mana costs. Not implemented: cards can't be cast from exile
}

bool CGixYawgmothPraetorCard::BeforeDraw(CAbilityAction* pAction)
{
	LoseLife(this, pAction->GetController(), 1);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CGnawingVerminCard::CGnawingVerminCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gnawing Vermin"), CardType::Creature, CREATURE_TYPE(Rat), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// When this creature enters, target player mills two cards.
	AddEnterTargetPlayerTrigger(this, &CGnawingVerminCard::BeforeMill, Characteristic::Negative);

	// When this creature dies, target creature you don't control gets -1/-1 until end of turn.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CGnawingVerminCard::BeforeShrink, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CGnawingVerminCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (pPlayer)
		Mill(pPlayer, 2);
	return false;
}

bool CGnawingVerminCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, -1, -1);
	return false;
}

//____________________________________________________________________________
//
CGurglingAnointerCard::CGurglingAnointerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Gurgling Anointer"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Horror), nID,
		_T("2") BLACK_MANA_TEXT, Power(1), Life(3))
	, m_nTurn(-1)
	, m_nDraws(0)
{
	// Whenever you draw your second card each turn, put a +1/+1 counter on this creature.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGurglingAnointerCard::SetDrawContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGurglingAnointerCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature dies, return another target creature card with mana value less than or equal to this creature's power from
	// your graveyard to the battlefield. (the power as it last existed on the battlefield)
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CGurglingAnointerCard::BeforeReturn, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
	pTargeting->GetSubjectCardFilter().AddComparer(new BroLastPowerManaValueComparer(this));
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CGurglingAnointerCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
	CPlayer* pByPlayer) const
{
	return IsSecondDrawThisTurn(GetGame(), m_nTurn, m_nDraws);
}

bool CGurglingAnointerCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

bool CGurglingAnointerCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CKillZoneAcrobatCard::CKillZoneAcrobatCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Kill-Zone Acrobat"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(2))
	, m_SacrificeFilter(_T("another creature or artifact"), _T("other creatures or artifacts"),
		new AndCardComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false),
			new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Whenever this creature attacks, you may sacrifice another creature or artifact. If you do, this creature gains flying until end
	// of turn. (as Brawl-Bash Ogre)
	AddSelfAttackTrigger(this, &CKillZoneAcrobatCard::BeforeSacrifice, true);
}

bool CKillZoneAcrobatCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nBefore = pController->GetZoneById(ZoneId::Battlefield)->GetSize();
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 0, 1, &m_SacrificeFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	if (pController->GetZoneById(ZoneId::Battlefield)->GetSize() < nBefore && GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 0, 0, CreatureKeyword::Flying);
	return true;
}

//____________________________________________________________________________
//
CMiserysShadowCard::CMiserysShadowCard(CGame* pGame, UINT nID)
	: CPumpCreatureCard(pGame, _T("Misery's Shadow"), CardType::Creature, CREATURE_TYPE(Shade), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2),
		_T("1"),
		Power(+1), Life(+1))
{
	// If a creature an opponent controls would die, exile it instead. Not implemented: there are no replacement effects on dying
}

//____________________________________________________________________________
//
CRavenousGigamoleCard::CRavenousGigamoleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ravenous Gigamole"), CardType::Creature, CREATURE_TYPE2(Mole, Horror), nID,
		_T("3") BLACK_MANA_TEXT, Power(2), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CRavenousGigamoleCard::OnSelected))
{
	// When this creature enters, mill three cards. You may put a creature card from among the cards milled this way into your hand.
	// If you don't, put a +1/+1 counter on this creature. (as Blanchwood Prowler)
	AddEnterTrigger(this, &CRavenousGigamoleCard::BeforeMill);
}

bool CRavenousGigamoleCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	CCountedCardContainer milled;
	for (int i = 0; i < 3 && i < pLibrary->GetSize(); ++i)
		milled.AddCard(pLibrary->GetAt(pLibrary->GetSize() - 1 - i), CardPlacement::Top);
	Mill(pController, 3);

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < milled.GetSize(); ++i)
	{
		CCard* pCard = milled.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard || !pCard->GetCardType().IsCreature())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into your hand"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.empty())
	{
		if (GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(this, 1);
		return true;
	}
	SelectionEntry entry;
	entry.dwContext = 0;
	entry.strText = _T("Put a +1/+1 counter on this creature instead");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CRavenousGigamoleCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		else if (GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(this, 1);
	}
}

//____________________________________________________________________________
//
CThraxodemonCard::CThraxodemonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Thraxodemon"), CardType::Creature, CREATURE_TYPE(Demon), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
	, m_SacrificeFilter(_T("another creature or artifact"), _T("other creatures or artifacts"),
		new AndCardComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false),
			new NegateCardComparer(new SpecificCardComparer(this))))
{
	// {3}, {T}, Sacrifice another creature or artifact: Draw a card.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("3"), 1));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CTrenchStalkerCard::CTrenchStalkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Trench Stalker"), CardType::Creature, CREATURE_TYPE2(Beast, Horror), nID,
		_T("4") BLACK_MANA_TEXT, Power(4), Life(5))
	, m_nTurn(-1)
	, m_nDraws(0)
	, m_nBonusTurn(-1)
{
	// As long as you've drawn two or more cards this turn, this creature has deathtouch and lifelink. (both until end of turn when you
	// draw your second card, or when it enters if you already did; the draws are counted from any zone, without triggering)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTrenchStalkerCard::SetDrawContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTrenchStalkerCard::SetEnterContext));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CTrenchStalkerCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
	CPlayer* pByPlayer) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (nTurn != m_nTurn)
	{
		m_nTurn = nTurn;
		m_nDraws = 0;
	}
	if (++m_nDraws >= 2)
		ApplyBonus();
	return false;
}

bool CTrenchStalkerCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nBonusTurn = -1;
	if (m_nTurn == GetGame()->GetGameTurnNumber() && m_nDraws >= 2)
		ApplyBonus();
	return false;
}

void CTrenchStalkerCard::ApplyBonus() const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (GetZoneId() != ZoneId::Battlefield || m_nBonusTurn == nTurn)
		return;
	m_nBonusTurn = nTurn;
	CTrenchStalkerCard* pThis = const_cast<CTrenchStalkerCard*>(this);
	pThis->GetCardKeyword()->AddDeathtouch(TRUE);
	pThis->GetCardKeyword()->AddLifelink(TRUE);
}

//____________________________________________________________________________
//
// Blue creatures of The Brothers' War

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

//____________________________________________________________________________
//
CAirMarshalCard::CAirMarshalCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Air Marshal"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// {3}: Target Soldier gains flying until end of turn. (as Mishra's Factory)
	counted_ptr<CActivatedAbility<CTargetChgPwrTghAttrSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetChgPwrTghAttrSpell>>(this,
			_T("3"),
			Power(+0), Life(+0),
			CreatureKeyword::Flying, CreatureKeyword::Null,
			TRUE, PreventableType::NotPreventable,
			new CreatureTypeComparer(CREATURE_TYPE(Soldier), false)));
	cpAbility->GetTargeting()->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CDrafnaFounderofLatNamCard::CDrafnaFounderofLatNamCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Drafna, Founder of Lat-Nam"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE3(Human, Artificer, Advisor), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	// {1}{U}: Return target artifact you control to its owner's hand.
	counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(this, _T("1") BLUE_MANA_TEXT,
			new CardTypeComparer(CardType::Artifact, false), ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others));
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	AddAbility(cpAbility.GetPointer());

	// {3}, {T}: Copy target artifact spell you control. Not implemented: a permanent spell can't be copied
}

//____________________________________________________________________________
//
CFallajiArchaeologistCard::CFallajiArchaeologistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fallaji Archaeologist"), CardType::Creature, CREATURE_TYPE2(Human, Scout), nID,
		_T("1") BLUE_MANA_TEXT, Power(0), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CFallajiArchaeologistCard::OnSelected))
{
	// When this creature enters, mill three cards. You may put a noncreature, nonland card from among the cards milled this way into
	// your hand. If you don't, put a +1/+1 counter on this creature. (as Blanchwood Prowler)
	AddEnterTrigger(this, &CFallajiArchaeologistCard::BeforeMill);
}

bool CFallajiArchaeologistCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	CCountedCardContainer milled;
	for (int i = 0; i < 3 && i < pLibrary->GetSize(); ++i)
		milled.AddCard(pLibrary->GetAt(pLibrary->GetSize() - 1 - i), CardPlacement::Top);
	Mill(pController, 3);

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < milled.GetSize(); ++i)
	{
		CCard* pCard = milled.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Graveyard || pCard->GetCardType().IsCreature() || pCard->GetCardType().IsLand())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s into your hand"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.empty())
	{
		if (GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(this, 1);
		return true;
	}
	SelectionEntry entry;
	entry.dwContext = 0;
	entry.strText = _T("Put a +1/+1 counter on this creature instead");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CFallajiArchaeologistCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		else if (GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(this, 1);
	}
}

//____________________________________________________________________________
//
CGeologyEnthusiastCard::CGeologyEnthusiastCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Geology Enthusiast"), CardType::Creature, CREATURE_TYPE2(Human, Artificer), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(5))
{
	// At the beginning of your end step, create a tapped Powerstone token.
	AddStepTrigger<CGeologyEnthusiastCard>(this, NodeId::EndStep, false, NULL, &CGeologyEnthusiastCard::BeforePowerstone);

	// {6}: Draw a card and put a +1/+1 counter on this creature.
	AddSelfAbility(this, _T("6"), _T("Draw a card and put a +1/+1 counter on this creature. Activates"), &CGeologyEnthusiastCard::BeforeDraw);
}

bool CGeologyEnthusiastCard::BeforePowerstone(CAbilityAction* pAction)
{
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CGeologyEnthusiastCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CHurkylMasterWizardCard::CHurkylMasterWizardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hurkyl, Master Wizard"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Human, Wizard, Advisor), nID,
		_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(4))
	, m_nTurn(-1)
	, m_nTypes(0)
	, m_nRevealTypes(0)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CHurkylMasterWizardCard::OnSelected))
{
	// (remembers the card types of the noncreature spells you cast this turn, without triggering; partial: only while Hurkyl is on
	// the battlefield)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("non-creatures")));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHurkylMasterWizardCard::SetCastContext));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, if you've cast a noncreature spell this turn, reveal the top five cards of your library. For
	// each card type among noncreature spells you've cast this turn, you may put a card of that type from among the revealed cards
	// into your hand. Put the rest on the bottom of your library in a random order. (one choice for each type; partial: not in a
	// random order)
	AddStepTrigger(this, NodeId::EndStep, false, &CHurkylMasterWizardCard::SetEndStepContext, &CHurkylMasterWizardCard::BeforeReveal);
}

bool CHurkylMasterWizardCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	int nTurn = GetGame()->GetGameTurnNumber();
	if (nTurn != m_nTurn)
	{
		m_nTurn = nTurn;
		m_nTypes = 0;
	}
	if (pCard)
		m_nTypes |= GetHurkylTypes(pCard);
	return false;
}

bool CHurkylMasterWizardCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nTurn == GetGame()->GetGameTurnNumber() && m_nTypes != 0;
}

bool CHurkylMasterWizardCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	m_Revealed.clear();
	for (int i = 0; i < 5 && i < pLibrary->GetSize(); ++i)
		m_Revealed.push_back(pLibrary->GetAt(pLibrary->GetSize() - 1 - i));
	m_nRevealTypes = m_nTypes;
	RequestType(pController, 0);
	return true;
}

void CHurkylMasterWizardCard::RequestType(CPlayer* pController, int nType)
{
	LPCTSTR names[] = { _T("artifact"), _T("enchantment"), _T("instant"), _T("sorcery"), _T("planeswalker") };
	for (; nType < 5; ++nType)
	{
		if (!(m_nRevealTypes & (1 << nType)))
			continue;
		std::vector<SelectionEntry> entries;
		for (size_t i = 0; i < m_Revealed.size(); ++i)
		{
			CCard* pCard = m_Revealed[i];
			if (pCard->GetZoneId() != ZoneId::Library || !(GetHurkylTypes(pCard) & (1 << nType)))
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Put %s into your hand (%s)"), pCard->GetCardName(TRUE), names[nType]);
			entries.push_back(entry);
		}
		if (entries.empty())
			continue;
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController, (DWORD)nType);
		return;
	}
	PutRestOnBottom(pController);
}

void CHurkylMasterWizardCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() == ZoneId::Library)
			CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
	RequestType(pSelectionPlayer, (int)dwContext1 + 1);
}

void CHurkylMasterWizardCard::PutRestOnBottom(CPlayer* pController)
{
	CCountedCardContainer rest;
	for (size_t i = 0; i < m_Revealed.size(); ++i)
		if (m_Revealed[i]->GetZoneId() == ZoneId::Library)
			rest.AddCard(m_Revealed[i], CardPlacement::Top);
	if (rest.GetSize() > 0)
		pController->GetZoneById(ZoneId::Library)->ReorderCards(rest, CardPlacement::Bottom);
	m_Revealed.clear();
}

//____________________________________________________________________________
//
CKeeperoftheCadenceCard::CKeeperoftheCadenceCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Keeper of the Cadence"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("4") BLUE_MANA_TEXT, Power(2), Life(5))
{
	// {3}: Put target artifact, instant, or sorcery card from a graveyard on the bottom of its owner's library.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("3"),
			new CardTypeComparer(CardType::Artifact | CardType::Instant | CardType::Sorcery, false), FALSE));
	cpAbility->GetTargeting()->SetSubjectZoneId(ZoneId::Graveyard);
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKeeperoftheCadenceCard::BeforeBottom));
	AddAbility(cpAbility.GetPointer());
}

bool CKeeperoftheCadenceCard::BeforeBottom(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others, pAction->GetController());
		pModifier.SetToTop(FALSE);
		pModifier.ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CKoilosRocCard::CKoilosRocCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Koilos Roc"), CardType::Creature, CREATURE_TYPE(Bird), nID,
		_T("4") BLUE_MANA_TEXT, Power(3), Life(3))
{
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, create a tapped Powerstone token.
	AddEnterTrigger(this, &CKoilosRocCard::BeforePowerstone);
}

bool CKoilosRocCard::BeforePowerstone(CAbilityAction* pAction)
{
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CLatNamAdeptCard::CLatNamAdeptCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lat-Nam Adept"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
	, m_nTurn(-1)
	, m_nDraws(0)
{
	// Whenever you draw your second card each turn, put a +1/+1 counter on this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CLatNamAdeptCard::SetDrawContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLatNamAdeptCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CLatNamAdeptCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
	CPlayer* pByPlayer) const
{
	return IsSecondDrawThisTurn(GetGame(), m_nTurn, m_nDraws);
}

bool CLatNamAdeptCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CRetrievalAgentCard::CRetrievalAgentCard(CGame* pGame, UINT nID)
	: CPumpCreatureCard(pGame, _T("Retrieval Agent"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("3") BLUE_MANA_TEXT, Power(2), Life(5),
		_T("2"),
		Power(+1), Life(-1))
{
}

//____________________________________________________________________________
//
CSkystrikeOfficerCard::CSkystrikeOfficerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Skystrike Officer"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(3))
	, m_SoldierFilter(_T("an untapped Soldier you control"), _T("untapped Soldiers you control"),
		new CreatureTypeComparer(CREATURE_TYPE(Soldier), false))
{
	m_SoldierFilter.AddNegateComparer(new TappedComparer);

	// Whenever this creature attacks, create a 1/1 colorless Soldier artifact creature token.
	AddSelfAttackTrigger(this, &CSkystrikeOfficerCard::BeforeToken);

	// Tap three untapped Soldiers you control: Draw a card. (as Kumena)
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T(""), 1));
	cpAbility->GetCost().AddTapCardCost(3, &m_SoldierFilter);
	AddAbility(cpAbility.GetPointer());
}

bool CSkystrikeOfficerCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SOLDIER_AC_TOKEN_NAME_BRO, SOLDIER_AC_TOKEN_ID_BRO, 1);
	return true;
}

//____________________________________________________________________________
//
CThirdPathSavantCard::CThirdPathSavantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Third Path Savant"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(3))
{
	// {7}: Draw two cards.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("7"), 2));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CThopterMechanicCard::CThopterMechanicCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Thopter Mechanic"), CardType::Creature, CREATURE_TYPE2(Human, Artificer), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
	, m_nTurn(-1)
	, m_nDraws(0)
{
	// Whenever you draw your second card each turn, put a +1/+1 counter on this creature.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CThopterMechanicCard::SetDrawContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThopterMechanicCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());

	// When this creature dies, create a 1/1 colorless Thopter artifact creature token with flying.
	AddDiesTrigger(this, &CThopterMechanicCard::BeforeThopter);
}

bool CThopterMechanicCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
	CPlayer* pByPlayer) const
{
	return IsSecondDrawThisTurn(GetGame(), m_nTurn, m_nDraws);
}

bool CThopterMechanicCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

bool CThopterMechanicCard::BeforeThopter(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), THOPTER_D_TOKEN_NAME, THOPTER_D_TOKEN_ID, 1);
	return true;
}

//____________________________________________________________________________
//
CUrzaPowerstoneProdigyCard::CUrzaPowerstoneProdigyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Urza, Powerstone Prodigy"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Artificer), nID,
		_T("2") BLUE_MANA_TEXT, Power(1), Life(3))
	, m_nTurn(-1)
{
	GetCreatureKeyword()->AddVigilance(FALSE);

	// {1}, {T}: Draw a card, then discard a card.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Draw a card, then discard a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUrzaPowerstoneProdigyCard::BeforeLoot));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you discard one or more artifact cards, create a tapped Powerstone token. This ability triggers only once each turn.
	// (as Mishra, Excavation Prodigy)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardDiscarded > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CUrzaPowerstoneProdigyCard::SetDiscardContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUrzaPowerstoneProdigyCard::BeforePowerstone));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CUrzaPowerstoneProdigyCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

bool CUrzaPowerstoneProdigyCard::SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
	CPlayer* pByPlayer) const
{
	if (!pCard || !pCard->GetCardType().IsArtifact() || pPlayer != GetController() || m_nTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CUrzaPowerstoneProdigyCard::BeforePowerstone(CAbilityAction* pAction)
{
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CWingCommandoCard::CWingCommandoCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Wing Commando"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(2))
{
	// Prowess
	AddProwess(this);
}

//____________________________________________________________________________
//
CZephyrSentinelCard::CZephyrSentinelCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Zephyr Sentinel"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, return up to one other target creature you control to its owner's hand. If it was a Soldier, put a
	// +1/+1 counter on this creature.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CZephyrSentinelCard::BeforeBounce, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CZephyrSentinelCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	BOOL bSoldier = CreatureTypeComparer(CREATURE_TYPE(Soldier), false)(pCard);
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (bSoldier && pCard->GetZoneId() == ZoneId::Hand && GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return false;
}

//____________________________________________________________________________
//
CArbalestEngineersCard::CArbalestEngineersCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Arbalest Engineers"), CardType::Creature, CREATURE_TYPE2(Human, Artificer), nID,
		_T("1") RED_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(2))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CArbalestEngineersCard::OnSelected))
{
	// When this creature enters, choose one -
	// * This creature deals 1 damage to any target.
	// * Put a +1/+1 counter on target creature. It gains trample and haste until end of turn.
	// * Create a tapped Powerstone token.
	// Partial: the target (any target) is chosen when the ability triggers and the mode as it resolves; the second mode needs
	// the target to be a creature.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CArbalestEngineersCard::BeforeMode, false, Characteristic::Negative);
	SetAnyTarget(pTargeting);
}

bool CArbalestEngineersCard::BeforeMode(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();

	std::vector<SelectionEntry> entries;
	{
		SelectionEntry entry;
		entry.dwContext = 1;
		if (!pPlayer && pTarget)
			entry.strText.Format(_T("Deal 1 damage to %s"), pTarget->GetCardName(TRUE));
		else
			entry.strText = _T("Deal 1 damage to the target player");
		entries.push_back(entry);
	}
	if (!pPlayer && pTarget && pTarget->GetZoneId() == ZoneId::Battlefield && pTarget->GetCardType().IsCreature())
	{
		SelectionEntry entry;
		entry.dwContext = 2;
		entry.strText.Format(_T("Put a +1/+1 counter on %s; it gains trample and haste"), pTarget->GetCardName(TRUE));
		entries.push_back(entry);
	}
	{
		SelectionEntry entry;
		entry.dwContext = 3;
		entry.strText = _T("Create a tapped Powerstone token");
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), (DWORD)pTarget, (DWORD)pPlayer);
	return false;
}

void CArbalestEngineersCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pTarget = (CCard*)dwContext1;
	CPlayer* pPlayer = (CPlayer*)dwContext2;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
		{
			if (pPlayer)
				DealDamageToPlayer(this, pPlayer, 1);
			else if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
				DealDamageToCreatureOrPlaneswalker(this, pTarget, 1);
		}
		else if (it->dwContext == 2)
		{
			if (pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
			{
				AddPlusCounter(pTarget, 1);
				PumpCreature(pTarget, 0, 0, CreatureKeyword::Trample | CreatureKeyword::Haste);
			}
		}
		else
			CreateTappedPowerstones(GetGame(), pSelectionPlayer, 1);
	}
}

//____________________________________________________________________________
//
CArgivianAvengerCard::CArgivianAvengerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Argivian Avenger"), CardType::_ArtifactCreature, CREATURE_TYPE(Shapeshifter), nID,
		_T("6"), Power(5), Life(5))
{
	// {1}: Until end of turn, this creature gets -1/-1 and gains your choice of flying, vigilance, deathtouch, or haste. (one ability
	// for each choice)
	AddSelfAbility(this, _T("1"), _T("This creature gets -1/-1 and gains flying until end of turn. Activates"), &CArgivianAvengerCard::BeforeFlying);
	AddSelfAbility(this, _T("1"), _T("This creature gets -1/-1 and gains vigilance until end of turn. Activates"), &CArgivianAvengerCard::BeforeVigilance);
	AddSelfAbility(this, _T("1"), _T("This creature gets -1/-1 and gains deathtouch until end of turn. Activates"), &CArgivianAvengerCard::BeforeDeathtouch);
	AddSelfAbility(this, _T("1"), _T("This creature gets -1/-1 and gains haste until end of turn. Activates"), &CArgivianAvengerCard::BeforeHaste);
}

bool CArgivianAvengerCard::BeforeFlying(CAbilityAction* pAction)
{
	PumpCreature(this, -1, -1, CreatureKeyword::Flying);
	return true;
}

bool CArgivianAvengerCard::BeforeVigilance(CAbilityAction* pAction)
{
	PumpCreature(this, -1, -1, CreatureKeyword::Vigilance);
	return true;
}

bool CArgivianAvengerCard::BeforeDeathtouch(CAbilityAction* pAction)
{
	PumpCreature(this, -1, -1);
	GainCardKeyword(this, CardKeyword::Deathtouch);
	return true;
}

bool CArgivianAvengerCard::BeforeHaste(CAbilityAction* pAction)
{
	PumpCreature(this, -1, -1, CreatureKeyword::Haste);
	return true;
}

//____________________________________________________________________________
//
CArtificersDragonCard::CArtificersDragonCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Artificer's Dragon"), CardType::_ArtifactCreature, CREATURE_TYPE(Dragon), nID,
		_T("6"), Power(4), Life(4))
	, m_Unearth(this)
{
	// {R}: Artifact creatures you control get +1/+0 until end of turn.
	AddSelfAbility(this, RED_MANA_TEXT, _T("Artifact creatures you control get +1/+0 until end of turn. Activates"),
		&CArtificersDragonCard::BeforePump);

	// Unearth {3}{R}{R}
	m_Unearth.AddUnearth(_T("3") RED_MANA_TEXT RED_MANA_TEXT);
}

bool CArtificersDragonCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i)->GetCardType().IsArtifact())
			PumpCreature(creatures.GetAt(i), 1, 0);
	return true;
}

//____________________________________________________________________________
//
CAshnodsHarvesterCard::CAshnodsHarvesterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ashnod's Harvester"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("2"), Power(3), Life(1))
	, m_Unearth(this)
{
	// Whenever this creature attacks, exile target card from a graveyard.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CAshnodsHarvesterCard::BeforeExile, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);

	// Unearth {1}{B}
	m_Unearth.AddUnearth(_T("1") BLACK_MANA_TEXT);
}

bool CAshnodsHarvesterCard::BeforeExile(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CAutonomousAssemblerCard::CAutonomousAssemblerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Autonomous Assembler"), CardType::_ArtifactCreature, CREATURE_TYPE(AssemblyWorker), nID,
		_T("5"), Power(4), Life(5))
	, m_Prototype(this)
{
	// Prototype {1}{W} - 2/2
	m_Prototype.AddPrototypeSpell(_T("1") WHITE_MANA_TEXT, Power(2), Life(2));

	// Vigilance
	GetCreatureKeyword()->AddVigilance(FALSE);

	// {1}, {T}: Put a +1/+1 counter on target Assembly-Worker you control.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1"),
			new CreatureTypeComparer(CREATURE_TYPE(AssemblyWorker), false), FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardCounterModifier(_T("+1/+1"), +1));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CBatteryBearerCard::CBatteryBearerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Battery Bearer"), CardType::Creature, CREATURE_TYPE2(Human, Artificer), nID,
		_T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(4))
{
	// Creatures you control have "{T}: Add {C}. This mana can't be spent to cast a nonartifact spell." (as Frondland Felidar;
	// partial: the mana has no restriction, as the Powerstones)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new AnyCreatureComparer, Power(+0), Life(+0), CreatureKeyword::Null));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CBatteryBearerCard::CreateManaAbility)));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you cast an artifact spell with mana value 6 or greater, draw a card.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new ConvertedManaCostComparer<std::greater_equal<int>>(6));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBatteryBearerCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

counted_ptr<CAbility> CBatteryBearerCard::CreateManaAbility(CCard* pCard)
{
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(pCard, _T(""), AbilityType::Activated, _T("1")));	// (as the Powerstone token)
	cpAbility->AddTapCost();
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

bool CBatteryBearerCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CBladecoilSerpentCard::CBladecoilSerpentCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bladecoil Serpent"), CardType::_ArtifactCreature, CREATURE_TYPE(Serpent), nID,
		_T("6"), Power(5), Life(4))
{
	// {X}{6} (as Hooded Hydra)
	GetSpells().GetAt(0)->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);

	// When this creature enters, for each {U}{U} spent to cast it, draw a card.
	AddEnterIfTrigger(this, &CBladecoilSerpentCard::SetBlueContext, &CBladecoilSerpentCard::BeforeDraw);

	// When this creature enters, for each {B}{B} spent to cast it, each opponent discards a card.
	AddEnterIfTrigger(this, &CBladecoilSerpentCard::SetBlackContext, &CBladecoilSerpentCard::BeforeDiscard);

	// When this creature enters, for each {R}{R} spent to cast it, it gets +1/+0 and gains trample and haste until end of turn.
	AddEnterIfTrigger(this, &CBladecoilSerpentCard::SetRedContext, &CBladecoilSerpentCard::BeforePump);
}

int CBladecoilSerpentCard::CountPairs(CManaPool::Color color) const
{
	return (int)GetLastCastingManaCost().GetMana(color) / 2;
}

bool CBladecoilSerpentCard::SetBlueContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && CountPairs(CManaPool::Color::Blue) > 0;
}

bool CBladecoilSerpentCard::SetBlackContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && CountPairs(CManaPool::Color::Black) > 0;
}

bool CBladecoilSerpentCard::SetRedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && CountPairs(CManaPool::Color::Red) > 0;
}

bool CBladecoilSerpentCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), CountPairs(CManaPool::Color::Blue));
	return true;
}

bool CBladecoilSerpentCard::BeforeDiscard(CAbilityAction* pAction)
{
	int nCount = CountPairs(CManaPool::Color::Black);
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		if (GetGame()->GetPlayer(ip) != pAction->GetController())
			DiscardCards(GetGame(), GetGame()->GetPlayer(ip), nCount);
	return true;
}

bool CBladecoilSerpentCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, CountPairs(CManaPool::Color::Red), 0, CreatureKeyword::Trample | CreatureKeyword::Haste);
	return true;
}

//____________________________________________________________________________
//
CBlitzAutomatonCard::CBlitzAutomatonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blitz Automaton"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("7"), Power(6), Life(4))
	, m_Prototype(this)
{
	// Prototype {2}{R} - 3/2
	m_Prototype.AddPrototypeSpell(_T("2") RED_MANA_TEXT, Power(3), Life(2));

	// Haste
	GetCreatureKeyword()->AddHaste(FALSE);
}

//____________________________________________________________________________
//
CBoulderbranchGolemCard::CBoulderbranchGolemCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Boulderbranch Golem"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("7"), Power(6), Life(5))
	, m_Prototype(this)
{
	// Prototype {3}{G} - 3/3
	m_Prototype.AddPrototypeSpell(_T("3") GREEN_MANA_TEXT, Power(3), Life(3));

	// When this creature enters, you gain life equal to its power.
	AddEnterTrigger(this, &CBoulderbranchGolemCard::BeforeGain);
}

bool CBoulderbranchGolemCard::BeforeGain(CAbilityAction* pAction)
{
	int nPower = GET_INTEGER(GetLastKnownPower());
	if (nPower > 0)
		GainLife(this, pAction->GetController(), nPower);
	return true;
}

//____________________________________________________________________________
//
CCityscapeLevelerCard::CCityscapeLevelerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cityscape Leveler"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("8"), Power(8), Life(8))
	, m_Unearth(this)
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// When you cast this spell and whenever this creature attacks, destroy up to one target nonland permanent. Its controller creates
	// a tapped Powerstone token.
	{
		// (as Hatchery Spider)
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Stack));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
		cpAbility->GetTargeting().SetSubjectCount(0, 1);
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCityscapeLevelerCard::BeforeDestroy));
		AddAbility(cpAbility.GetPointer());
	}
	{
		CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CCityscapeLevelerCard::BeforeDestroy, Characteristic::Negative);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
		pTargeting->SetSubjectCount(0, 1);
	}

	// Unearth {8}
	m_Unearth.AddUnearth(_T("8"));
}

bool CCityscapeLevelerCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CPlayer* pController = pCard->GetController();
		DestroyPermanent(pCard, pAction->GetController());
		CreateTappedPowerstones(GetGame(), pController, 1);
	}
	return false;
}

//____________________________________________________________________________
//
CClayChampionCard::CClayChampionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Clay Champion"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("4"), Power(2), Life(2))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CClayChampionCard::OnZoneChanged))
{
	// {X}{4} (as Hooded Hydra)
	GetSpells().GetAt(0)->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);

	// This creature enters with three +1/+1 counters on it for each {G}{G} spent to cast it. (as AEther Figment)
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// When this creature enters, choose up to two other target creatures you control. For each {W}{W} spent to cast this creature,
	// put a +1/+1 counter on each of them.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CClayChampionCard::BeforeCounters, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 2);
}

void CClayChampionCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pToZone || pToZone->GetZoneId() != ZoneId::Battlefield || moveType != MoveType::Cast)
		return;
	int nPairs = (int)GetLastCastingManaCost().GetMana(CManaPool::Color::Green) / 2;
	if (nPairs > 0)
		CCardCounterModifier(_T("+1/+1"), 3 * nPairs).ApplyTo(this);
}

bool CClayChampionCard::BeforeCounters(CAbilityAction* pAction)
{
	int nPairs = (int)GetLastCastingManaCost().GetMana(CManaPool::Color::White) / 2;
	if (nPairs <= 0)
		return false;
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		AddPlusCounter(targets.GetAt(i), nPairs);
	return false;
}

//____________________________________________________________________________
//
CClayRevenantCard::CClayRevenantCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Clay Revenant"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("1"), Power(1), Life(2))
{
	// This creature enters tapped.
	SetIntoPlayTapped();

	// {2}{B}: Return this card from your graveyard to your hand.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLACK_MANA_TEXT));
	cpAbility->SetGraveyardOnly();
	cpAbility->SetAbilityText(_T("Return this card from your graveyard to your hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CClayRevenantCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CClayRevenantCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CCoastalBulwarkCard::CCoastalBulwarkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Coastal Bulwark"), CardType::_ArtifactCreature, CREATURE_TYPE(Wall), nID,
		_T("2"), Power(1), Life(3))
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// This creature gets +2/+0 as long as you control an Island.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new SpecificCardComparer(this), Power(+2), Life(+0)));
		cpAbility->SetConditionWork();
		cpAbility->GetConditionFilter().AddComparer(new CardTypeComparer(CardType::Island, false));
		cpAbility->SetConditionCheckPlayer(CEnchantment::ConditionCheckPlayerType::CheckControllerOnly);
		cpAbility->SetConditionValue(1);
		AddAbility(cpAbility.GetPointer());
	}

	// {2}, {T}: Surveil 1.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2")));
		cpAbility->AddTapCost();
		cpAbility->SetAbilityText(_T("Surveil 1. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCoastalBulwarkCard::BeforeSurveil));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CCoastalBulwarkCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CCombatCourierCard::CCombatCourierCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Combat Courier"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("1"), Power(1), Life(1))
	, m_Unearth(this)
{
	// {2}, Sacrifice this creature: Draw a card.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, _T("2"), 1));
	cpAbility->AddSacrificeCost();
	AddAbility(cpAbility.GetPointer());

	// Unearth {U}
	m_Unearth.AddUnearth(BLUE_MANA_TEXT);
}

//____________________________________________________________________________
//
CCombatThresherCard::CCombatThresherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Combat Thresher"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("7"), Power(3), Life(3))
	, m_Prototype(this)
{
	// Prototype {2}{W} - 1/1
	m_Prototype.AddPrototypeSpell(_T("2") WHITE_MANA_TEXT, Power(1), Life(1));

	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// When this creature enters, draw a card.
	AddEnterTrigger(this, &CCombatThresherCard::BeforeDraw);
}

bool CCombatThresherCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CCradleClearcutterCard::CCradleClearcutterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cradle Clearcutter"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("6"), Power(3), Life(6))
	, m_Prototype(this)
{
	// Prototype {2}{G} - 1/3
	m_Prototype.AddPrototypeSpell(_T("2") GREEN_MANA_TEXT, Power(1), Life(3));

	// {T}: Add an amount of {G} equal to this creature's power. (the mana is added in its resolution, as Nyx Lotus)
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, _T("")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Add {G} for each point of this creature's power"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCradleClearcutterCard::BeforeMana));
	AddAbility(cpAbility.GetPointer());
}

bool CCradleClearcutterCard::BeforeMana(CAbilityAction* pAction)
{
	int nPower = GET_INTEGER(GetPower());
	CManaPoolModifier pModifier = CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(GREEN_MANA_TEXT));
	for (int i = 0; i < nPower; ++i)
		pModifier.ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CDeathbloomRitualistCard::CDeathbloomRitualistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Deathbloom Ritualist"), CardType::Creature, CREATURE_TYPE2(Elf, Warlock), nID,
		_T("3") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(5))
{
	// {T}: Add X mana of any one color, where X is the number of creature cards in your graveyard. (one mana ability for each
	// color, as Nyx Lotus)
	typedef bool (CDeathbloomRitualistCard::*Callback)(CAbilityAction*);
	Callback callbacks[] = { &CDeathbloomRitualistCard::BeforeWhite, &CDeathbloomRitualistCard::BeforeBlue,
		&CDeathbloomRitualistCard::BeforeBlack, &CDeathbloomRitualistCard::BeforeRed, &CDeathbloomRitualistCard::BeforeGreen };
	LPCTSTR texts[] = { _T("Add {W} for each creature card in your graveyard"), _T("Add {U} for each creature card in your graveyard"),
		_T("Add {B} for each creature card in your graveyard"), _T("Add {R} for each creature card in your graveyard"),
		_T("Add {G} for each creature card in your graveyard") };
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

void CDeathbloomRitualistCard::AddGraveyardMana(CPlayer* pPlayer, LPCTSTR strMana)
{
	int nCount = CountCreatureCardsInGraveyard(pPlayer);
	CManaPoolModifier pModifier = CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(strMana));
	for (int i = 0; i < nCount; ++i)
		pModifier.ApplyTo(pPlayer);
}

bool CDeathbloomRitualistCard::BeforeWhite(CAbilityAction* pAction)
{
	AddGraveyardMana(pAction->GetController(), WHITE_MANA_TEXT);
	return true;
}

bool CDeathbloomRitualistCard::BeforeBlue(CAbilityAction* pAction)
{
	AddGraveyardMana(pAction->GetController(), BLUE_MANA_TEXT);
	return true;
}

bool CDeathbloomRitualistCard::BeforeBlack(CAbilityAction* pAction)
{
	AddGraveyardMana(pAction->GetController(), BLACK_MANA_TEXT);
	return true;
}

bool CDeathbloomRitualistCard::BeforeRed(CAbilityAction* pAction)
{
	AddGraveyardMana(pAction->GetController(), RED_MANA_TEXT);
	return true;
}

bool CDeathbloomRitualistCard::BeforeGreen(CAbilityAction* pAction)
{
	AddGraveyardMana(pAction->GetController(), GREEN_MANA_TEXT);
	return true;
}

//____________________________________________________________________________
//
CDepthChargeColossusCard::CDepthChargeColossusCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Depth Charge Colossus"), CardType::_ArtifactCreature, CREATURE_TYPE(Dreadnought), nID,
		_T("9"), Power(9), Life(9))
	, m_Prototype(this)
{
	// Prototype {4}{U}{U} - 6/6
	m_Prototype.AddPrototypeSpell(_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(6), Life(6));

	// This creature doesn't untap during your untap step.
	GetCardKeyword()->AddNoUntapInUntapPhase();

	// {3}: Untap this creature.
	AddSelfAbility(this, _T("3"), _T("Untap this creature. Activates"), &CDepthChargeColossusCard::BeforeUntap);
}

bool CDepthChargeColossusCard::BeforeUntap(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && GetOrientation()->IsTapped())
		CCardOrientationModifier(FALSE).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CEvangelofSynthesisCard::CEvangelofSynthesisCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Evangel of Synthesis"), CardType::Creature, CREATURE_TYPE3(Phyrexian, Human, Cleric), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(3))
	, m_nTurn(-1)
	, m_nDraws(0)
{
	// When this creature enters, draw a card, then discard a card.
	AddEnterTrigger(this, &CEvangelofSynthesisCard::BeforeLoot);

	// As long as you've drawn two or more cards this turn, this creature gets +1/+0 and has menace.
	// Partial: when you draw your second card each turn, it gets +1/+0 and gains menace until end of turn (it doesn't count the
	// cards drawn before it entered).
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CEvangelofSynthesisCard::SetDrawContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEvangelofSynthesisCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CEvangelofSynthesisCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

bool CEvangelofSynthesisCard::SetDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
	CPlayer* pByPlayer) const
{
	return IsSecondDrawThisTurn(GetGame(), m_nTurn, m_nDraws);
}

bool CEvangelofSynthesisCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 0, CreatureKeyword::CantBeBlockedBy1);
	return true;
}

//____________________________________________________________________________
//
CFallajiDragonEngineCard::CFallajiDragonEngineCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fallaji Dragon Engine"), CardType::_ArtifactCreature, CREATURE_TYPE(Dragon), nID,
		_T("8"), Power(5), Life(5))
	, m_Prototype(this)
{
	// Prototype {2}{R} - 1/3
	m_Prototype.AddPrototypeSpell(_T("2") RED_MANA_TEXT, Power(1), Life(3));

	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// {2}: This creature gets +1/+0 until end of turn.
	AddSelfAbility(this, _T("2"), _T("This creature gets +1/+0 until end of turn. Activates"), &CFallajiDragonEngineCard::BeforePump);
}

bool CFallajiDragonEngineCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(this, 1, 0);
	return true;
}

//____________________________________________________________________________
//
CFallajiVanguardCard::CFallajiVanguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Fallaji Vanguard"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") RED_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(3))
{
	// First strike
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// Whenever this creature or another creature you control enters, target creature gets +2/+0 until end of turn. (as Forerunner
	// of the Legion)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CFallajiVanguardCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CFallajiVanguardCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 2, 0);
	return false;
}

//____________________________________________________________________________
//
CGoringWarplowCard::CGoringWarplowCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Goring Warplow"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("6"), Power(5), Life(4))
	, m_Prototype(this)
{
	// Prototype {1}{B} - 1/1
	m_Prototype.AddPrototypeSpell(_T("1") BLACK_MANA_TEXT, Power(1), Life(1));

	// Deathtouch
	GetCardKeyword()->AddDeathtouch(FALSE);
}

//____________________________________________________________________________
//
CHajarLoyalBodyguardCard::CHajarLoyalBodyguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hajar, Loyal Bodyguard"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Soldier), nID,
		RED_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Sacrifice Hajar: Legendary creatures you control get +1/+0 and gain indestructible until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Legendary creatures you control get +1/+0 and gain indestructible until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CHajarLoyalBodyguardCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CHajarLoyalBodyguardCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCreature = creatures.GetAt(i);
		if ((pCreature->GetCardType() & CardType::Legendary).Any())
		{
			PumpCreature(pCreature, 1, 0);
			GainCardKeyword(pCreature, CardKeyword::Indestructible);
		}
	}
	return true;
}

//____________________________________________________________________________
//
CHarbinVanguardAviatorCard::CHarbinVanguardAviatorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Harbin, Vanguard Aviator"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Soldier), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(2))
{
	// Whenever you attack with five or more Soldiers, creatures you control get +1/+1 and gain flying until end of turn. (a trigger at
	// the end of the attacker declaration, as "whenever you attack")
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CHarbinVanguardAviatorCard::SetAttackContext,
		&CHarbinVanguardAviatorCard::BeforePump);
}

bool CHarbinVanguardAviatorCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (GetGame()->GetActivePlayer() != GetController())
		return false;
	CCountedCardContainer attackers;
	GetYourAttackers(GetController(), attackers);
	int nSoldiers = 0;
	for (int i = 0; i < attackers.GetSize(); ++i)
		if (CreatureTypeComparer(CREATURE_TYPE(Soldier), false)(attackers.GetAt(i)))
			++nSoldiers;
	return nSoldiers >= 5;
}

bool CHarbinVanguardAviatorCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 1, CreatureKeyword::Flying);
	return true;
}

//____________________________________________________________________________
//
CHaywireMiteCard::CHaywireMiteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Haywire Mite"), CardType::_ArtifactCreature, CREATURE_TYPE(Insect), nID,
		_T("1"), Power(1), Life(1))
{
	// When this creature dies, you gain 2 life.
	AddDiesTrigger(this, &CHaywireMiteCard::BeforeGain);

	// {G}, Sacrifice this creature: Exile target noncreature artifact or noncreature enchantment.
	counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(this, GREEN_MANA_TEXT,
			new AndCardComparer(
				new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false),
				new NegateCardComparer(new CardTypeComparer(CardType::Creature, false))),
			ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others));
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	AddAbility(cpAbility.GetPointer());
}

bool CHaywireMiteCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CHeavyweightDemolisherCard::CHeavyweightDemolisherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Heavyweight Demolisher"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("7"), Power(8), Life(6))
	, m_Unearth(this)
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// At the beginning of your upkeep, tap this creature unless you pay {3}. (paying the denial cost counters the trigger, as
	// Smothering Tithe)
	CAbility* pAbility = AddStepTrigger<CHeavyweightDemolisherCard>(this, NodeId::UpkeepStep, false, NULL,
		&CHeavyweightDemolisherCard::BeforeTap);
	CTriggeredAbility<>* pTrigger = dynamic_cast<CTriggeredAbility<>*>(pAbility);
	if (pTrigger)
	{
		pTrigger->SetCanBeDenied();
		pTrigger->GetDenialCost().SetManaCost(_T("3"));
	}

	// Unearth {6}{R}{R}
	m_Unearth.AddUnearth(_T("6") RED_MANA_TEXT RED_MANA_TEXT);
}

bool CHeavyweightDemolisherCard::BeforeTap(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && !GetOrientation()->IsTapped())
		CCardOrientationModifier(TRUE).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CHerooftheDunesCard::CHerooftheDunesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hero of the Dunes"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("3") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, return target artifact or creature card with mana value 3 or less from your graveyard to the
	// battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CHerooftheDunesCard::BeforeReturn, false, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewArtifactOrCreatureComparer());
	pTargeting->GetSubjectCardFilter().AddComparer(new ConvertedManaCostComparer<std::less_equal<int>>(3));
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();

	// Creatures you control with mana value 3 or less get +1/+0.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new AnyCreatureComparer, new ConvertedManaCostComparer<std::less_equal<int>>(3)),
			Power(+1), Life(+0)));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());
}

bool CHerooftheDunesCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CIronCrawCrusherCard::CIronCrawCrusherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Iron-Craw Crusher"), CardType::_ArtifactCreature, CREATURE_TYPE(Wurm), nID,
		_T("7"), Power(4), Life(6))
	, m_Prototype(this)
{
	// Prototype {2}{G}{G} - 2/5
	m_Prototype.AddPrototypeSpell(_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(2), Life(5));

	// Whenever this creature attacks, target attacking creature gets +X/+0 until end of turn, where X is this creature's power.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CIronCrawCrusherCard::BeforePump, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AttackingCreatureComparer);
}

bool CIronCrawCrusherCard::BeforePump(CAbilityAction* pAction)
{
	int nPower = GET_INTEGER(GetLastKnownPower());
	if (nPower > 0)
		PumpCreature(pAction->GetAssociatedCard(), nPower, 0);
	return false;
}

//____________________________________________________________________________
//
CJunkyardGeniusCard::CJunkyardGeniusCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Junkyard Genius"), CardType::Creature, CREATURE_TYPE2(Human, Artificer), nID,
		_T("1") BLACK_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2))
	, m_SacrificeFilter(_T("another creature or artifact"), _T("other creatures or artifacts"),
		new AndCardComparer(NewArtifactOrCreatureComparer(), new NegateCardComparer(new SpecificCardComparer(this))))
{
	// When this creature enters, create a tapped Powerstone token.
	AddEnterTrigger(this, &CJunkyardGeniusCard::BeforePowerstone);

	// {1}{B}{R}, Sacrifice another creature or artifact: Until end of turn, other creatures you control get +1/+0 and gain menace and
	// haste.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT RED_MANA_TEXT));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_SacrificeFilter);
	cpAbility->SetAbilityText(_T("Other creatures you control get +1/+0 and gain menace and haste until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJunkyardGeniusCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CJunkyardGeniusCard::BeforePowerstone(CAbilityAction* pAction)
{
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CJunkyardGeniusCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (creatures.GetAt(i) != this)
			PumpCreature(creatures.GetAt(i), 1, 0, CreatureKeyword::CantBeBlockedBy1 | CreatureKeyword::Haste);
	return true;
}

//____________________________________________________________________________
//
CLiberatorUrzasBattlethopterCard::CLiberatorUrzasBattlethopterCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Liberator, Urza's Battlethopter"), CardType::_ArtifactCreature | CardType::Legendary,
		CREATURE_TYPE(Thopter), nID, _T("3"), Power(1), Life(2))
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// You may cast colorless spells and artifact spells as though they had flash. (as Alchemist's Refuge Effect)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(
					new OrCardComparer(new ColorlessComparer, new CardTypeComparer(CardType::Artifact, false)),
					new NegateCardComparer(new CardTypeComparer(CardType::_Land, false))),
				Power(+0), Life(+0), CreatureKeyword::Null));
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(CardKeyword::Pflash);
		cpAbility->GetCardKeywordMod().GetModifier().SetOneTurnOnly(FALSE);
		cpAbility->SetAffectCardsInTheseZones(ZoneId::Hand | ZoneId::Stack | ZoneId::Graveyard | ZoneId::Library | ZoneId::Exile);
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever you cast a spell, if the amount of mana spent to cast that spell is greater than Liberator's power, put a +1/+1 counter
	// on Liberator.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CLiberatorUrzasBattlethopterCard::SetCastContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLiberatorUrzasBattlethopterCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CLiberatorUrzasBattlethopterCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	return (int)pCard->GetLastCastingManaCost().GetTotal() > GET_INTEGER(GetPower());
}

bool CLiberatorUrzasBattlethopterCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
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

CMineWorkerCard::CMineWorkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mine Worker"), CardType::_ArtifactCreature, CREATURE_TYPE(AssemblyWorker), nID,
		_T("2"), Power(2), Life(1))
{
	// {T}: You gain 1 life. If you control creatures named Power Plant Worker and Tower Worker, you gain 3 life instead.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("You gain 1 life (3 with Power Plant Worker and Tower Worker). Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMineWorkerCard::BeforeGain));
	AddAbility(cpAbility.GetPointer());
}

bool CMineWorkerCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(),
		ControlsNamedCreatures(this, _T("Power Plant Worker"), _T("Tower Worker")) ? 3 : 1);
	return true;
}

//____________________________________________________________________________
//
CMishraClaimedbyGixCard::CMishraClaimedbyGixCard(CGame* pGame, UINT nID)
	: CMeldCreatureCard(pGame, _T("Mishra, Claimed by Gix"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE3(Phyrexian, Human, Artificer), nID,
		_T("2") BLACK_MANA_TEXT RED_MANA_TEXT, Power(3), Life(5), Power(9), Life(9), _T("Mishra, Lost to Phyrexia"))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CMishraClaimedbyGixCard::OnSelected))
{
	// Mishra, Lost to Phyrexia: legendary artifact creature, Phyrexian Artificer (as Hanweir, the Writhing Township)
	AddCardModifier(new CCardTypeModifier(CardType::Artifact));
	AddCreatureModifier(new CCreatureTypeModifier(SingleCreatureType::Human, FALSE));

	// Whenever you attack, each opponent loses X life and you gain X life, where X is the number of attacking creatures. If Mishra,
	// Claimed by Gix and a creature named Phyrexian Dragon Engine are attacking, and you both own and control them, exile them, then
	// meld them into Mishra, Lost to Phyrexia. It enters tapped and attacking.
	// Partial: the melded permanent enters tapped, but not attacking.
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CMishraClaimedbyGixCard::SetAttackContext,
		&CMishraClaimedbyGixCard::BeforeDrain);

	// Mishra, Lost to Phyrexia: Whenever Mishra enters or attacks, choose three -
	// * Target opponent discards two cards.
	// * Mishra deals 3 damage to any target.
	// * Destroy target artifact or planeswalker.
	// * Creatures you control gain menace and trample until end of turn.
	// * Creatures you don't control get -1/-1 until end of turn.
	// * Create two tapped Powerstone tokens.
	// Partial: the modes and their "targets" are chosen as the ability resolves (they aren't targets).
	AddEnterIfTrigger(this, &CMishraClaimedbyGixCard::SetMeldedEnterContext, &CMishraClaimedbyGixCard::BeforeModes);
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfAttackedBlocked,
							   CWhenSelfAttackedBlocked::AttackEventCallback,
							   &CWhenSelfAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CMishraClaimedbyGixCard::SetMeldedAttackContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CMishraClaimedbyGixCard::BeforeModes));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CMishraClaimedbyGixCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (GetOrientation()->IsSecondFaced() || GetGame()->GetActivePlayer() != GetController())
		return false;
	CCountedCardContainer attackers;
	GetYourAttackers(GetController(), attackers);
	return attackers.GetSize() > 0;
}

bool CMishraClaimedbyGixCard::BeforeDrain(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CCountedCardContainer attackers;
	GetYourAttackers(pController, attackers);
	int nX = attackers.GetSize();
	if (nX > 0)
		DrainOpponents(this, pController, nX, TRUE);

	// (the meld)
	if (GetZoneId() != ZoneId::Battlefield || GetOrientation()->IsSecondFaced() || !IsAttacking() || GetOwner() != pController)
		return true;
	CCreatureCard* pEngine = dynamic_cast<CCreatureCard*>(FindMeldPartner(pController, _T("Phyrexian Dragon Engine")));
	if (!pEngine || !pEngine->IsAttacking())
		return true;
	if (ExileAndMeld(this, _T("Phyrexian Dragon Engine"), pController) && GetZoneId() == ZoneId::Battlefield &&
		!GetOrientation()->IsTapped())
		CCardOrientationModifier(TRUE).ApplyTo(this);
	return true;
}

bool CMishraClaimedbyGixCard::SetMeldedEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetOrientation()->IsSecondFaced() ? true : false;
}

bool CMishraClaimedbyGixCard::SetMeldedAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	AttackSubject attacked) const
{
	return GetOrientation()->IsSecondFaced() ? true : false;
}

bool CMishraClaimedbyGixCard::BeforeModes(CAbilityAction* pAction)
{
	LPCTSTR texts[] = { _T("An opponent discards two cards"), _T("Mishra deals 3 damage to any target"),
		_T("Destroy an artifact or planeswalker"), _T("Creatures you control gain menace and trample until end of turn"),
		_T("Creatures you don't control get -1/-1 until end of turn"), _T("Create two tapped Powerstone tokens") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 6; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)(1 << i);
		entry.strText = texts[i];
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 3, 3, this, pAction->GetController(), 0);
	return true;
}

// Applies the chosen modes in order (nModes: bit i = mode i + 1); the modes that need a choice stop and continue after it
void CMishraClaimedbyGixCard::ProcessModes(CPlayer* pController, int nModes)
{
	CGame* pGame = GetGame();
	for (int i = 0; i < 6; ++i)
	{
		int nBit = 1 << i;
		if (!(nModes & nBit))
			continue;
		nModes &= ~nBit;

		if (i == 0)
		{
			CPlayer* pOpponent = GetFirstOpponent(pGame, pController);
			if (pOpponent)
				DiscardCards(pGame, pOpponent, 2);
		}
		else if (i == 1 || i == 2)
		{
			// (the damage: an opponent, a creature or a planeswalker; the destruction: an artifact or a planeswalker)
			std::vector<SelectionEntry> entries;
			if (i == 1)
			{
				for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
				{
					CPlayer* pPlayer = pGame->GetPlayer(ip);
					if (pPlayer == pController)
						continue;
					SelectionEntry entry;
					entry.dwContext = (DWORD)(ip + 1);
					entry.pAssociatedPlayer = pPlayer;
					entry.strText = _T("Deal 3 damage to an opponent");
					entries.push_back(entry);
				}
			}
			for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
			{
				CZone* pBattlefield = pGame->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
				for (int j = 0; j < pBattlefield->GetSize(); ++j)
				{
					CCard* pCard = pBattlefield->GetAt(j);
					CardType cardType = pCard->GetCardType();
					BOOL bValid = (i == 1) ? (cardType.IsCreature() || (cardType & CardType::Planeswalker).Any())
						: (cardType.IsArtifact() || (cardType & CardType::Planeswalker).Any());
					if (!bValid)
						continue;
					SelectionEntry entry;
					entry.dwContext = (DWORD)pCard;
					entry.cpAssociatedCard = pCard;
					entry.strText.Format(i == 1 ? _T("Deal 3 damage to %s") : _T("Destroy %s"), pCard->GetCardName(TRUE));
					entries.push_back(entry);
				}
			}
			if (!entries.empty())
			{
				m_Selection.AddSelectionRequest(entries, 1, 1, this, pController, (DWORD)(i + 1), (DWORD)nModes);
				return;
			}
		}
		else if (i == 3)
		{
			CCountedCardContainer creatures;
			GetCreatures(pGame, pController, TRUE, creatures);
			for (int j = 0; j < creatures.GetSize(); ++j)
				PumpCreature(creatures.GetAt(j), 0, 0, CreatureKeyword::CantBeBlockedBy1 | CreatureKeyword::Trample);
		}
		else if (i == 4)
		{
			for (int ip = 0; ip < pGame->GetPlayerCount(); ++ip)
				if (pGame->GetPlayer(ip) != pController)
				{
					CCountedCardContainer creatures;
					GetCreatures(pGame, pGame->GetPlayer(ip), TRUE, creatures);
					for (int j = 0; j < creatures.GetSize(); ++j)
						PumpCreature(creatures.GetAt(j), -1, -1);
				}
		}
		else
			CreateTappedPowerstones(pGame, pController, 2);
	}
}

void CMishraClaimedbyGixCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	if (dwContext1 == 0)
	{
		// (the three modes)
		int nModes = 0;
		for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
			if (it->bSelected)
				nModes |= (int)it->dwContext;
		ProcessModes(pSelectionPlayer, nModes);
		return;
	}

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext <= 8)
		{
			CPlayer* pPlayer = GetGame()->GetPlayer((int)it->dwContext - 1);
			if (pPlayer)
				DealDamageToPlayer(this, pPlayer, 3);
			continue;
		}
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		if (dwContext1 == 2)
			DealDamageToCreatureOrPlaneswalker(this, pCard, 3);
		else
			DestroyPermanent(pCard, pSelectionPlayer);
	}
	ProcessModes(pSelectionPlayer, (int)dwContext2);
}

// Melded face of Mishra, Claimed by Gix and Phyrexian Dragon Engine: its abilities are in CMishraClaimedbyGixCard
CMishraLosttoPhyrexiaCard::CMishraLosttoPhyrexiaCard(CGame* pGame, UINT nID)
	: CDoubleFacedCreatureCard(pGame, _T("Mishra, Lost to Phyrexia"), CardType::_ArtifactCreature | CardType::Legendary,
		CREATURE_TYPE2(Phyrexian, Artificer), nID,
		_T(""), Power(9), Life(9), Power(3), Life(5), _T("Mishra, Claimed by Gix"))
{
	AddCardType(CardType::Black | CardType::Red, CardType::_ColorMask);
}

//____________________________________________________________________________
//
CMishrasJuggernautCard::CMishrasJuggernautCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mishra's Juggernaut"), CardType::_ArtifactCreature, CREATURE_TYPE(Juggernaut), nID,
		_T("5"), Power(5), Life(3))
	, m_Unearth(this)
{
	// Trample. This creature attacks each combat if able.
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddMustAttackEachCombat(FALSE);

	// Unearth {5}{R}
	m_Unearth.AddUnearth(_T("5") RED_MANA_TEXT);
}

//____________________________________________________________________________
//
CPerennialBehemothCard::CPerennialBehemothCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Perennial Behemoth"), CardType::_ArtifactCreature, CREATURE_TYPE(Beast), nID,
		_T("5"), Power(2), Life(7))
	, m_Unearth(this)
{
	// You may play lands from your graveyard. (as Ramunap Excavator)
	counted_ptr<CPlayerEffectEnchantment> cpAbility(
		::CreateObject<CPlayerEffectEnchantment>(this,
			PlayerEffectType::PlayCardsFromGraveyard,
			(int)CCardFilter::GetFilter(_T("lands"))));
	cpAbility->SetAffectControllerOnly();
	AddAbility(cpAbility.GetPointer());

	// Unearth {G}{G}
	m_Unearth.AddUnearth(GREEN_MANA_TEXT GREEN_MANA_TEXT);
}

//____________________________________________________________________________
//
CPhyrexianDragonEngineCard::CPhyrexianDragonEngineCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Phyrexian Dragon Engine"), CardType::_ArtifactCreature, CREATURE_TYPE2(Phyrexian, Dragon), nID,
		_T("3"), Power(2), Life(2))
	, m_Unearth(this)
{
	// Double strike
	GetCreatureKeyword()->AddDoubleStrike(FALSE);

	// When this creature enters from your graveyard, you may discard your hand. If you do, draw three cards.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPhyrexianDragonEngineCard::SetGraveyardEnterContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPhyrexianDragonEngineCard::BeforeWheel));
		AddAbility(cpAbility.GetPointer());
	}

	// Unearth {3}{R}{R}
	m_Unearth.AddUnearth(_T("3") RED_MANA_TEXT RED_MANA_TEXT);

	// (Melds with Mishra, Claimed by Gix: the meld is done by Mishra)
}

bool CPhyrexianDragonEngineCard::SetGraveyardEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pFromZone && pFromZone->GetZoneId() == ZoneId::Graveyard && pFromZone->GetPlayer() == GetOwner();
}

bool CPhyrexianDragonEngineCard::BeforeWheel(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	CCountedCardContainer cards;
	for (int i = 0; i < pHand->GetSize(); ++i)
		cards.AddCard(pHand->GetAt(i), CardPlacement::Top);
	for (int i = 0; i < cards.GetSize(); ++i)
		CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pController).ApplyTo(cards.GetAt(i));
	DrawCards(GetGame(), pController, 3);
	return true;
}

//____________________________________________________________________________
//
CPhyrexianFleshgorgerCard::CPhyrexianFleshgorgerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Phyrexian Fleshgorger"), CardType::_ArtifactCreature, CREATURE_TYPE2(Phyrexian, Wurm), nID,
		_T("7"), Power(7), Life(5))
	, m_Prototype(this)
	, m_Ward(this)
{
	// Prototype {1}{B}{B} - 3/3
	m_Prototype.AddPrototypeSpell(_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3));

	// Menace, lifelink
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);

	// Ward-Pay life equal to this creature's power.
	// Partial: the life is the power it had as it entered (7, or 3 if it was prototyped).
	m_Ward.SetLifeCost(7);
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPhyrexianFleshgorgerCard::SetWardContext));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CPhyrexianFleshgorgerCard::SetWardContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_Ward.SetLifeCost(CPrototypeSupport::IsPrototyped(this) ? 3 : 7);
	return false;
}

//____________________________________________________________________________
//
CPlatoonDispenserCard::CPlatoonDispenserCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Platoon Dispenser"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("5"), Power(4), Life(6))
	, m_Unearth(this)
{
	// At the beginning of your end step, if you control two or more other creatures, draw a card.
	AddStepTrigger(this, NodeId::EndStep, false, &CPlatoonDispenserCard::SetEndStepContext, &CPlatoonDispenserCard::BeforeDraw);

	// {3}{W}: Create a 1/1 colorless Soldier artifact creature token.
	counted_ptr<CActivatedAbility<CTokenProductionSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTokenProductionSpell>>(this, _T("3") WHITE_MANA_TEXT,
			SOLDIER_AC_TOKEN_NAME_BRO, SOLDIER_AC_TOKEN_ID_BRO, 1));
	AddAbility(cpAbility.GetPointer());

	// Unearth {2}{W}{W}
	m_Unearth.AddUnearth(_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT);
}

bool CPlatoonDispenserCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	int nOthers = CountCreatures(GetGame(), GetController()) - (GetCardType().IsCreature() ? 1 : 0);
	return nOthers >= 2;
}

bool CPlatoonDispenserCard::BeforeDraw(CAbilityAction* pAction)
{
	int nOthers = CountCreatures(GetGame(), pAction->GetController()) - (GetZoneId() == ZoneId::Battlefield ? 1 : 0);
	if (nOthers >= 2)
		DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CPowerPlantWorkerCard::CPowerPlantWorkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Power Plant Worker"), CardType::_ArtifactCreature, CREATURE_TYPE(AssemblyWorker), nID,
		_T("5"), Power(4), Life(4))
{
	// {3}: This creature gets +2/+2 until end of turn. If you control creatures named Mine Worker and Tower Worker, put two +1/+1
	// counters on this creature instead. Activate only once each turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3")));
	cpAbility->SetAbilityText(_T("This creature gets +2/+2 until end of turn (two +1/+1 counters with Mine Worker and Tower Worker). Activates"));
	cpAbility->SetMaxTurnUsageCount(1);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPowerPlantWorkerCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CPowerPlantWorkerCard::BeforePump(CAbilityAction* pAction)
{
	if (ControlsNamedCreatures(this, _T("Mine Worker"), _T("Tower Worker")))
		AddPlusCounter(this, 2);
	else
		PumpCreature(this, 2, 2);
	return true;
}

//____________________________________________________________________________
//
CQueenKaylabinKroogCard::CQueenKaylabinKroogCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Queen Kayla bin-Kroog"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Noble), nID,
		_T("1") RED_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CQueenKaylabinKroogCard::OnSelected))
{
	// {4}, {T}: Discard all the cards in your hand, then draw that many cards. You may choose an artifact or creature card with mana
	// value 1 you discarded this way, then do the same for artifact or creature cards with mana values 2 and 3. Return those cards
	// to the battlefield. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Discard your hand, draw that many cards and return discarded artifacts or creatures with mana values 1, 2 and 3. Activates"));
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CQueenKaylabinKroogCard::BeforeWheel));
	AddAbility(cpAbility.GetPointer());
}

bool CQueenKaylabinKroogCard::BeforeWheel(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	CCountedCardContainer cards;
	for (int i = 0; i < pHand->GetSize(); ++i)
		cards.AddCard(pHand->GetAt(i), CardPlacement::Top);

	m_Discarded.clear();
	m_Chosen.clear();
	for (int i = 0; i < cards.GetSize(); ++i)
	{
		CMoveCardModifier(ZoneId::Hand, ZoneId::Graveyard, TRUE, MoveType::Discard, pController).ApplyTo(cards.GetAt(i));
		if (cards.GetAt(i)->GetZoneId() == ZoneId::Graveyard)
			m_Discarded.push_back(cards.GetAt(i));
	}
	DrawCards(GetGame(), pController, cards.GetSize());
	RequestManaValue(pController, 1);
	return true;
}

void CQueenKaylabinKroogCard::RequestManaValue(CPlayer* pController, int nManaValue)
{
	for (; nManaValue <= 3; ++nManaValue)
	{
		std::vector<SelectionEntry> entries;
		for (size_t i = 0; i < m_Discarded.size(); ++i)
		{
			CCard* pCard = m_Discarded[i];
			if (pCard->GetZoneId() != ZoneId::Graveyard || (int)pCard->GetConvertedManaCost() != nManaValue ||
				!(pCard->GetCardType().IsArtifact() || pCard->GetCardType().IsCreature()))
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Return %s to the battlefield"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
		if (!entries.empty())
		{
			m_Selection.AddSelectionRequest(entries, 0, 1, this, pController, (DWORD)nManaValue);
			return;
		}
	}

	// (the chosen cards return at the same time)
	for (size_t i = 0; i < m_Chosen.size(); ++i)
		if (m_Chosen[i]->GetZoneId() == ZoneId::Graveyard)
			CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(m_Chosen[i]);
	m_Chosen.clear();
	m_Discarded.clear();
}

void CQueenKaylabinKroogCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		if (it->bSelected)
			m_Chosen.push_back((CCard*)it->dwContext);
	RequestManaValue(pSelectionPlayer, (int)dwContext1 + 1);
}

//____________________________________________________________________________
//
CRazorlashTransmograntCard::CRazorlashTransmograntCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Razorlash Transmogrant"), CardType::_ArtifactCreature, CREATURE_TYPE(Zombie), nID,
		_T("2"), Power(3), Life(1))
{
	// This creature can't block.
	GetCreatureKeyword()->AddCantBlock(FALSE);

	// {4}{B}{B}: Return this card from your graveyard to the battlefield with a +1/+1 counter on it. This ability costs {4} less to
	// activate if an opponent controls four or more nonbasic lands. (a cheaper version with a condition, as Ghalta)
	LPCTSTR costs[] = { _T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, BLACK_MANA_TEXT BLACK_MANA_TEXT };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		cpAbility->SetGraveyardOnly();
		cpAbility->SetAbilityText(_T("Return this card from your graveyard to the battlefield with a +1/+1 counter on it. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRazorlashTransmograntCard::BeforeReturn));
		AddPlayableIf(this, cpAbility.GetPointer(), i == 0 ? &CRazorlashTransmograntCard::CantReduce : &CRazorlashTransmograntCard::CanReduce);
		AddAbility(cpAbility.GetPointer());
	}
}

BOOL CRazorlashTransmograntCard::CanReduce(BOOL bIncludeTricks)
{
	AndCardComparer nonbasic(new CardTypeComparer(CardType::_Land, false),
		new NegateCardComparer(new CardTypeComparer(CardType::BasicLand, false)));
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer == GetController())
			continue;
		int nCount = 0;
		CZone* pBattlefield = pPlayer->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (nonbasic(pBattlefield->GetAt(i)))
				++nCount;
		if (nCount >= 4)
			return TRUE;
	}
	return FALSE;
}

BOOL CRazorlashTransmograntCard::CantReduce(BOOL bIncludeTricks)
{
	return !CanReduce(bIncludeTricks);
}

bool CRazorlashTransmograntCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
		AddPlusCounter(this, 1);
	}
	return true;
}

//____________________________________________________________________________
//
CReconstructedThopterCard::CReconstructedThopterCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Reconstructed Thopter"), CardType::_ArtifactCreature, CREATURE_TYPE(Thopter), nID,
		_T("3"), Power(2), Life(1))
	, m_Unearth(this)
{
	// Unearth {2}
	m_Unearth.AddUnearth(_T("2"));
}

//____________________________________________________________________________
//
CRootwireAmalgamCard::CRootwireAmalgamCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rootwire Amalgam"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("5"), Power(5), Life(5))
	, m_Prototype(this)
{
	// Prototype {1}{G} - 2/3
	m_Prototype.AddPrototypeSpell(_T("1") GREEN_MANA_TEXT, Power(2), Life(3));

	// {3}{G}{G}, Sacrifice this creature: Create an X/X colorless Golem artifact creature token, where X is three times this
	// creature's power. It gains haste until end of turn. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Create an X/X Golem token, where X is three times this creature's power. Activates"));
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRootwireAmalgamCard::BeforeGolem));
	AddAbility(cpAbility.GetPointer());
}

bool CRootwireAmalgamCard::BeforeGolem(CAbilityAction* pAction)
{
	int nX = 3 * GET_INTEGER(GetLastKnownPower());
	if (nX < 0)
		nX = 0;
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), GOLEM_G_TOKEN_NAME_BRO, GOLEM_G_TOKEN_ID_BRO, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
	{
		SetBasePowerToughness(tokens.GetAt(i), nX, nX, FALSE);
		CCreatureCard* pToken = dynamic_cast<CCreatureCard*>(tokens.GetAt(i));
		if (pToken)
			pToken->GetCreatureKeyword()->AddHaste(TRUE);
	}
	return true;
}

//____________________________________________________________________________
//
CRustGoliathCard::CRustGoliathCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rust Goliath"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("10"), Power(10), Life(10))
	, m_Prototype(this)
{
	// Prototype {3}{G}{G} - 3/5
	m_Prototype.AddPrototypeSpell(_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(5));

	// Reach, trample
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);
}

//____________________________________________________________________________
//
CSarinthGreatwurmCard::CSarinthGreatwurmCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sarinth Greatwurm"), CardType::Creature, CREATURE_TYPE(Wurm), nID,
		_T("4") RED_MANA_TEXT GREEN_MANA_TEXT, Power(7), Life(6))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever a land enters, create a tapped Powerstone token.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSarinthGreatwurmCard::BeforePowerstone));
	AddAbility(cpAbility.GetPointer());
}

bool CSarinthGreatwurmCard::BeforePowerstone(CAbilityAction* pAction)
{
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CScrapworkCohortCard::CScrapworkCohortCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scrapwork Cohort"), CardType::_ArtifactCreature, CREATURE_TYPE(Soldier), nID,
		_T("4"), Power(3), Life(1))
	, m_Unearth(this)
{
	// When this creature enters, create a 1/1 colorless Soldier artifact creature token.
	AddEnterTrigger(this, &CScrapworkCohortCard::BeforeToken);

	// Unearth {2}{W}
	m_Unearth.AddUnearth(_T("2") WHITE_MANA_TEXT);
}

bool CScrapworkCohortCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SOLDIER_AC_TOKEN_NAME_BRO, SOLDIER_AC_TOKEN_ID_BRO, 1);
	return true;
}

//____________________________________________________________________________
//
CScrapworkMuttCard::CScrapworkMuttCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scrapwork Mutt"), CardType::_ArtifactCreature, CREATURE_TYPE(Dog), nID,
		_T("2"), Power(2), Life(1))
	, m_Unearth(this)
{
	// When this creature enters, you may discard a card. If you do, draw a card.
	AddEnterTrigger(this, &CScrapworkMuttCard::BeforeRummage, true);

	// Unearth {1}{R}
	m_Unearth.AddUnearth(_T("1") RED_MANA_TEXT);
}

bool CScrapworkMuttCard::BeforeRummage(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (pController->GetZoneById(ZoneId::Hand)->GetSize() == 0)
		return true;
	DiscardCards(GetGame(), pController, 1);
	DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CScrapworkRagerCard::CScrapworkRagerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Scrapwork Rager"), CardType::_ArtifactCreature, CREATURE_TYPE2(Phyrexian, Horror), nID,
		_T("4"), Power(2), Life(2))
	, m_Unearth(this)
{
	// When this creature enters, you draw a card and you lose 1 life.
	AddEnterTrigger(this, &CScrapworkRagerCard::BeforeDraw);

	// Unearth {3}{B}
	m_Unearth.AddUnearth(_T("3") BLACK_MANA_TEXT);
}

bool CScrapworkRagerCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 1);
	CLifeModifier(Life(-1), this, PreventableType::NotPreventable, DamageType::NotDealingDamage).ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CSimianSimulacrumCard::CSimianSimulacrumCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Simian Simulacrum"), CardType::_ArtifactCreature, CREATURE_TYPE(Ape), nID,
		_T("3"), Power(2), Life(1))
	, m_Unearth(this)
{
	// When this creature enters, put two +1/+1 counters on target creature you control.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSimianSimulacrumCard::BeforeCounters, false, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();

	// Unearth {2}{G}{G}
	m_Unearth.AddUnearth(_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT);
}

bool CSimianSimulacrumCard::BeforeCounters(CAbilityAction* pAction)
{
	AddPlusCounter(pAction->GetAssociatedCard(), 2);
	return false;
}

//____________________________________________________________________________
//
CSkitterbeamBattalionCard::CSkitterbeamBattalionCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skitterbeam Battalion"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("9"), Power(4), Life(4))
	, m_Prototype(this)
{
	// Prototype {3}{R}{R} - 2/2
	m_Prototype.AddPrototypeSpell(_T("3") RED_MANA_TEXT RED_MANA_TEXT, Power(2), Life(2));

	// Trample, haste
	GetCreatureKeyword()->AddTrample(FALSE);
	GetCreatureKeyword()->AddHaste(FALSE);

	// When this creature enters, if you cast it, create two tokens that are copies of it.
	// Partial: the copies of a prototyped creature have its normal characteristics (as every copy of a prototyped permanent).
	AddEnterIfTrigger(this, &CSkitterbeamBattalionCard::SetCastContext, &CSkitterbeamBattalionCard::BeforeCopies);
}

bool CSkitterbeamBattalionCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast;
}

bool CSkitterbeamBattalionCard::BeforeCopies(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	for (int i = 0; i < 2; ++i)
	{
		CCountedCardContainer tokens;
		CCardCopyModifier(GetGame(), this, NULL, NULL, &tokens).ApplyTo(this);
	}
	return true;
}

//____________________________________________________________________________
//
CSkyfisherSpiderCard::CSkyfisherSpiderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Skyfisher Spider"), CardType::Creature, CREATURE_TYPE(Spider), nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this creature enters, you may sacrifice another creature. When you do, destroy target nonland permanent.
	// Partial: the target is chosen when the ability triggers.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSkyfisherSpiderCard::BeforeDestroy, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));

	// When this creature dies, you may gain 1 life for each creature card in your graveyard. If you do, exile this card from your
	// graveyard.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
						   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetLeaveEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->GetTrigger().SetToThisZoneOnly(ZoneId::Graveyard);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSkyfisherSpiderCard::BeforeGain));
	AddAbility(cpAbility.GetPointer());
}

bool CSkyfisherSpiderCard::BeforeDestroy(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	int nBefore = m_OtherCreatureFilter.CountIncluded(battlefield);
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 0, 1, &m_OtherCreatureFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	if (m_OtherCreatureFilter.CountIncluded(battlefield) < nBefore)
		DestroyPermanent(pAction->GetAssociatedCard(), pController);
	return false;
}

bool CSkyfisherSpiderCard::BeforeGain(CAbilityAction* pAction)
{
	int nCount = CountCreatureCardsInGraveyard(pAction->GetController());
	if (nCount > 0)
		GainLife(this, pAction->GetController(), nCount);
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CSpectrumSentinelCard::CSpectrumSentinelCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spectrum Sentinel"), CardType::_ArtifactCreature, CREATURE_TYPE(Soldier), nID,
		_T("1"), Power(1), Life(2))
	, m_MulticoloredFilter(_T("a multicolored card"), _T("multicolored cards"), new CardMulticoloredComparer)
{
	// Protection from multicolored (as Basri's Lieutenant)
	GetCardKeyword()->AddSpecialProtection(FALSE, &m_MulticoloredFilter);

	// Whenever a nonbasic land an opponent controls enters, you gain 1 life.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
		new NegateCardComparer(new CardTypeComparer(CardType::BasicLand, false)));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSpectrumSentinelCard::SetLandContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSpectrumSentinelCard::BeforeGain));
	AddAbility(cpAbility.GetPointer());
}

bool CSpectrumSentinelCard::SetLandContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard->GetController() != GetController();
}

bool CSpectrumSentinelCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSpotterThopterCard::CSpotterThopterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Spotter Thopter"), CardType::_ArtifactCreature, CREATURE_TYPE(Thopter), nID,
		_T("8"), Power(4), Life(5))
	, m_Prototype(this)
{
	// Prototype {3}{U} - 2/3
	m_Prototype.AddPrototypeSpell(_T("3") BLUE_MANA_TEXT, Power(2), Life(3));

	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// When this creature enters, scry X, where X is its power.
	AddEnterTrigger(this, &CSpotterThopterCard::BeforeScry);
}

bool CSpotterThopterCard::BeforeScry(CAbilityAction* pAction)
{
	int nPower = GET_INTEGER(GetLastKnownPower());
	if (nPower > 0)
		CScryModifier(GetGame(), nPower, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSteelExemplarCard::CSteelExemplarCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Steel Exemplar"), CardType::_ArtifactCreature, CREATURE_TYPE(Wizard), nID,
		_T("5"), Power(4), Life(4))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CSteelExemplarCard::OnZoneChanged))
{
	// Trample
	GetCreatureKeyword()->AddTrample(FALSE);

	// This creature enters with two +1/+1 counters on it unless two or more colors of mana were spent to cast it. (as AEther Figment)
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
}

void CSteelExemplarCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone || pToZone->GetZoneId() != ZoneId::Battlefield ||
		pFromZone->GetZoneId() == ZoneId::Battlefield)
		return;
	if (moveType == MoveType::Cast && GetLastCastingManaCost().GetColorCount(FALSE) >= 2)
		return;
	CCardCounterModifier(_T("+1/+1"), 2).ApplyTo(this);
}

//____________________________________________________________________________
//
CSteelSeraphCard::CSteelSeraphCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Steel Seraph"), CardType::_ArtifactCreature, CREATURE_TYPE(Angel), nID,
		_T("6"), Power(5), Life(4))
	, m_Prototype(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSteelSeraphCard::OnSelected))
{
	// Prototype {1}{W}{W} - 3/3
	m_Prototype.AddPrototypeSpell(_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3));

	// Flying
	GetCreatureKeyword()->AddFlying(FALSE);

	// At the beginning of combat on your turn, target creature you control gains your choice of flying, vigilance, or lifelink until
	// end of turn.
	CTargeting* pTargeting = AddStepTargetTrigger(this, NodeId::BeginningOfCombatStep, &CSteelSeraphCard::SetCombatContext,
		&CSteelSeraphCard::BeforeChoose, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CSteelSeraphCard::SetCombatContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return GetGame()->GetActivePlayer() == GetController();
}

bool CSteelSeraphCard::BeforeChoose(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;

	LPCTSTR texts[] = { _T("Flying"), _T("Vigilance"), _T("Lifelink") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 3; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)(i + 1);
		entry.strText.Format(_T("%s gains %s until end of turn"), pTarget->GetCardName(TRUE), texts[i]);
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController(), (DWORD)pTarget);
	return false;
}

void CSteelSeraphCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pTarget = (CCard*)dwContext1;
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		if (it->dwContext == 1)
			PumpCreature(pTarget, 0, 0, CreatureKeyword::Flying);
		else if (it->dwContext == 2)
			PumpCreature(pTarget, 0, 0, CreatureKeyword::Vigilance);
		else
			GainCardKeyword(pTarget, CardKeyword::Lifelink);
	}
}

//____________________________________________________________________________
//
CStoneRetrievalUnitCard::CStoneRetrievalUnitCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stone Retrieval Unit"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("4"), Power(2), Life(3))
{
	// When this creature enters, create a tapped Powerstone token.
	AddEnterTrigger(this, &CStoneRetrievalUnitCard::BeforePowerstone);
}

bool CStoneRetrievalUnitCard::BeforePowerstone(CAbilityAction* pAction)
{
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CSuChiCaveGuardCard::CSuChiCaveGuardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Su-Chi Cave Guard"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("8"), Power(8), Life(8))
	, m_Ward(this)
{
	// Vigilance, ward {4}
	GetCreatureKeyword()->AddVigilance(FALSE);
	m_Ward.SetManaCost(_T("4"));

	// When this creature dies, add eight {C}. Until end of turn, you don't lose this mana as steps and phases end.
	// Partial: the mana empties as any other mana.
	AddDiesTrigger(this, &CSuChiCaveGuardCard::BeforeMana);
}

bool CSuChiCaveGuardCard::BeforeMana(CAbilityAction* pAction)
{
	CManaPoolModifier(CManaPoolModifier::Operation::Add, CManaPool::CManaPool(_T("8"))).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSurgeEngineCard::CSurgeEngineCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Surge Engine"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("2"), Power(3), Life(2))
	, m_bDrew(FALSE)
{
	// Defender
	GetCreatureKeyword()->AddDefender(FALSE);

	// {U}: This creature loses defender and gains "This creature can't be blocked."
	AddSelfAbility(this, BLUE_MANA_TEXT, _T("This creature loses defender and gains \"This creature can't be blocked.\" Activates"),
		&CSurgeEngineCard::BeforeUnblockable);

	// {2}{U}: This creature becomes blue and has base power and toughness 5/4. Activate only if this creature doesn't have defender.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLUE_MANA_TEXT));
		cpAbility->SetAbilityText(_T("This creature becomes blue and has base power and toughness 5/4. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSurgeEngineCard::BeforeBlue));
		AddPlayableIf(this, cpAbility.GetPointer(), &CSurgeEngineCard::HasNoDefender);
		AddAbility(cpAbility.GetPointer());
	}

	// {4}{U}{U}: Draw three cards. Activate only if this creature is blue and only once.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT));
		cpAbility->SetAbilityText(_T("Draw three cards. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSurgeEngineCard::BeforeDraw));
		AddPlayableIf(this, cpAbility.GetPointer(), &CSurgeEngineCard::CanDraw);
		AddAbility(cpAbility.GetPointer());
	}
}

BOOL CSurgeEngineCard::HasNoDefender(BOOL bIncludeTricks)
{
	return !GetCreatureKeyword()->Defender();
}

BOOL CSurgeEngineCard::CanDraw(BOOL bIncludeTricks)
{
	return !m_bDrew && (GetCardType() & CardType::Blue).Any();
}

bool CSurgeEngineCard::BeforeUnblockable(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	CCreatureKeywordModifier pModifier;
	pModifier.GetModifier().SetToRemove(CreatureKeyword::Defender);
	pModifier.GetModifier().SetOneTurnOnly(FALSE);
	pModifier.ApplyTo(this);
	GetCreatureKeyword()->AddUnblockable(FALSE);
	return true;
}

bool CSurgeEngineCard::BeforeBlue(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	CCardTypeModifier(CardType::Blue).ApplyTo(this);
	SetBasePowerToughness(this, 5, 4, FALSE);
	return true;
}

bool CSurgeEngineCard::BeforeDraw(CAbilityAction* pAction)
{
	m_bDrew = TRUE;
	DrawCards(GetGame(), pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CSwiftgearDrakeCard::CSwiftgearDrakeCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Swiftgear Drake"), CardType::_ArtifactCreature, CREATURE_TYPE(Drake), nID,
		_T("5"), Power(2), Life(4))
{
	// Flying, haste
	GetCreatureKeyword()->AddHaste(FALSE);

	// When this creature enters, put up to one target card from a graveyard on the bottom of its owner's library.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CSwiftgearDrakeCard::BeforeBottom, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new TrueCardComparer);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetSubjectCount(0, 1);
}

bool CSwiftgearDrakeCard::BeforeBottom(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Library, TRUE, MoveType::Others, pAction->GetController());
		pModifier.SetToTop(FALSE);
		pModifier.ApplyTo(pCard);
	}
	return false;
}

//____________________________________________________________________________
//
CTerisianMindbreakerCard::CTerisianMindbreakerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Terisian Mindbreaker"), CardType::_ArtifactCreature, CREATURE_TYPE(Juggernaut), nID,
		_T("7"), Power(6), Life(4))
	, m_Unearth(this)
{
	// Whenever this creature attacks, defending player mills half their library, rounded up. (the defending player is the opponent
	// of a two-player game)
	AddSelfAttackTrigger(this, &CTerisianMindbreakerCard::BeforeMill);

	// Unearth {1}{U}{U}{U}
	m_Unearth.AddUnearth(_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT);
}

bool CTerisianMindbreakerCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pOpponent = GetFirstOpponent(GetGame(), pAction->GetController());
	if (pOpponent)
		Mill(pOpponent, (pOpponent->GetZoneById(ZoneId::Library)->GetSize() + 1) / 2);
	return true;
}

//____________________________________________________________________________
//
CTerrorBallistaCard::CTerrorBallistaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Terror Ballista"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("7"), Power(5), Life(3))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
	, m_Unearth(this)
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever this creature attacks, you may sacrifice another creature. When you do, destroy target creature an opponent controls.
	// Partial: the target is chosen when the ability triggers.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CTerrorBallistaCard::BeforeDestroy, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// Unearth {3}{B}{B}
	m_Unearth.AddUnearth(_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT);
}

bool CTerrorBallistaCard::BeforeDestroy(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	const CCountedCardContainer& battlefield = pController->GetZoneById(ZoneId::Battlefield)->GetCardContainer();
	int nBefore = m_OtherCreatureFilter.CountIncluded(battlefield);
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 0, 1, &m_OtherCreatureFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	if (m_OtherCreatureFilter.CountIncluded(battlefield) < nBefore)
		DestroyPermanent(pAction->GetAssociatedCard(), pController);
	return false;
}

//____________________________________________________________________________
//
CThirdPathIconoclastCard::CThirdPathIconoclastCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Third Path Iconoclast"), CardType::Creature, CREATURE_TYPE2(Human, Monk), nID,
		BLUE_MANA_TEXT RED_MANA_TEXT, Power(2), Life(1))
{
	// Whenever you cast a noncreature spell, create a 1/1 colorless Soldier artifact creature token.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(
		new NegateCardComparer(new CardTypeComparer(CardType::Creature, false)));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThirdPathIconoclastCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool CThirdPathIconoclastCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SOLDIER_AC_TOKEN_NAME_BRO, SOLDIER_AC_TOKEN_ID_BRO, 1);
	return true;
}

//____________________________________________________________________________
//
CThranSpiderCard::CThranSpiderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Thran Spider"), CardType::_ArtifactCreature, CREATURE_TYPE(Spider), nID,
		_T("3"), Power(2), Life(4))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// When this creature enters, you and target opponent each create a tapped Powerstone token.
	{
		typedef
			TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfInplay,
									 CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new FalseCardComparer);
		cpAbility->GetTargeting().SetIncludePlayers(TRUE);
		cpAbility->GetTargeting().SetIncludeOpponentPlayersOnly();
		cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CThranSpiderCard::BeforePowerstones));
		AddAbility(cpAbility.GetPointer());
	}

	// {7}: Look at the top four cards of your library. You may reveal an artifact card from among them and put it into your hand. Put
	// the rest on the bottom of your library in a random order. (partial: not in a random order)
	AddSelfAbility(this, _T("7"), _T("Look at the top four cards of your library and put an artifact card among them into your hand. Activates"),
		&CThranSpiderCard::BeforeLook);
}

bool CThranSpiderCard::BeforePowerstones(CAbilityAction* pAction)
{
	CreateTappedPowerstones(GetGame(), pAction->GetController(), 1);
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (pOpponent)
		CreateTappedPowerstones(GetGame(), pOpponent, 1);
	return false;
}

bool CThranSpiderCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHand(GetGame(), pAction->GetController(), 4, CCardFilter::GetFilter(_T("artifacts")));
	return true;
}

//____________________________________________________________________________
//
CTocasiaDigSiteMentorCard::CTocasiaDigSiteMentorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tocasia, Dig Site Mentor"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Artificer), nID,
		_T("1") GREEN_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(3))
	, m_SelfFilter(_T("this card"), _T("this card"), new SpecificCardComparer(this))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTocasiaDigSiteMentorCard::OnSelected))
{
	// Creatures you control have vigilance and "{T}: Surveil 1." (as Frondland Felidar)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new AnyCreatureComparer, Power(+0), Life(+0), CreatureKeyword::Vigilance));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetOtherCardModifiers().push_back(new CCardAbilityModifier(
			CCardAbilityModifier::CreateAbilityCallback(this, &CTocasiaDigSiteMentorCard::CreateSurveilAbility)));
		AddAbility(cpAbility.GetPointer());
	}

	// {2}{G}{G}{W}{W}{U}{U}, Exile this card from your graveyard: Return any number of target artifact cards with total mana value 10
	// or less from your graveyard to the battlefield. Activate only as a sorcery.
	// Partial: the artifact cards are chosen as the ability resolves (they aren't targets).
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this,
				_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT));
		cpAbility->SetGraveyardOnly();
		cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_SelfFilter);
		cpAbility->SetAbilityText(_T("Return artifact cards with total mana value 10 or less from your graveyard to the battlefield. Activates"));
		cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTocasiaDigSiteMentorCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
}

counted_ptr<CAbility> CTocasiaDigSiteMentorCard::CreateSurveilAbility(CCard* pCard)
{
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(pCard, _T("")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Surveil 1. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTocasiaDigSiteMentorCard::BeforeSurveil));
	return counted_ptr<CAbility>(cpAbility.GetPointer());
}

bool CTocasiaDigSiteMentorCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, pAction->GetAbility()->GetCard()).ApplyTo(pAction->GetController());
	return true;
}

bool CTocasiaDigSiteMentorCard::BeforeReturn(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pGraveyard = pController->GetZoneById(ZoneId::Graveyard);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pGraveyard->GetSize(); ++i)
	{
		CCard* pCard = pGraveyard->GetAt(i);
		if (!pCard->GetCardType().IsArtifact() || (int)pCard->GetConvertedManaCost() > 10)
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Return %s (mana value %d)"), pCard->GetCardName(TRUE), (int)pCard->GetConvertedManaCost());
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, (int)entries.size(), this, pController);
	return true;
}

void CTocasiaDigSiteMentorCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	// (the cards are taken in order while their total mana value is 10 or less)
	int nTotal = 0;
	CCountedCardContainer cards;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		int nValue = (int)pCard->GetConvertedManaCost();
		if (pCard->GetZoneId() != ZoneId::Graveyard || nTotal + nValue > 10)
			continue;
		nTotal += nValue;
		cards.AddCard(pCard, CardPlacement::Top);
	}
	for (int i = 0; i < cards.GetSize(); ++i)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(cards.GetAt(i));
}

//____________________________________________________________________________
//
CTocasiasOnuletCard::CTocasiasOnuletCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tocasia's Onulet"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("5"), Power(4), Life(4))
	, m_Unearth(this)
{
	// When this creature leaves the battlefield, you gain 2 life.
	AddLeaveTrigger(this, &CTocasiasOnuletCard::BeforeGain);

	// Unearth {3}{W}
	m_Unearth.AddUnearth(_T("3") WHITE_MANA_TEXT);
}

bool CTocasiasOnuletCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CTowerWorkerCard::CTowerWorkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tower Worker"), CardType::_ArtifactCreature, CREATURE_TYPE(AssemblyWorker), nID,
		_T("3"), Power(1), Life(3))
{
	// Reach
	GetCreatureKeyword()->AddReach(FALSE);

	// {T}: Add {C}. If you control creatures named Mine Worker and Power Plant Worker, add {C}{C}{C} instead. (one mana ability for
	// each case, as Mox Amber)
	LPCTSTR mana[] = { _T("1"), _T("3") };
	for (int i = 0; i < 2; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, mana[i]));
		cpAbility->AddTapCost();
		AddPlayableIf(this, cpAbility.GetPointer(), i == 0 ? &CTowerWorkerCard::HasNoWorkers : &CTowerWorkerCard::HasWorkers);
		AddAbility(cpAbility.GetPointer());
	}
}

BOOL CTowerWorkerCard::HasWorkers(BOOL bIncludeTricks)
{
	return ControlsNamedCreatures(this, _T("Mine Worker"), _T("Power Plant Worker"));
}

BOOL CTowerWorkerCard::HasNoWorkers(BOOL bIncludeTricks)
{
	return !HasWorkers(bIncludeTricks);
}

//____________________________________________________________________________
//
CUrzaLordProtectorCard::CUrzaLordProtectorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Urza, Lord Protector"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Artificer), nID,
		_T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(4))
{
	// Artifact, instant, and sorcery spells you cast cost {1} less to cast.
	counted_ptr<CConsLessManaEnchantment> cpAbility(
		::CreateObject<CConsLessManaEnchantment>(this,
			new CardTypeComparer(CardType::Artifact | CardType::Instant | CardType::Sorcery, false), _T("1")));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());

	// {7}: If you both own and control Urza, Lord Protector and an artifact named The Mightstone and Weakstone, exile them, then meld
	// them into Urza, Planeswalker. Activate only as a sorcery.
	// Not implemented: Urza and The Mightstone and Weakstone don't meld (decision of the user).
}

//____________________________________________________________________________
//
CUrzaPrinceofKroogCard::CUrzaPrinceofKroogCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Urza, Prince of Kroog"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Artificer), nID,
		_T("2") WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(3))
{
	// Artifact creatures you control get +2/+2.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new CardTypeComparer(CardType::_ArtifactCreature, true),
			Power(+2), Life(+2)));
	cpAbility->SetAffectControllerCardsOnly();
	AddAbility(cpAbility.GetPointer());

	// {6}: Create a token that's a copy of target artifact you control, except it's a 1/1 Soldier creature in addition to its other
	// types.
	// Not implemented: a copy of a noncreature artifact can't become a creature.
}

//____________________________________________________________________________
//
CWoodcallerAutomatonCard::CWoodcallerAutomatonCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Woodcaller Automaton"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("10"), Power(8), Life(8))
	, m_Prototype(this)
{
	// Prototype {2}{G}{G} - 3/3
	m_Prototype.AddPrototypeSpell(_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3));

	// When this creature enters, if you cast it, untap target land you control. It becomes a Treefolk creature with haste and base
	// power and toughness equal to this creature's power and toughness. It's still a land. (an IsAlsoA 0/0 Treefolk, as Elvish
	// Branchbender)
	CTargeting* pTargeting = AddEnterIfTargetTrigger(this, &CWoodcallerAutomatonCard::SetCastContext,
		&CWoodcallerAutomatonCard::BeforeAnimate, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CWoodcallerAutomatonCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast;
}

bool CWoodcallerAutomatonCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pLand = pAction->GetAssociatedCard();
	if (!pLand || pLand->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (pLand->GetOrientation()->IsTapped())
		CCardOrientationModifier(FALSE).ApplyTo(pLand);

	int nPower = GET_INTEGER(GetLastKnownPower());
	int nToughness = GET_INTEGER(GetLastKnownToughness());
	CCard* pCreature = pLand;
	if (!pLand->GetCardType().IsCreature())
	{
		if (pLand->GetIsAlsoA())
			return false;
		CCardIsAlsoAModifier(_T("Treefolk (AA)"), 64053, pAction->GetController()).ApplyTo(pLand);
		pCreature = pLand->GetIsAlsoA();
	}
	CCreatureCard* pTreefolk = dynamic_cast<CCreatureCard*>(pCreature);
	if (pTreefolk)
	{
		SetBasePowerToughness(pTreefolk, nPower, nToughness, FALSE);
		pTreefolk->GetCreatureKeyword()->AddHaste(FALSE);
	}
	return false;
}

//____________________________________________________________________________
//
CYotianDissidentCard::CYotianDissidentCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Yotian Dissident"), CardType::Creature, CREATURE_TYPE2(Human, Artificer), nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(1), Life(1))
{
	// Whenever an artifact you control enters, put a +1/+1 counter on target creature you control.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CYotianDissidentCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CYotianDissidentCard::BeforeCounter(CAbilityAction* pAction)
{
	AddPlusCounter(pAction->GetAssociatedCard(), 1);
	return false;
}

//____________________________________________________________________________
//
CYotianFrontlinerCard::CYotianFrontlinerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Yotian Frontliner"), CardType::_ArtifactCreature, CREATURE_TYPE(Soldier), nID,
		_T("1"), Power(1), Life(1))
	, m_Unearth(this)
{
	// Whenever this creature attacks, another target creature you control gets +1/+1 until end of turn.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CYotianFrontlinerCard::BeforePump, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	pTargeting->SetIncludeControllerCardsOnly();

	// Unearth {W}
	m_Unearth.AddUnearth(WHITE_MANA_TEXT);
}

bool CYotianFrontlinerCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 1, 1);
	return false;
}

//____________________________________________________________________________
//
CYotianTacticianCard::CYotianTacticianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Yotian Tactician"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("2") WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(4))
{
	// Other Soldiers you control get +1/+1.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new CreatureTypeComparer(CREATURE_TYPE(Soldier), false),
			Power(+1), Life(+1)));
	cpAbility->SetAffectControllerCardsOnly();
	cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
