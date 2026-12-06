#include "stdafx.h"
#include "CardDominariaUnited.h"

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

//____________________________________________________________________________
//
counted_ptr<CCard> CreateCard(CGame* pGame, LPCTSTR strCardName, StringArray& cardClassNames, UINT uID)
{
	counted_ptr<CCard> cpCard;
	do
	{
		DEFINE_CARD(CContaminatedAquiferCard);
		DEFINE_CARD(CCrystalGrottoCard);
		DEFINE_CARD(CGeothermalBogCard);
		DEFINE_CARD(CHauntedMireCard);
		DEFINE_CARD(CIdyllicBeachfrontCard);
		DEFINE_CARD(CMoltenTributaryCard);
		DEFINE_CARD(CPlazaofHeroesCard);
		DEFINE_CARD(CRadiantGroveCard);
		DEFINE_CARD(CSacredPeaksCard);
		DEFINE_CARD(CSunlitMarshCard);
		DEFINE_CARD(CTangledIsletCard);
		DEFINE_CARD(CThranPortalCard);
		DEFINE_CARD(CWoodedRidgelineCard);
		DEFINE_CARD(CAjaniSleeperAgentCard);
		DEFINE_CARD(CJayaFieryNegotiatorCard);
		DEFINE_CARD(CKarnLivingLegacyCard);
		DEFINE_CARD(CBraidssFrightfulReturnCard);
		DEFINE_CARD(CCitizensArrestCard);
		DEFINE_CARD(CCombatResearchCard);
		DEFINE_CARD(CLeylineBindingCard);
		DEFINE_CARD(CLoveSongofNightandDayCard);
		DEFINE_CARD(CPrayerofBindingCard);
		DEFINE_CARD(CStrongholdArenaCard);
		DEFINE_CARD(CTemporaryLockdownCard);
		DEFINE_CARD(CTheCrueltyofGixCard);
		DEFINE_CARD(CTheElderDragonWarCard);
		DEFINE_CARD(CThePhasingofZhalfirCard);
		DEFINE_CARD(CTheWeatherseedTreatyCard);
		DEFINE_CARD(CTheWorldSpellCard);
		DEFINE_CARD(CUrzaAssemblestheTitansCard);
		DEFINE_CARD(CVesuvanDuplimancyCard);
		DEFINE_CARD(CYotiaDeclaresWarCard);
		DEFINE_CARD(CGoldenArgosyCard);
		DEFINE_CARD(CHerosHeirloomCard);
		DEFINE_CARD(CInscribedTabletCard);
		DEFINE_CARD(CJodahsCodexCard);
		DEFINE_CARD(CKarnsSylexCard);
		DEFINE_CARD(CRelicofLegendsCard);
		DEFINE_CARD(CTimelessLotusCard);
		DEFINE_CARD(CVanquishersAxeCard);
		DEFINE_CARD(CWeatherlightCompleatedCard);
		DEFINE_CARD(CAggressiveSabotageCard);
		DEFINE_CARD(CChaoticTransformationCard);
		DEFINE_CARD(CChokingMiasmaCard);
		DEFINE_CARD(CCosmicEpiphanyCard);
		DEFINE_CARD(CDragtotheBottomCard);
		DEFINE_CARD(CHerdMigrationCard);
		DEFINE_CARD(CImpedeMomentumCard);
		DEFINE_CARD(CInThralltothePitCard);
		DEFINE_CARD(CJayasFirenadoCard);
		DEFINE_CARD(CPhyrexianEspionageCard);
		DEFINE_CARD(CPilferCard);
		DEFINE_CARD(CRunicShotCard);
		DEFINE_CARD(CScouttheWildernessCard);
		DEFINE_CARD(CSheoldredsRestorationCard);
		DEFINE_CARD(CSilverScrutinyCard);
		DEFINE_CARD(CSlimefootsSurveyCard);
		DEFINE_CARD(CSmashtoDustCard);
		DEFINE_CARD(CTemporalFirestormCard);
		DEFINE_CARD(CThreatsUndetectedCard);
		DEFINE_CARD(CTolarianGeyserCard);
		DEFINE_CARD(CUrborgRepossessionCard);
		DEFINE_CARD(CArtilleryBlastCard);
		DEFINE_CARD(CBattleRageBlessingCard);
		DEFINE_CARD(CBiteDownCard);
		DEFINE_CARD(CColossalGrowthCard);
		DEFINE_CARD(CCutDownCard);
		DEFINE_CARD(CDestroyEvilCard);
		DEFINE_CARD(CErtaisScornCard);
		DEFINE_CARD(CExtinguishtheLightCard);
		DEFINE_CARD(CFiresofVictoryCard);
		DEFINE_CARD(CFlowstoneInfusionCard);
		DEFINE_CARD(CFuriousBellowCard);
		DEFINE_CARD(CHeroicChargeCard);
		DEFINE_CARD(CHurloonBattleHymnCard);
		DEFINE_CARD(CJoinForcesCard);
		DEFINE_CARD(CJointExplorationCard);
		DEFINE_CARD(CProtecttheNegotiatorsCard);
		DEFINE_CARD(CRonasVortexCard);
		DEFINE_CARD(CShadowProphecyCard);
		DEFINE_CARD(CShoreUpCard);
		DEFINE_CARD(CStallforTimeCard);
		DEFINE_CARD(CStrengthoftheCoalitionCard);
		DEFINE_CARD(CTailSwipeCard);
		DEFINE_CARD(CTakeUptheShieldCard);
		DEFINE_CARD(CTearAsunderCard);
		DEFINE_CARD(CTimelyInterferenceCard);
		DEFINE_CARD(CTributetoUrborgCard);
		DEFINE_CARD(CTwinfernoCard);
		DEFINE_CARD(CWarhostsFrenzyCard);
		DEFINE_CARD(CArchangelofWrathCard);
		DEFINE_CARD(CArgivianCavalierCard);
		DEFINE_CARD(CArgivianPhalanxCard);
		DEFINE_CARD(CBenalishFaithbonderCard);
		DEFINE_CARD(CBenalishSleeperCard);
		DEFINE_CARD(CCharismaticVanguardCard);
		DEFINE_CARD(CCleavingSkyriderCard);
		DEFINE_CARD(CClockworkDrawbridgeCard);
		DEFINE_CARD(CCoalitionSkyknightCard);
		DEFINE_CARD(CDanithaBenaliasHopeCard);
		DEFINE_CARD(CDefilerofFaithCard);
		DEFINE_CARD(CGuardianofNewBenaliaCard);
		DEFINE_CARD(CJuniperOrderRootweaverCard);
		DEFINE_CARD(CKnightofDawnsLightCard);
		DEFINE_CARD(CMesaCavalierCard);
		DEFINE_CARD(CPhyrexianMissionaryCard);
		DEFINE_CARD(CResoluteReinforcementsCard);
		DEFINE_CARD(CSamiteHerbalistCard);
		DEFINE_CARD(CSerraRedeemerCard);
		DEFINE_CARD(CShalaisAcolyteCard);
		DEFINE_CARD(CValiantVeteranCard);
		DEFINE_CARD(CWingmantleChaplainCard);
		DEFINE_CARD(CBarkweaveCrusherCard);
		DEFINE_CARD(CBogBadgerCard);
		DEFINE_CARD(CBriarHydraCard);
		DEFINE_CARD(CDeathbloomGardenerCard);
		DEFINE_CARD(CDefilerofVigorCard);
		DEFINE_CARD(CElfhameWurmCard);
		DEFINE_CARD(CElvishHydromancerCard);
		DEFINE_CARD(CFloriferousVinewallCard);
		DEFINE_CARD(CHexbaneTortoiseCard);
		DEFINE_CARD(CLeafCrownedVisionaryCard);
		DEFINE_CARD(CLinebreakerBalothCard);
		DEFINE_CARD(CLlanowarGreenwidowCard);
		DEFINE_CARD(CLlanowarLoamspeakerCard);
		DEFINE_CARD(CLlanowarStalkerCard);
		DEFINE_CARD(CMagnigothSentryCard);
		DEFINE_CARD(CMossbeardAncientCard);
		DEFINE_CARD(CNishobaBrawlerCard);
		DEFINE_CARD(CQuirionBeastcallerCard);
		DEFINE_CARD(CSilverbackElderCard);
		DEFINE_CARD(CSunbathingRootwallaCard);
		DEFINE_CARD(CTerritorialMaroCard);
		DEFINE_CARD(CUrborgLhurgoyfCard);
		DEFINE_CARD(CVineshaperProdigyCard);
		DEFINE_CARD(CYavimayaIconoclastCard);
		DEFINE_CARD(CYavimayaSojournerCard);
		DEFINE_CARD(CBalduvianBerserkerCard);
		DEFINE_CARD(CCoalitionWarbruteCard);
		DEFINE_CARD(CDefilerofInstinctCard);
		DEFINE_CARD(CElectrostaticInfantryCard);
		DEFINE_CARD(CFlowstoneKavuCard);
		DEFINE_CARD(CGhituAmplifierCard);
		DEFINE_CARD(CGoblinPickerCard);
		DEFINE_CARD(CHurlerCyclopsCard);
		DEFINE_CARD(CKeldonStrikeTeamCard);
		DEFINE_CARD(CMeriasOutriderCard);
		DEFINE_CARD(CMoltenMonstrosityCard);
		DEFINE_CARD(CPhoenixChickCard);
		DEFINE_CARD(CRadhasFirebrandCard);
		DEFINE_CARD(CRagefireHellkiteCard);
		DEFINE_CARD(CRundveltHordemasterCard);
		DEFINE_CARD(CShivanDevastatorCard);
		DEFINE_CARD(CSproutingGoblinCard);
		DEFINE_CARD(CSqueeDubiousMonarchCard);
		DEFINE_CARD(CViashinoBranchriderCard);
		DEFINE_CARD(CYavimayaSteelcrusherCard);
		DEFINE_CARD(CBalduvianAtrocityCard);
		DEFINE_CARD(CBattleflySwarmCard);
		DEFINE_CARD(CBlightPileCard);
		DEFINE_CARD(CBraidsArisenNightmareCard);
		DEFINE_CARD(CCultConscriptCard);
		DEFINE_CARD(CDefilerofFleshCard);
		DEFINE_CARD(CEerieSoultenderCard);
		DEFINE_CARD(CEvolvedSleeperCard);
		DEFINE_CARD(CGibberingBarricadeCard);
		DEFINE_CARD(CKnightofDusksShadowCard);
		DEFINE_CARD(CMonstrousWarLeechCard);
		DEFINE_CARD(CPhyrexianVivisectorCard);
		DEFINE_CARD(CPhyrexianWarhorseCard);
		DEFINE_CARD(CSengirConnoisseurCard);
		DEFINE_CARD(CShadowRitePriestCard);
		DEFINE_CARD(CSheoldredtheApocalypseCard);
		DEFINE_CARD(CSplatterGoblinCard);
		DEFINE_CARD(CTatteredApparitionCard);
		DEFINE_CARD(CTheRavenManCard);
		DEFINE_CARD(CToxicAbominationCard);
		DEFINE_CARD(CTyrannicalPitlordCard);
		DEFINE_CARD(CWrithingNecromassCard);
		DEFINE_CARD(CAcademyWallCard);
		DEFINE_CARD(CAetherChannelerCard);
		DEFINE_CARD(CBattlewingMysticCard);
		DEFINE_CARD(CCoralColonyCard);
		DEFINE_CARD(CDefilerofDreamsCard);
		DEFINE_CARD(CDjinnoftheFountainCard);
		DEFINE_CARD(CFrostfistStriderCard);
		DEFINE_CARD(CHaughtyDjinnCard);
		DEFINE_CARD(CHauntingFigmentCard);
		DEFINE_CARD(CMicromancerCard);
		DEFINE_CARD(CPixieIllusionistCard);
		DEFINE_CARD(CSoaringDrakeCard);
		DEFINE_CARD(CSphinxofClearSkiesCard);
		DEFINE_CARD(CTalasLookoutCard);
		DEFINE_CARD(CTidepoolTurtleCard);
		DEFINE_CARD(CTolarianTerrorCard);
		DEFINE_CARD(CVodalianHexcatcherCard);
		DEFINE_CARD(CVodalianMindsingerCard);
		DEFINE_CARD(CVodaSeaScavengerCard);
		DEFINE_CARD(CVolsheTideturnerCard);
		DEFINE_CARD(CAronBenaliasRuinCard);
		DEFINE_CARD(CAstorBearerofBladesCard);
		DEFINE_CARD(CAutomaticLibrarianCard);
		DEFINE_CARD(CBairdArgivianRecruiterCard);
		DEFINE_CARD(CBalmorBattlemageCaptainCard);
		DEFINE_CARD(CBortukBonerattleCard);
		DEFINE_CARD(CElasilKorSadisticPilgrimCard);
		DEFINE_CARD(CErtaiResurrectedCard);
		DEFINE_CARD(CGarnaBloodfistofKeldCard);
		DEFINE_CARD(CKingDarienXLVIIICard);
		DEFINE_CARD(CLagomosHandofHatredCard);
		DEFINE_CARD(CMeriaScholarofAntiquityCard);
		DEFINE_CARD(CNaelAvizoaAeronautCard);
		DEFINE_CARD(CNemataPrimevalWardenCard);
		DEFINE_CARD(CQueenAllenalofRuadachCard);
		DEFINE_CARD(CRadhaCoalitionWarlordCard);
		DEFINE_CARD(CRaffWeatherlightStalwartCard);
		DEFINE_CARD(CRatadrabikofUrborgCard);
		DEFINE_CARD(CRonaSheoldredsFaithfulCard);
		DEFINE_CARD(CRulikMonsWarrenChiefCard);
		DEFINE_CARD(CSalvagedManaworkerCard);
		DEFINE_CARD(CShieldWallSentinelCard);
		DEFINE_CARD(CSolKanartheTaintedCard);
		DEFINE_CARD(CSoulofWindgraceCard);
		DEFINE_CARD(CStennParanoidPartisanCard);
		DEFINE_CARD(CTatyovaStewardofTidesCard);
		DEFINE_CARD(CToriDAvenantFuryRiderCard);
		DEFINE_CARD(CTuraKennerudSkyknightCard);
		DEFINE_CARD(CUurgSpawnofTurgCard);
		DEFINE_CARD(CVoharVodalianDesecratorCard);
		DEFINE_CARD(CWalkingBulwarkCard);
		DEFINE_CARD(CZarOjanenScionofEfravaCard);
		DEFINE_CARD(CZurEternalSchemerCard);
		DEFINE_CARD(CJhoiraAgelessInnovatorCard);
	} while (false);

	return cpCard;
}

//____________________________________________________________________________
//
CDmuDualBase::CDmuDualBase(CGame* pGame, LPCTSTR strCardName, UINT nID, CardType landTypes, LPCTSTR strMana1, LPCTSTR strMana2)
	: CDualLandCard(pGame, strCardName, nID, landTypes | CardType::NonbasicLand, strMana1, strMana2)
{
	// This land enters tapped.
	SetIntoPlayTapped();
}

//____________________________________________________________________________
//
CContaminatedAquiferCard::CContaminatedAquiferCard(CGame* pGame, UINT nID)
	: CDmuDualBase(pGame, _T("Contaminated Aquifer"), nID, CardType::Island | CardType::Swamp, BLUE_MANA_TEXT, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CCrystalGrottoCard::CCrystalGrottoCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Crystal Grotto"), nID)
{
	// When this land enters, scry 1.
	AddEnterTrigger(this, &CCrystalGrottoCard::BeforeScry);

	// {T}: Add {C}.
	AddTapManaAbility(this, _T("1"));

	// {1}, {T}: Add one mana of any color.
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T("1"), AbilityType::Activated, colors[i]));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
	}
}

bool CCrystalGrottoCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CGeothermalBogCard::CGeothermalBogCard(CGame* pGame, UINT nID)
	: CDmuDualBase(pGame, _T("Geothermal Bog"), nID, CardType::Swamp | CardType::Mountain, BLACK_MANA_TEXT, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CHauntedMireCard::CHauntedMireCard(CGame* pGame, UINT nID)
	: CDmuDualBase(pGame, _T("Haunted Mire"), nID, CardType::Swamp | CardType::Forest, BLACK_MANA_TEXT, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CIdyllicBeachfrontCard::CIdyllicBeachfrontCard(CGame* pGame, UINT nID)
	: CDmuDualBase(pGame, _T("Idyllic Beachfront"), nID, CardType::Plains | CardType::Island, WHITE_MANA_TEXT, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CMoltenTributaryCard::CMoltenTributaryCard(CGame* pGame, UINT nID)
	: CDmuDualBase(pGame, _T("Molten Tributary"), nID, CardType::Island | CardType::Mountain, BLUE_MANA_TEXT, RED_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CPlazaofHeroesCard::CPlazaofHeroesCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Plaza of Heroes"), nID)
{
	// {T}: Add {C}.
	AddTapManaAbility(this, _T("1"));

	// {T}: Add one mana of any color. Spend this mana only to cast a legendary spell.
	// Not implemented: the engine has no restricted mana (an unrestricted version would make it a land of every color)

	// {T}: Add one mana of any color among legendary permanents you control. (one mana ability for each color, playable if
	// you control a legendary permanent of that color, as Mox Amber)
	typedef BOOL (CPlazaofHeroesCard::*Condition)(BOOL);
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	Condition conditions[] = { &CPlazaofHeroesCard::CanWhite, &CPlazaofHeroesCard::CanBlue, &CPlazaofHeroesCard::CanBlack,
		&CPlazaofHeroesCard::CanRed, &CPlazaofHeroesCard::CanGreen };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, colors[i]));
		cpAbility->AddTapCost();
		AddAbility(cpAbility.GetPointer());
		AddPlayableIf(this, cpAbility.GetPointer(), conditions[i]);
	}

	// {3}, {T}, Exile this land: Target legendary creature gains hexproof and indestructible until end of turn.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("3"),
			new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::Legendary, false)), FALSE));
	cpAbility->AddTapCost();
	cpAbility->AddExileCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPlazaofHeroesCard::BeforeProtect));
	AddAbility(cpAbility.GetPointer());
}

BOOL CPlazaofHeroesCard::HasLegendaryColor(CardType color) const
{
	if (!GetController())
		return FALSE;
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetCardType().IsLegendary() && CardTypeComparer(color, false)(pCard))
			return TRUE;
	}
	return FALSE;
}

BOOL CPlazaofHeroesCard::CanWhite(BOOL bIncludeTricks) { return HasLegendaryColor(CardType::White); }
BOOL CPlazaofHeroesCard::CanBlue(BOOL bIncludeTricks) { return HasLegendaryColor(CardType::Blue); }
BOOL CPlazaofHeroesCard::CanBlack(BOOL bIncludeTricks) { return HasLegendaryColor(CardType::Black); }
BOOL CPlazaofHeroesCard::CanRed(BOOL bIncludeTricks) { return HasLegendaryColor(CardType::Red); }
BOOL CPlazaofHeroesCard::CanGreen(BOOL bIncludeTricks) { return HasLegendaryColor(CardType::Green); }

bool CPlazaofHeroesCard::BeforeProtect(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		GainCardKeyword(pCard, CardKeyword::Hexproof);
		GainCardKeyword(pCard, CardKeyword::Indestructible);
	}
	return false;
}

//____________________________________________________________________________
//
CRadiantGroveCard::CRadiantGroveCard(CGame* pGame, UINT nID)
	: CDmuDualBase(pGame, _T("Radiant Grove"), nID, CardType::Forest | CardType::Plains, GREEN_MANA_TEXT, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CSacredPeaksCard::CSacredPeaksCard(CGame* pGame, UINT nID)
	: CDmuDualBase(pGame, _T("Sacred Peaks"), nID, CardType::Mountain | CardType::Plains, RED_MANA_TEXT, WHITE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CSunlitMarshCard::CSunlitMarshCard(CGame* pGame, UINT nID)
	: CDmuDualBase(pGame, _T("Sunlit Marsh"), nID, CardType::Plains | CardType::Swamp, WHITE_MANA_TEXT, BLACK_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CTangledIsletCard::CTangledIsletCard(CGame* pGame, UINT nID)
	: CDmuDualBase(pGame, _T("Tangled Islet"), nID, CardType::Forest | CardType::Island, GREEN_MANA_TEXT, BLUE_MANA_TEXT)
{
}

//____________________________________________________________________________
//
CThranPortalCard::CThranPortalCard(CGame* pGame, UINT nID)
	: CNonbasicLandCard(pGame, _T("Thran Portal"), nID, CardType::_GateLand)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CThranPortalCard::OnZoneChanged))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CThranPortalCard::OnTypeSelected))
	, m_nChosen(-1)
{
	// This land enters tapped unless you control two or fewer other lands. (as the fastlands of Kaladesh)
	// As this land enters, choose a basic land type. This land is the chosen type in addition to its other types.
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// Mana abilities of this land cost an additional 1 life to activate. (the mana ability of the chosen basic land type)
	typedef BOOL (CThranPortalCard::*Condition)(BOOL);
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	Condition conditions[] = { &CThranPortalCard::CanWhite, &CThranPortalCard::CanBlue, &CThranPortalCard::CanBlack,
		&CThranPortalCard::CanRed, &CThranPortalCard::CanGreen };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, colors[i]));
		cpAbility->AddTapCost();
		cpAbility->AddPayLifeDeltaCost(Life(-1));
		AddAbility(cpAbility.GetPointer());
		AddPlayableIf(this, cpAbility.GetPointer(), conditions[i]);
	}
}

void CThranPortalCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pCard != this)
		return;

	if (pToZone->GetZoneId() != ZoneId::Battlefield)
	{
		m_nChosen = -1;
		return;
	}
	if (pFromZone->GetZoneId() == ZoneId::Battlefield)
		return;

	// Enters tapped unless you control two or fewer other lands (this land is already on the battlefield)
	CZone* pBattlefield = GetController()->GetZoneById(ZoneId::Battlefield);
	if (CCardFilter::GetFilter(_T("lands"))->CountIncluded(pBattlefield->GetCardContainer()) > 3)
		GetOrientation()->Tap();

	// Choose a basic land type
	LPCTSTR types[] = { _T("Plains"), _T("Island"), _T("Swamp"), _T("Mountain"), _T("Forest") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 5; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = i;
		entry.strText.Format(_T("%s is also %s"), GetCardName(TRUE), types[i]);
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, GetController());
}

void CThranPortalCard::OnTypeSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CardType types[] = { CardType::Plains, CardType::Island, CardType::Swamp, CardType::Mountain, CardType::Forest };
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || GetZoneId() != ZoneId::Battlefield)
			continue;
		m_nChosen = (int)it->dwContext;
		CCardTypeModifier(types[m_nChosen]).ApplyTo(this);
	}
}

//____________________________________________________________________________
//
CWoodedRidgelineCard::CWoodedRidgelineCard(CGame* pGame, UINT nID)
	: CDmuDualBase(pGame, _T("Wooded Ridgeline"), nID, CardType::Mountain | CardType::Forest, RED_MANA_TEXT, GREEN_MANA_TEXT)
{
}

//____________________________________________________________________________
//
#define AJANI_SLEEPER_AGENT_EMBLEM_NAME		_T("Ajani, Sleeper Agent Emblem")
#define AJANI_SLEEPER_AGENT_EMBLEM_ID		61188
#define JAYA_FIERY_NEGOTIATOR_EMBLEM_NAME	_T("Jaya, Fiery Negotiator Emblem")
#define JAYA_FIERY_NEGOTIATOR_EMBLEM_ID		61189
#define KARN_LIVING_LEGACY_EMBLEM_NAME		_T("Karn, Living Legacy Emblem")
#define KARN_LIVING_LEGACY_EMBLEM_ID		61190
#define MONK_B_TOKEN_NAME					_T("Monk (B)")
#define MONK_B_TOKEN_ID						55250

//____________________________________________________________________________
//
CAjaniSleeperAgentCard::CAjaniSleeperAgentCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Ajani, Sleeper Agent"), nID,
		_T("1") GREEN_MANA_TEXT GREEN_MANA_TEXT WHITE_MANA_TEXT, PlaneswalkerType::Ajani, 4)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CAjaniSleeperAgentCard::OnSelected))
	, m_bCompleated(FALSE)
{
	// {1}{G}{G/W/P}{W}. Compleated ({G/W/P} can be paid with {G}, {W}, or 2 life. If life was paid, this planeswalker enters with
	// two fewer loyalty counters.) (one version of the spell for each way of paying, as the Phyrexian mana of NEO)
	GetSpells().GetAt(0)->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAjaniSleeperAgentCard::BeforeNormalCast));
	{
		counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(),
			_T("1") GREEN_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, TRUE));
		cpSpell->SetMainSpell(FALSE);
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAjaniSleeperAgentCard::BeforeNormalCast));
		AddSpell(cpSpell.GetPointer());
	}
	{
		counted_ptr<CSpell> cpSpell(::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(),
			_T("1") GREEN_MANA_TEXT WHITE_MANA_TEXT, TRUE));
		cpSpell->AddPayLifeDeltaCost(Life(-2));
		cpSpell->SetMainSpell(FALSE);
		cpSpell->SetAbilityText(_T("Casts paying 2 life for {G/W/P} (two fewer loyalty counters)"));
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAjaniSleeperAgentCard::BeforeCompleatedCast));
		AddSpell(cpSpell.GetPointer());
	}
	{
		// (the loyalty counters are removed when it enters, without the stack)
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAjaniSleeperAgentCard::SetEnterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// +1: Reveal the top card of your library. If it's a creature or planeswalker card, put it into your hand. Otherwise, you may
	// put it on the bottom of your library.
	AddLoyaltyAbility(this, +1, _T("+1: Reveal the top card of your library. If it's a creature or planeswalker card, put it into your hand. Otherwise, you may put it on the bottom of your library."),
		&CAjaniSleeperAgentCard::BeforeReveal);

	// -3: Distribute three +1/+1 counters among up to three target creatures. They gain vigilance until end of turn.
	// (one target gets three, two targets get two and one, three targets get one each)
	CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, -3, new AnyCreatureComparer, FALSE, Characteristic::Positive,
		&CAjaniSleeperAgentCard::BeforeCounters);
	pAbility->GetTargeting()->SetSubjectCount(1, 3);
	pAbility->SetAbilityText(_T("-3: Distribute three +1/+1 counters among up to three target creatures. They gain vigilance until end of turn."));

	// -6: You get an emblem with "Whenever you cast a creature or planeswalker spell, target opponent gets two poison counters."
	AddEmblemLoyaltyAbility(this, -6, AJANI_SLEEPER_AGENT_EMBLEM_NAME, AJANI_SLEEPER_AGENT_EMBLEM_ID,
		_T("-6: You get an emblem with \"Whenever you cast a creature or planeswalker spell, target opponent gets two poison counters.\" Activates"));
}

bool CAjaniSleeperAgentCard::BeforeNormalCast(CAbilityAction* pAction)
{
	m_bCompleated = FALSE;
	return true;
}

bool CAjaniSleeperAgentCard::BeforeCompleatedCast(CAbilityAction* pAction)
{
	m_bCompleated = TRUE;
	return true;
}

bool CAjaniSleeperAgentCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType == MoveType::Cast && m_bCompleated)
		CCardCounterModifier(LOYALTY_COUNTER, -2).ApplyTo(const_cast<CAjaniSleeperAgentCard*>(this));
	m_bCompleated = FALSE;
	return false;
}

bool CAjaniSleeperAgentCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;

	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);
	if ((pTop->GetCardType() & (CardType::Creature | CardType::Planeswalker)).Any())
	{
		CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pTop);
		return true;
	}

	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 0;
	entry.cpAssociatedCard = pTop;
	entry.strText.Format(_T("Leave %s on top of your library"), pTop->GetCardName(TRUE));
	entries.push_back(entry);
	entry.dwContext = 1;
	entry.strText.Format(_T("Put %s on the bottom of your library"), pTop->GetCardName(TRUE));
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pController, (DWORD)pTop);
	return true;
}

void CAjaniSleeperAgentCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CCard* pTop = (CCard*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected || it->dwContext != 1 || !pTop || pTop->GetZoneId() != ZoneId::Library)
			continue;
		CCountedCardContainer cards;
		cards.AddCard(pTop, CardPlacement::Top);
		PutOnBottomRandomly(pSelectionPlayer, cards);		// (ReorderCards to the bottom)
	}
}

bool CAjaniSleeperAgentCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer targets, creatures;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			creatures.AddCard(targets.GetAt(i), CardPlacement::Top);

	int counts1[] = { 3 };
	int counts2[] = { 2, 1 };
	int counts3[] = { 1, 1, 1 };
	int* counts = creatures.GetSize() == 1 ? counts1 : creatures.GetSize() == 2 ? counts2 : counts3;
	for (int i = 0; i < creatures.GetSize() && i < 3; ++i)
	{
		AddPlusCounter(creatures.GetAt(i), counts[i]);
		PumpCreature(creatures.GetAt(i), 0, 0, CreatureKeyword::Vigilance);
	}
	return false;
}

//____________________________________________________________________________
//
CJayaFieryNegotiatorCard::CJayaFieryNegotiatorCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Jaya, Fiery Negotiator"), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, PlaneswalkerType::Jaya, 4)
	, m_pChosen(NULL)
	, m_nTurn(-1)
{
	// +1: Create a 1/1 red Monk creature token with prowess.
	AddLoyaltyAbility(this, +1, _T("+1: Create a 1/1 red Monk creature token with prowess."), &CJayaFieryNegotiatorCard::BeforeMonk);

	// -1: Exile the top two cards of your library. Choose one of them. You may play that card this turn.
	// Not implemented: the engine can't play exiled cards

	// -2: Choose target creature an opponent controls. Whenever you attack this turn, Jaya deals damage equal to the number of
	// attacking creatures to that creature. (the attack trigger is Jaya's: it needs Jaya on the battlefield)
	CActivatedAbility<CTargetSpell>* pAbility = AddTargetLoyaltyAbility(this, -2, new AnyCreatureComparer, FALSE, Characteristic::Negative,
		&CJayaFieryNegotiatorCard::BeforeChoose);
	pAbility->GetTargeting()->SetIncludeNonControllerCardsOnly();
	pAbility->SetAbilityText(_T("-2: Choose target creature an opponent controls. Whenever you attack this turn, Jaya deals damage equal to the number of attacking creatures to that creature."));
	AddStepTrigger(this, NodeId::DeclareAttackersStep2, false, &CJayaFieryNegotiatorCard::SetAttackContext,
		&CJayaFieryNegotiatorCard::BeforeDamage);

	// -8: You get an emblem with "Whenever you cast a red instant or sorcery spell, copy it twice. You may choose new targets for
	// the copies."
	AddEmblemLoyaltyAbility(this, -8, JAYA_FIERY_NEGOTIATOR_EMBLEM_NAME, JAYA_FIERY_NEGOTIATOR_EMBLEM_ID,
		_T("-8: You get an emblem with \"Whenever you cast a red instant or sorcery spell, copy it twice. You may choose new targets for the copies.\" Activates"));
}

bool CJayaFieryNegotiatorCard::BeforeMonk(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), MONK_B_TOKEN_NAME, MONK_B_TOKEN_ID, 1).ApplyTo(pAction->GetController());
	return true;
}

bool CJayaFieryNegotiatorCard::BeforeChoose(CAbilityAction* pAction)
{
	m_pChosen = pAction->GetAssociatedCard();
	m_nTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CJayaFieryNegotiatorCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (GetGame()->GetGameTurnNumber() != m_nTurn || !m_pChosen || m_pChosen->GetZoneId() != ZoneId::Battlefield)
		return false;
	CCountedCardContainer attackers;
	GetYourAttackers(GetController(), attackers);
	return attackers.GetSize() > 0;
}

bool CJayaFieryNegotiatorCard::BeforeDamage(CAbilityAction* pAction)
{
	CCountedCardContainer attackers;
	GetYourAttackers(pAction->GetController(), attackers);
	if (m_pChosen && m_pChosen->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreatureOrPlaneswalker(this, m_pChosen, attackers.GetSize());
	return true;
}

//____________________________________________________________________________
//
CKarnLivingLegacyCard::CKarnLivingLegacyCard(CGame* pGame, UINT nID)
	: CPlaneswalkerCard(pGame, _T("Karn, Living Legacy"), nID,
		_T("4"), PlaneswalkerType::Karn, 4)
{
	// +1: Create a tapped Powerstone token. (Partial: the Powerstone's mana has no restriction)
	AddLoyaltyAbility(this, +1, _T("+1: Create a tapped Powerstone token."), &CKarnLivingLegacyCard::BeforePowerstone);

	// -1: Pay any amount of mana. Look at that many cards from the top of your library, then put one of those cards into your hand
	// and the rest on the bottom of your library in a random order. (the rest go to the bottom in any order)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
		cpAbility->GetCost().AddCounterCost(GetLoyaltyCounter(), -1);
		cpAbility->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
		cpAbility->SetAbilityText(_T("-1: Pay any amount of mana. Look at that many cards from the top of your library, then put one of those cards into your hand and the rest on the bottom of your library."));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKarnLivingLegacyCard::BeforeLook));
		AddAbility(cpAbility.GetPointer());
	}

	// -7: You get an emblem with "Tap an untapped artifact you control: This emblem deals 1 damage to any target."
	AddEmblemLoyaltyAbility(this, -7, KARN_LIVING_LEGACY_EMBLEM_NAME, KARN_LIVING_LEGACY_EMBLEM_ID,
		_T("-7: You get an emblem with \"Tap an untapped artifact you control: This emblem deals 1 damage to any target.\" Activates"));
}

bool CKarnLivingLegacyCard::BeforePowerstone(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), POWERSTONE_TOKEN_NAME, POWERSTONE_TOKEN_ID, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (tokens.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	return true;
}

bool CKarnLivingLegacyCard::BeforeLook(CAbilityAction* pAction)
{
	int nX = GetX(pAction);
	if (nX > 0)
		LookTopToHandRestBottom(GetGame(), pAction->GetController(), nX, 1, 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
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

//____________________________________________________________________________
//
CBraidssFrightfulReturnCard::CBraidssFrightfulReturnCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Braids's Frightful Return"), CardType::GlobalEnchantment, nID,
		_T("2") BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CBraidssFrightfulReturnCard::OnSelected))
{
	// Read ahead
	m_Saga.SetReadAhead();

	// I - You may sacrifice a creature. If you do, each opponent discards a card.
	SAGA_CHAPTER(1, CBraidssFrightfulReturnCard, BeforeChapter1);

	// II - Return target creature card from your graveyard to your hand.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(2,
		CAbility::ResolutionStartedCallback(this, &CBraidssFrightfulReturnCard::BeforeChapter2), Characteristic::Positive);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
	pTargeting->SetIncludeControllerCardsOnly();

	// III - Target opponent may sacrifice a nonland, nontoken permanent of their choice. If they don't, they lose 2 life and you
	// draw a card.
	pTargeting = m_Saga.AddChapterTarget(3,
		CAbility::ResolutionStartedCallback(this, &CBraidssFrightfulReturnCard::BeforeChapter3), Characteristic::Negative);
	SetChapterPlayerTarget(pTargeting, TRUE);
}

bool CBraidssFrightfulReturnCard::BeforeChapter1(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	int nBefore = CCardFilter::GetFilter(_T("creatures"))->CountIncluded(pBattlefield->GetCardContainer());
	if (nBefore == 0)
		return true;
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 0, 1, CCardFilter::GetFilter(_T("creatures")), ZoneId::Graveyard, MoveType::Sacrifice);
	if (CCardFilter::GetFilter(_T("creatures"))->CountIncluded(pBattlefield->GetCardContainer()) < nBefore)
	{
		for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
			if (GetGame()->GetPlayer(ip) != pController)
				DiscardCards(GetGame(), GetGame()->GetPlayer(ip), 1);
	}
	return true;
}

bool CBraidssFrightfulReturnCard::BeforeChapter2(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

bool CBraidssFrightfulReturnCard::BeforeChapter3(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (!pOpponent)
		return false;

	std::vector<SelectionEntry> entries;
	SelectionEntry none;
	none.dwContext = 0;
	none.strText.Format(_T("Don't sacrifice (lose 2 life and %s draws a card)"), pAction->GetController()->GetPlayerName());
	entries.push_back(none);
	CZone* pBattlefield = pOpponent->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (pCard->GetCardType().IsLand() || pCard->GetCardType().IsToken())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Sacrifice %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pOpponent, (DWORD)pAction->GetController());
	return false;
}

void CBraidssFrightfulReturnCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CPlayer* pController = (CPlayer*)dwContext1;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pSelectionPlayer).ApplyTo(pCard);
		else
		{
			LoseLife(this, pSelectionPlayer, 2);
			if (pController)
				DrawCards(GetGame(), pController, 1);
		}
	}
}

//____________________________________________________________________________
//
CCitizensArrestCard::CCitizensArrestCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Citizen's Arrest"), CardType::GlobalEnchantment, nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, exile target creature or planeswalker an opponent controls until this enchantment leaves the
	// battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CCitizensArrestCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	pTargeting->SetIncludeNonControllerCardsOnly();
	AddLeaveTrigger(this, &CCitizensArrestCard::BeforeReturn);
}

bool CCitizensArrestCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CCitizensArrestCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CCombatResearchCard::CCombatResearchCard(CGame* pGame, UINT nID)
	: CSncAuraBase(pGame, _T("Combat Research"), nID, BLUE_MANA_TEXT, 0, 0, CreatureKeyword::Null)
{
	// Enchanted creature has "Whenever this creature deals combat damage to a player, draw a card." (the trigger is the Aura's)
	AddEnchantedDamageTrigger(CAbility::ResolutionStartedCallback(this, &CCombatResearchCard::BeforeDraw));

	// As long as enchanted creature is legendary, it gets +1/+1 and has ward {1}.
	// Partial: without ward (the engine can't give ward to another permanent)
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new EnchantedByComparer(this), new CardTypeComparer(CardType::Legendary, false)),
			Power(+1), Life(+1), CreatureKeyword::Null));
	AddAbility(cpAbility.GetPointer());
}

bool CCombatResearchCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CLeylineBindingCard::CLeylineBindingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Leyline Binding"), CardType::GlobalEnchantment, nID,
		_T("5") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// Domain - This spell costs {1} less to cast for each basic land type among lands you control. (as the reductions of ELD)
	AddCountReductionSpells(this, m_Reductions, 5, WHITE_MANA_TEXT, 1, &CountYourDomain);

	// When this enchantment enters, exile target nonland permanent an opponent controls until this enchantment leaves the
	// battlefield.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CLeylineBindingCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();
	AddLeaveTrigger(this, &CLeylineBindingCard::BeforeReturn);
}

bool CLeylineBindingCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	return false;
}

bool CLeylineBindingCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CLoveSongofNightandDayCard::CLoveSongofNightandDayCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Love Song of Night and Day"), CardType::GlobalEnchantment, nID,
		_T("2") WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// Read ahead
	m_Saga.SetReadAhead();

	// I - You and target opponent each draw two cards.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(1,
		CAbility::ResolutionStartedCallback(this, &CLoveSongofNightandDayCard::BeforeChapter1), Characteristic::Positive);
	SetChapterPlayerTarget(pTargeting, TRUE);

	// II - Create a 1/1 white Bird creature token with flying.
	SAGA_CHAPTER(2, CLoveSongofNightandDayCard, BeforeChapter2);

	// III - Put a +1/+1 counter on each of up to two target creatures.
	pTargeting = m_Saga.AddChapterTarget(3,
		CAbility::ResolutionStartedCallback(this, &CLoveSongofNightandDayCard::BeforeChapter3), Characteristic::Positive);
	pTargeting->SetSubjectCount(0, 2);
}

bool CLoveSongofNightandDayCard::BeforeChapter1(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 2);
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (pOpponent)
		DrawCards(GetGame(), pOpponent, 2);
	return false;
}

bool CLoveSongofNightandDayCard::BeforeChapter2(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), BIRD_A_TOKEN_NAME_DMU, BIRD_A_TOKEN_ID_DMU, 1);
	return true;
}

bool CLoveSongofNightandDayCard::BeforeChapter3(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetActionCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
		if (targets.GetAt(i)->GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(targets.GetAt(i), 1);
	return false;
}

//____________________________________________________________________________
//
CPrayerofBindingCard::CPrayerofBindingCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Prayer of Binding"), CardType::GlobalEnchantment, nID,
		_T("3") WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// Flash
	GetCardKeyword()->AddFlash(FALSE);

	// When this enchantment enters, exile up to one target nonland permanent an opponent controls until this enchantment leaves
	// the battlefield. You gain 2 life.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CPrayerofBindingCard::BeforeExile, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
	pTargeting->SetIncludeNonControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
	AddLeaveTrigger(this, &CPrayerofBindingCard::BeforeReturn);
}

bool CPrayerofBindingCard::BeforeExile(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield && pAction->GetAssociatedCard())
		ExileUntilLeaves(m_Exiled, pAction->GetAssociatedCard(), pAction->GetController());
	GainLife(this, pAction->GetController(), 2);
	return false;
}

bool CPrayerofBindingCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CStrongholdArenaCard::CStrongholdArenaCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Stronghold Arena"), CardType::GlobalEnchantment, nID,
		_T("1") BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_KickerG(GREEN_MANA_TEXT)
	, m_KickerW(WHITE_MANA_TEXT)
	, m_nTurn(-1)
	, m_pNode(NULL)
{
	// Kicker {G} and/or {W} (two optional costs, as the kicker of Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerG);
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerW);

	// When this enchantment enters, you gain 3 life for each time it was kicked. (the kicks in nValue1, as Gatekeeper of Malakir)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CStrongholdArenaCard::SetKickedContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStrongholdArenaCard::BeforeGain));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever one or more creatures you control deal combat damage to a player, you may reveal the top card of your library and put
	// it into your hand. If you do, you lose life equal to its mana value. (once each combat damage step, as Professional
	// Face-Breaker)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenDamageDealt,
							   CWhenDamageDealt::PlayerEventCallback, &CWhenDamageDealt::SetPlayerEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().SetToOpponentsOnly(TRUE);
		cpAbility->GetTrigger().SetCombatDamageOnly(TRUE);
		cpAbility->GetTrigger().GetFromCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetFromCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CStrongholdArenaCard::SetDamageContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CStrongholdArenaCard::BeforeReveal));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CStrongholdArenaCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (moveType != MoveType::Cast)
		return false;
	int nKicks = (GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerG) ? 1 : 0) +
		(GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerW) ? 1 : 0);
	triggerContext.nValue1 = (DWORD)nKicks;
	return nKicks > 0;
}

bool CStrongholdArenaCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3 * GetTriggerValue1(pAction));
	return true;
}

bool CStrongholdArenaCard::SetDamageContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard,
	CPlayer* pToPlayer, Damage damage) const
{
	if (GetGame()->GetGameTurnNumber() == m_nTurn && GetGame()->GetCurrentNode() == m_pNode)
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	m_pNode = GetGame()->GetCurrentNode();
	return true;
}

bool CStrongholdArenaCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() == 0)
		return true;
	CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);
	int nValue = (int)pTop->GetConvertedManaCost();
	CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pTop);
	if (nValue > 0)
		LoseLife(this, pController, nValue);
	return true;
}

//____________________________________________________________________________
//
CTemporaryLockdownCard::CTemporaryLockdownCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Temporary Lockdown"), CardType::GlobalEnchantment, nID,
		_T("1") WHITE_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
{
	// When this enchantment enters, exile each nonland permanent with mana value 2 or less until this enchantment leaves the
	// battlefield.
	AddEnterTrigger(this, &CTemporaryLockdownCard::BeforeExile);
	AddLeaveTrigger(this, &CTemporaryLockdownCard::BeforeReturn);
}

bool CTemporaryLockdownCard::BeforeExile(CAbilityAction* pAction)
{
	CCountedCardContainer cards;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
		{
			CCard* pCard = pBattlefield->GetAt(i);
			if (pCard != this && !CardTypeComparer(CardType::_Land, false)(pCard) && (int)pCard->GetConvertedManaCost() <= 2)
				cards.AddCard(pCard, CardPlacement::Top);
		}
	}
	for (int i = 0; i < cards.GetSize(); ++i)
		if (GetZoneId() == ZoneId::Battlefield)
			ExileUntilLeaves(m_Exiled, cards.GetAt(i), pAction->GetController());
	return true;
}

bool CTemporaryLockdownCard::BeforeReturn(CAbilityAction* pAction)
{
	ReturnExiled(m_Exiled, pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTheCrueltyofGixCard::CTheCrueltyofGixCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Cruelty of Gix"), CardType::GlobalEnchantment, nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTheCrueltyofGixCard::OnSelected))
{
	// Read ahead
	m_Saga.SetReadAhead();

	// I - Target opponent reveals their hand. You choose a creature or planeswalker card from it. That player discards that card.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(1,
		CAbility::ResolutionStartedCallback(this, &CTheCrueltyofGixCard::BeforeChapter1), Characteristic::Negative);
	SetChapterPlayerTarget(pTargeting, TRUE);

	// II - Search your library for a card, put that card into your hand, then shuffle. You lose 3 life.
	SAGA_CHAPTER(2, CTheCrueltyofGixCard, BeforeChapter2);

	// III - Put target creature card from a graveyard onto the battlefield under your control.
	pTargeting = m_Saga.AddChapterTarget(3,
		CAbility::ResolutionStartedCallback(this, &CTheCrueltyofGixCard::BeforeChapter3), Characteristic::Positive);
	pTargeting->SetSubjectZoneId(ZoneId::Graveyard);
}

bool CTheCrueltyofGixCard::BeforeChapter1(CAbilityAction* pAction)
{
	CPlayer* pOpponent = pAction->GetAssociatedPlayer();
	if (!pOpponent)
		return false;

	std::vector<SelectionEntry> entries;
	CZone* pHand = pOpponent->GetZoneById(ZoneId::Hand);
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		if (!(pCard->GetCardType() & (CardType::Creature | CardType::Planeswalker)).Any())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Discard %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController(), (DWORD)pOpponent);
	return false;
}

void CTheCrueltyofGixCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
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

bool CTheCrueltyofGixCard::BeforeChapter2(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("cards")));
	LoseLife(this, pAction->GetController(), 3);
	return true;
}

bool CTheCrueltyofGixCard::BeforeChapter3(CAbilityAction* pAction)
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

//____________________________________________________________________________
//
CTheElderDragonWarCard::CTheElderDragonWarCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Elder Dragon War"), CardType::GlobalEnchantment, nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// Read ahead
	m_Saga.SetReadAhead();

	// I - This Saga deals 2 damage to each creature and each opponent.
	SAGA_CHAPTER(1, CTheElderDragonWarCard, BeforeChapter1);
	// II - Discard any number of cards, then draw that many cards.
	SAGA_CHAPTER(2, CTheElderDragonWarCard, BeforeChapter2);
	// III - Create a 4/4 red Dragon creature token with flying.
	SAGA_CHAPTER(3, CTheElderDragonWarCard, BeforeChapter3);
}

bool CTheElderDragonWarCard::BeforeChapter1(CAbilityAction* pAction)
{
	DamageEachCreature(this, 2, FALSE);
	DamageEachOpponent(this, pAction->GetController(), 2);
	return true;
}

bool CTheElderDragonWarCard::BeforeChapter2(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	if (nBefore > 0)
		ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, nBefore, CCardFilter::GetFilter(_T("cards")), ZoneId::Graveyard, MoveType::Discard);
	int nDiscarded = nBefore - pHand->GetSize();
	if (nDiscarded > 0)
		DrawCards(GetGame(), pController, nDiscarded);
	return true;
}

bool CTheElderDragonWarCard::BeforeChapter3(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), DRAGON_A_TOKEN_NAME_DMU, DRAGON_A_TOKEN_ID_DMU, 1);
	return true;
}

//____________________________________________________________________________
//
CThePhasingofZhalfirCard::CThePhasingofZhalfirCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Phasing of Zhalfir"), CardType::GlobalEnchantment, nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// Read ahead
	m_Saga.SetReadAhead();

	// I, II - Another target nonland permanent phases out. It can't phase in for as long as you control this Saga.
	// (it phases out without the phase flag; when this Saga leaves the battlefield the flag is added, and it phases in during its
	// controller's next untap step; this card is in PhasingCardNameComparer)
	for (int n = 1; n <= 2; ++n)
	{
		CTargeting* pTargeting = m_Saga.AddChapterTarget(n,
			CAbility::ResolutionStartedCallback(this, &CThePhasingofZhalfirCard::BeforePhase), Characteristic::Negative);
		pTargeting->GetSubjectCardFilter().RemoveAllComparers();
		pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)));
		pTargeting->GetSubjectCardFilter().AddComparer(new NegateCardComparer(new SpecificCardComparer(this)));
	}

	// III - Destroy all creatures. For each creature destroyed this way, its controller creates a 2/2 black Phyrexian creature
	// token.
	SAGA_CHAPTER(3, CThePhasingofZhalfirCard, BeforeChapter3);

	AddLeaveTrigger(this, &CThePhasingofZhalfirCard::BeforeRelease);
}

bool CThePhasingofZhalfirCard::BeforePhase(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield || GetZoneId() != ZoneId::Battlefield)
		return false;
	PhaseOut(pCard, FALSE);
	if (pCard->GetZoneId() == ZoneId::_PhasedOut)
		m_Phased.AddCard(pCard, CardPlacement::Top);
	return false;
}

bool CThePhasingofZhalfirCard::BeforeChapter3(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	std::vector<CPlayer*> controllers;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pBattlefield = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Battlefield);
		for (int i = 0; i < pBattlefield->GetSize(); ++i)
			if (pBattlefield->GetAt(i)->GetCardType().IsCreature())
			{
				creatures.AddCard(pBattlefield->GetAt(i), CardPlacement::Top);
				controllers.push_back(pBattlefield->GetAt(i)->GetController());
			}
	}
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCreature = creatures.GetAt(i);
		DestroyPermanent(pCreature, pAction->GetController());
		if (pCreature->GetZoneId() != ZoneId::Battlefield && i < (int)controllers.size())
			CreateTokens(GetGame(), controllers[i], PHYREXIAN_A_TOKEN_NAME, PHYREXIAN_A_TOKEN_ID, 1);
	}
	return true;
}

bool CThePhasingofZhalfirCard::BeforeRelease(CAbilityAction* pAction)
{
	// The permanents phased out by this Saga can phase in again (during their controllers' next untap step)
	while (m_Phased.GetSize() > 0)
	{
		CCard* pCard = m_Phased.GetAt(0);
		m_Phased.RemoveCard(pCard);
		if (pCard->GetZoneId() != ZoneId::_PhasedOut)
			continue;
		CCardFlagModifier pFlagModifier = CCardFlagModifier();
		pFlagModifier.GetModifier().SetToAdd(CardFlag::PhaseFlag);
		pFlagModifier.GetModifier().SetOneTurnOnly(FALSE);
		pFlagModifier.GetModifier().SetAdditionData(pCard->GetInstanceID());
		pFlagModifier.ApplyTo(pCard);
	}
	return true;
}

//____________________________________________________________________________
//
CTheWeatherseedTreatyCard::CTheWeatherseedTreatyCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The Weatherseed Treaty"), CardType::GlobalEnchantment, nID,
		_T("2") GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
{
	// Read ahead
	m_Saga.SetReadAhead();

	// I - Search your library for a basic land card, put it onto the battlefield tapped, then shuffle.
	SAGA_CHAPTER(1, CTheWeatherseedTreatyCard, BeforeChapter1);
	// II - Create a 1/1 green Saproling creature token.
	SAGA_CHAPTER(2, CTheWeatherseedTreatyCard, BeforeChapter2);
	// III - Domain - Target creature you control gets +X/+X and gains trample until end of turn, where X is the number of basic land
	// types among lands you control.
	CTargeting* pTargeting = m_Saga.AddChapterTarget(3,
		CAbility::ResolutionStartedCallback(this, &CTheWeatherseedTreatyCard::BeforeChapter3), Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CTheWeatherseedTreatyCard::BeforeChapter1(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	return true;
}

bool CTheWeatherseedTreatyCard::BeforeChapter2(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SAPROLING_K_TOKEN_NAME_DMU, SAPROLING_K_TOKEN_ID_DMU, 1);
	return true;
}

bool CTheWeatherseedTreatyCard::BeforeChapter3(CAbilityAction* pAction)
{
	int nX = CountDomain(pAction->GetController());
	PumpCreature(pAction->GetAssociatedCard(), nX, nX, CreatureKeyword::Trample);
	return false;
}

//____________________________________________________________________________
//
CTheWorldSpellCard::CTheWorldSpellCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("The World Spell"), CardType::GlobalEnchantment, nID,
		_T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_PermanentFilter(_T("a non-Saga permanent card"), _T("non-Saga permanent cards"), new NonSagaPermanentComparer)
{
	// Read ahead
	m_Saga.SetReadAhead();

	// I, II - Look at the top seven cards of your library. You may reveal a non-Saga permanent card from among them and put it into
	// your hand. Put the rest on the bottom of your library in a random order. (the rest in any order)
	SAGA_CHAPTER(1, CTheWorldSpellCard, BeforeLook);
	SAGA_CHAPTER(2, CTheWorldSpellCard, BeforeLook);
	// III - Put up to two non-Saga permanent cards from your hand onto the battlefield.
	SAGA_CHAPTER(3, CTheWorldSpellCard, BeforeChapter3);
}

bool CTheWorldSpellCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 7, 0, 1, &m_PermanentFilter);
	return true;
}

bool CTheWorldSpellCard::BeforeChapter3(CAbilityAction* pAction)
{
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Hand, 0, 2, &m_PermanentFilter, ZoneId::Battlefield, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CUrzaAssemblestheTitansCard::CUrzaAssemblestheTitansCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Urza Assembles the Titans"), CardType::GlobalEnchantment, nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_PlaneswalkerFilter(_T("a planeswalker card with mana value 6 or less"), _T("planeswalker cards with mana value 6 or less"),
		new CardTypeComparer(CardType::Planeswalker, false))
{
	m_PlaneswalkerFilter.AddComparer(new ConvertedManaCostComparer<std::less_equal<int>>(6));

	// Read ahead
	m_Saga.SetReadAhead();

	// I - Scry 4, then you may reveal the top card of your library. If a planeswalker card is revealed this way, put it into your
	// hand.
	SAGA_CHAPTER(1, CUrzaAssemblestheTitansCard, BeforeChapter1);
	// II - You may put a planeswalker card with mana value 6 or less from your hand onto the battlefield.
	SAGA_CHAPTER(2, CUrzaAssemblestheTitansCard, BeforeChapter2);
	// III - You may activate the loyalty abilities of planeswalkers you control twice this turn rather than only once.
	// Not implemented: the engine allows one loyalty ability for each planeswalker and turn
	SAGA_CHAPTER(3, CUrzaAssemblestheTitansCard, BeforeChapter3);
}

bool CUrzaAssemblestheTitansCard::BeforeChapter1(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CScryModifier(GetGame(), 4, this).ApplyTo(pController);
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (pLibrary->GetSize() > 0)
	{
		CCard* pTop = pLibrary->GetAt(pLibrary->GetSize() - 1);
		if (pTop->GetCardType().IsPlaneswalker())
			CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pTop);
	}
	return true;
}

bool CUrzaAssemblestheTitansCard::BeforeChapter2(CAbilityAction* pAction)
{
	ChooseAndMove(GetGame(), pAction->GetController(), ZoneId::Hand, 0, 1, &m_PlaneswalkerFilter, ZoneId::Battlefield, MoveType::Others);
	return true;
}

bool CUrzaAssemblestheTitansCard::BeforeChapter3(CAbilityAction* pAction)
{
	return true;
}

//____________________________________________________________________________
//
CVesuvanDuplimancyCard::CVesuvanDuplimancyCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Vesuvan Duplimancy"), CardType::GlobalEnchantment, nID,
		_T("3") BLUE_MANA_TEXT, AbilityType::Enchantment)
{
	// Whenever you cast a spell that targets only a single artifact or creature you control, create a token that's a copy of that
	// artifact or creature, except it's not legendary. (as the heroic of THB: CWhenSubjectTargeted and your spell on top of the stack)
	// Partial: it doesn't check that the spell has only that target
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSubjectTargeted,
						   CWhenSubjectTargeted::CardEventCallback, &CWhenSubjectTargeted::SetCardEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, TRUE, FALSE));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Artifact | CardType::Creature, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CVesuvanDuplimancyCard::SetTargetedContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVesuvanDuplimancyCard::BeforeCopy));
	AddAbility(cpAbility.GetPointer());
}

bool CVesuvanDuplimancyCard::SetTargetedContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard, CPlayer* pPlayer) const
{
	if (!pCard || pCard->GetController() != GetController() || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (!IsYourSpellOnTop(GetGame(), pPlayer, GetController()))
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CVesuvanDuplimancyCard::BeforeCopy(CAbilityAction* pAction)
{
	CCard* pCard = reinterpret_cast<CCard*>(GetTriggerValue1(pAction));
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return true;

	CCountedCardContainer created;
	CCardCopyModifier(GetGame(), this, NULL, NULL, &created).ApplyTo(pCard);
	for (int i = 0; i < created.GetSize(); ++i)
		if (created.GetAt(i)->GetCardType().IsLegendary())
			CCardTypeModifier(CardType::Null, FALSE, CardType::Legendary).ApplyTo(created.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CYotiaDeclaresWarCard::CYotiaDeclaresWarCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Yotia Declares War"), CardType::GlobalEnchantment, nID,
		_T("1") RED_MANA_TEXT, AbilityType::Enchantment)
	, m_Saga(this, 3)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CYotiaDeclaresWarCard::OnSelected))
{
	// Read ahead
	m_Saga.SetReadAhead();

	// I - Create a 0/2 colorless Thopter artifact creature token with flying named Ornithopter.
	SAGA_CHAPTER(1, CYotiaDeclaresWarCard, BeforeChapter1);

	// II - Tap any number of untapped artifacts you control. When you do, this Saga deals that much damage to target creature or
	// planeswalker. (the target is chosen when the chapter triggers)
	CTargeting* pTargeting = m_Saga.AddChapterTarget(2,
		CAbility::ResolutionStartedCallback(this, &CYotiaDeclaresWarCard::BeforeChapter2), Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());

	// III - Up to one target artifact you control becomes an artifact creature with base power and toughness 4/4 until end of turn.
	pTargeting = m_Saga.AddChapterTarget(3,
		CAbility::ResolutionStartedCallback(this, &CYotiaDeclaresWarCard::BeforeChapter3), Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::Artifact, false));
	pTargeting->SetIncludeControllerCardsOnly();
	pTargeting->SetSubjectCount(0, 1);
}

bool CYotiaDeclaresWarCard::BeforeChapter1(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), ORNITHOPTER_TOKEN_NAME, ORNITHOPTER_TOKEN_ID, 1);
	return true;
}

bool CYotiaDeclaresWarCard::BeforeChapter2(CAbilityAction* pAction)
{
	CCard* pTarget = pAction->GetAssociatedCard();
	if (!pTarget || pTarget->GetZoneId() != ZoneId::Battlefield)
		return false;

	std::vector<SelectionEntry> entries;
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!pCard->GetCardType().IsArtifact() || pCard->GetOrientation()->IsTapped())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Tap %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, (int)entries.size(), NULL, pAction->GetController(), (DWORD)pTarget);
	return false;
}

void CYotiaDeclaresWarCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int nTapped = 0;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (!it->bSelected || pCard->GetZoneId() != ZoneId::Battlefield || pCard->GetOrientation()->IsTapped())
			continue;
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
		++nTapped;
	}
	CCard* pTarget = (CCard*)dwContext1;
	if (nTapped > 0 && pTarget && pTarget->GetZoneId() == ZoneId::Battlefield)
		DealDamageToCreatureOrPlaneswalker(this, pTarget, nTapped);
}

bool CYotiaDeclaresWarCard::BeforeChapter3(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;

	if (pCard->GetCardType().IsCreature())
	{
		SetBasePowerToughness(pCard, 4, 4, TRUE);
		return false;
	}
	if (pCard->GetIsAlsoA())
		return false;

	// (as Tezzeret, Cruel Machinist in M19: an IsAlsoA removed in the cleanup step, with base power and toughness 4/4 as Karn,
	// the Great Creator)
	CPlayer* pController = pAction->GetController();
	CCardIsAlsoAModifier* pAnimate = new CCardIsAlsoAModifier(ANIMATED_ARTIFACT_B_TOKEN_NAME, ANIMATED_ARTIFACT_B_TOKEN_ID, pController);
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
#define GOLDEN_ARGOSY_VEHICLE_NAME				_T("Golden Argosy (Vehicle)")
#define GOLDEN_ARGOSY_VEHICLE_ID				64203
#define WEATHERLIGHT_COMPLEATED_VEHICLE_NAME	_T("Weatherlight Compleated (Vehicle)")
#define WEATHERLIGHT_COMPLEATED_VEHICLE_ID		64204
#define PHYRESIS_COUNTER						_T("phyresis counter")

//____________________________________________________________________________
//
CGoldenArgosyCard::CGoldenArgosyCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Golden Argosy"), CardType::Artifact | CardType::Legendary, nID,
		_T("4"), AbilityType::Artifact)
	, m_Crew(this)
{
	// Crew 1
	m_Crew.AddCrewAbility(1, GOLDEN_ARGOSY_VEHICLE_NAME, GOLDEN_ARGOSY_VEHICLE_ID);

	// Whenever Golden Argosy attacks, exile each creature that crewed it this turn. Return them to the battlefield tapped under
	// their owner's control at the beginning of the next end step. (the trigger is on the Vehicle card, as Mysterious Limousine)
	// Partial: the engine doesn't remember the creatures that crewed it; it exiles the other tapped creatures you control that
	// aren't attacking
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenAttackedBlocked,
						   CWhenAttackedBlocked::PlayerEventCallback, &CWhenAttackedBlocked::SetAttackingEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGoldenArgosyCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGoldenArgosyCard::BeforeExile));
	AddAbility(cpAbility.GetPointer());
}

bool CGoldenArgosyCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCreatureCard* pCreature,
	AttackSubject attacked) const
{
	const CCard* pAttacker = pCreature;
	return pAttacker && (pAttacker == static_cast<const CCard*>(this) || pAttacker == GetIsAlsoA());
}

bool CGoldenArgosyCard::BeforeExile(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (!pCreature || static_cast<CCard*>(pCreature) == static_cast<CCard*>(this) || static_cast<CCard*>(pCreature) == GetIsAlsoA() ||
			pCreature->IsAttacking() ||
			!pCreature->GetOrientation()->IsTapped())
			continue;

		// (as Long Road Home: back at the beginning of the next end step)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCreature);
		if (pCreature->GetZoneId() != ZoneId::Exile || pCreature->GetCardType().IsToken())
			continue;
		CMoveCardModifier* pReturn = new CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others);
		pReturn->SetTapped(TRUE);
		CScheduledCardModifier(GetGame(), pReturn, TurnNumberDelta(-1), NodeId::EndStep, false,
			CScheduledCardModifier::Operation::ApplyToLater).ApplyTo(pCreature);
	}
	return true;
}

//____________________________________________________________________________
//
CHerosHeirloomCard::CHerosHeirloomCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Hero's Heirloom"), CardType::Artifact | CardType::Equipment, nID,
		_T("2"), AbilityType::Artifact)
{
	// Equipped creature gets +2/+1. Equip {2}
	AddSimpleEquip(this, _T("2"), +2, +1, CreatureKeyword::Null);

	// As long as equipped creature is legendary, it has trample and haste.
	counted_ptr<CPwrTghAttrEnchantment> cpAbility(
		::CreateObject<CPwrTghAttrEnchantment>(this,
			new AndCardComparer(new EquippedByComparer(this), new CardTypeComparer(CardType::Legendary, false)),
			Power(+0), Life(+0), CreatureKeyword::Trample | CreatureKeyword::Haste));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CInscribedTabletCard::CInscribedTabletCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Inscribed Tablet"), CardType::Artifact, nID,
		_T("1"), AbilityType::Artifact)
{
	// {1}, {T}, Sacrifice this artifact: Reveal the top five cards of your library. Put a land card from among them into your hand
	// and the rest on the bottom of your library in a random order. If you didn't put a card into your hand this way, draw a card.
	// (the rest go to the bottom in any order)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->AddTapCost();
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Reveal the top five cards of your library and put a land card from among them into your hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CInscribedTabletCard::BeforeReveal));
	AddAbility(cpAbility.GetPointer());
}

bool CInscribedTabletCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	int nBefore = pHand->GetSize();
	LookTopToHandRestBottom(GetGame(), pController, 5, 0, 1, CCardFilter::GetFilter(_T("lands")));
	if (pHand->GetSize() == nBefore)
		DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CJodahsCodexCard::CJodahsCodexCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Jodah's Codex"), CardType::Artifact, nID,
		_T("5"), AbilityType::Artifact)
{
	// Domain - {5}, {T}: Draw a card. This ability costs {1} less to activate for each basic land type among lands you control.
	// (one version of the ability for each reduction, as Seafloor Stalker in ZNR)
	LPCTSTR costs[] = { _T("5"), _T("4"), _T("3"), _T("2"), _T("1"), _T("") };
	for (int k = 0; k <= 5; ++k)
	{
		counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, costs[k], 1));
		cpAbility->AddTapCost();
		m_Reductions.push_back(CCountReduction(this, &CountYourDomain, k, k == 5));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(cpAbility.GetPointer(), CPlayableIfTrait::PlayableCallback(&m_Reductions.back(), &CCountReduction::IsPlayable)));
		cpAbility->Add(cpTrait.GetPointer());
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CKarnsSylexCard::CKarnsSylexCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Karn's Sylex"), CardType::Artifact | CardType::Legendary, nID,
		_T("3"), AbilityType::Artifact)
{
	// Karn's Sylex enters tapped.
	SetIntoPlayTapped();

	// Players can't pay life to cast spells or to activate abilities that aren't mana abilities.
	// Not implemented: the engine can't forbid life costs

	// {X}, {T}, Exile Karn's Sylex: Destroy each nonland permanent with mana value X or less. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	cpAbility->AddTapCost();
	cpAbility->AddExileCost();
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetAbilityText(_T("Destroy each nonland permanent with mana value X or less. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKarnsSylexCard::BeforeDestroy));
	AddAbility(cpAbility.GetPointer());
}

bool CKarnsSylexCard::BeforeDestroy(CAbilityAction* pAction)
{
	AndCardComparer comparer(new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)),
		new ConvertedManaCostComparer<std::less_equal<int>>(GetX(pAction)));
	DestroyAll(GetGame(), comparer);
	return true;
}

//____________________________________________________________________________
//
CRelicofLegendsCard::CRelicofLegendsCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Relic of Legends"), CardType::Artifact, nID,
		_T("3"), AbilityType::Artifact)
	, m_LegendaryFilter(_T("an untapped legendary creature you control"), _T("untapped legendary creatures you control"),
		new AnyCreatureComparer)
{
	m_LegendaryFilter.AddComparer(new CardTypeComparer(CardType::Legendary, false));
	m_LegendaryFilter.AddNegateComparer(new TappedComparer);

	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);

	// Tap an untapped legendary creature you control: Add one mana of any color.
	LPCTSTR colors[] = { WHITE_MANA_TEXT, BLUE_MANA_TEXT, BLACK_MANA_TEXT, RED_MANA_TEXT, GREEN_MANA_TEXT };
	for (int i = 0; i < 5; ++i)
	{
		counted_ptr<CManaProductionAbility> cpAbility(
			::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, colors[i]));
		cpAbility->GetCost().AddTapCardCost(1, &m_LegendaryFilter);
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CTimelessLotusCard::CTimelessLotusCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Timeless Lotus"), CardType::Artifact | CardType::Legendary, nID,
		_T("5"), AbilityType::Artifact)
{
	// Timeless Lotus enters tapped.
	SetIntoPlayTapped();

	// {T}: Add {W}{U}{B}{R}{G}.
	AddTapManaAbility(this, WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT);
}

//____________________________________________________________________________
//
CVanquishersAxeCard::CVanquishersAxeCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Vanquisher's Axe"), CardType::Artifact | CardType::Equipment, nID,
		_T("1"), AbilityType::Artifact)
{
	// Equipped creature gets +2/+0. Equip {2}
	AddSimpleEquip(this, _T("2"), +2, 0, CreatureKeyword::Null);
}

//____________________________________________________________________________
//
CWeatherlightCompleatedCard::CWeatherlightCompleatedCard(CGame* pGame, UINT nID)
	: CInPlaySpellCard(pGame, _T("Weatherlight Compleated"), CardType::Artifact | CardType::Legendary, nID,
		_T("2"), AbilityType::Artifact)
{
	// Flying (in the creature). As long as Weatherlight Compleated has four or more phyresis counters on it, it's a Phyrexian
	// creature in addition to its other types. (the IsAlsoA creature of ATokens is applied for good when the fourth counter is put:
	// the counters only grow while it stays on the battlefield)

	// Whenever a creature you control dies, put a phyresis counter on Weatherlight Compleated. Then draw a card if it has seven or
	// more phyresis counters on it. If it doesn't, scry 1.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWeatherlightCompleatedCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CWeatherlightCompleatedCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	CCardCounterModifier(PHYRESIS_COUNTER, +1).ApplyTo(this);
	int nCount = CountCounters(this, PHYRESIS_COUNTER);
	if (nCount >= 4 && !GetIsAlsoA() && !GetCardType().IsCreature())
		CCardIsAlsoAModifier(WEATHERLIGHT_COMPLEATED_VEHICLE_NAME, WEATHERLIGHT_COMPLEATED_VEHICLE_ID, pAction->GetController()).ApplyTo(this);

	if (nCount >= 7)
		DrawCards(GetGame(), pAction->GetController(), 1);
	else
		CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
#define SOLDIER_A_TOKEN_NAME_DMU	_T("Soldier (A)")
#define SOLDIER_A_TOKEN_ID_DMU		2713
#define BEAST_O_TOKEN_NAME_DMU		_T("Beast (O)")
#define BEAST_O_TOKEN_ID_DMU		55037

//____________________________________________________________________________
//
CAggressiveSabotageCard::CAggressiveSabotageCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Aggressive Sabotage"), CardType::Sorcery, nID)
	, m_Kicker(RED_MANA_TEXT)
{
	// Kicker {R}. Target player discards two cards. If this spell was kicked, it deals 3 damage to that player. (as Zendikar)
	CTargetSpell* pSpell = AddPlayerSorcery(this, _T("2") BLACK_MANA_TEXT, &CAggressiveSabotageCard::BeforeDiscard);
	pSpell->GetCost().AddOptionalManaCost(m_Kicker);
}

bool CAggressiveSabotageCard::BeforeDiscard(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;
	DiscardCards(GetGame(), pPlayer, 2);
	if (pAction->GetCostConfigEntry().HasOptionalManaCost(m_Kicker))
		DealDamageToPlayer(this, pPlayer, 3);
	return false;
}

//____________________________________________________________________________
//
CChaoticTransformationCard::CChaoticTransformationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Chaotic Transformation"), CardType::Sorcery, nID)
{
	// Exile up to one target artifact, up to one target creature, up to one target enchantment, up to one target planeswalker,
	// and/or up to one target land. For each permanent exiled this way, its controller reveals cards from the top of their library
	// until they reveal a card that shares a card type with it, puts that card onto the battlefield, then shuffles.
	// Partial: up to five target permanents (one of each type isn't checked)
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("5") RED_MANA_TEXT, new TrueCardComparer, FALSE));
	cpSpell->GetTargeting()->SetSubjectCount(0, 5);
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CChaoticTransformationCard::BeforeExile));
	AddSpell(cpSpell.GetPointer());
}

bool CChaoticTransformationCard::BeforeExile(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	CardType mask = CardType::Artifact | CardType::Creature | CardType::_Enchantment | CardType::Planeswalker | CardType::_Land;
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCard* pCard = targets.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		CPlayer* pController = pCard->GetController();
		CardType types = pCard->GetCardType() & mask;
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
		if (pCard->GetZoneId() != ZoneId::Exile || !types.Any())
			continue;

		// Reveals from the top until a card that shares a card type
		CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
		for (int j = pLibrary->GetSize() - 1; j >= 0; --j)
		{
			CCard* pTop = pLibrary->GetAt(j);
			if ((pTop->GetCardType() & types).Any())
			{
				CMoveCardModifier(ZoneId::Library, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pTop);
				break;
			}
		}
		pLibrary->Shuffle();
	}
	return false;
}

//____________________________________________________________________________
//
CChokingMiasmaCard::CChokingMiasmaCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Choking Miasma"), CardType::Sorcery, nID)
	, m_Kicker(GREEN_MANA_TEXT)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CChokingMiasmaCard::OnSelected))
{
	// Kicker {G}. If this spell was kicked, put a +1/+1 counter on a creature you control. All creatures get -2/-2 until end of
	// turn. (the -2/-2 after the choice of the creature)
	CGenericSpell* pSpell = AddSorcery(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CChokingMiasmaCard::BeforeShrink);
	pSpell->GetCost().AddOptionalManaCost(m_Kicker);
}

void CChokingMiasmaCard::ShrinkAll()
{
	CCountedCardContainer creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		PumpCreature(creatures.GetAt(i), -2, -2);
}

bool CChokingMiasmaCard::BeforeShrink(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	if (!pAction->GetCostConfigEntry().HasOptionalManaCost(m_Kicker) || creatures.GetSize() == 0)
	{
		ShrinkAll();
		return true;
	}

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		SelectionEntry entry;
		entry.dwContext = (DWORD)creatures.GetAt(i);
		entry.cpAssociatedCard = creatures.GetAt(i);
		entry.strText.Format(_T("Put a +1/+1 counter on %s"), creatures.GetAt(i)->GetCardName(TRUE));
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CChokingMiasmaCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard->GetZoneId() == ZoneId::Battlefield)
			AddPlusCounter(pCard, 1);
	}
	ShrinkAll();
}

//____________________________________________________________________________
//
CCosmicEpiphanyCard::CCosmicEpiphanyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cosmic Epiphany"), CardType::Sorcery, nID)
{
	// Draw cards equal to the number of instant and sorcery cards in your graveyard.
	AddSorcery(this, _T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, &CCosmicEpiphanyCard::BeforeDraw);
}

bool CCosmicEpiphanyCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nCount = CCardFilter::GetFilter(_T("instant cards or sorcery cards"))->CountIncluded(
		pController->GetZoneById(ZoneId::Graveyard)->GetCardContainer());
	if (nCount > 0)
		DrawCards(GetGame(), pController, nCount);
	return true;
}

//____________________________________________________________________________
//
CDragtotheBottomCard::CDragtotheBottomCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Drag to the Bottom"), CardType::Sorcery, nID)
{
	// Domain - Each creature gets -X/-X until end of turn, where X is 1 plus the number of basic land types among lands you control.
	AddSorcery(this, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, &CDragtotheBottomCard::BeforeShrink);
}

bool CDragtotheBottomCard::BeforeShrink(CAbilityAction* pAction)
{
	int nX = 1 + CountDomain(pAction->GetController());
	CCountedCardContainer creatures;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		GetCreatures(GetGame(), GetGame()->GetPlayer(ip), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		PumpCreature(creatures.GetAt(i), -nX, -nX);
	return true;
}

//____________________________________________________________________________
//
CHerdMigrationCard::CHerdMigrationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Herd Migration"), CardType::Sorcery, nID)
{
	// Domain - Create a 3/3 green Beast creature token for each basic land type among lands you control.
	AddSorcery(this, _T("6") GREEN_MANA_TEXT, &CHerdMigrationCard::BeforeBeasts);

	// {1}{G}, Discard this card: Search your library for a basic land card, reveal it, put it into your hand, then shuffle. You
	// gain 3 life. (as Channel)
	AddChannelAbility(this, _T("1") GREEN_MANA_TEXT,
		_T("Search your library for a basic land card, put it into your hand, then shuffle. You gain 3 life. Activates"),
		&CHerdMigrationCard::BeforeSearch);
}

bool CHerdMigrationCard::BeforeBeasts(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), BEAST_O_TOKEN_NAME_DMU, BEAST_O_TOKEN_ID_DMU, CountDomain(pAction->GetController()));
	return true;
}

bool CHerdMigrationCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")));
	GainLife(this, pAction->GetController(), 3);
	return true;
}

//____________________________________________________________________________
//
CImpedeMomentumCard::CImpedeMomentumCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Impede Momentum"), CardType::Sorcery, nID)
{
	// Tap target creature and put three stun counters on it. Scry 1.
	AddCreatureSorcery(this, _T("1") BLUE_MANA_TEXT, Characteristic::Negative, &CImpedeMomentumCard::BeforeStun);
}

bool CImpedeMomentumCard::BeforeStun(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
	{
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
		CCardCounterModifier(STUN_COUNTER, +3).ApplyTo(pCard);
	}
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CInThralltothePitCard::CInThralltothePitCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("In Thrall to the Pit"), CardType::Sorcery, nID)
	, m_Kicker(_T("2") BLACK_MANA_TEXT)
{
	// Kicker {2}{B}. Gain control of target creature until end of turn. Untap that creature. It gains haste until end of turn. If
	// this spell was kicked, sacrifice that creature at the beginning of the next end step.
	CTargetSpell* pSpell = AddCreatureSorcery(this, _T("3") RED_MANA_TEXT, Characteristic::Negative, &CInThralltothePitCard::BeforeControl);
	pSpell->GetCost().AddOptionalManaCost(m_Kicker);
}

bool CInThralltothePitCard::BeforeControl(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	GainControlUntilEndOfTurn(this, pCard);
	if (pAction->GetCostConfigEntry().HasOptionalManaCost(m_Kicker))
	{
		// (End Step Sacrifice Effect, as the Elementals of M20)
		CCountedCardContainer subjects;
		subjects.AddCard(pCard, CardPlacement::Top);
		CContainerEffectModifier(GetGame(), _T("End Step Sacrifice Effect"), 61058, &subjects).ApplyTo(pAction->GetController());
	}
	return false;
}

//____________________________________________________________________________
//
CJayasFirenadoCard::CJayasFirenadoCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Jaya's Firenado"), CardType::Sorcery, nID)
{
	// Jaya's Firenado deals 5 damage to target creature or planeswalker. Scry 1.
	counted_ptr<CTargetSpell> cpSpell(
		::CreateObject<CTargetSpell>(this, AbilityType::Sorcery, _T("4") RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), FALSE));
	cpSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJayasFirenadoCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CJayasFirenadoCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), 5);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CPhyrexianEspionageCard::CPhyrexianEspionageCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Phyrexian Espionage"), CardType::Sorcery, nID)
	, m_Kicker(_T("1") BLACK_MANA_TEXT)
{
	// Kicker {1}{B}. Draw two cards. If this spell was kicked, each opponent discards a card.
	CGenericSpell* pSpell = AddSorcery(this, _T("2") BLUE_MANA_TEXT, &CPhyrexianEspionageCard::BeforeDraw);
	pSpell->GetCost().AddOptionalManaCost(m_Kicker);
}

bool CPhyrexianEspionageCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DrawCards(GetGame(), pController, 2);
	if (pAction->GetCostConfigEntry().HasOptionalManaCost(m_Kicker))
		for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
			if (GetGame()->GetPlayer(ip) != pController)
				DiscardCards(GetGame(), GetGame()->GetPlayer(ip), 1);
	return true;
}

//____________________________________________________________________________
//
CPilferCard::CPilferCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Pilfer"), CardType::Sorcery, nID)
	, m_NonlandFilter(_T("a nonland card"), _T("nonland cards"), new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)))
{
	// Target opponent reveals their hand. You choose a nonland card from it. That player discards that card. (as Dark Inquiry)
	counted_ptr<CTargetPlayerDiscardCardSpell> cpSpell(
		::CreateObject<CTargetPlayerDiscardCardSpell>(this, AbilityType::Sorcery, _T("1") BLACK_MANA_TEXT,
			1, MoveType::Discard, ZoneId::Graveyard, TRUE, FALSE, &m_NonlandFilter));
	cpSpell->GetTargeting()->SetIncludeOpponentPlayersOnly();
	AddSpell(cpSpell.GetPointer());
}

//____________________________________________________________________________
//
CRunicShotCard::CRunicShotCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Runic Shot"), CardType::Sorcery, nID)
	, m_Kicker(BLUE_MANA_TEXT)
{
	// Kicker {U}. Destroy target tapped creature. If this spell was kicked, scry 2.
	CTargetSpell* pSpell = AddCreatureSorcery(this, WHITE_MANA_TEXT, Characteristic::Negative, &CRunicShotCard::BeforeDestroy);
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new TappedComparer);
	pSpell->GetCost().AddOptionalManaCost(m_Kicker);
}

bool CRunicShotCard::BeforeDestroy(CAbilityAction* pAction)
{
	DestroyPermanent(pAction->GetAssociatedCard(), pAction->GetController());
	if (pAction->GetCostConfigEntry().HasOptionalManaCost(m_Kicker))
		CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CScouttheWildernessCard::CScouttheWildernessCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Scout the Wilderness"), CardType::Sorcery, nID)
	, m_Kicker(_T("1") WHITE_MANA_TEXT)
{
	// Kicker {1}{W}. Search your library for a basic land card, put it onto the battlefield tapped, then shuffle. If this spell was
	// kicked, create two 1/1 white Soldier creature tokens.
	CGenericSpell* pSpell = AddSorcery(this, _T("2") GREEN_MANA_TEXT, &CScouttheWildernessCard::BeforeSearch);
	pSpell->GetCost().AddOptionalManaCost(m_Kicker);
}

bool CScouttheWildernessCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("basic lands")), TRUE);
	if (pAction->GetCostConfigEntry().HasOptionalManaCost(m_Kicker))
		CreateTokens(GetGame(), pAction->GetController(), SOLDIER_A_TOKEN_NAME_DMU, SOLDIER_A_TOKEN_ID_DMU, 2);
	return true;
}

//____________________________________________________________________________
//
CSheoldredsRestorationCard::CSheoldredsRestorationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Sheoldred's Restoration"), CardType::Sorcery, nID)
	, m_Kicker(_T("2") WHITE_MANA_TEXT)
{
	// Kicker {2}{W}. Return target creature card from your graveyard to the battlefield. If this spell was kicked, you gain life
	// equal to that card's mana value. Otherwise, you lose that much life. Exile Sheoldred's Restoration.
	CTargetSpell* pSpell = AddGraveyardSorcery(this, _T("3") BLACK_MANA_TEXT, new AnyCreatureComparer, &CSheoldredsRestorationCard::BeforeReturn);
	pSpell->GetCost().AddOptionalManaCost(m_Kicker);
	pSpell->SetToZoneIfSuccess(ZoneId::Exile, TRUE);
}

bool CSheoldredsRestorationCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	int nValue = (int)pCard->GetConvertedManaCost();
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	if (pAction->GetCostConfigEntry().HasOptionalManaCost(m_Kicker))
		GainLife(this, pAction->GetController(), nValue);
	else if (nValue > 0)
		LoseLife(this, pAction->GetController(), nValue);
	return false;
}

//____________________________________________________________________________
//
CSilverScrutinyCard::CSilverScrutinyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Silver Scrutiny"), CardType::Sorcery, nID)
{
	// Draw X cards.
	CGenericSpell* pSpell = AddSorcery(this, BLUE_MANA_TEXT BLUE_MANA_TEXT, &CSilverScrutinyCard::BeforeDraw);
	pSpell->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);

	// You may cast this spell as though it had flash if X is 3 or less. (one instant version for each X from 0 to 3)
	LPCTSTR costs[] = { BLUE_MANA_TEXT BLUE_MANA_TEXT, _T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, _T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT };
	for (int i = 0; i < 4; ++i)
	{
		CGenericSpell* pFlash = AddInstant(this, costs[i], &CSilverScrutinyCard::BeforeDraw);
		pFlash->SetMainSpell(FALSE);
		CString strText;
		strText.Format(_T("Casts with flash and X = %d"), i);
		pFlash->SetAbilityText(strText);
		m_pFlashSpells[i] = pFlash;
	}
}

bool CSilverScrutinyCard::BeforeDraw(CAbilityAction* pAction)
{
	int nX = -1;
	for (int i = 0; i < 4; ++i)
		if (pAction->GetAbility() == m_pFlashSpells[i])
			nX = i;
	if (nX < 0)
		nX = GetX(pAction);
	if (nX > 0)
		DrawCards(GetGame(), pAction->GetController(), nX);
	return true;
}

//____________________________________________________________________________
//
CSlimefootsSurveyCard::CSlimefootsSurveyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Slimefoot's Survey"), CardType::Sorcery, nID)
	, m_LandFilter(_T("a land card with a basic land type"), _T("land cards with a basic land type"),
		new CardTypeComparer(CardType::Plains | CardType::Island | CardType::Swamp | CardType::Mountain | CardType::Forest, false))
{
	// Domain - Search your library for up to two land cards that each have a basic land type, put them onto the battlefield tapped,
	// then shuffle. Look at the top X cards of your library, where X is the number of basic land types among lands you control. Put
	// up to one of them on top of your library and the rest on the bottom of your library in a random order.
	// (the rest go to the bottom in any order)
	AddSorcery(this, _T("4") GREEN_MANA_TEXT, &CSlimefootsSurveyCard::BeforeSearch);
}

bool CSlimefootsSurveyCard::BeforeSearch(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	SearchToBattlefield(GetGame(), pController, 2, &m_LandFilter, TRUE);

	int nX = CountDomain(pController);
	if (nX <= 0)
		return true;
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, nX,
		CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Bottom, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(0), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::AllPlayers, CCardFilter::GetFilter(_T("cards")),
		ZoneId::Library, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.ApplyTo(pController);
	return true;
}

//____________________________________________________________________________
//
CSmashtoDustCard::CSmashtoDustCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Smash to Dust"), CardType::Sorcery, nID)
{
	// Choose one -
	// * Destroy target artifact.
	CTargetMoveCardSpell* pArtifact = AddMoveSorcery(this, _T("1") RED_MANA_TEXT, new CardTypeComparer(CardType::Artifact, false),
		ZoneId::Graveyard, MoveType::Destroy);
	pArtifact->SetAbilityText(_T("Destroy target artifact. Casts"));

	// * Destroy target creature with defender.
	CTargetMoveCardSpell* pDefender = AddMoveSorcery(this, _T("1") RED_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new CreatureKeywordComparer(CreatureKeyword::Defender, false)),
		ZoneId::Graveyard, MoveType::Destroy);
	pDefender->SetAbilityText(_T("Destroy target creature with defender. Casts"));

	// * Smash to Dust deals 1 damage to each creature your opponents control.
	CGenericSpell* pDamage = AddSorcery(this, _T("1") RED_MANA_TEXT, &CSmashtoDustCard::BeforeDamage);
	pDamage->SetAbilityText(_T("Deals 1 damage to each creature your opponents control. Casts"));
}

bool CSmashtoDustCard::BeforeDamage(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), FALSE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		DealDamageToCreature(this, creatures.GetAt(i), 1);
	return true;
}

//____________________________________________________________________________
//
CTemporalFirestormCard::CTemporalFirestormCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Temporal Firestorm"), CardType::Sorcery, nID)
	, m_KickerW(_T("1") WHITE_MANA_TEXT)
	, m_KickerU(_T("1") BLUE_MANA_TEXT)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTemporalFirestormCard::OnSelected))
{
	// Kicker {1}{W} and/or {1}{U}. Choose up to X creatures and/or planeswalkers you control, where X is the number of times this
	// spell was kicked. Those permanents phase out. Temporal Firestorm deals 5 damage to each creature and each planeswalker.
	// (the damage after the choice; this card is in PhasingCardNameComparer)
	CGenericSpell* pSpell = AddSorcery(this, _T("3") RED_MANA_TEXT RED_MANA_TEXT, &CTemporalFirestormCard::BeforeDamage);
	pSpell->GetCost().AddOptionalManaCost(m_KickerW);
	pSpell->GetCost().AddOptionalManaCost(m_KickerU);
}

void CTemporalFirestormCard::DealDamage()
{
	CCountedCardContainer cards;
	GetCreaturesAndPlaneswalkers(GetGame(), cards);
	for (int i = 0; i < cards.GetSize(); ++i)
		DealDamageToCreatureOrPlaneswalker(this, cards.GetAt(i), 5);
}

bool CTemporalFirestormCard::BeforeDamage(CAbilityAction* pAction)
{
	int nX = (pAction->GetCostConfigEntry().HasOptionalManaCost(m_KickerW) ? 1 : 0) +
		(pAction->GetCostConfigEntry().HasOptionalManaCost(m_KickerU) ? 1 : 0);

	std::vector<SelectionEntry> entries;
	CZone* pBattlefield = pAction->GetController()->GetZoneById(ZoneId::Battlefield);
	for (int i = 0; i < pBattlefield->GetSize() && nX > 0; ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (!pCard->GetCardType().IsCreature() && !pCard->GetCardType().IsPlaneswalker())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("%s phases out"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.empty())
	{
		DealDamage();
		return true;
	}
	m_Selection.AddSelectionRequest(entries, 0, nX, NULL, pAction->GetController());
	return true;
}

void CTemporalFirestormCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (it->bSelected && pCard->GetZoneId() == ZoneId::Battlefield)
			PhaseOut(pCard, TRUE);
	}
	DealDamage();
}

//____________________________________________________________________________
//
CThreatsUndetectedCard::CThreatsUndetectedCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Threats Undetected"), CardType::Sorcery, nID)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CThreatsUndetectedCard::OnSelected))
{
	// Search your library for up to four creature cards with different powers and reveal them. An opponent chooses two of those
	// cards. Shuffle the chosen cards into your library and put the rest into your hand.
	// Partial: the different powers aren't checked
	AddSorcery(this, _T("2") GREEN_MANA_TEXT, &CThreatsUndetectedCard::BeforeSearch);
}

bool CThreatsUndetectedCard::BeforeSearch(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	CZone* pLibrary = pAction->GetController()->GetZoneById(ZoneId::Library);
	for (int i = 0; i < pLibrary->GetSize(); ++i)
	{
		CCard* pCard = pLibrary->GetAt(i);
		if (!pCard->GetCardType().IsCreature())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Reveal %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.empty())
	{
		pLibrary->Shuffle();
		return true;
	}
	m_Selection.AddSelectionRequest(entries, 0, 4, NULL, pAction->GetController(), 1, (DWORD)pAction->GetController());
	return true;
}

void CThreatsUndetectedCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	CPlayer* pController = (CPlayer*)dwContext2;
	if (dwContext1 == 1)
	{
		// The revealed cards: an opponent chooses two of them
		m_Found.clear();
		for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
			if (it->bSelected)
				m_Found.push_back((CCard*)it->dwContext);

		CPlayer* pOpponent = GetGame()->GetNextPlayer(pController);
		if (m_Found.empty() || !pOpponent || pOpponent == pController)
		{
			pController->GetZoneById(ZoneId::Library)->Shuffle();
			return;
		}
		std::vector<SelectionEntry> entries;
		for (size_t i = 0; i < m_Found.size(); ++i)
		{
			SelectionEntry entry;
			entry.dwContext = (DWORD)m_Found[i];
			entry.cpAssociatedCard = m_Found[i];
			entry.strText.Format(_T("Shuffle %s into the library"), m_Found[i]->GetCardName(TRUE));
			entries.push_back(entry);
		}
		int nChoose = m_Found.size() < 2 ? (int)m_Found.size() : 2;
		m_Selection.AddSelectionRequest(entries, nChoose, nChoose, NULL, pOpponent, 2, (DWORD)pController);
		return;
	}

	// The chosen cards stay in the library; the rest go to the hand
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		CCard* pCard = (CCard*)it->dwContext;
		if (!it->bSelected && pCard->GetZoneId() == ZoneId::Library)
			CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	}
	pController->GetZoneById(ZoneId::Library)->Shuffle();
	m_Found.clear();
}

//____________________________________________________________________________
//
CTolarianGeyserCard::CTolarianGeyserCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Tolarian Geyser"), CardType::Sorcery, nID)
	, m_Kicker(WHITE_MANA_TEXT)
{
	// Kicker {W}. Return target creature to its owner's hand. Draw a card. If this spell was kicked, you gain 3 life.
	CTargetSpell* pSpell = AddCreatureSorcery(this, _T("2") BLUE_MANA_TEXT, Characteristic::Negative, &CTolarianGeyserCard::BeforeBounce);
	pSpell->GetCost().AddOptionalManaCost(m_Kicker);
}

bool CTolarianGeyserCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	DrawCards(GetGame(), pAction->GetController(), 1);
	if (pAction->GetCostConfigEntry().HasOptionalManaCost(m_Kicker))
		GainLife(this, pAction->GetController(), 3);
	return false;
}

//____________________________________________________________________________
//
CUrborgRepossessionCard::CUrborgRepossessionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Urborg Repossession"), CardType::Sorcery, nID)
{
	// Return target creature card from your graveyard to your hand. You gain 2 life.
	AddGraveyardSorcery(this, BLACK_MANA_TEXT, new AnyCreatureComparer, &CUrborgRepossessionCard::BeforeReturn);

	// Kicker {1}{G}: If this spell was kicked, return another target permanent card from your graveyard to your hand. (the kicker
	// changes the targets: a second spell, as Zendikar)
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Sorcery,
			_T("1") BLACK_MANA_TEXT GREEN_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new CardTypeComparer(CardType::_Permanent, false), FALSE, _T("")));
	cpSpell->GetTargeting1()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetSubjectZoneId(ZoneId::Graveyard);
	cpSpell->GetTargeting2()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->SetAbilityText(_T("Casts kicked"));
	cpSpell->SetMainSpell(FALSE);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUrborgRepossessionCard::BeforeReturnKicked));
	AddSpell(cpSpell.GetPointer());
}

bool CUrborgRepossessionCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	GainLife(this, pAction->GetController(), 2);
	return false;
}

bool CUrborgRepossessionCard::BeforeReturnKicked(CAbilityAction* pAction)
{
	CDoubleTargetSpellAction* pDoubleAction = dynamic_cast<CDoubleTargetSpellAction*>(pAction);
	if (pDoubleAction)
	{
		CCountedCardContainer cards1, cards2;
		pDoubleAction->GetTargetGroup1().GetCardSubjects(cards1);
		pDoubleAction->GetTargetGroup2().GetCardSubjects(cards2);
		CCountedCardContainer* groups[] = { &cards1, &cards2 };
		for (int g = 0; g < 2; ++g)
			for (int i = 0; i < groups[g]->GetSize(); ++i)
			{
				CCard* pCard = groups[g]->GetAt(i);
				if (pCard->GetZoneId() == ZoneId::Graveyard)
					CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
			}
	}
	GainLife(this, pAction->GetController(), 2);
	return false;
}

//____________________________________________________________________________
//
CArtilleryBlastCard::CArtilleryBlastCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Artillery Blast"), CardType::Instant, nID)
{
	// Domain - Artillery Blast deals X damage to target tapped creature, where X is 1 plus the number of basic land types among
	// lands you control.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("1") WHITE_MANA_TEXT, Characteristic::Negative, &CArtilleryBlastCard::BeforeDamage);
	pSpell->GetTargeting()->GetSubjectCardFilter().AddComparer(new TappedComparer);
}

bool CArtilleryBlastCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreature(this, pAction->GetAssociatedCard(), 1 + CountDomain(pAction->GetController()));
	return false;
}

//____________________________________________________________________________
//
CBattleRageBlessingCard::CBattleRageBlessingCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Battle-Rage Blessing"), CardType::Instant, nID)
{
	// Target creature gains deathtouch and indestructible until end of turn.
	AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Positive, &CBattleRageBlessingCard::BeforeBless);
}

bool CBattleRageBlessingCard::BeforeBless(CAbilityAction* pAction)
{
	GainCardKeyword(pAction->GetAssociatedCard(), CardKeyword::Deathtouch);
	GainCardKeyword(pAction->GetAssociatedCard(), CardKeyword::Indestructible);
	return false;
}

//____________________________________________________________________________
//
CBiteDownCard::CBiteDownCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Bite Down"), CardType::Instant, nID)
{
	// Target creature you control deals damage equal to its power to target creature or planeswalker you don't control.
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant,
			_T("1") GREEN_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			NewCreatureOrPlaneswalkerComparer(), FALSE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBiteDownCard::BeforeDamage));
	AddSpell(cpSpell.GetPointer());
}

bool CBiteDownCard::BeforeDamage(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard1);
	if (pCreature && pCard2)
		DealDamageToCreatureOrPlaneswalker(pCreature, pCard2, GET_INTEGER(pCreature->GetPower()));
	return false;
}

//____________________________________________________________________________
//
CColossalGrowthCard::CColossalGrowthCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Colossal Growth"), CardType::Instant, nID)
	, m_Kicker(RED_MANA_TEXT)
{
	// Kicker {R}. Target creature gets +3/+3 until end of turn. If this spell was kicked, instead that creature gets +4/+4 and gains
	// trample and haste until end of turn.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("1") GREEN_MANA_TEXT, Characteristic::Positive, &CColossalGrowthCard::BeforePump);
	pSpell->GetCost().AddOptionalManaCost(m_Kicker);
}

bool CColossalGrowthCard::BeforePump(CAbilityAction* pAction)
{
	if (pAction->GetCostConfigEntry().HasOptionalManaCost(m_Kicker))
		PumpCreature(pAction->GetAssociatedCard(), 4, 4, CreatureKeyword::Trample | CreatureKeyword::Haste);
	else
		PumpCreature(pAction->GetAssociatedCard(), 3, 3);
	return false;
}

//____________________________________________________________________________
//
CCutDownCard::CCutDownCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Cut Down"), CardType::Instant, nID)
{
	// Destroy target creature with total power and toughness 5 or less.
	AddMoveInstant(this, BLACK_MANA_TEXT, new TotalPowerToughnessAtMostComparer(5), ZoneId::Graveyard, MoveType::Destroy);
}

//____________________________________________________________________________
//
CDestroyEvilCard::CDestroyEvilCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Destroy Evil"), CardType::Instant, nID)
{
	// Choose one -
	// * Destroy target creature with toughness 4 or greater.
	CTargetMoveCardSpell* pCreature = AddMoveInstant(this, _T("1") WHITE_MANA_TEXT,
		new AndCardComparer(new AnyCreatureComparer, new CreatureToughnessComparer<std::greater_equal<int>>(4)),
		ZoneId::Graveyard, MoveType::Destroy);
	pCreature->SetAbilityText(_T("Destroy target creature with toughness 4 or greater. Casts"));

	// * Destroy target enchantment.
	CTargetMoveCardSpell* pEnchantment = AddMoveInstant(this, _T("1") WHITE_MANA_TEXT,
		new CardTypeComparer(CardType::_Enchantment, false), ZoneId::Graveyard, MoveType::Destroy);
	pEnchantment->SetAbilityText(_T("Destroy target enchantment. Casts"));
}

//____________________________________________________________________________
//
CErtaisScornCard::CErtaisScornCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Ertai's Scorn"), CardType::Instant, nID)
{
	// Counter target spell.
	{
		counted_ptr<CCounterSpell> cpSpell(
			::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, new TrueCardComparer));
		AddSpell(cpSpell.GetPointer());
	}

	// This spell costs {U} less to cast if an opponent cast two or more spells this turn. (a cheaper version, as Ghalta)
	{
		counted_ptr<CCounterSpell> cpSpell(
			::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT, new TrueCardComparer));
		cpSpell->SetMainSpell(FALSE);
		AddSpell(cpSpell.GetPointer());
		AddPlayableIf(this, cpSpell.GetPointer(), &CErtaisScornCard::CanReduce);
	}
}

BOOL CErtaisScornCard::CanReduce(BOOL bIncludeTricks)
{
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CPlayer* pPlayer = GetGame()->GetPlayer(ip);
		if (pPlayer != GetController() && pPlayer->GetTurnCastedSpellCount() >= 2)
			return TRUE;
	}
	return FALSE;
}

//____________________________________________________________________________
//
CExtinguishtheLightCard::CExtinguishtheLightCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Extinguish the Light"), CardType::Instant, nID)
{
	// Destroy target creature or planeswalker. If its mana value was 3 or less, you gain 3 life.
	AddTargetInstant(this, _T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), Characteristic::Negative,
		&CExtinguishtheLightCard::BeforeDestroy);
}

bool CExtinguishtheLightCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	int nValue = (int)pCard->GetConvertedManaCost();
	DestroyPermanent(pCard, pAction->GetController());
	if (nValue <= 3)
		GainLife(this, pAction->GetController(), 3);
	return false;
}

//____________________________________________________________________________
//
CFiresofVictoryCard::CFiresofVictoryCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Fires of Victory"), CardType::Instant, nID)
	, m_Kicker(_T("2") BLUE_MANA_TEXT)
{
	// Kicker {2}{U}. If this spell was kicked, draw a card. Fires of Victory deals damage to target creature or planeswalker equal
	// to the number of cards in your hand.
	CTargetSpell* pSpell = AddTargetInstant(this, _T("1") RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), Characteristic::Negative,
		&CFiresofVictoryCard::BeforeDamage);
	pSpell->GetCost().AddOptionalManaCost(m_Kicker);
}

bool CFiresofVictoryCard::BeforeDamage(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (pAction->GetCostConfigEntry().HasOptionalManaCost(m_Kicker))
		DrawCards(GetGame(), pController, 1);
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), pController->GetZoneById(ZoneId::Hand)->GetSize());
	return false;
}

//____________________________________________________________________________
//
CFlowstoneInfusionCard::CFlowstoneInfusionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Flowstone Infusion"), CardType::Instant, nID)
{
	// Target creature gets +2/-2 until end of turn.
	CTargetChgPwrTghAttrSpell* pSpell = AddPumpInstant(this, RED_MANA_TEXT, +2, -2);
	pSpell->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
}

//____________________________________________________________________________
//
CFuriousBellowCard::CFuriousBellowCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Furious Bellow"), CardType::Instant, nID)
{
	// Target creature gets +3/+0 and gains first strike until end of turn. Scry 1.
	AddCreatureInstant(this, _T("1") RED_MANA_TEXT, Characteristic::Positive, &CFuriousBellowCard::BeforePump);
}

bool CFuriousBellowCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 3, 0, CreatureKeyword::FirstStrike);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return false;
}

//____________________________________________________________________________
//
CHeroicChargeCard::CHeroicChargeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Heroic Charge"), CardType::Instant, nID)
	, m_Kicker(_T("1") RED_MANA_TEXT)
{
	// Kicker {1}{R}. Creatures you control get +2/+1 until end of turn. If this spell was kicked, those creatures also gain trample
	// until end of turn.
	CGenericSpell* pSpell = AddInstant(this, _T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, &CHeroicChargeCard::BeforePump);
	pSpell->GetCost().AddOptionalManaCost(m_Kicker);
}

bool CHeroicChargeCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 2, 1,
		pAction->GetCostConfigEntry().HasOptionalManaCost(m_Kicker) ? CreatureKeyword::Trample : CreatureKeyword::Null);
	return true;
}

//____________________________________________________________________________
//
CHurloonBattleHymnCard::CHurloonBattleHymnCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Hurloon Battle Hymn"), CardType::Instant, nID)
	, m_Kicker(WHITE_MANA_TEXT)
{
	// Kicker {W}. Hurloon Battle Hymn deals 4 damage to target creature or planeswalker. If this spell was kicked, you gain 4 life.
	CTargetSpell* pSpell = AddTargetInstant(this, _T("2") RED_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), Characteristic::Negative,
		&CHurloonBattleHymnCard::BeforeDamage);
	pSpell->GetCost().AddOptionalManaCost(m_Kicker);
}

bool CHurloonBattleHymnCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToCreatureOrPlaneswalker(this, pAction->GetAssociatedCard(), 4);
	if (pAction->GetCostConfigEntry().HasOptionalManaCost(m_Kicker))
		GainLife(this, pAction->GetController(), 4);
	return false;
}

//____________________________________________________________________________
//
CJoinForcesCard::CJoinForcesCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Join Forces"), CardType::Instant, nID)
{
	// Untap up to two target creatures. They each get +2/+2 until end of turn.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("2") WHITE_MANA_TEXT, Characteristic::Positive, &CJoinForcesCard::BeforePump);
	pSpell->GetTargeting()->SetSubjectCount(0, 2);
}

bool CJoinForcesCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCard* pCard = targets.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		CCardOrientationModifier(FALSE).ApplyTo(pCard);
		PumpCreature(pCard, 2, 2);
	}
	return false;
}

//____________________________________________________________________________
//
CJointExplorationCard::CJointExplorationCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Joint Exploration"), CardType::Instant, nID)
	, m_Kicker(GREEN_MANA_TEXT)
{
	// Kicker {G}. Scry 2, then draw a card. If this spell was kicked, you may put a land card from your hand onto the battlefield.
	CGenericSpell* pSpell = AddInstant(this, _T("1") BLUE_MANA_TEXT, &CJointExplorationCard::BeforeScry);
	pSpell->GetCost().AddOptionalManaCost(m_Kicker);
}

bool CJointExplorationCard::BeforeScry(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CScryModifier(GetGame(), 2, this).ApplyTo(pController);
	DrawCards(GetGame(), pController, 1);
	if (pAction->GetCostConfigEntry().HasOptionalManaCost(m_Kicker))
		ChooseAndMove(GetGame(), pController, ZoneId::Hand, 0, 1, CCardFilter::GetFilter(_T("lands")), ZoneId::Battlefield, MoveType::Others);
	return true;
}

//____________________________________________________________________________
//
CProtecttheNegotiatorsCard::CProtecttheNegotiatorsCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Protect the Negotiators"), CardType::Instant, nID)
	, m_Kicker(WHITE_MANA_TEXT)
{
	// Kicker {W}. If this spell was kicked, create a 1/1 white Soldier creature token. Counter target spell unless its controller
	// pays {1} for each creature you control. (as Mana Leak: one version for each number of creatures you control, up to 8 or more,
	// with that denial cost)
	typedef BOOL (CProtecttheNegotiatorsCard::*Condition)(BOOL);
	Condition conditions[] = { &CProtecttheNegotiatorsCard::Can0, &CProtecttheNegotiatorsCard::Can1, &CProtecttheNegotiatorsCard::Can2,
		&CProtecttheNegotiatorsCard::Can3, &CProtecttheNegotiatorsCard::Can4, &CProtecttheNegotiatorsCard::Can5,
		&CProtecttheNegotiatorsCard::Can6, &CProtecttheNegotiatorsCard::Can7, &CProtecttheNegotiatorsCard::Can8 };
	for (int n = 0; n <= 8; ++n)
	{
		counted_ptr<CCounterSpell> cpSpell(
			::CreateObject<CCounterSpell>(this, AbilityType::Instant, _T("1") BLUE_MANA_TEXT, new TrueCardComparer));
		cpSpell->GetCost().AddOptionalManaCost(m_Kicker);
		if (n > 0)
		{
			CString strCost;
			strCost.Format(_T("%d"), n);
			cpSpell->SetCanBeDenied();
			cpSpell->GetDenialCost().SetManaCost((LPCTSTR)strCost);
			cpSpell->SetMainSpell(FALSE);
		}
		cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CProtecttheNegotiatorsCard::BeforeCounter));
		AddSpell(cpSpell.GetPointer());
		AddPlayableIf(this, cpSpell.GetPointer(), conditions[n]);
	}
}

BOOL CProtecttheNegotiatorsCard::HasCreatures(int nCount) const
{
	if (!GetController())
		return nCount == 0;
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), GetController(), TRUE, creatures);
	return nCount == 8 ? creatures.GetSize() >= 8 : creatures.GetSize() == nCount;
}

bool CProtecttheNegotiatorsCard::BeforeCounter(CAbilityAction* pAction)
{
	if (pAction->GetCostConfigEntry().HasOptionalManaCost(m_Kicker))
		CreateTokens(GetGame(), pAction->GetController(), SOLDIER_A_TOKEN_NAME_DMU, SOLDIER_A_TOKEN_ID_DMU, 1);
	return true;
}

//____________________________________________________________________________
//
CRonasVortexCard::CRonasVortexCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Rona's Vortex"), CardType::Instant, nID)
	, m_Kicker(_T("2") BLACK_MANA_TEXT)
{
	// Kicker {2}{B}. Return target creature or planeswalker you don't control to its owner's hand. If this spell was kicked, put
	// that permanent on the bottom of its owner's library instead.
	CTargetSpell* pSpell = AddTargetInstant(this, BLUE_MANA_TEXT, NewCreatureOrPlaneswalkerComparer(), Characteristic::Negative,
		&CRonasVortexCard::BeforeBounce);
	pSpell->GetTargeting()->SetIncludeNonControllerCardsOnly();
	pSpell->GetCost().AddOptionalManaCost(m_Kicker);
}

bool CRonasVortexCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (pAction->GetCostConfigEntry().HasOptionalManaCost(m_Kicker))
	{
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Battlefield, ZoneId::Library, TRUE, MoveType::Others, pAction->GetController());
		pModifier.SetToTop(FALSE);
		pModifier.ApplyTo(pCard);
	}
	else
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CShadowProphecyCard::CShadowProphecyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Shadow Prophecy"), CardType::Instant, nID)
{
	// Domain - Look at the top X cards of your library, where X is the number of basic land types among lands you control. Put up
	// to two of them into your hand and the rest into your graveyard. You lose 2 life. (as Ral, Izzet Viceroy)
	AddInstant(this, _T("2") BLACK_MANA_TEXT, &CShadowProphecyCard::BeforeLook);
}

bool CShadowProphecyCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nX = CountDomain(pController);
	if (nX > 0)
	{
		CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, nX, CZoneModifier::RoleType::PrimaryPlayer);
		pModifier.AddSelection(MinimumValue(0), MaximumValue(2),
			CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::PrimaryPlayer, CCardFilter::GetFilter(_T("cards")),
			ZoneId::Hand, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
			CZoneModifier::RoleType::PrimaryPlayer);
		pModifier.SetReorderInformation(true, ZoneId::Graveyard, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
		pModifier.ApplyTo(pController);
	}
	LoseLife(this, pController, 2);
	return true;
}

//____________________________________________________________________________
//
CShoreUpCard::CShoreUpCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Shore Up"), CardType::Instant, nID)
{
	// Target creature you control gets +1/+1 and gains hexproof until end of turn. Untap it.
	CTargetSpell* pSpell = AddCreatureInstant(this, BLUE_MANA_TEXT, Characteristic::Positive, &CShoreUpCard::BeforePump);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
}

bool CShoreUpCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	PumpCreature(pCard, 1, 1);
	GainCardKeyword(pCard, CardKeyword::Hexproof);
	CCardOrientationModifier(FALSE).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CStallforTimeCard::CStallforTimeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Stall for Time"), CardType::Instant, nID)
	, m_Kicker(_T("1") BLUE_MANA_TEXT)
{
	// Kicker {1}{U}. Tap up to two target creatures. If this spell was kicked, put a stun counter on each of those creatures. Draw a
	// card.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("2") WHITE_MANA_TEXT, Characteristic::Negative, &CStallforTimeCard::BeforeTap);
	pSpell->GetTargeting()->SetSubjectCount(0, 2);
	pSpell->GetCost().AddOptionalManaCost(m_Kicker);
}

bool CStallforTimeCard::BeforeTap(CAbilityAction* pAction)
{
	BOOL bKicked = pAction->GetCostConfigEntry().HasOptionalManaCost(m_Kicker);
	CCountedCardContainer targets;
	GetCardTargets(pAction, targets);
	for (int i = 0; i < targets.GetSize(); ++i)
	{
		CCard* pCard = targets.GetAt(i);
		if (pCard->GetZoneId() != ZoneId::Battlefield)
			continue;
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
		if (bKicked)
			CCardCounterModifier(STUN_COUNTER, +1).ApplyTo(pCard);
	}
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CStrengthoftheCoalitionCard::CStrengthoftheCoalitionCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Strength of the Coalition"), CardType::Instant, nID)
	, m_Kicker(_T("2") WHITE_MANA_TEXT)
{
	// Kicker {2}{W}. Target creature you control gets +2/+2 until end of turn. If this spell was kicked, put a +1/+1 counter on each
	// creature you control.
	CTargetSpell* pSpell = AddCreatureInstant(this, GREEN_MANA_TEXT, Characteristic::Positive, &CStrengthoftheCoalitionCard::BeforePump);
	pSpell->GetTargeting()->SetIncludeControllerCardsOnly();
	pSpell->GetCost().AddOptionalManaCost(m_Kicker);
}

bool CStrengthoftheCoalitionCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 2, 2);
	if (pAction->GetCostConfigEntry().HasOptionalManaCost(m_Kicker))
	{
		CCountedCardContainer creatures;
		GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
		for (int i = 0; i < creatures.GetSize(); ++i)
			AddPlusCounter(creatures.GetAt(i), 1);
	}
	return false;
}

//____________________________________________________________________________
//
CTailSwipeCard::CTailSwipeCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Tail Swipe"), CardType::Instant, nID)
{
	// Choose target creature you control and target creature you don't control. If you cast this spell during your main phase, the
	// creature you control gets +1/+1 until end of turn. Then those creatures fight each other. (the main phase checked at
	// resolution, as Addendum)
	counted_ptr<CDoubleTargetSpell> cpSpell(
		::CreateObject<CDoubleTargetSpell>(this, AbilityType::Instant,
			GREEN_MANA_TEXT,
			new AnyCreatureComparer, FALSE,
			new AnyCreatureComparer, FALSE, _T("")));
	cpSpell->GetTargeting1()->SetIncludeControllerCardsOnly();
	cpSpell->GetTargeting1()->SetDefaultCharacteristic(Characteristic::Positive);
	cpSpell->GetTargeting2()->SetIncludeNonControllerCardsOnly();
	cpSpell->GetTargeting2()->SetDefaultCharacteristic(Characteristic::Negative);
	cpSpell->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTailSwipeCard::BeforeFight));
	AddSpell(cpSpell.GetPointer());
}

bool CTailSwipeCard::BeforeFight(CAbilityAction* pAction)
{
	CCard* pCard1;
	CCard* pCard2;
	GetDoubleTargets(pAction, pCard1, pCard2);
	if (pCard1 && IsYourMainPhase(pAction->GetController()))
		PumpCreature(pCard1, 1, 1);
	if (pCard1 && pCard2)
		Fight(pCard1, pCard2);
	return false;
}

//____________________________________________________________________________
//
CTakeUptheShieldCard::CTakeUptheShieldCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Take Up the Shield"), CardType::Instant, nID)
{
	// Put a +1/+1 counter on target creature. It gains lifelink and indestructible until end of turn.
	AddCreatureInstant(this, _T("1") WHITE_MANA_TEXT, Characteristic::Positive, &CTakeUptheShieldCard::BeforeShield);
}

bool CTakeUptheShieldCard::BeforeShield(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	AddPlusCounter(pCard, 1);
	GainCardKeyword(pCard, CardKeyword::Lifelink);
	GainCardKeyword(pCard, CardKeyword::Indestructible);
	return false;
}

//____________________________________________________________________________
//
CTearAsunderCard::CTearAsunderCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Tear Asunder"), CardType::Instant, nID)
{
	// Exile target artifact or enchantment.
	AddMoveInstant(this, _T("1") GREEN_MANA_TEXT,
		new CardTypeComparer(CardType::Artifact | CardType::_Enchantment, false), ZoneId::Exile, MoveType::Others);

	// Kicker {1}{B}: If this spell was kicked, exile target nonland permanent instead. (the kicker changes the targets: a second
	// spell, as Zendikar)
	CTargetMoveCardSpell* pKicked = AddMoveInstant(this, _T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT,
		new NegateCardComparer(new CardTypeComparer(CardType::_Land, false)), ZoneId::Exile, MoveType::Others);
	pKicked->SetAbilityText(_T("Casts kicked"));
	pKicked->SetMainSpell(FALSE);
}

//____________________________________________________________________________
//
CTimelyInterferenceCard::CTimelyInterferenceCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Timely Interference"), CardType::Instant, nID)
	, m_Kicker(_T("1") RED_MANA_TEXT)
{
	// Kicker {1}{R}. Target creature gets -1/-0 until end of turn. If this spell was kicked, that creature blocks this turn if able.
	// Draw a card.
	// Partial: the engine has no "blocks if able"
	CTargetSpell* pSpell = AddCreatureInstant(this, BLUE_MANA_TEXT, Characteristic::Negative, &CTimelyInterferenceCard::BeforeShrink);
	pSpell->GetCost().AddOptionalManaCost(m_Kicker);
}

bool CTimelyInterferenceCard::BeforeShrink(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), -1, 0);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return false;
}

//____________________________________________________________________________
//
CTributetoUrborgCard::CTributetoUrborgCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Tribute to Urborg"), CardType::Instant, nID)
	, m_Kicker(_T("1") BLUE_MANA_TEXT)
{
	// Kicker {1}{U}. Target creature gets -2/-2 until end of turn. If this spell was kicked, that creature gets an additional -1/-1
	// until end of turn for each instant and sorcery card in your graveyard.
	CTargetSpell* pSpell = AddCreatureInstant(this, _T("1") BLACK_MANA_TEXT, Characteristic::Negative, &CTributetoUrborgCard::BeforeShrink);
	pSpell->GetCost().AddOptionalManaCost(m_Kicker);
}

bool CTributetoUrborgCard::BeforeShrink(CAbilityAction* pAction)
{
	int nX = 2;
	if (pAction->GetCostConfigEntry().HasOptionalManaCost(m_Kicker))
		nX += CCardFilter::GetFilter(_T("instant cards or sorcery cards"))->CountIncluded(
			pAction->GetController()->GetZoneById(ZoneId::Graveyard)->GetCardContainer());
	PumpCreature(pAction->GetAssociatedCard(), -nX, -nX);
	return false;
}

//____________________________________________________________________________
//
CTwinfernoCard::CTwinfernoCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Twinferno"), CardType::Instant, nID)
{
	// Choose one -
	// * When you cast your next instant or sorcery spell this turn, copy that spell. You may choose new targets for the copy.
	//   (Chandra, the Firebrand Effect of Effects, as the +1 of Chandra, the Firebrand in M12)
	CGenericSpell* pCopy = AddInstant(this, _T("1") RED_MANA_TEXT, &CTwinfernoCard::BeforeCopy);
	pCopy->SetAbilityText(_T("When you cast your next instant or sorcery spell this turn, copy that spell. Casts"));

	// * Target creature you control gains double strike until end of turn.
	CTargetSpell* pDouble = AddCreatureInstant(this, _T("1") RED_MANA_TEXT, Characteristic::Positive, &CTwinfernoCard::BeforeDoubleStrike);
	pDouble->GetTargeting()->SetIncludeControllerCardsOnly();
	pDouble->SetAbilityText(_T("Target creature you control gains double strike until end of turn. Casts"));
}

bool CTwinfernoCard::BeforeCopy(CAbilityAction* pAction)
{
	CTokenCreationModifier(GetGame(), _T("Chandra, the Firebrand Effect"), 61018, 1, FALSE, ZoneId::_Effects).ApplyTo(pAction->GetController());
	return true;
}

bool CTwinfernoCard::BeforeDoubleStrike(CAbilityAction* pAction)
{
	PumpCreature(pAction->GetAssociatedCard(), 0, 0, CreatureKeyword::DoubleStrike);
	return false;
}

//____________________________________________________________________________
//
CWarhostsFrenzyCard::CWarhostsFrenzyCard(CGame* pGame, UINT nID)
	: CCard(pGame, _T("Warhost's Frenzy"), CardType::Instant, nID)
	, m_Kicker(BLACK_MANA_TEXT)
	, m_nKickedTurn(-1)
{
	// Kicker {B}. Creatures you control get +2/+0 until end of turn. If this spell was kicked, whenever a creature you control dies
	// this turn, draw a card.
	CGenericSpell* pSpell = AddInstant(this, _T("2") RED_MANA_TEXT, &CWarhostsFrenzyCard::BeforePump);
	pSpell->GetCost().AddOptionalManaCost(m_Kicker);

	// (the delayed trigger is a trigger of this card in the graveyard, as Abnormal Endurance in M19)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWarhostsFrenzyCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWarhostsFrenzyCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CWarhostsFrenzyCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 2, 0);
	if (pAction->GetCostConfigEntry().HasOptionalManaCost(m_Kicker))
		m_nKickedTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CWarhostsFrenzyCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return GetZoneId() == ZoneId::Graveyard && GetGame()->GetGameTurnNumber() == m_nKickedTurn;
}

bool CWarhostsFrenzyCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
// White creatures of Dominaria United

#define SOLDIER_A_TOKEN_NAME_DMU_W	_T("Soldier (A)")
#define SOLDIER_A_TOKEN_ID_DMU_W	2713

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

//____________________________________________________________________________
//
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

//____________________________________________________________________________
//
CArchangelofWrathCard::CArchangelofWrathCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Archangel of Wrath"), CardType::Creature, CREATURE_TYPE(Angel), nID,
		_T("2") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(4))
	, m_KickerB(BLACK_MANA_TEXT)
	, m_KickerR(RED_MANA_TEXT)
{
	GetCardKeyword()->AddLifelink(FALSE);

	// Kicker {B} and/or {R} (two optional costs, as Stronghold Arena)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerB);
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerR);

	// When this creature enters, if it was kicked, it deals 2 damage to any target.
	SetAnyTarget(AddEnterIfTargetTrigger(this, &CArchangelofWrathCard::SetKickedContext, &CArchangelofWrathCard::BeforeDamage,
		Characteristic::Negative));

	// When this creature enters, if it was kicked twice, it deals 2 damage to any target.
	SetAnyTarget(AddEnterIfTargetTrigger(this, &CArchangelofWrathCard::SetKickedTwiceContext, &CArchangelofWrathCard::BeforeDamage,
		Characteristic::Negative));
}

int CArchangelofWrathCard::CountKicks() const
{
	return (GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerB) ? 1 : 0) +
		(GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerR) ? 1 : 0);
}

bool CArchangelofWrathCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && CountKicks() >= 1;
}

bool CArchangelofWrathCard::SetKickedTwiceContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && CountKicks() >= 2;
}

bool CArchangelofWrathCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 2);
	return false;
}

//____________________________________________________________________________
//
CArgivianCavalierCard::CArgivianCavalierCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Argivian Cavalier"), CardType::Creature, CREATURE_TYPE2(Orc, Knight), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Enlist(this)
{
	// Enlist
	m_Enlist.AddEnlist();

	// When this creature enters, create a 1/1 white Soldier creature token.
	AddEnterTrigger(this, &CArgivianCavalierCard::BeforeToken);
}

bool CArgivianCavalierCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SOLDIER_A_TOKEN_NAME_DMU_W, SOLDIER_A_TOKEN_ID_DMU_W, 1);
	return true;
}

//____________________________________________________________________________
//
CArgivianPhalanxCard::CArgivianPhalanxCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Argivian Phalanx"), CardType::Creature, CREATURE_TYPE3(Human, Kor, Soldier), nID,
		_T("5") WHITE_MANA_TEXT, Power(4), Life(4))
{
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Affinity for creatures (as the reductions of Throne of Eldraine)
	AddCountReductionSpells(this, m_Reductions, 5, WHITE_MANA_TEXT, 1, &CountYourCreaturesDmu);
}

//____________________________________________________________________________
//
CBenalishFaithbonderCard::CBenalishFaithbonderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Benalish Faithbonder"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(3))
	, m_Enlist(this)
{
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Enlist
	m_Enlist.AddEnlist();
}

//____________________________________________________________________________
//
CBenalishSleeperCard::CBenalishSleeperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Benalish Sleeper"), CardType::Creature, CREATURE_TYPE3(Phyrexian, Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(3), Life(1))
	, m_Kicker(BLACK_MANA_TEXT)
{
	// Kicker {B}
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_Kicker);

	// When this creature enters, if it was kicked, each player sacrifices a creature of their choice.
	AddEnterIfTrigger(this, &CBenalishSleeperCard::SetKickedContext, &CBenalishSleeperCard::BeforeSacrifice);
}

bool CBenalishSleeperCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && GetLastCastingCostConfigEntry().HasOptionalManaCost(m_Kicker);
}

bool CBenalishSleeperCard::BeforeSacrifice(CAbilityAction* pAction)
{
	EachPlayerSacrificesCreature(GetGame(), pAction->GetController(), FALSE);
	return true;
}

//____________________________________________________________________________
//
CCharismaticVanguardCard::CCharismaticVanguardCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Charismatic Vanguard"), CardType::Creature, CREATURE_TYPE2(Dwarf, Soldier), nID,
		_T("2") WHITE_MANA_TEXT, Power(3), Life(2))
{
	// {4}{W}: Creatures you control get +1/+1 until end of turn.
	AddSelfAbility(this, _T("4") WHITE_MANA_TEXT, _T("Creatures you control get +1/+1 until end of turn. Activates"),
		&CCharismaticVanguardCard::BeforePump);
}

bool CCharismaticVanguardCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 1);
	return true;
}

//____________________________________________________________________________
//
CCleavingSkyriderCard::CCleavingSkyriderCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Cleaving Skyrider"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Kicker(_T("2") RED_MANA_TEXT)
{
	GetCardKeyword()->AddFlash(FALSE);

	// Kicker {2}{R}
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_Kicker);

	// When this creature enters, if it was kicked, it deals X damage to any target, where X is the number of attacking creatures.
	SetAnyTarget(AddEnterIfTargetTrigger(this, &CCleavingSkyriderCard::SetKickedContext, &CCleavingSkyriderCard::BeforeDamage,
		Characteristic::Negative));
}

bool CCleavingSkyriderCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && GetLastCastingCostConfigEntry().HasOptionalManaCost(m_Kicker);
}

bool CCleavingSkyriderCard::BeforeDamage(CAbilityAction* pAction)
{
	int nAttacking = 0;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
		nAttacking += CountAttackingCreatures(GetGame(), GetGame()->GetPlayer(ip));
	DealDamageToAnyTarget(this, pAction, nAttacking);
	return false;
}

//____________________________________________________________________________
//
CClockworkDrawbridgeCard::CClockworkDrawbridgeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Clockwork Drawbridge"), CardType::_ArtifactCreature, CREATURE_TYPE(Wall), nID,
		WHITE_MANA_TEXT, Power(0), Life(3))
{
	GetCreatureKeyword()->AddDefender(FALSE);

	// {2}{W}, {T}: Tap target creature.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2") WHITE_MANA_TEXT, new AnyCreatureComparer, FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->GetTargetModifier().CCardModifiers::push_back(new CCardOrientationModifier(TRUE));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CCoalitionSkyknightCard::CCoalitionSkyknightCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Coalition Skyknight"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("3") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Enlist(this)
{
	// Enlist
	m_Enlist.AddEnlist();
}

//____________________________________________________________________________
//
CDanithaBenaliasHopeCard::CDanithaBenaliasHopeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Danitha, Benalia's Hope"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Knight), nID,
		_T("4") WHITE_MANA_TEXT, Power(4), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CDanithaBenaliasHopeCard::OnSelected))
{
	GetCreatureKeyword()->AddFirstStrike(FALSE);
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCardKeyword()->AddLifelink(FALSE);

	// When Danitha enters, you may put an Aura or Equipment card from your hand or graveyard onto the battlefield attached to
	// Danitha. Partial: only Equipment cards (an Aura can't be put onto the battlefield attached)
	AddEnterTrigger(this, &CDanithaBenaliasHopeCard::BeforeAttach, true);
}

bool CDanithaBenaliasHopeCard::BeforeAttach(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	CardTypeComparer equipment(CardType::Equipment, false);
	ZoneId zones[] = { ZoneId::Hand, ZoneId::Graveyard };
	std::vector<SelectionEntry> entries;
	for (int z = 0; z < 2; ++z)
	{
		CZone* pZone = pController->GetZoneById(zones[z]);
		for (int i = 0; i < pZone->GetSize(); ++i)
		{
			CCard* pCard = pZone->GetAt(i);
			if (!equipment(pCard))
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Put %s onto the battlefield attached to %s"), pCard->GetCardName(TRUE), GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController);
	return true;
}

void CDanithaBenaliasHopeCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Hand && pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		CMoveCardModifier(pCard->GetZoneId(), ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
		if (pCard->GetZoneId() == ZoneId::Battlefield)
			AttachEquipment(pCard, this);
	}
}

//____________________________________________________________________________
//
CDefilerofFaithCard::CDefilerofFaithCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Defiler of Faith"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Human), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(5), Life(5))
{
	GetCreatureKeyword()->AddVigilance(FALSE);

	// As an additional cost to cast white permanent spells, you may pay 2 life. Those spells cost {W} less to cast if you paid life
	// this way. Not implemented: a cost for other cards can't be added

	// Whenever you cast a white permanent spell, create a 1/1 white Soldier creature token.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(NewPermanentCardComparer());
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::White, false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDefilerofFaithCard::BeforeToken));
	AddAbility(cpAbility.GetPointer());
}

bool CDefilerofFaithCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SOLDIER_A_TOKEN_NAME_DMU_W, SOLDIER_A_TOKEN_ID_DMU_W, 1);
	return true;
}

//____________________________________________________________________________
//
CGuardianofNewBenaliaCard::CGuardianofNewBenaliaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Guardian of New Benalia"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Enlist(this)
{
	// Enlist. Whenever this creature enlists a creature, scry 2.
	m_Enlist.AddEnlist(2);

	// Discard a card: This creature gains indestructible until end of turn. Tap it.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	cpAbility->SetAbilityText(_T("This creature gains indestructible until end of turn. Tap it. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGuardianofNewBenaliaCard::BeforeIndestructible));
	AddAbility(cpAbility.GetPointer());
}

bool CGuardianofNewBenaliaCard::BeforeIndestructible(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	GetCardKeyword()->AddIndestructible(TRUE);
	if (!GetOrientation()->IsTapped())
		CCardOrientationModifier(TRUE).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CJuniperOrderRootweaverCard::CJuniperOrderRootweaverCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Juniper Order Rootweaver"), CardType::Creature, CREATURE_TYPE2(Human, Druid), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_Kicker(GREEN_MANA_TEXT)
{
	// Kicker {G}
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_Kicker);

	// When this creature enters, if it was kicked, put a +1/+1 counter on target creature you control.
	CTargeting* pTargeting = AddEnterIfTargetTrigger(this, &CJuniperOrderRootweaverCard::SetKickedContext,
		&CJuniperOrderRootweaverCard::BeforeCounter, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CJuniperOrderRootweaverCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && GetLastCastingCostConfigEntry().HasOptionalManaCost(m_Kicker);
}

bool CJuniperOrderRootweaverCard::BeforeCounter(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 1);
	return false;
}

//____________________________________________________________________________
//
CKnightofDawnsLightCard::CKnightofDawnsLightCard(CGame* pGame, UINT nID)
	: CPumpCreatureCard(pGame, _T("Knight of Dawn's Light"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2),
		_T("1") WHITE_MANA_TEXT,
		Power(+1), Life(+1))
{
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// If you would gain life, you gain that much life plus 1 instead. Not implemented: there are no replacement effects on life
	// gain
}

//____________________________________________________________________________
//
CMesaCavalierCard::CMesaCavalierCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Mesa Cavalier"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("2") WHITE_MANA_TEXT, Power(2), Life(1))
{
	// When this creature enters, you gain 2 life.
	AddEnterTrigger(this, &CMesaCavalierCard::BeforeGain);
}

bool CMesaCavalierCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CPhyrexianMissionaryCard::CPhyrexianMissionaryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Phyrexian Missionary"), CardType::Creature, CREATURE_TYPE3(Phyrexian, Human, Cleric), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(3))
	, m_Kicker(_T("1") BLACK_MANA_TEXT)
{
	GetCardKeyword()->AddLifelink(FALSE);

	// Kicker {1}{B}
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_Kicker);

	// When this creature enters, if it was kicked, return target creature card from your graveyard to your hand.
	SetGraveyardCreatureTarget(AddEnterIfTargetTrigger(this, &CPhyrexianMissionaryCard::SetKickedContext,
		&CPhyrexianMissionaryCard::BeforeReturn, Characteristic::Positive));
}

bool CPhyrexianMissionaryCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && GetLastCastingCostConfigEntry().HasOptionalManaCost(m_Kicker);
}

bool CPhyrexianMissionaryCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CResoluteReinforcementsCard::CResoluteReinforcementsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Resolute Reinforcements"), CardType::Creature, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(1), Life(1))
{
	GetCardKeyword()->AddFlash(FALSE);

	// When this creature enters, create a 1/1 white Soldier creature token.
	AddEnterTrigger(this, &CResoluteReinforcementsCard::BeforeToken);
}

bool CResoluteReinforcementsCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SOLDIER_A_TOKEN_NAME_DMU_W, SOLDIER_A_TOKEN_ID_DMU_W, 1);
	return true;
}

//____________________________________________________________________________
//
CSamiteHerbalistCard::CSamiteHerbalistCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Samite Herbalist"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(1))
{
	// Whenever this creature becomes tapped, you gain 1 life and scry 1.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfOrientationChanged,
						   CWhenSelfOrientationChanged::EventCallback, &CWhenSelfOrientationChanged::SetTapEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSamiteHerbalistCard::BeforeGain));
	AddAbility(cpAbility.GetPointer());
}

bool CSamiteHerbalistCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CSerraRedeemerCard::CSerraRedeemerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Serra Redeemer"), CardType::Creature, CREATURE_TYPE2(Angel, Soldier), nID,
		_T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(4))
{
	// Whenever another creature you control with power 2 or less enters, put two +1/+1 counters on that creature. (the creature in
	// nValue1, as Gishath)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSerraRedeemerCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSerraRedeemerCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CSerraRedeemerCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard == this)
		return false;
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (!pCreature || GET_INTEGER(pCreature->GetPower()) > 2)
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CSerraRedeemerCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)(DWORD)GetTriggerValue1(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(pCard, 2);
	return true;
}

//____________________________________________________________________________
//
CShalaisAcolyteCard::CShalaisAcolyteCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Shalai's Acolyte"), CardType::Creature, CREATURE_TYPE(Angel), nID,
		_T("4") WHITE_MANA_TEXT, Power(3), Life(4))
	, m_Kicker(_T("1") GREEN_MANA_TEXT)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CShalaisAcolyteCard::OnZoneChanged))
{
	// Kicker {1}{G}. If this creature was kicked, it enters with two +1/+1 counters on it. (as AEther Figment in Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_Kicker);
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
}

void CShalaisAcolyteCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard == this)
		PutKickerCounters(this, pFromZone, pToZone, moveType, m_Kicker, 2);
}

//____________________________________________________________________________
//
CValiantVeteranCard::CValiantVeteranCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Valiant Veteran"), CardType::Creature, CREATURE_TYPE2(Kor, Soldier), nID,
		_T("1") WHITE_MANA_TEXT, Power(2), Life(2))
	, m_SelfFilter(_T("this card"), _T("this card"), new SpecificCardComparer(this))
{
	// Other Soldiers you control get +1/+1.
	AddOtherTypeLord(this, CREATURE_TYPE(Soldier), 1, CreatureKeyword::Null);

	// {3}{W}{W}, Exile this card from your graveyard: Put a +1/+1 counter on each Soldier you control. (the exile cost as Bone
	// Dragon in M19)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_SelfFilter);
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on each Soldier you control. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CValiantVeteranCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CValiantVeteranCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer soldiers;
	GetCreaturesOfType(GetGame(), pAction->GetController(), CREATURE_TYPE(Soldier), soldiers);
	for (int i = 0; i < soldiers.GetSize(); ++i)
		AddPlusCounter(soldiers.GetAt(i), 1);
	return true;
}

//____________________________________________________________________________
//
CWingmantleChaplainCard::CWingmantleChaplainCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Wingmantle Chaplain"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("3") WHITE_MANA_TEXT, Power(0), Life(3))
{
	GetCreatureKeyword()->AddDefender(FALSE);

	// When this creature enters, create a 1/1 white Bird creature token with flying for each creature with defender you control.
	AddEnterTrigger(this, &CWingmantleChaplainCard::BeforeBirds);

	// Whenever another creature you control with defender enters, create a 1/1 white Bird creature token with flying.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureKeywordComparer(CreatureKeyword::Defender, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CWingmantleChaplainCard::SetDefenderContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWingmantleChaplainCard::BeforeBird));
	AddAbility(cpAbility.GetPointer());
}

bool CWingmantleChaplainCard::BeforeBirds(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	CreatureKeywordComparer defender(CreatureKeyword::Defender, false);
	int nCount = 0;
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (defender(creatures.GetAt(i)))
			++nCount;
	CreateTokens(GetGame(), pAction->GetController(), BIRD_A_TOKEN_NAME_DMU, BIRD_A_TOKEN_ID_DMU, nCount);
	return true;
}

bool CWingmantleChaplainCard::SetDefenderContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this;
}

bool CWingmantleChaplainCard::BeforeBird(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), BIRD_A_TOKEN_NAME_DMU, BIRD_A_TOKEN_ID_DMU, 1);
	return true;
}

//____________________________________________________________________________
//
// Green creatures of Dominaria United

#define ELEMENTAL_AO_TOKEN_NAME_DMU	_T("Elemental (AO)")
#define ELEMENTAL_AO_TOKEN_ID_DMU	64094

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

//____________________________________________________________________________
//
CBarkweaveCrusherCard::CBarkweaveCrusherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Barkweave Crusher"), CardType::Creature, CREATURE_TYPE2(Elemental, Warrior), nID,
		_T("3") GREEN_MANA_TEXT, Power(2), Life(5))
	, m_Enlist(this)
{
	// Enlist
	m_Enlist.AddEnlist();
}

//____________________________________________________________________________
//
CBogBadgerCard::CBogBadgerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bog Badger"), CardType::Creature, CREATURE_TYPE(Badger), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(3))
	, m_Kicker(BLACK_MANA_TEXT)
{
	// Kicker {B}
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_Kicker);

	// When this creature enters, if it was kicked, creatures you control gain menace until end of turn.
	AddEnterIfTrigger(this, &CBogBadgerCard::SetKickedContext, &CBogBadgerCard::BeforeMenace);
}

bool CBogBadgerCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && GetLastCastingCostConfigEntry().HasOptionalManaCost(m_Kicker);
}

bool CBogBadgerCard::BeforeMenace(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 0, 0, CreatureKeyword::CantBeBlockedBy1);
	return true;
}

//____________________________________________________________________________
//
CBriarHydraCard::CBriarHydraCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Briar Hydra"), CardType::Creature, CREATURE_TYPE2(Plant, Hydra), nID,
		_T("5") GREEN_MANA_TEXT, Power(6), Life(6))
{
	GetCreatureKeyword()->AddTrample(FALSE);

	// Domain - Whenever this creature deals combat damage to a player, put X +1/+1 counters on target creature you control, where
	// X is the number of basic land types among lands you control.
	CTargeting* pTargeting = AddCombatDamagePlayerTargetTrigger(this, &CBriarHydraCard::BeforeCounters, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CBriarHydraCard::BeforeCounters(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nDomain = CountDomain(pAction->GetController());
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nDomain > 0)
		AddPlusCounter(pCard, nDomain);
	return false;
}

//____________________________________________________________________________
//
CDeathbloomGardenerCard::CDeathbloomGardenerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Deathbloom Gardener"), CardType::Creature, CREATURE_TYPE2(Elf, Druid), nID,
		_T("2") GREEN_MANA_TEXT, Power(1), Life(1))
{
	GetCardKeyword()->AddDeathtouch(FALSE);

	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);
}

//____________________________________________________________________________
//
CDefilerofVigorCard::CDefilerofVigorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Defiler of Vigor"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Wurm), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(6), Life(6))
{
	GetCreatureKeyword()->AddTrample(FALSE);

	// As an additional cost to cast green permanent spells, you may pay 2 life. Those spells cost {G} less to cast if you paid
	// life this way. Not implemented: a cost for other cards can't be added

	// Whenever you cast a green permanent spell, put a +1/+1 counter on each creature you control.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(NewPermanentCardComparer());
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Green, false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDefilerofVigorCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CDefilerofVigorCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		AddPlusCounter(creatures.GetAt(i), 1);
	return true;
}

//____________________________________________________________________________
//
CElfhameWurmCard::CElfhameWurmCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Elfhame Wurm"), CardType::Creature, CREATURE_TYPE(Wurm), nID,
		_T("4") GREEN_MANA_TEXT, Power(5), Life(4))
{
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);
}

//____________________________________________________________________________
//
CElvishHydromancerCard::CElvishHydromancerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Elvish Hydromancer"), CardType::Creature, CREATURE_TYPE2(Elf, Wizard), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(2))
	, m_Kicker(_T("3") BLUE_MANA_TEXT)
{
	// Kicker {3}{U}
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_Kicker);

	// When this creature enters, if it was kicked, create a token that's a copy of target creature you control.
	CTargeting* pTargeting = AddEnterIfTargetTrigger(this, &CElvishHydromancerCard::SetKickedContext,
		&CElvishHydromancerCard::BeforeCopy, Characteristic::Positive);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CElvishHydromancerCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && GetLastCastingCostConfigEntry().HasOptionalManaCost(m_Kicker);
}

bool CElvishHydromancerCard::BeforeCopy(CAbilityAction* pAction)
{
	// (as Quasiduplicate in Guilds of Ravnica)
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		CCardCopyModifier(GetGame(), this).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CFloriferousVinewallCard::CFloriferousVinewallCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Floriferous Vinewall"), CardType::Creature, CREATURE_TYPE2(Plant, Wall), nID,
		_T("1") GREEN_MANA_TEXT, Power(0), Life(2))
{
	GetCreatureKeyword()->AddDefender(FALSE);

	// When this creature enters, look at the top six cards of your library. You may reveal a land card from among them and put it
	// into your hand. Put the rest on the bottom of your library in a random order. (partial: not in a random order)
	AddEnterTrigger(this, &CFloriferousVinewallCard::BeforeLook);
}

bool CFloriferousVinewallCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 6, 0, 1, CCardFilter::GetFilter(_T("lands")));
	return true;
}

//____________________________________________________________________________
//
CHexbaneTortoiseCard::CHexbaneTortoiseCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hexbane Tortoise"), CardType::Creature, CREATURE_TYPE(Turtle), nID,
		_T("2") GREEN_MANA_TEXT, Power(3), Life(2))
	, m_Ward(this)
	, m_Enlist(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// Enlist
	m_Enlist.AddEnlist();
}

//____________________________________________________________________________
//
CLeafCrownedVisionaryCard::CLeafCrownedVisionaryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Leaf-Crowned Visionary"), CardType::Creature, CREATURE_TYPE2(Elf, Druid), nID,
		GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(1), Life(1))
{
	// Other Elves you control get +1/+1.
	AddOtherTypeLord(this, CREATURE_TYPE(Elf), 1, CreatureKeyword::Null);

	// Whenever you cast an Elf spell, you may pay {G}. If you do, draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CreatureTypeComparer(CREATURE_TYPE(Elf), false));
	cpAbility->SetResolutionCost(GREEN_MANA_TEXT);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLeafCrownedVisionaryCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CLeafCrownedVisionaryCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CLinebreakerBalothCard::CLinebreakerBalothCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Linebreaker Baloth"), CardType::Creature, CREATURE_TYPE(Beast), nID,
		_T("3") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(5))
	, m_BlockerFilter(_T("a creature with power 3 or greater"), _T("creatures with power 3 or greater"),
		new CreaturePowerComparer<std::greater_equal<int>>(3))
	, m_Enlist(this)
{
	// Enlist
	m_Enlist.AddEnlist();

	// This creature can't be blocked by creatures with power 2 or less. (as Giltgrove Stalker)
	GetCreatureKeyword()->AddUnblockable(FALSE, &m_BlockerFilter);
}

//____________________________________________________________________________
//
CLlanowarGreenwidowCard::CLlanowarGreenwidowCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Llanowar Greenwidow"), CardType::Creature, CREATURE_TYPE(Spider), nID,
		_T("2") GREEN_MANA_TEXT, Power(4), Life(3))
{
	GetCreatureKeyword()->AddReach(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);

	// Domain - {7}{G}: Return this card from your graveyard to the battlefield tapped. It gains "If this permanent would leave the
	// battlefield, exile it instead of putting it anywhere else." This ability costs {1} less to activate for each basic land type
	// among lands you control. (one ability for each domain count, as the reductions of Throne of Eldraine; partial: the
	// replacement only exiles it instead of putting it into a graveyard)
	for (int k = 0; k <= 5; ++k)
	{
		CString strCost = MakeCost(7 - k, GREEN_MANA_TEXT);
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, (LPCTSTR)strCost));
		cpAbility->SetPlayableFrom(ZoneId::Graveyard);
		cpAbility->SetAbilityText(_T("Return this card from your graveyard to the battlefield tapped. Activates"));

		m_Reductions.push_back(CCountReduction(this, &CountYourDomain, k, k == 5));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(cpAbility.GetPointer(), CPlayableIfTrait::PlayableCallback(&m_Reductions.back(), &CCountReduction::IsPlayable)));
		cpAbility->Add(cpTrait.GetPointer());

		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLlanowarGreenwidowCard::BeforeReturn));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CLlanowarGreenwidowCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Graveyard)
		return true;

	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController());
	pModifier.SetTapped(TRUE);
	pModifier.ApplyTo(this);

	if (GetZoneId() == ZoneId::Battlefield)
	{
		// (as Necrotic Wound in Guilds of Ravnica, for good)
		CReplacementKeywordModifier pExile;
		pExile.GetModifier().SetOneTurnOnly(FALSE);
		pExile.GetModifier().SetToAdd(ReplacementKeyword::GraveyardToExile);
		pExile.ApplyTo(this);
	}
	return true;
}

//____________________________________________________________________________
//
CLlanowarLoamspeakerCard::CLlanowarLoamspeakerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Llanowar Loamspeaker"), CardType::Creature, CREATURE_TYPE2(Elf, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(1), Life(3))
{
	// {T}: Add one mana of any color.
	AddAnyColorManaAbility(this);

	// {T}: Target land you control becomes a 3/3 Elemental creature with haste until end of turn. It's still a land. Activate only
	// as a sorcery. (an IsAlsoA removed in the cleanup step, as Tezzeret, Cruel Machinist in M19)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T(""), new CardTypeComparer(CardType::_Land, false), FALSE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLlanowarLoamspeakerCard::BeforeAnimate));
	AddAbility(cpAbility.GetPointer());
}

bool CLlanowarLoamspeakerCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield || pCard->GetIsAlsoA())
		return false;

	CCardIsAlsoAModifier* pAnimate = new CCardIsAlsoAModifier(ELEMENTAL_AO_TOKEN_NAME_DMU, ELEMENTAL_AO_TOKEN_ID_DMU, pAction->GetController());
	CScheduledCardModifier pRemove = CScheduledCardModifier(GetGame(), pAnimate,
		TurnNumberDelta(-1), NodeId::CleanupStep2, true, CScheduledCardModifier::Operation::RemoveFromLater);
	pAnimate->ApplyTo(pCard);
	pRemove.ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CLlanowarStalkerCard::CLlanowarStalkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Llanowar Stalker"), CardType::Creature, CREATURE_TYPE2(Elf, Warrior), nID,
		GREEN_MANA_TEXT, Power(1), Life(1))
{
	// Whenever another creature you control enters, this creature gets +1/+0 until end of turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CLlanowarStalkerCard::SetEnterContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLlanowarStalkerCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CLlanowarStalkerCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this;
}

bool CLlanowarStalkerCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 1, 0);
	return true;
}

//____________________________________________________________________________
//
CMagnigothSentryCard::CMagnigothSentryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Magnigoth Sentry"), CardType::Creature, CREATURE_TYPE(Treefolk), nID,
		_T("3") GREEN_MANA_TEXT, Power(4), Life(4))
{
	GetCreatureKeyword()->AddReach(FALSE);
}

//____________________________________________________________________________
//
CMossbeardAncientCard::CMossbeardAncientCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Mossbeard Ancient"), CardType::Creature, CREATURE_TYPE(Treefolk), nID,
		_T("5") GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(7), Life(7))
{
	GetCreatureKeyword()->AddTrample(FALSE);

	// When this creature enters, you gain 5 life.
	AddEnterTrigger(this, &CMossbeardAncientCard::BeforeGain);
}

bool CMossbeardAncientCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 5);
	return true;
}

//____________________________________________________________________________
//
CNishobaBrawlerCard::CNishobaBrawlerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nishoba Brawler"), CardType::Creature, CREATURE_TYPE2(Cat, Warrior), nID,
		_T("1") GREEN_MANA_TEXT, Power(0), Life(3))
	, m_Domain(this, 1, TRUE, FALSE)
{
	GetCreatureKeyword()->AddTrample(FALSE);

	// Domain - Nishoba Brawler's power is equal to the number of basic land types among lands you control. (CDmuDomainStatSupport)
}

//____________________________________________________________________________
//
CQuirionBeastcallerCard::CQuirionBeastcallerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Quirion Beastcaller"), CardType::Creature, CREATURE_TYPE2(Dryad, Warrior), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_nCounters(0)
{
	// Whenever you cast a creature spell, put a +1/+1 counter on this creature.
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CQuirionBeastcallerCard::BeforeCounter));
		AddAbility(cpAbility.GetPointer());
	}

	// (keeps the +1/+1 counters of this creature as they change, as Skyclave Shadowcat: the engine removes the counters before
	// the moved event)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCounterMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CQuirionBeastcallerCard::SetCounterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// When this creature dies, distribute X +1/+1 counters among any number of target creatures you control, where X is the
	// number of +1/+1 counters on this creature. (partial: all of them on one target creature you control)
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CQuirionBeastcallerCard::BeforeDistribute, Characteristic::Positive);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeControllerCardsOnly();
}

bool CQuirionBeastcallerCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

bool CQuirionBeastcallerCard::SetCounterContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pFromCard, LPCTSTR name,
	int old, int n_value)
{
	if (pFromCard == this && GetZoneId() == ZoneId::Battlefield && (CString)name == _T("+1/+1"))
		m_nCounters = n_value;
	return false;
}

bool CQuirionBeastcallerCard::BeforeDistribute(CAbilityAction* pAction)
{
	int nCounters = m_nCounters;
	m_nCounters = 0;
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nCounters > 0)
		AddPlusCounter(pCard, nCounters);
	return false;
}

//____________________________________________________________________________
//
CSilverbackElderCard::CSilverbackElderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Silverback Elder"), CardType::Creature, CREATURE_TYPE2(Ape, Shaman), nID,
		_T("2") GREEN_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(7))
	, m_LandFilter(_T("a land card"), _T("land cards"), new CardTypeComparer(CardType::_Land, false))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSilverbackElderCard::OnSelected))
{
	// Whenever you cast a creature spell, choose one - ... (the mode is chosen at resolution, and the artifact or enchantment of
	// the first mode is chosen then too, as Knight of Autumn: partial, it isn't a target)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Creature, false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSilverbackElderCard::BeforeChoose));
	AddAbility(cpAbility.GetPointer());
}

bool CSilverbackElderCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.strText = _T("Destroy an artifact or enchantment");
	entries.push_back(entry);
	entry.dwContext = 2;
	entry.strText = _T("Look at the top five cards of your library and put a land card from among them onto the battlefield tapped");
	entries.push_back(entry);
	entry.dwContext = 3;
	entry.strText = _T("Gain 4 life");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController(), 0);
	return true;
}

void CSilverbackElderCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (dwContext1 == 1)
		{
			// The artifact or enchantment to destroy
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard->GetZoneId() == ZoneId::Battlefield)
				DestroyPermanent(pCard, pSelectionPlayer);
			continue;
		}

		if (it->dwContext == 1)
		{
			CCountedCardContainer permanents;
			GetAllPermanents(GetGame(), TrueCardComparer(), permanents);
			std::vector<SelectionEntry> entries;
			for (int i = 0; i < permanents.GetSize(); ++i)
			{
				CCard* pCard = permanents.GetAt(i);
				if (!pCard->GetCardType().IsArtifact() && !pCard->GetCardType().IsEnchantment())
					continue;
				SelectionEntry entry;
				entry.dwContext = (DWORD)pCard;
				entry.cpAssociatedCard = pCard;
				entry.strText.Format(_T("Destroy %s"), pCard->GetCardName(TRUE));
				entries.push_back(entry);
			}
			if (!entries.empty())
				m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pSelectionPlayer, 1);
		}
		else if (it->dwContext == 2)
		{
			// (partial: the rest on the bottom not in a random order)
			CCountedCardContainer moved;
			CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 5,
				CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Bottom, CZoneModifier::RoleType::PrimaryPlayer, &moved);
			pModifier.AddSelection(MinimumValue(0), MaximumValue(1),
				CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::AllPlayers, &m_LandFilter,
				ZoneId::Battlefield, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
				CZoneModifier::RoleType::PrimaryPlayer);
			pModifier.ApplyTo(pSelectionPlayer);
			for (int i = 0; i < moved.GetSize(); ++i)
			{
				CCard* pLand = moved.GetAt(i);
				if (pLand->GetZoneId() == ZoneId::Battlefield && !pLand->GetOrientation()->IsTapped())
					CCardOrientationModifier(TRUE).ApplyTo(pLand);
			}
		}
		else if (it->dwContext == 3)
			GainLife(this, pSelectionPlayer, 4);
	}
}

//____________________________________________________________________________
//
CSunbathingRootwallaCard::CSunbathingRootwallaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sunbathing Rootwalla"), CardType::Creature, CREATURE_TYPE(Lizard), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
{
	// Domain - {3}{G}: Until end of turn, this creature gets +1/+1 for each basic land type among lands you control. Activate
	// only once each turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") GREEN_MANA_TEXT));
	cpAbility->SetAbilityText(_T("This creature gets +1/+1 for each basic land type among lands you control. Activates"));
	cpAbility->SetMaxTurnUsageCount(1);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSunbathingRootwallaCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CSunbathingRootwallaCard::BeforePump(CAbilityAction* pAction)
{
	int nDomain = CountDomain(pAction->GetController());
	if (GetZoneId() == ZoneId::Battlefield && nDomain > 0)
		PumpCreature(this, nDomain, nDomain);
	return true;
}

//____________________________________________________________________________
//
CTerritorialMaroCard::CTerritorialMaroCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Territorial Maro"), CardType::Creature, CREATURE_TYPE(Elemental), nID,
		_T("4") GREEN_MANA_TEXT, Power(0), Life(0))
	, m_Domain(this, 2, TRUE, TRUE)
{
	// Domain - Territorial Maro's power and toughness are each equal to twice the number of basic land types among lands you
	// control. (CDmuDomainStatSupport)
}

//____________________________________________________________________________
//
CUrborgLhurgoyfCard::CUrborgLhurgoyfCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Urborg Lhurgoyf"), CardType::Creature, CREATURE_TYPE(Lhurgoyf), nID,
		_T("1") GREEN_MANA_TEXT, Power(0), Life(1))
	, m_KickerU(BLUE_MANA_TEXT)
	, m_KickerB(BLACK_MANA_TEXT)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CUrborgLhurgoyfCard::OnZoneChanged))
{
	// Kicker {U} and/or {B}
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerU);
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerB);

	// As this creature enters, mill three cards for each time it was kicked. (when it enters, as AEther Figment)
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// Urborg Lhurgoyf's power is equal to the number of creature cards in your graveyard and its toughness is equal to that number
	// plus 1. (as Old Stickfingers, with a printed toughness of 1)
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Graveyard, new AnyCreatureComparer));
	AddAbility(cpAbility.GetPointer());
}

void CUrborgLhurgoyfCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield || moveType != MoveType::Cast)
		return;

	int nKicks = (GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerU) ? 1 : 0) +
		(GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerB) ? 1 : 0);
	if (nKicks > 0)
		Mill(GetController(), 3 * nKicks);
}

//____________________________________________________________________________
//
CVineshaperProdigyCard::CVineshaperProdigyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vineshaper Prodigy"), CardType::Creature, CREATURE_TYPE2(Elf, Druid), nID,
		_T("1") GREEN_MANA_TEXT, Power(2), Life(2))
	, m_Kicker(_T("1") BLUE_MANA_TEXT)
{
	// Kicker {1}{U}
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_Kicker);

	// When this creature enters, if it was kicked, look at the top three cards of your library. Put one of them into your hand and
	// the rest on the bottom of your library in any order.
	AddEnterIfTrigger(this, &CVineshaperProdigyCard::SetKickedContext, &CVineshaperProdigyCard::BeforeLook);
}

bool CVineshaperProdigyCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && GetLastCastingCostConfigEntry().HasOptionalManaCost(m_Kicker);
}

bool CVineshaperProdigyCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 3, 1, 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CYavimayaIconoclastCard::CYavimayaIconoclastCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Yavimaya Iconoclast"), CardType::Creature, CREATURE_TYPE(Elf), nID,
		_T("1") GREEN_MANA_TEXT, Power(3), Life(2))
	, m_Kicker(RED_MANA_TEXT)
{
	GetCreatureKeyword()->AddTrample(FALSE);

	// Kicker {R}
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_Kicker);

	// When this creature enters, if it was kicked, it gets +1/+1 and gains haste until end of turn.
	AddEnterIfTrigger(this, &CYavimayaIconoclastCard::SetKickedContext, &CYavimayaIconoclastCard::BeforePump);
}

bool CYavimayaIconoclastCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && GetLastCastingCostConfigEntry().HasOptionalManaCost(m_Kicker);
}

bool CYavimayaIconoclastCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 1, 1, CreatureKeyword::Haste);
	return true;
}

//____________________________________________________________________________
//
CYavimayaSojournerCard::CYavimayaSojournerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Yavimaya Sojourner"), CardType::Creature, CREATURE_TYPE(Treefolk), nID,
		_T("7") GREEN_MANA_TEXT, Power(4), Life(6))
{
	// Domain - This spell costs {1} less to cast for each basic land type among lands you control.
	AddCountReductionSpells(this, m_Reductions, 7, GREEN_MANA_TEXT, 1, &CountYourDomain);
}

//____________________________________________________________________________
//
// Red creatures of Dominaria United

#define GOBLIN_C_TOKEN_NAME_DMU		_T("Goblin (C)")
#define GOBLIN_C_TOKEN_ID_DMU		2702

CBalduvianBerserkerCard::CBalduvianBerserkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Balduvian Berserker"), CardType::Creature, CREATURE_TYPE2(Kor, Berserker), nID,
		_T("2") RED_MANA_TEXT, Power(1), Life(3))
	, m_Enlist(this)
{
	// Enlist
	m_Enlist.AddEnlist();

	// When this creature dies, it deals damage equal to its power to any target.
	SetAnyTarget(AddDiesTargetTrigger(this, &CBalduvianBerserkerCard::BeforeDamage, Characteristic::Negative));
}

bool CBalduvianBerserkerCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, GET_INTEGER(GetLastKnownPower()));
	return false;
}

//____________________________________________________________________________
//
CCoalitionWarbruteCard::CCoalitionWarbruteCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Coalition Warbrute"), CardType::Creature, CREATURE_TYPE2(Minotaur, Berserker), nID,
		_T("3") RED_MANA_TEXT, Power(3), Life(4))
	, m_Enlist(this)
{
	GetCreatureKeyword()->AddTrample(FALSE);

	// Enlist
	m_Enlist.AddEnlist();
}

//____________________________________________________________________________
//
CDefilerofInstinctCard::CDefilerofInstinctCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Defiler of Instinct"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Kavu), nID,
		_T("2") RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(4))
{
	GetCreatureKeyword()->AddFirstStrike(FALSE);

	// As an additional cost to cast red permanent spells, you may pay 2 life. Those spells cost {R} less to cast if you paid life
	// this way. Not implemented: a cost for other cards can't be added

	// Whenever you cast a red permanent spell, this creature deals 1 damage to any target.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(NewPermanentCardComparer());
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Red, false));
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Negative);
	SetAnyTarget(&cpAbility->GetTargeting());
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDefilerofInstinctCard::BeforeDamage));
	AddAbility(cpAbility.GetPointer());
}

bool CDefilerofInstinctCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 1);
	return false;
}

//____________________________________________________________________________
//
CElectrostaticInfantryCard::CElectrostaticInfantryCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Electrostatic Infantry"), CardType::Creature, CREATURE_TYPE2(Dwarf, Wizard), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(2))
{
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever you cast an instant or sorcery spell, put a +1/+1 counter on this creature.
	AddInstantSorceryCastTrigger(this, &CElectrostaticInfantryCard::BeforeCounter);
}

bool CElectrostaticInfantryCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CFlowstoneKavuCard::CFlowstoneKavuCard(CGame* pGame, UINT nID)
	: CPumpCreatureCard(pGame, _T("Flowstone Kavu"), CardType::Creature, CREATURE_TYPE(Kavu), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(3),
		RED_MANA_TEXT,
		Power(+1), Life(-1))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);
}

//____________________________________________________________________________
//
CGhituAmplifierCard::CGhituAmplifierCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ghitu Amplifier"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(2))
	, m_Kicker(_T("2") BLUE_MANA_TEXT)
{
	// Kicker {2}{U}
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_Kicker);

	// When this creature enters, if it was kicked, return target creature an opponent controls to its owner's hand.
	CTargeting* pTargeting = AddEnterIfTargetTrigger(this, &CGhituAmplifierCard::SetKickedContext, &CGhituAmplifierCard::BeforeBounce,
		Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();

	// Whenever you cast an instant or sorcery spell, this creature gets +2/+0 until end of turn.
	AddInstantSorceryCastTrigger(this, &CGhituAmplifierCard::BeforePump);
}

bool CGhituAmplifierCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && GetLastCastingCostConfigEntry().HasOptionalManaCost(m_Kicker);
}

bool CGhituAmplifierCard::BeforeBounce(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		BounceCreature(pCard);
	return false;
}

bool CGhituAmplifierCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 0);
	return true;
}

//____________________________________________________________________________
//
CGoblinPickerCard::CGoblinPickerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Goblin Picker"), CardType::Creature, CREATURE_TYPE(Goblin), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
{
	// {R}, {T}, Discard a card: Draw a card.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, RED_MANA_TEXT, 1));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("cards")));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CHurlerCyclopsCard::CHurlerCyclopsCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Hurler Cyclops"), CardType::Creature, CREATURE_TYPE(Cyclops), nID,
		_T("3") RED_MANA_TEXT RED_MANA_TEXT, Power(5), Life(4))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// {1}, Sacrifice another creature: This creature deals 1 damage to any target.
	CActivatedAbility<CTargetSpell>* pAbility = AddAnyTargetAbility(this, _T("1"), FALSE, &CHurlerCyclopsCard::BeforeDamage);
	pAbility->GetCost().AddSacrificeCardCost(1, &m_OtherCreatureFilter);
}

bool CHurlerCyclopsCard::BeforeDamage(CAbilityAction* pAction)
{
	DealDamageToAnyTarget(this, pAction, 1);
	return false;
}

//____________________________________________________________________________
//
CKeldonStrikeTeamCard::CKeldonStrikeTeamCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Keldon Strike Team"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") RED_MANA_TEXT, Power(3), Life(1))
	, m_Kicker(_T("1") WHITE_MANA_TEXT)
	, m_nEnteredTurn(-1)
{
	// Kicker {1}{W}
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_Kicker);

	// When this creature enters, if it was kicked, create two 1/1 white Soldier creature tokens.
	AddEnterIfTrigger(this, &CKeldonStrikeTeamCard::SetKickedContext, &CKeldonStrikeTeamCard::BeforeTokens);

	// As long as this creature entered this turn, creatures you control have haste. (haste until end of turn for your creatures
	// when it enters and for each creature that enters under your control this turn, with triggers without the stack)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKeldonStrikeTeamCard::SetSelfEnterContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CKeldonStrikeTeamCard::SetOtherEnterContext));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CKeldonStrikeTeamCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && GetLastCastingCostConfigEntry().HasOptionalManaCost(m_Kicker);
}

bool CKeldonStrikeTeamCard::BeforeTokens(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SOLDIER_A_TOKEN_NAME_DMU_W, SOLDIER_A_TOKEN_ID_DMU_W, 2);
	return true;
}

bool CKeldonStrikeTeamCard::SetSelfEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nEnteredTurn = GetGame()->GetGameTurnNumber();
	PumpCreatures(GetGame(), GetController(), 0, 0, CreatureKeyword::Haste);
	return false;
}

bool CKeldonStrikeTeamCard::SetOtherEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard != this && GetZoneId() == ZoneId::Battlefield && m_nEnteredTurn == GetGame()->GetGameTurnNumber())
		PumpCreature(pCard, 0, 0, CreatureKeyword::Haste);
	return false;
}

//____________________________________________________________________________
//
CMeriasOutriderCard::CMeriasOutriderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Meria's Outrider"), CardType::Creature, CREATURE_TYPE2(Elf, Archer), nID,
		_T("4") RED_MANA_TEXT, Power(4), Life(4))
{
	GetCreatureKeyword()->AddReach(FALSE);

	// Domain - When this creature enters, it deals damage to each opponent equal to the number of basic land types among lands you
	// control.
	AddEnterTrigger(this, &CMeriasOutriderCard::BeforeDamage);
}

bool CMeriasOutriderCard::BeforeDamage(CAbilityAction* pAction)
{
	int nDomain = CountDomain(pAction->GetController());
	if (nDomain > 0)
		DamageEachOpponent(this, pAction->GetController(), nDomain);
	return true;
}

//____________________________________________________________________________
//
CMoltenMonstrosityCard::CMoltenMonstrosityCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Molten Monstrosity"), CardType::Creature, CREATURE_TYPE(Hellion), nID,
		_T("7") RED_MANA_TEXT, Power(5), Life(5))
{
	GetCreatureKeyword()->AddTrample(FALSE);

	// This spell costs {X} less to cast, where X is the greatest power among creatures you control. (as the reductions of Throne of
	// Eldraine)
	AddCountReductionSpells(this, m_Reductions, 7, RED_MANA_TEXT, 1, &GetGreatestPower);
}

//____________________________________________________________________________
//
CPhoenixChickCard::CPhoenixChickCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Phoenix Chick"), CardType::Creature, CREATURE_TYPE(Phoenix), nID,
		RED_MANA_TEXT, Power(1), Life(1))
{
	GetCreatureKeyword()->AddHaste(FALSE);
	GetCreatureKeyword()->AddCantBlock(FALSE);

	// Whenever you attack with three or more creatures, you may pay {R}{R}. If you do, return this card from your graveyard to
	// the battlefield tapped and attacking with a +1/+1 counter on it. (from the graveyard once every attacker is declared, as
	// Arclight Phoenix; partial: it returns tapped but not attacking)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::DeclareAttackersStep2, FALSE));
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->SetResolutionCost(RED_MANA_TEXT RED_MANA_TEXT);
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CPhoenixChickCard::SetAttackContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPhoenixChickCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CPhoenixChickCard::SetAttackContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	if (GetZoneId() != ZoneId::Graveyard)
		return false;
	CCountedCardContainer attackers;
	GetYourAttackers(GetController(), attackers);
	return attackers.GetSize() >= 3;
}

bool CPhoenixChickCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Graveyard)
		return true;
	CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController());
	pModifier.SetTapped(TRUE);
	pModifier.ApplyTo(this);
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CRadhasFirebrandCard::CRadhasFirebrandCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Radha's Firebrand"), CardType::Creature, CREATURE_TYPE2(Human, Warrior), nID,
		_T("1") RED_MANA_TEXT, Power(3), Life(1))
{
	// Whenever this creature attacks, target creature defending player controls with power less than this creature's power can't
	// block this turn.
	CTargeting* pTargeting = AddSelfAttackTargetTrigger(this, &CRadhasFirebrandCard::BeforeCantBlock, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new LesserPowerComparer(this));
	pTargeting->SetIncludeNonControllerCardsOnly();

	// Domain - {5}{R}: This creature gets +2/+2 until end of turn. This ability costs {1} less to activate for each basic land type
	// among lands you control. Activate only once each turn. (one ability for each domain count, as Llanowar Greenwidow)
	for (int k = 0; k <= 5; ++k)
	{
		CString strCost = MakeCost(5 - k, RED_MANA_TEXT);
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, (LPCTSTR)strCost));
		cpAbility->SetAbilityText(_T("This creature gets +2/+2 until end of turn. Activates"));
		cpAbility->SetMaxTurnUsageCount(1);

		m_Reductions.push_back(CCountReduction(this, &CountYourDomain, k, k == 5));
		counted_ptr<CPlayableIfTrait> cpTrait(
			::CreateObject<CPlayableIfTrait>(cpAbility.GetPointer(), CPlayableIfTrait::PlayableCallback(&m_Reductions.back(), &CCountReduction::IsPlayable)));
		cpAbility->Add(cpTrait.GetPointer());

		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRadhasFirebrandCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CRadhasFirebrandCard::BeforeCantBlock(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (pCreature && pCreature->GetZoneId() == ZoneId::Battlefield && pCreature->GetPower() < GetPower())
		pCreature->GetCreatureKeyword()->AddCantBlock(TRUE);
	return false;
}

bool CRadhasFirebrandCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 2);
	return true;
}

//____________________________________________________________________________
//
CRagefireHellkiteCard::CRagefireHellkiteCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Ragefire Hellkite"), CardType::Creature, CREATURE_TYPE(Dragon), nID,
		_T("4") RED_MANA_TEXT RED_MANA_TEXT, Power(5), Life(3))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Whenever this creature attacks, you may sacrifice another creature. If you do, this creature gains double strike until end
	// of turn. (as Brawl-Bash Ogre in M19)
	AddSelfAttackTrigger(this, &CRagefireHellkiteCard::BeforeSacrifice, true);
}

bool CRagefireHellkiteCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nBefore = CountCreatures(GetGame(), pController);
	ChooseAndMove(GetGame(), pController, ZoneId::Battlefield, 0, 1, &m_OtherCreatureFilter, ZoneId::Graveyard, MoveType::Sacrifice);
	if (CountCreatures(GetGame(), pController) < nBefore && GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 0, 0, CreatureKeyword::DoubleStrike);
	return true;
}

//____________________________________________________________________________
//
CRundveltHordemasterCard::CRundveltHordemasterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rundvelt Hordemaster"), CardType::Creature, CREATURE_TYPE2(Goblin, Warrior), nID,
		_T("1") RED_MANA_TEXT, Power(1), Life(1))
{
	// Other Goblins you control get +1/+1.
	AddOtherTypeLord(this, CREATURE_TYPE(Goblin), 1, CreatureKeyword::Null);

	// Whenever this creature or another Goblin you control dies, exile the top card of your library. If it's a Goblin creature
	// card, you may cast that card until the end of your next turn. Not implemented: cards can't be cast from exile
}

//____________________________________________________________________________
//
CShivanDevastatorCard::CShivanDevastatorCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Shivan Devastator"), CardType::Creature, CREATURE_TYPE2(Dragon, Hydra), nID,
		RED_MANA_TEXT, Power(0), Life(0))
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CShivanDevastatorCard::OnZoneChanged))
{
	GetCreatureKeyword()->AddHaste(FALSE);

	// {X}{R}. This creature enters with X +1/+1 counters on it. (as Hooded Hydra in Khans of Tarkir)
	GetSpells().GetAt(0)->GetCost().SetExtraManaCost(SpecialNumber::Any, TRUE, CManaCost::AllCostColors, FALSE);
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
}

void CShivanDevastatorCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (!pFromZone || !pToZone || pCard != this || moveType != MoveType::Cast)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield)
		return;
	int nX = GetLastCastingCostConfigEntry().GetExtraValue();
	if (nX > 0)
		AddPlusCounter(this, nX);
}

//____________________________________________________________________________
//
CSproutingGoblinCard::CSproutingGoblinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sprouting Goblin"), CardType::Creature, CREATURE_TYPE2(Goblin, Druid), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
	, m_Kicker(GREEN_MANA_TEXT)
	, m_LandFilter(_T("a land card with a basic land type"), _T("land cards with a basic land type"),
		new CardTypeComparer(CardType::Plains | CardType::Island | CardType::Swamp | CardType::Mountain | CardType::Forest, false))
{
	// Kicker {G}
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_Kicker);

	// When this creature enters, if it was kicked, search your library for a land card with a basic land type, reveal it, put it
	// into your hand, then shuffle.
	AddEnterIfTrigger(this, &CSproutingGoblinCard::SetKickedContext, &CSproutingGoblinCard::BeforeSearch);

	// {R}, {T}, Sacrifice a land: Draw a card.
	counted_ptr<CActivatedAbility<CDrawCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CDrawCardSpell>>(this, RED_MANA_TEXT, 1));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("lands")));
	AddAbility(cpAbility.GetPointer());
}

bool CSproutingGoblinCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && GetLastCastingCostConfigEntry().HasOptionalManaCost(m_Kicker);
}

bool CSproutingGoblinCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_LandFilter);
	return true;
}

//____________________________________________________________________________
//
CSqueeDubiousMonarchCard::CSqueeDubiousMonarchCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Squee, Dubious Monarch"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Goblin, Noble), nID,
		_T("2") RED_MANA_TEXT, Power(2), Life(2))
	, m_OtherCardFilter(_T("another card"), _T("other cards"), new NegateCardComparer(new SpecificCardComparer(this)))
{
	GetCreatureKeyword()->AddHaste(FALSE);

	// Whenever Squee attacks, create a 1/1 red Goblin creature token that's tapped and attacking. (partial: tapped, not attacking)
	AddSelfAttackTrigger(this, &CSqueeDubiousMonarchCard::BeforeToken);

	// You may cast this card from your graveyard by paying {3}{R} and exiling four other cards from your graveyard rather than
	// paying its mana cost. (a second spell castable only from the graveyard, as Oathsworn Vampire, with the exile cost of Escape)
	counted_ptr<CSpell> cpSpell(
		::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), _T("3") RED_MANA_TEXT, TRUE));
	cpSpell->SetGraveyardOnly();
	cpSpell->SetMainSpell(FALSE);
	cpSpell->GetCost().AddExileGraveyardCardCost(4, &m_OtherCardFilter);
	cpSpell->SetAbilityText(_T("Casts from your graveyard"));
	AddSpell(cpSpell.GetPointer());
}

bool CSqueeDubiousMonarchCard::BeforeToken(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), GOBLIN_C_TOKEN_NAME_DMU, GOBLIN_C_TOKEN_ID_DMU, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	for (int i = 0; i < tokens.GetSize(); ++i)
		if (!tokens.GetAt(i)->GetOrientation()->IsTapped())
			CCardOrientationModifier(TRUE).ApplyTo(tokens.GetAt(i));
	return true;
}

//____________________________________________________________________________
//
CViashinoBranchriderCard::CViashinoBranchriderCard(CGame* pGame, UINT nID)
	: CPumpCreatureCard(pGame, _T("Viashino Branchrider"), CardType::Creature, CREATURE_TYPE2(Lizard, Warrior), nID,
		RED_MANA_TEXT, Power(1), Life(1),
		_T("2") RED_MANA_TEXT,
		Power(+2), Life(+0))
	, m_Kicker(_T("2") GREEN_MANA_TEXT)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CViashinoBranchriderCard::OnZoneChanged))
{
	GetCreatureKeyword()->AddHaste(FALSE);

	// Kicker {2}{G}. If this creature was kicked, it enters with two +1/+1 counters on it. (as AEther Figment in Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_Kicker);
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());
}

void CViashinoBranchriderCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard == this)
		PutKickerCounters(this, pFromZone, pToZone, moveType, m_Kicker, 2);
}

//____________________________________________________________________________
//
CYavimayaSteelcrusherCard::CYavimayaSteelcrusherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Yavimaya Steelcrusher"), CardType::Creature, CREATURE_TYPE2(Ape, Warrior), nID,
		_T("1") RED_MANA_TEXT, Power(2), Life(2))
	, m_Enlist(this)
{
	// Enlist
	m_Enlist.AddEnlist();

	// {1}, Sacrifice this creature: Destroy target artifact.
	counted_ptr<CActivatedAbility<CTargetMoveCardSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetMoveCardSpell>>(this, _T("1"),
			new CardTypeComparer(CardType::Artifact, false),
			ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Destroy));
	cpAbility->AddSacrificeCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
// Black creatures of Dominaria United

#define BIRD_O_TOKEN_NAME_DMU		_T("Bird (O)")
#define BIRD_O_TOKEN_ID_DMU			55253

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
CBalduvianAtrocityCard::CBalduvianAtrocityCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Balduvian Atrocity"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Berserker), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(3))
	, m_Kicker(RED_MANA_TEXT)
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Kicker {R}
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_Kicker);

	// When this creature enters, if it was kicked, return target creature card with mana value 3 or less from your graveyard to the
	// battlefield. It gains haste. Sacrifice it at the beginning of the next end step.
	CTargeting* pTargeting = AddEnterIfTargetTrigger(this, &CBalduvianAtrocityCard::SetKickedContext,
		&CBalduvianAtrocityCard::BeforeReturn, Characteristic::Positive);
	SetGraveyardCreatureTarget(pTargeting);
	pTargeting->GetSubjectCardFilter().AddComparer(new ConvertedManaCostComparer<std::less_equal<int>>(3));
}

bool CBalduvianAtrocityCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && GetLastCastingCostConfigEntry().HasOptionalManaCost(m_Kicker);
}

bool CBalduvianAtrocityCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;

	CPlayer* pController = pAction->GetController();
	CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return false;

	// (the sacrifice at the next end step as the Elementals of M20)
	pCreature->GetCreatureKeyword()->AddHaste(FALSE);
	CCountedCardContainer subjects;
	subjects.AddCard(pCreature, CardPlacement::Top);
	CContainerEffectModifier(GetGame(), _T("End Step Sacrifice Effect"), 61058, &subjects).ApplyTo(pController);
	return false;
}

//____________________________________________________________________________
//
CBattleflySwarmCard::CBattleflySwarmCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Battlefly Swarm"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Insect), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// {B}: This creature gains deathtouch until end of turn.
	AddSelfAbility(this, BLACK_MANA_TEXT, _T("This creature gains deathtouch until end of turn. Activates"),
		&CBattleflySwarmCard::BeforeDeathtouch);
}

bool CBattleflySwarmCard::BeforeDeathtouch(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		GetCardKeyword()->AddDeathtouch(TRUE);
	return true;
}

//____________________________________________________________________________
//
CBlightPileCard::CBlightPileCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Blight Pile"), CardType::Creature, CREATURE_TYPE(Phyrexian), nID,
		_T("1") BLACK_MANA_TEXT, Power(3), Life(3))
{
	GetCreatureKeyword()->AddDefender(FALSE);

	// {2}{B}, {T}: Each opponent loses X life, where X is the number of creatures with defender you control.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLACK_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Each opponent loses X life, where X is the number of creatures with defender you control. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CBlightPileCard::BeforeLoseLife));
	AddAbility(cpAbility.GetPointer());
}

bool CBlightPileCard::BeforeLoseLife(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	CreatureKeywordComparer defender(CreatureKeyword::Defender, false);
	int nCount = 0;
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (defender(creatures.GetAt(i)))
			++nCount;
	if (nCount > 0)
		EachOpponentLosesLife(this, pAction->GetController(), nCount);
	return true;
}

//____________________________________________________________________________
//
CBraidsArisenNightmareCard::CBraidsArisenNightmareCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Braids, Arisen Nightmare"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Nightmare), nID,
		_T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CBraidsArisenNightmareCard::OnSelected))
{
	// At the beginning of your end step, you may sacrifice an artifact, creature, enchantment, land, or planeswalker. If you do,
	// each opponent may sacrifice a permanent of their choice that shares a card type with it. For each opponent who doesn't, that
	// player loses 2 life and you draw a card. (the sacrifice is chosen at resolution)
	AddStepTrigger<CBraidsArisenNightmareCard>(this, NodeId::EndStep, false, NULL, &CBraidsArisenNightmareCard::BeforeSacrifice);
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

bool CBraidsArisenNightmareCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pBattlefield = pController->GetZoneById(ZoneId::Battlefield);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pBattlefield->GetSize(); ++i)
	{
		CCard* pCard = pBattlefield->GetAt(i);
		if (GetBraidsTypes(pCard) == 0)
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Sacrifice %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pController, 0);
	return true;
}

void CBraidsArisenNightmareCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (dwContext1 == 1)
		{
			// An opponent's choice: sacrifice the permanent, or lose 2 life and Braids's controller draws a card
			CPlayer* pController = (CPlayer*)dwContext2;
			CCard* pCard = (CCard*)it->dwContext;
			if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
				CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pSelectionPlayer).ApplyTo(pCard);
			else
			{
				LoseLife(this, pSelectionPlayer, 2);
				DrawCards(GetGame(), pController, 1);
			}
			continue;
		}

		// The sacrificed permanent
		CCard* pSacrificed = (CCard*)it->dwContext;
		if (pSacrificed->GetZoneId() != ZoneId::Battlefield)
			continue;
		int nTypes = GetBraidsTypes(pSacrificed);
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pSelectionPlayer).ApplyTo(pSacrificed);

		std::vector<CPlayer*> opponents;
		GetOpponents(GetGame(), pSelectionPlayer, opponents);
		for (size_t o = 0; o < opponents.size(); ++o)
		{
			CPlayer* pOpponent = opponents[o];
			CZone* pBattlefield = pOpponent->GetZoneById(ZoneId::Battlefield);
			std::vector<SelectionEntry> entries;
			for (int i = 0; i < pBattlefield->GetSize(); ++i)
			{
				CCard* pCard = pBattlefield->GetAt(i);
				if ((GetBraidsTypes(pCard) & nTypes) == 0)
					continue;
				SelectionEntry entry;
				entry.dwContext = (DWORD)pCard;
				entry.cpAssociatedCard = pCard;
				entry.strText.Format(_T("Sacrifice %s"), pCard->GetCardName(TRUE));
				entries.push_back(entry);
			}
			if (entries.empty())
			{
				LoseLife(this, pOpponent, 2);
				DrawCards(GetGame(), pSelectionPlayer, 1);
				continue;
			}
			SelectionEntry entry;
			entry.dwContext = 0;
			entry.strText = _T("Don't sacrifice a permanent (lose 2 life)");
			entries.push_back(entry);
			m_Selection.AddSelectionRequest(entries, 1, 1, this, pOpponent, 1, (DWORD)pSelectionPlayer);
		}
	}
}

//____________________________________________________________________________
//
CCultConscriptCard::CCultConscriptCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Cult Conscript"), CardType::Creature, CREATURE_TYPE2(Skeleton, Warrior), nID,
		BLACK_MANA_TEXT, Power(2), Life(1))
	, m_nDiedTurn(-1)
{
	// This creature enters tapped.
	SetIntoPlayTapped();

	// (remembers the turn a non-Skeleton creature died under your control, from any zone, without triggering)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddNegateComparer(new CreatureTypeComparer(CREATURE_TYPE(Skeleton), false));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CCultConscriptCard::SetDiesContext));
		AddAbility(cpAbility.GetPointer());
	}

	// {1}{B}: Return this card from your graveyard to the battlefield. Activate only if a non-Skeleton creature died under your
	// control this turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT));
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->SetAbilityText(_T("Return this card from your graveyard to the battlefield. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCultConscriptCard::BeforeReturn));
	AddPlayableIf(this, cpAbility.GetPointer(), &CCultConscriptCard::CanReturn);
	AddAbility(cpAbility.GetPointer());
}

bool CCultConscriptCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nDiedTurn = GetGame()->GetGameTurnNumber();
	return false;
}

BOOL CCultConscriptCard::CanReturn(BOOL bIncludeTricks)
{
	return m_nDiedTurn == GetGame()->GetGameTurnNumber();
}

bool CCultConscriptCard::BeforeReturn(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CDefilerofFleshCard::CDefilerofFleshCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Defiler of Flesh"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Horror), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(4))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// As an additional cost to cast black permanent spells, you may pay 2 life. Those spells cost {B} less to cast if you paid
	// life this way. Not implemented: a cost for other cards can't be added

	// Whenever you cast a black permanent spell, target creature you control gets +1/+1 and gains menace until end of turn.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(NewPermanentCardComparer());
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Black, false));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDefilerofFleshCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CDefilerofFleshCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, 1, 1, CreatureKeyword::CantBeBlockedBy1);
	return false;
}

//____________________________________________________________________________
//
CEerieSoultenderCard::CEerieSoultenderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Eerie Soultender"), CardType::Creature, CREATURE_TYPE2(Spirit, Cleric), nID,
		_T("2") BLACK_MANA_TEXT, Power(3), Life(1))
	, m_SelfFilter(_T("this card"), _T("this card"), new SpecificCardComparer(this))
{
	// When this creature enters, mill three cards.
	AddEnterTrigger(this, &CEerieSoultenderCard::BeforeMill);

	// {4}{B}, Exile this card from your graveyard: Return another target creature card from your graveyard to your hand. (the
	// exile cost as Bone Dragon in M19)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("4") BLACK_MANA_TEXT, new AnyCreatureComparer, FALSE));
	SetGraveyardCreatureTarget(cpAbility->GetTargeting());
	cpAbility->GetTargeting()->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetPlayableFrom(ZoneId::Graveyard);
	cpAbility->GetCost().AddExileGraveyardCardCost(1, &m_SelfFilter);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CEerieSoultenderCard::BeforeReturn));
	AddAbility(cpAbility.GetPointer());
}

bool CEerieSoultenderCard::BeforeMill(CAbilityAction* pAction)
{
	Mill(pAction->GetController(), 3);
	return true;
}

bool CEerieSoultenderCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (pCard && pCard->GetZoneId() == ZoneId::Graveyard)
		CMoveCardModifier(ZoneId::Graveyard, ZoneId::Hand, TRUE, MoveType::Others, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CEvolvedSleeperCard::CEvolvedSleeperCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Evolved Sleeper"), CardType::Creature, CREATURE_TYPE(Human), nID,
		BLACK_MANA_TEXT, Power(1), Life(1))
{
	// {B}: This creature becomes a Human Cleric with base power and toughness 2/2.
	AddSelfAbility(this, BLACK_MANA_TEXT, _T("This creature becomes a Human Cleric with base power and toughness 2/2. Activates"),
		&CEvolvedSleeperCard::BeforeCleric);

	// {1}{B}: If this creature is a Cleric, put a deathtouch counter on it and it becomes a Phyrexian Human Cleric with base power
	// and toughness 3/3.
	AddSelfAbility(this, _T("1") BLACK_MANA_TEXT,
		_T("If this creature is a Cleric, put a deathtouch counter on it and it becomes a Phyrexian Human Cleric with base power and toughness 3/3. Activates"),
		&CEvolvedSleeperCard::BeforePhyrexian);

	// {1}{B}{B}: If this creature is a Phyrexian, put a +1/+1 counter on it, then you draw a card and you lose 1 life.
	AddSelfAbility(this, _T("1") BLACK_MANA_TEXT BLACK_MANA_TEXT,
		_T("If this creature is a Phyrexian, put a +1/+1 counter on it, then you draw a card and you lose 1 life. Activates"),
		&CEvolvedSleeperCard::BeforeDraw);
}

bool CEvolvedSleeperCard::BeforeCleric(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	if (!CreatureTypeComparer(CREATURE_TYPE(Cleric), false)(this))
		CCreatureTypeModifier(SingleCreatureType::Cleric).ApplyTo(this);
	SetBasePowerToughness(this, 2, 2, FALSE);
	return true;
}

bool CEvolvedSleeperCard::BeforePhyrexian(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield || !CreatureTypeComparer(CREATURE_TYPE(Cleric), false)(this))
		return true;
	CCardCounterModifier(DEATHTOUCH_COUNTER, +1).ApplyTo(this);
	if (!CreatureTypeComparer(CREATURE_TYPE(Phyrexian), false)(this))
		CCreatureTypeModifier(SingleCreatureType::Phyrexian).ApplyTo(this);
	SetBasePowerToughness(this, 3, 3, FALSE);
	return true;
}

bool CEvolvedSleeperCard::BeforeDraw(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield || !CreatureTypeComparer(CREATURE_TYPE(Phyrexian), false)(this))
		return true;
	AddPlusCounter(this, 1);
	DrawCards(GetGame(), pAction->GetController(), 1);
	LoseLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CGibberingBarricadeCard::CGibberingBarricadeCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Gibbering Barricade"), CardType::Creature, CREATURE_TYPE2(Nightmare, Wall), nID,
		_T("2") BLACK_MANA_TEXT, Power(2), Life(4))
{
	GetCreatureKeyword()->AddDefender(FALSE);

	// {2}{B}, Sacrifice a creature: You gain 1 life and draw a card.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("2") BLACK_MANA_TEXT));
	cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("creatures")));
	cpAbility->SetAbilityText(_T("You gain 1 life and draw a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGibberingBarricadeCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CGibberingBarricadeCard::BeforeDraw(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CKnightofDusksShadowCard::CKnightofDusksShadowCard(CGame* pGame, UINT nID)
	: CPumpCreatureCard(pGame, _T("Knight of Dusk's Shadow"), CardType::Creature, CREATURE_TYPE2(Human, Knight), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2),
		_T("1") BLACK_MANA_TEXT,
		Power(+1), Life(+1))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Your opponents can't gain life. (as Kaldheim)
	counted_ptr<CPlayerEffectEnchantment> cpAbility(
		::CreateObject<CPlayerEffectEnchantment>(this, PlayerEffectType::CantGainLife));
	cpAbility->SetAffectOpponentsOnly();
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CMonstrousWarLeechCard::CMonstrousWarLeechCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Monstrous War-Leech"), CardType::Creature, CREATURE_TYPE2(Leech, Horror), nID,
		_T("3") BLACK_MANA_TEXT, Power(0), Life(0))
	, m_Kicker(BLUE_MANA_TEXT)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CMonstrousWarLeechCard::OnZoneChanged))
	, m_Stats(this)
{
	// Kicker {U}. As this creature enters, if it was kicked, mill four cards. (when it enters, as AEther Figment)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_Kicker);
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// Monstrous War-Leech's power and toughness are each equal to the greatest mana value among cards in your graveyard.
	// (CDmuGraveyardManaValueSupport)
}

void CMonstrousWarLeechCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield || moveType != MoveType::Cast)
		return;
	if (GetLastCastingCostConfigEntry().HasOptionalManaCost(m_Kicker))
	{
		Mill(GetController(), 4);
		m_Stats.Update();
	}
}

//____________________________________________________________________________
//
CPhyrexianVivisectorCard::CPhyrexianVivisectorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Phyrexian Vivisector"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Human), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
{
	// Whenever a creature you control dies, scry 1.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().SetReportSelfMoves(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPhyrexianVivisectorCard::BeforeScry));
	AddAbility(cpAbility.GetPointer());
}

bool CPhyrexianVivisectorCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CPhyrexianWarhorseCard::CPhyrexianWarhorseCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Phyrexian Warhorse"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Horse), nID,
		_T("3") BLACK_MANA_TEXT, Power(3), Life(3))
	, m_Kicker(WHITE_MANA_TEXT)
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Kicker {W}
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_Kicker);

	// When this creature enters, if it was kicked, create a 1/1 white Soldier creature token.
	AddEnterIfTrigger(this, &CPhyrexianWarhorseCard::SetKickedContext, &CPhyrexianWarhorseCard::BeforeToken);

	// {1}, Sacrifice another creature: This creature gets +2/+1 until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1")));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherCreatureFilter);
	cpAbility->SetAbilityText(_T("This creature gets +2/+1 until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CPhyrexianWarhorseCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CPhyrexianWarhorseCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && GetLastCastingCostConfigEntry().HasOptionalManaCost(m_Kicker);
}

bool CPhyrexianWarhorseCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SOLDIER_A_TOKEN_NAME_DMU_W, SOLDIER_A_TOKEN_ID_DMU_W, 1);
	return true;
}

bool CPhyrexianWarhorseCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 1);
	return true;
}

//____________________________________________________________________________
//
CSengirConnoisseurCard::CSengirConnoisseurCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Sengir Connoisseur"), CardType::Creature, CREATURE_TYPE(Vampire), nID,
		_T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
	, m_nTurn(-1)
{
	// Whenever one or more other creatures die, put a +1/+1 counter on this creature. This ability triggers only once each turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSengirConnoisseurCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSengirConnoisseurCard::BeforeCounter));
	AddAbility(cpAbility.GetPointer());
}

bool CSengirConnoisseurCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard == this || m_nTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CSengirConnoisseurCard::BeforeCounter(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	return true;
}

//____________________________________________________________________________
//
CShadowRitePriestCard::CShadowRitePriestCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shadow-Rite Priest"), CardType::Creature, CREATURE_TYPE2(Human, Cleric), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(2))
	, m_OtherClericFilter(_T("another Cleric"), _T("other Clerics"),
		new AndCardComparer(new CreatureTypeComparer(CREATURE_TYPE(Cleric), false), new NegateCardComparer(new SpecificCardComparer(this))))
	, m_BlackCreatureFilter(_T("a black creature card"), _T("black creature cards"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new CardTypeComparer(CardType::Black, false)))
{
	// Other Clerics you control get +1/+1.
	AddOtherTypeLord(this, CREATURE_TYPE(Cleric), 1, CreatureKeyword::Null);

	// {3}{B}{B}, {T}, Sacrifice another Cleric: Search your library for a black creature card, put it onto the battlefield, then
	// shuffle.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") BLACK_MANA_TEXT BLACK_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherClericFilter);
	cpAbility->SetAbilityText(_T("Search your library for a black creature card and put it onto the battlefield. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CShadowRitePriestCard::BeforeSearch));
	AddAbility(cpAbility.GetPointer());
}

bool CShadowRitePriestCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToBattlefield(GetGame(), pAction->GetController(), 1, &m_BlackCreatureFilter, FALSE);
	return true;
}

//____________________________________________________________________________
//
CSheoldredtheApocalypseCard::CSheoldredtheApocalypseCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sheoldred, the Apocalypse"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Phyrexian, Praetor), nID,
		_T("2") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(4), Life(5))
{
	GetCardKeyword()->AddDeathtouch(FALSE);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardDrew > TriggeredAbility;

	// Whenever you draw a card, you gain 2 life.
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSheoldredtheApocalypseCard::BeforeGain));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever an opponent draws a card, they lose 2 life. (the player in nValue1)
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetMonitorOpponentsOnly(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSheoldredtheApocalypseCard::SetOpponentDrawContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CSheoldredtheApocalypseCard::BeforeLose));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSheoldredtheApocalypseCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

bool CSheoldredtheApocalypseCard::SetOpponentDrawContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer,
	CCard* pCard, CPlayer* pByPlayer) const
{
	triggerContext.nValue1 = (DWORD)pPlayer;
	return pPlayer != NULL && pPlayer != GetController();
}

bool CSheoldredtheApocalypseCard::BeforeLose(CAbilityAction* pAction)
{
	CPlayer* pPlayer = (CPlayer*)(DWORD)GetTriggerValue1(pAction);
	if (pPlayer)
		LoseLife(this, pPlayer, 2);
	return true;
}

//____________________________________________________________________________
//
CSplatterGoblinCard::CSplatterGoblinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Splatter Goblin"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Goblin), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1))
{
	// When this creature dies, target creature an opponent controls gets -1/-1 until end of turn.
	CTargeting* pTargeting = AddDiesTargetTrigger(this, &CSplatterGoblinCard::BeforeShrink, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CSplatterGoblinCard::BeforeShrink(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield)
		PumpCreature(pCard, -1, -1);
	return false;
}

//____________________________________________________________________________
//
CTatteredApparitionCard::CTatteredApparitionCard(CGame* pGame, UINT nID)
	: CPumpCreatureCard(pGame, _T("Tattered Apparition"), CardType::Creature, CREATURE_TYPE(Shade), nID,
		_T("3") BLACK_MANA_TEXT, Power(2), Life(2),
		_T("1") BLACK_MANA_TEXT,
		Power(+1), Life(+1))
{
	GetCreatureKeyword()->AddFlying(FALSE);
}

//____________________________________________________________________________
//
CTheRavenManCard::CTheRavenManCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("The Raven Man"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") BLACK_MANA_TEXT, Power(2), Life(1))
	, m_nDiscardTurn(-1)
{
	// (remembers the turn a player discarded a card, without triggering; partial: only while The Raven Man is on the battlefield)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardDiscarded > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTheRavenManCard::SetDiscardContext));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of each end step, if a player discarded a card this turn, create a 1/1 black Bird creature token with
	// flying and "This token can't block."
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenNodeChanged > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, NodeId::EndStep));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTheRavenManCard::SetEndStepContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheRavenManCard::BeforeToken));
		AddAbility(cpAbility.GetPointer());
	}

	// {3}{B}, {T}: Each opponent discards a card. Activate only as a sorcery.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("3") BLACK_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Each opponent discards a card. Activates"));
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTheRavenManCard::BeforeDiscard));
	AddAbility(cpAbility.GetPointer());
}

bool CTheRavenManCard::SetDiscardContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CPlayer* pPlayer, CCard* pCard,
	CPlayer* pByPlayer) const
{
	m_nDiscardTurn = GetGame()->GetGameTurnNumber();
	return false;
}

bool CTheRavenManCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	return m_nDiscardTurn == GetGame()->GetGameTurnNumber();
}

bool CTheRavenManCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), BIRD_O_TOKEN_NAME_DMU, BIRD_O_TOKEN_ID_DMU, 1);
	return true;
}

bool CTheRavenManCard::BeforeDiscard(CAbilityAction* pAction)
{
	std::vector<CPlayer*> opponents;
	GetOpponents(GetGame(), pAction->GetController(), opponents);
	for (size_t i = 0; i < opponents.size(); ++i)
		DiscardCards(GetGame(), opponents[i], 1);
	return true;
}

//____________________________________________________________________________
//
CToxicAbominationCard::CToxicAbominationCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Toxic Abomination"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Zombie), nID,
		_T("1") BLACK_MANA_TEXT, Power(3), Life(2))
{
	// When this creature enters, you lose 2 life.
	AddEnterTrigger(this, &CToxicAbominationCard::BeforeLoseLife);
}

bool CToxicAbominationCard::BeforeLoseLife(CAbilityAction* pAction)
{
	LoseLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CTyrannicalPitlordCard::CTyrannicalPitlordCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Tyrannical Pitlord"), CardType::Creature, CREATURE_TYPE(Demon), nID,
		_T("4") BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(6), Life(6))
	, m_pChosen(NULL)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CTyrannicalPitlordCard::OnSelected))
{
	GetCreatureKeyword()->AddTrample(FALSE);

	// As this creature enters, choose another creature you control. The chosen creature gets +3/+3 and has flying. (partial: chosen
	// with an enter trigger; the bonus is removed when this creature leaves the battlefield)
	AddEnterTrigger(this, &CTyrannicalPitlordCard::BeforeChoose);

	// When this creature leaves the battlefield, sacrifice the chosen creature.
	AddLeaveTrigger(this, &CTyrannicalPitlordCard::BeforeSacrifice);
}

bool CTyrannicalPitlordCard::BeforeChoose(CAbilityAction* pAction)
{
	m_pChosen = NULL;
	if (GetZoneId() != ZoneId::Battlefield)
		return true;

	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCard = creatures.GetAt(i);
		if (pCard == this)
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Choose %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CTyrannicalPitlordCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>((CCard*)it->dwContext);
		if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield || GetZoneId() != ZoneId::Battlefield)
			continue;

		m_pChosen = pCreature;
		CPowerModifier(Power(+3), FALSE).ApplyTo(pCreature);
		CLifeModifier(Life(+3), this, PreventableType::NotPreventable, DamageType::NotDealingDamage, FALSE).ApplyTo(pCreature);
		CCreatureKeywordModifier pFlying;
		pFlying.GetModifier().SetToAdd(CreatureKeyword::Flying);
		pFlying.GetModifier().SetOneTurnOnly(FALSE);
		pFlying.ApplyTo(pCreature);
	}
}

void CTyrannicalPitlordCard::RemoveBonus()
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(m_pChosen);
	m_pChosen = NULL;
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield)
		return;
	CPowerModifier(Power(+3), FALSE).RemoveFrom(pCreature);
	CLifeModifier(Life(+3), this, PreventableType::NotPreventable, DamageType::NotDealingDamage, FALSE).RemoveFrom(pCreature);
	CCreatureKeywordModifier pFlying;
	pFlying.GetModifier().SetToAdd(CreatureKeyword::Flying);
	pFlying.GetModifier().SetOneTurnOnly(FALSE);
	pFlying.RemoveFrom(pCreature);
}

bool CTyrannicalPitlordCard::BeforeSacrifice(CAbilityAction* pAction)
{
	CCard* pChosen = m_pChosen;
	RemoveBonus();
	if (pChosen && pChosen->GetZoneId() == ZoneId::Battlefield && pChosen->GetController() == pAction->GetController())
		CMoveCardModifier(ZoneId::Battlefield, ZoneId::Graveyard, TRUE, MoveType::Sacrifice, pAction->GetController()).ApplyTo(pChosen);
	return true;
}

//____________________________________________________________________________
//
CWrithingNecromassCard::CWrithingNecromassCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Writhing Necromass"), CardType::Creature, CREATURE_TYPE2(Zombie, Giant), nID,
		_T("6") BLACK_MANA_TEXT, Power(5), Life(5))
{
	GetCardKeyword()->AddDeathtouch(FALSE);

	// This spell costs {1} less to cast for each creature card in your graveyard. (as the reductions of Throne of Eldraine)
	AddCountReductionSpells(this, m_Reductions, 6, BLACK_MANA_TEXT, 1, &CountYourCreatureCardsInGraveyard);
}

//____________________________________________________________________________
//
// Blue creatures of Dominaria United

CAcademyWallCard::CAcademyWallCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Academy Wall"), CardType::Creature, CREATURE_TYPE(Wall), nID,
		_T("2") BLUE_MANA_TEXT, Power(0), Life(5))
	, m_nTurn(-1)
{
	GetCreatureKeyword()->AddDefender(FALSE);

	// Whenever you cast an instant or sorcery spell, you may draw a card. If you do, discard a card. This ability triggers only
	// once each turn.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CAcademyWallCard::SetCastContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAcademyWallCard::BeforeLoot));
	AddAbility(cpAbility.GetPointer());
}

bool CAcademyWallCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (m_nTurn == GetGame()->GetGameTurnNumber())
		return false;
	m_nTurn = GetGame()->GetGameTurnNumber();
	return true;
}

bool CAcademyWallCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CAetherChannelerCard::CAetherChannelerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Aether Channeler"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(1))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CAetherChannelerCard::OnSelected))
{
	// When this creature enters, choose one - Create a 1/1 white Bird creature token with flying; or return another target
	// nonland permanent to its owner's hand; or draw a card. (the mode is chosen at resolution, and the permanent of the second
	// mode is chosen then too, as Knight of Autumn: partial, it isn't a target)
	AddEnterTrigger(this, &CAetherChannelerCard::BeforeChoose);
}

bool CAetherChannelerCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.strText = _T("Create a 1/1 white Bird creature token with flying");
	entries.push_back(entry);
	entry.dwContext = 2;
	entry.strText = _T("Return another nonland permanent to its owner's hand");
	entries.push_back(entry);
	entry.dwContext = 3;
	entry.strText = _T("Draw a card");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController(), 0);
	return true;
}

void CAetherChannelerCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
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
				CMoveCardModifier(ZoneId::Battlefield, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
			continue;
		}

		if (it->dwContext == 1)
			CreateTokens(GetGame(), pSelectionPlayer, BIRD_A_TOKEN_NAME_DMU, BIRD_A_TOKEN_ID_DMU, 1);
		else if (it->dwContext == 2)
		{
			CCountedCardContainer permanents;
			GetAllPermanents(GetGame(), TrueCardComparer(), permanents);
			std::vector<SelectionEntry> entries;
			for (int i = 0; i < permanents.GetSize(); ++i)
			{
				CCard* pCard = permanents.GetAt(i);
				if (pCard == this || pCard->GetCardType().IsLand())
					continue;
				SelectionEntry entry;
				entry.dwContext = (DWORD)pCard;
				entry.cpAssociatedCard = pCard;
				entry.strText.Format(_T("Return %s to its owner's hand"), pCard->GetCardName(TRUE));
				entries.push_back(entry);
			}
			if (!entries.empty())
				m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pSelectionPlayer, 1);
		}
		else if (it->dwContext == 3)
			DrawCards(GetGame(), pSelectionPlayer, 1);
	}
}

//____________________________________________________________________________
//
CBattlewingMysticCard::CBattlewingMysticCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Battlewing Mystic"), CardType::Creature, CREATURE_TYPE2(Bird, Wizard), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
	, m_Kicker(RED_MANA_TEXT)
{
	// Kicker {R}
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_Kicker);

	// When this creature enters, if it was kicked, discard your hand, then draw two cards.
	AddEnterIfTrigger(this, &CBattlewingMysticCard::SetKickedContext, &CBattlewingMysticCard::BeforeDraw);
}

bool CBattlewingMysticCard::SetKickedContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast && GetLastCastingCostConfigEntry().HasOptionalManaCost(m_Kicker);
}

bool CBattlewingMysticCard::BeforeDraw(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	DiscardCards(GetGame(), pController, pController->GetZoneById(ZoneId::Hand)->GetSize());
	DrawCards(GetGame(), pController, 2);
	return true;
}

//____________________________________________________________________________
//
CCoralColonyCard::CCoralColonyCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Coral Colony"), CardType::Creature, CREATURE_TYPE(Wall), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(4))
{
	GetCreatureKeyword()->AddDefender(FALSE);

	// {1}{U}, {T}: Target player mills X cards, where X is the number of creatures you control with defender.
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("1") BLUE_MANA_TEXT, new FalseCardComparer, TRUE));
	cpAbility->AddTapCost();
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Negative);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CCoralColonyCard::BeforeMill));
	AddAbility(cpAbility.GetPointer());
}

bool CCoralColonyCard::BeforeMill(CAbilityAction* pAction)
{
	CPlayer* pPlayer = pAction->GetAssociatedPlayer();
	if (!pPlayer)
		return false;
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	CreatureKeywordComparer defender(CreatureKeyword::Defender, false);
	int nCount = 0;
	for (int i = 0; i < creatures.GetSize(); ++i)
		if (defender(creatures.GetAt(i)))
			++nCount;
	if (nCount > 0)
		Mill(pPlayer, nCount);
	return false;
}

//____________________________________________________________________________
//
CDefilerofDreamsCard::CDefilerofDreamsCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Defiler of Dreams"), CardType::Creature, CREATURE_TYPE2(Phyrexian, Sphinx), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(3))
{
	// As an additional cost to cast blue permanent spells, you may pay 2 life. Those spells cost {U} less to cast if you paid life
	// this way. Not implemented: a cost for other cards can't be added

	// Whenever you cast a blue permanent spell, draw a card.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(NewPermanentCardComparer());
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Blue, false));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CDefilerofDreamsCard::BeforeDraw));
	AddAbility(cpAbility.GetPointer());
}

bool CDefilerofDreamsCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CDjinnoftheFountainCard::CDjinnoftheFountainCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Djinn of the Fountain"), CardType::Creature, CREATURE_TYPE(Djinn), nID,
		_T("4") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CDjinnoftheFountainCard::OnSelected))
{
	// Whenever you cast an instant or sorcery spell, choose one - This creature gets +1/+1 until end of turn; or exile this
	// creature and return it to the battlefield under its owner's control at the beginning of the next end step; or scry 1.
	// (the mode is chosen at resolution)
	AddInstantSorceryCastTrigger(this, &CDjinnoftheFountainCard::BeforeChoose);
}

bool CDjinnoftheFountainCard::BeforeChoose(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = 1;
	entry.strText = _T("This creature gets +1/+1 until end of turn");
	entries.push_back(entry);
	entry.dwContext = 2;
	entry.strText = _T("Exile this creature and return it at the beginning of the next end step");
	entries.push_back(entry);
	entry.dwContext = 3;
	entry.strText = _T("Scry 1");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController());
	return true;
}

void CDjinnoftheFountainCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (it->dwContext == 1)
		{
			if (GetZoneId() == ZoneId::Battlefield)
				PumpCreature(this, 1, 1);
		}
		else if (it->dwContext == 2)
		{
			// (as Nezahal in Rivals of Ixalan)
			if (GetZoneId() != ZoneId::Battlefield)
				continue;
			CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(this);
			if (GetZoneId() != ZoneId::Exile)
				continue;
			CMoveCardModifier* pReturn = new CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer);
			CScheduledCardModifier pSchedule = CScheduledCardModifier(GetGame(), pReturn,
				TurnNumberDelta(-1), NodeId::EndStep, false, CScheduledCardModifier::Operation::ApplyToLater);
			pSchedule.ApplyTo(this);
		}
		else if (it->dwContext == 3)
			CScryModifier(GetGame(), 1, this).ApplyTo(pSelectionPlayer);
	}
}

//____________________________________________________________________________
//
CFrostfistStriderCard::CFrostfistStriderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Frostfist Strider"), CardType::Creature, CREATURE_TYPE2(Elemental, Giant), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(4), Life(4))
	, m_Ward(this)
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// When this creature enters, tap target creature an opponent controls and put a stun counter on it.
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CFrostfistStriderCard::BeforeStun, false, Characteristic::Negative);
	pTargeting->SetIncludeNonControllerCardsOnly();
}

bool CFrostfistStriderCard::BeforeStun(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	if (!pCard->GetOrientation()->IsTapped())
		CCardOrientationModifier(TRUE).ApplyTo(pCard);
	CCardCounterModifier(STUN_COUNTER, +1).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CHaughtyDjinnCard::CHaughtyDjinnCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Haughty Djinn"), CardType::Creature, CREATURE_TYPE(Djinn), nID,
		_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(0), Life(4))
{
	// Haughty Djinn's power is equal to the number of instant and sorcery cards in your graveyard. (as Old Stickfingers, power
	// only)
	{
		counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
			::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Graveyard,
				new CardTypeComparer(CardType::Instant | CardType::Sorcery, false)));
		cpAbility->SetChangePowerOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Instant and sorcery spells you cast cost {1} less to cast.
	{
		counted_ptr<CConsLessManaEnchantment> cpAbility(
			::CreateObject<CConsLessManaEnchantment>(this, new CardTypeComparer(CardType::Instant | CardType::Sorcery, false), _T("1")));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}
}

//____________________________________________________________________________
//
CHauntingFigmentCard::CHauntingFigmentCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Haunting Figment"), CardType::Creature, CREATURE_TYPE(Illusion), nID,
		_T("1") BLUE_MANA_TEXT, Power(2), Life(1))
{
	GetCreatureKeyword()->AddVigilance(FALSE);

	// This creature can't be blocked as long as you've cast an instant or sorcery spell this turn. (unblockable until end of turn
	// when you cast one, or when it enters if you already did, with triggers without the stack)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHauntingFigmentCard::SetCastContext));
		AddAbility(cpAbility.GetPointer());
	}
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CHauntingFigmentCard::SetEnterContext));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CHauntingFigmentCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CCard* pCard) const
{
	if (GetZoneId() == ZoneId::Battlefield)
		const_cast<CHauntingFigmentCard*>(this)->GetCreatureKeyword()->AddUnblockable(TRUE);
	return false;
}

bool CHauntingFigmentCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (CastInstantOrSorceryThisTurn(GetController()))
		const_cast<CHauntingFigmentCard*>(this)->GetCreatureKeyword()->AddUnblockable(TRUE);
	return false;
}

//____________________________________________________________________________
//
CMicromancerCard::CMicromancerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Micromancer"), CardType::Creature, CREATURE_TYPE2(Human, Wizard), nID,
		_T("3") BLUE_MANA_TEXT, Power(3), Life(3))
	, m_SpellFilter(_T("an instant or sorcery card with mana value 1"), _T("instant or sorcery cards with mana value 1"),
		new AndCardComparer(new CardTypeComparer(CardType::Instant | CardType::Sorcery, false),
			new ConvertedManaCostComparer<std::equal_to<int>>(1)))
{
	// When this creature enters, you may search your library for an instant or sorcery card with mana value 1, reveal it, put it
	// into your hand, then shuffle.
	AddEnterTrigger(this, &CMicromancerCard::BeforeSearch, true);
}

bool CMicromancerCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_SpellFilter);
	return true;
}

//____________________________________________________________________________
//
CPixieIllusionistCard::CPixieIllusionistCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Pixie Illusionist"), CardType::Creature, CREATURE_TYPE2(Faerie, Wizard), nID,
		BLUE_MANA_TEXT, Power(1), Life(1))
	, m_Kicker(_T("3") GREEN_MANA_TEXT)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CPixieIllusionistCard::OnZoneChanged))
{
	// Kicker {3}{G}. If this creature was kicked, it enters with two +1/+1 counters on it. (as AEther Figment in Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_Kicker);
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// {T}: Target land you control becomes the basic land type of your choice until end of turn. Not implemented: a land can't
	// lose its land types and mana abilities
}

void CPixieIllusionistCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard == this)
		PutKickerCounters(this, pFromZone, pToZone, moveType, m_Kicker, 2);
}

//____________________________________________________________________________
//
CSoaringDrakeCard::CSoaringDrakeCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Soaring Drake"), CardType::Creature, CREATURE_TYPE(Drake), nID,
		_T("2") BLUE_MANA_TEXT, Power(2), Life(3))
{
}

//____________________________________________________________________________
//
CSphinxofClearSkiesCard::CSphinxofClearSkiesCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Sphinx of Clear Skies"), CardType::Creature, CREATURE_TYPE(Sphinx), nID,
		_T("3") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(5), Life(5))
	, m_Ward(this)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSphinxofClearSkiesCard::OnSelected))
{
	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// Domain - Whenever this creature deals combat damage to a player, reveal the top X cards of your library, where X is the
	// number of basic land types among lands you control. An opponent separates those cards into two piles. Put one pile into
	// your hand and the other into your graveyard. (the opponent selects the cards of the first pile; then you choose a pile)
	AddCombatDamagePlayerTrigger(this, &CSphinxofClearSkiesCard::BeforeReveal);
}

bool CSphinxofClearSkiesCard::BeforeReveal(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nX = CountDomain(pController);
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	if (nX > pLibrary->GetSize())
		nX = pLibrary->GetSize();
	m_Revealed.clear();
	m_Pile1.clear();
	m_Pile2.clear();
	if (nX <= 0)
		return true;

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < nX; ++i)
	{
		CCard* pCard = pLibrary->GetAt(pLibrary->GetSize() - 1 - i);
		m_Revealed.push_back(pCard);
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Put %s in the first pile"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}

	CPlayer* pOpponent = GetFirstOpponent(GetGame(), pController);
	if (!pOpponent)
		pOpponent = pController;
	m_Selection.AddSelectionRequest(entries, 0, nX, this, pOpponent, 1, (DWORD)pController);
	return true;
}

void CSphinxofClearSkiesCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	if (dwContext1 == 1)
	{
		// The opponent separated the piles: the controller chooses one
		CPlayer* pController = (CPlayer*)dwContext2;
		m_Pile1.clear();
		m_Pile2.clear();
		for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
		{
			if (it->bSelected)
				m_Pile1.push_back((CCard*)it->dwContext);
			else
				m_Pile2.push_back((CCard*)it->dwContext);
		}

		std::vector<SelectionEntry> entries;
		for (int p = 0; p < 2; ++p)
		{
			const std::vector<CCard*>& pile = p == 0 ? m_Pile1 : m_Pile2;
			CString strNames;
			for (size_t i = 0; i < pile.size(); ++i)
			{
				if (i > 0)
					strNames += _T(", ");
				strNames += pile[i]->GetCardName(TRUE);
			}
			if (pile.empty())
				strNames = _T("no cards");
			SelectionEntry entry;
			entry.dwContext = p + 1;
			entry.strText.Format(_T("Put pile %d (%s) into your hand"), p + 1, (LPCTSTR)strNames);
			entries.push_back(entry);
		}
		m_Selection.AddSelectionRequest(entries, 1, 1, this, pController, 2);
		return;
	}

	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		const std::vector<CCard*>& toHand = it->dwContext == 1 ? m_Pile1 : m_Pile2;
		const std::vector<CCard*>& toGraveyard = it->dwContext == 1 ? m_Pile2 : m_Pile1;
		for (size_t i = 0; i < toHand.size(); ++i)
			if (toHand[i]->GetZoneId() == ZoneId::Library)
				CMoveCardModifier(ZoneId::Library, ZoneId::Hand, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(toHand[i]);
		for (size_t i = 0; i < toGraveyard.size(); ++i)
			if (toGraveyard[i]->GetZoneId() == ZoneId::Library)
				CMoveCardModifier(ZoneId::Library, ZoneId::Graveyard, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(toGraveyard[i]);
	}
	m_Revealed.clear();
	m_Pile1.clear();
	m_Pile2.clear();
}

//____________________________________________________________________________
//
CTalasLookoutCard::CTalasLookoutCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Talas Lookout"), CardType::Creature, CREATURE_TYPE2(Human, Pirate), nID,
		_T("2") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(2))
{
	// When this creature dies, look at the top two cards of your library. Put one of them into your hand and the other into your
	// graveyard.
	AddDiesTrigger(this, &CTalasLookoutCard::BeforeLook);
}

bool CTalasLookoutCard::BeforeLook(CAbilityAction* pAction)
{
	// (as Ral, Izzet Viceroy in Guilds of Ravnica)
	CZoneModifier pModifier = CZoneModifier(GetGame(), ZoneId::Library, 2, CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.AddSelection(MinimumValue(1), MaximumValue(1),
		CZoneModifier::RoleType::PrimaryPlayer, CZoneModifier::RoleType::PrimaryPlayer, CCardFilter::GetFilter(_T("cards")),
		ZoneId::Hand, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top, MoveType::Others,
		CZoneModifier::RoleType::PrimaryPlayer);
	pModifier.SetReorderInformation(true, ZoneId::Graveyard, CZoneModifier::RoleType::PrimaryPlayer, CardPlacement::Top);
	pModifier.ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTidepoolTurtleCard::CTidepoolTurtleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tidepool Turtle"), CardType::Creature, CREATURE_TYPE(Turtle), nID,
		_T("3") BLUE_MANA_TEXT, Power(2), Life(5))
{
	// {2}{U}: Scry 1.
	AddSelfAbility(this, _T("2") BLUE_MANA_TEXT, _T("Scry 1. Activates"), &CTidepoolTurtleCard::BeforeScry);
}

bool CTidepoolTurtleCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CTolarianTerrorCard::CTolarianTerrorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tolarian Terror"), CardType::Creature, CREATURE_TYPE(Serpent), nID,
		_T("6") BLUE_MANA_TEXT, Power(5), Life(5))
	, m_Ward(this)
{
	// This spell costs {1} less to cast for each instant and sorcery card in your graveyard. (as the reductions of Throne of
	// Eldraine)
	AddCountReductionSpells(this, m_Reductions, 6, BLUE_MANA_TEXT, 1, &CountInstantsSorceriesInGraveyard);

	// Ward {2}
	m_Ward.SetManaCost(_T("2"));
}

//____________________________________________________________________________
//
CVodalianHexcatcherCard::CVodalianHexcatcherCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vodalian Hexcatcher"), CardType::Creature, CREATURE_TYPE2(Merfolk, Wizard), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(1))
	, m_MerfolkFilter(_T("a Merfolk"), _T("Merfolk"), new CreatureTypeComparer(CREATURE_TYPE(Merfolk), false))
{
	GetCardKeyword()->AddFlash(FALSE);

	// Other Merfolk you control get +1/+1.
	AddOtherTypeLord(this, CREATURE_TYPE(Merfolk), 1, CreatureKeyword::Null);

	// Sacrifice a Merfolk: Counter target noncreature spell unless its controller pays {1}. (as Cerulean Drake in M20, with the
	// denial cost of Mana Leak)
	counted_ptr<CActivatedAbility<CCounterSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CCounterSpell>>(this, _T(""),
			new NegateCardComparer(new CardTypeComparer(CardType::Creature, false))));
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_MerfolkFilter);
	cpAbility->SetCanBeDenied();
	cpAbility->GetDenialCost().SetManaCost(_T("1"));
	AddAbility(cpAbility.GetPointer());
}

//____________________________________________________________________________
//
CVodalianMindsingerCard::CVodalianMindsingerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vodalian Mindsinger"), CardType::Creature, CREATURE_TYPE2(Merfolk, Wizard), nID,
		_T("1") BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
	, m_KickerR(_T("1") RED_MANA_TEXT)
	, m_KickerG(_T("1") GREEN_MANA_TEXT)
	, m_cpAListener(VAR_NAME(m_cpAListener), CardMovementEventSource::Listener::EventCallback(this, &CVodalianMindsingerCard::OnZoneChanged))
	, m_pStolen(NULL)
{
	// Kicker {1}{R} and/or {1}{G}. This creature enters with two +1/+1 counters on it for each time it was kicked. (as AEther
	// Figment in Zendikar)
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerR);
	GetSpells().GetAt(0)->GetCost().AddOptionalManaCost(m_KickerG);
	GetMovedEventSource()->AddListener(m_cpAListener.GetPointer());

	// When this creature enters, gain control of target creature with power less than this creature's power for as long as you
	// control this creature. (partial: until this creature leaves the battlefield)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CVodalianMindsingerCard::BeforeControl, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().AddComparer(new LesserPowerComparer(this));
	pTargeting->SetIncludeNonControllerCardsOnly();

	AddLeaveTrigger(this, &CVodalianMindsingerCard::BeforeReturnControl);
}

void CVodalianMindsingerCard::OnZoneChanged(CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType)
{
	if (pCard != this || !pFromZone || !pToZone)
		return;
	if (pFromZone->GetZoneId() == ZoneId::Battlefield || pToZone->GetZoneId() != ZoneId::Battlefield || moveType != MoveType::Cast)
		return;
	int nKicks = (GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerR) ? 1 : 0) +
		(GetLastCastingCostConfigEntry().HasOptionalManaCost(m_KickerG) ? 1 : 0);
	if (nKicks > 0)
		AddPlusCounter(this, 2 * nKicks);
}

bool CVodalianMindsingerCard::BeforeControl(CAbilityAction* pAction)
{
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pAction->GetAssociatedCard());
	if (!pCreature || pCreature->GetZoneId() != ZoneId::Battlefield || GetZoneId() != ZoneId::Battlefield ||
		!(pCreature->GetPower() < GetPower()))
		return false;
	CGainControlModifier(GetGame(), this).ApplyTo(pCreature);
	m_pStolen = pCreature;
	return false;
}

bool CVodalianMindsingerCard::BeforeReturnControl(CAbilityAction* pAction)
{
	CCard* pStolen = m_pStolen;
	m_pStolen = NULL;
	if (pStolen && pStolen->GetZoneId() == ZoneId::Battlefield)
		CGainControlModifier(GetGame(), this, true).ApplyTo(pStolen);
	return true;
}

//____________________________________________________________________________
//
CVodaSeaScavengerCard::CVodaSeaScavengerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Voda Sea Scavenger"), CardType::Creature, CREATURE_TYPE2(Merfolk, Rogue), nID,
		_T("2") BLUE_MANA_TEXT, Power(3), Life(2))
{
	// Domain - When this creature enters, look at the top X cards of your library, where X is the number of basic land types among
	// lands you control. You may put one of those cards on top of your library. Put the rest on the bottom of your library in a
	// random order. (partial: not in a random order)
	AddEnterTrigger(this, &CVodaSeaScavengerCard::BeforeLook);
}

bool CVodaSeaScavengerCard::BeforeLook(CAbilityAction* pAction)
{
	int nX = CountDomain(pAction->GetController());
	if (nX > 0)
		LookTopToTopRestBottom(GetGame(), pAction->GetController(), nX, 0, 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CVolsheTideturnerCard::CVolsheTideturnerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Volshe Tideturner"), CardType::Creature, CREATURE_TYPE2(Merfolk, Wizard), nID,
		_T("1") BLUE_MANA_TEXT, Power(1), Life(3))
{
	// {T}: Add {U}. Spend this mana only to cast an instant or sorcery spell or a kicked spell. (partial: the mana has no
	// restriction, as Powerstone)
	AddTapManaAbility(this, BLUE_MANA_TEXT);
}

//____________________________________________________________________________
//
// Multicolored and colorless creatures of Dominaria United

#define ELEMENTAL_ZE_TOKEN_NAME_DMU	_T("Elemental (ZE)")
#define ELEMENTAL_ZE_TOKEN_ID_DMU	55254

CAronBenaliasRuinCard::CAronBenaliasRuinCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Aron, Benalia's Ruin"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Phyrexian, Human), nID,
		WHITE_MANA_TEXT WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
	, m_OtherCreatureFilter(_T("another creature"), _T("other creatures"),
		new AndCardComparer(new AnyCreatureComparer, new NegateCardComparer(new SpecificCardComparer(this))))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// {W}{B}, {T}, Sacrifice another creature: Put a +1/+1 counter on each creature you control.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, WHITE_MANA_TEXT BLACK_MANA_TEXT));
	cpAbility->AddTapCost();
	cpAbility->GetCost().AddSacrificeCardCost(1, &m_OtherCreatureFilter);
	cpAbility->SetAbilityText(_T("Put a +1/+1 counter on each creature you control. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CAronBenaliasRuinCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CAronBenaliasRuinCard::BeforeCounters(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
		AddPlusCounter(creatures.GetAt(i), 1);
	return true;
}

//____________________________________________________________________________
//
CAstorBearerofBladesCard::CAstorBearerofBladesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Astor, Bearer of Blades"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Warrior), nID,
		_T("2") RED_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
	, m_EquipmentVehicleFilter(_T("an Equipment or Vehicle card"), _T("Equipment or Vehicle cards"),
		new OrCardComparer(new CardTypeComparer(CardType::Equipment, false), new VehicleComparer))
{
	// When Astor enters, look at the top seven cards of your library. You may reveal an Equipment or Vehicle card from among them
	// and put it into your hand. Put the rest on the bottom of your library in a random order. (partial: not in a random order)
	AddEnterTrigger(this, &CAstorBearerofBladesCard::BeforeLook);

	// Equipment you control have equip {1}. Vehicles you control have crew 1. Not implemented: abilities can't be changed on
	// other cards
}

bool CAstorBearerofBladesCard::BeforeLook(CAbilityAction* pAction)
{
	LookTopToHandRestBottom(GetGame(), pAction->GetController(), 7, 0, 1, &m_EquipmentVehicleFilter);
	return true;
}

//____________________________________________________________________________
//
CAutomaticLibrarianCard::CAutomaticLibrarianCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Automatic Librarian"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("3"), Power(3), Life(2))
{
	// When this creature enters, scry 2.
	AddEnterTrigger(this, &CAutomaticLibrarianCard::BeforeScry);
}

bool CAutomaticLibrarianCard::BeforeScry(CAbilityAction* pAction)
{
	CScryModifier(GetGame(), 2, this).ApplyTo(pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CBairdArgivianRecruiterCard::CBairdArgivianRecruiterCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Baird, Argivian Recruiter"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Soldier), nID,
		RED_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(2))
{
	// At the beginning of your end step, if you control a creature with power greater than its base power, create a 1/1 white
	// Soldier creature token. (the base power is the printed power)
	AddStepTrigger(this, NodeId::EndStep, false, &CBairdArgivianRecruiterCard::SetEndStepContext, &CBairdArgivianRecruiterCard::BeforeToken);
}

bool CBairdArgivianRecruiterCard::SetEndStepContext(CTriggeredAbility<>::TriggerContextType& triggerContext, CNode* pToNode) const
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && pCreature->GetPrintedPower() < pCreature->GetPower())
			return true;
	}
	return false;
}

bool CBairdArgivianRecruiterCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SOLDIER_A_TOKEN_NAME_DMU_W, SOLDIER_A_TOKEN_ID_DMU_W, 1);
	return true;
}

//____________________________________________________________________________
//
CBalmorBattlemageCaptainCard::CBalmorBattlemageCaptainCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Balmor, Battlemage Captain"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Bird, Wizard), nID,
		BLUE_MANA_TEXT RED_MANA_TEXT, Power(1), Life(3))
{
	// Whenever you cast an instant or sorcery spell, creatures you control get +1/+0 and gain trample until end of turn.
	AddInstantSorceryCastTrigger(this, &CBalmorBattlemageCaptainCard::BeforePump);
}

bool CBalmorBattlemageCaptainCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 0, CreatureKeyword::Trample);
	return true;
}

//____________________________________________________________________________
//
CBortukBonerattleCard::CBortukBonerattleCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Bortuk Bonerattle"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Troll, Shaman), nID,
		_T("4") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(4), Life(4))
{
	// Domain - When Bortuk Bonerattle enters, if you cast it, choose target creature card in your graveyard. Return that card to
	// the battlefield if its mana value is less than or equal to the number of basic land types among lands you control.
	// Otherwise, put it into your hand.
	SetGraveyardCreatureTarget(AddEnterIfTargetTrigger(this, &CBortukBonerattleCard::SetCastContext, &CBortukBonerattleCard::BeforeReturn,
		Characteristic::Positive));
}

bool CBortukBonerattleCard::SetCastContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return moveType == MoveType::Cast;
}

bool CBortukBonerattleCard::BeforeReturn(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return false;
	CPlayer* pController = pAction->GetController();
	ZoneId toZone = pCard->GetConvertedManaCost() <= CountDomain(pController) ? ZoneId::Battlefield : ZoneId::Hand;
	CMoveCardModifier(ZoneId::Graveyard, toZone, TRUE, MoveType::Others, pController).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CElasilKorSadisticPilgrimCard::CElasilKorSadisticPilgrimCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Elas il-Kor, Sadistic Pilgrim"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE3(Phyrexian, Kor, Cleric), nID,
		WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(2), Life(2))
{
	GetCardKeyword()->AddDeathtouch(FALSE);

	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	// Whenever another creature you control enters, you gain 1 life.
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetToControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CElasilKorSadisticPilgrimCard::SetOtherContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CElasilKorSadisticPilgrimCard::BeforeGain));
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever another creature you control dies, each opponent loses 1 life.
	{
		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CElasilKorSadisticPilgrimCard::SetOtherContext));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CElasilKorSadisticPilgrimCard::BeforeDrain));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CElasilKorSadisticPilgrimCard::SetOtherContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return pCard != this;
}

bool CElasilKorSadisticPilgrimCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 1);
	return true;
}

bool CElasilKorSadisticPilgrimCard::BeforeDrain(CAbilityAction* pAction)
{
	EachOpponentLosesLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CErtaiResurrectedCard::CErtaiResurrectedCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ertai Resurrected"), CardType::Creature | CardType::Legendary, CREATURE_TYPE3(Phyrexian, Human, Wizard), nID,
		_T("2") BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(2))
{
	GetCardKeyword()->AddFlash(FALSE);

	// When Ertai Resurrected enters, choose up to one - Counter target spell, activated ability, or triggered ability. Its
	// controller draws a card; or destroy another target creature or planeswalker. Its controller draws a card. (partial: only the
	// second mode, with up to one target)
	CTargeting* pTargeting = AddEnterTargetTrigger(this, &CErtaiResurrectedCard::BeforeDestroy, false, Characteristic::Negative);
	pTargeting->GetSubjectCardFilter().RemoveAllComparers();
	pTargeting->GetSubjectCardFilter().AddComparer(NewCreatureOrPlaneswalkerComparer());
	pTargeting->GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	pTargeting->SetSubjectCount(0, 1);
}

bool CErtaiResurrectedCard::BeforeDestroy(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	CPlayer* pController = pCard->GetController();
	DestroyPermanent(pCard, pAction->GetController());
	DrawCards(GetGame(), pController, 1);
	return false;
}

//____________________________________________________________________________
//
CGarnaBloodfistofKeldCard::CGarnaBloodfistofKeldCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Garna, Bloodfist of Keld"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Berserker), nID,
		_T("1") BLACK_MANA_TEXT RED_MANA_TEXT RED_MANA_TEXT, Power(4), Life(3))
{
	// Whenever another creature you control dies, draw a card if it was attacking. Otherwise, Garna deals 1 damage to each
	// opponent. (partial: "attacking" is "attacked this turn"; whether it attacked is in nValue1)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CGarnaBloodfistofKeldCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CGarnaBloodfistofKeldCard::BeforeEffect));
	AddAbility(cpAbility.GetPointer());
}

bool CGarnaBloodfistofKeldCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard == this)
		return false;
	CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(pCard);
	triggerContext.nValue1 = (pCreature && (pCreature->IsAttacking() || pCreature->AttackedThisTurn())) ? 1 : 0;
	return true;
}

bool CGarnaBloodfistofKeldCard::BeforeEffect(CAbilityAction* pAction)
{
	if (GetTriggerValue1(pAction))
		DrawCards(GetGame(), pAction->GetController(), 1);
	else
		DamageEachOpponent(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CKingDarienXLVIIICard::CKingDarienXLVIIICard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("King Darien XLVIII"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Soldier), nID,
		_T("1") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(2), Life(3))
{
	// Other creatures you control get +1/+1.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this, new AnyCreatureComparer, Power(+1), Life(+1)));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetEnchantmentCardFilter().AddNegateComparer(new SpecificCardComparer(this));
		AddAbility(cpAbility.GetPointer());
	}

	// {3}{G}{W}: Put a +1/+1 counter on King Darien and create a 1/1 white Soldier creature token.
	AddSelfAbility(this, _T("3") GREEN_MANA_TEXT WHITE_MANA_TEXT,
		_T("Put a +1/+1 counter on King Darien and create a 1/1 white Soldier creature token. Activates"),
		&CKingDarienXLVIIICard::BeforeToken);

	// Sacrifice King Darien: Creature tokens you control gain hexproof and indestructible until end of turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddSacrificeCost();
	cpAbility->SetAbilityText(_T("Creature tokens you control gain hexproof and indestructible until end of turn. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CKingDarienXLVIIICard::BeforeProtect));
	AddAbility(cpAbility.GetPointer());
}

bool CKingDarienXLVIIICard::BeforeToken(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		AddPlusCounter(this, 1);
	CreateTokens(GetGame(), pAction->GetController(), SOLDIER_A_TOKEN_NAME_DMU_W, SOLDIER_A_TOKEN_ID_DMU_W, 1);
	return true;
}

bool CKingDarienXLVIIICard::BeforeProtect(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCard = creatures.GetAt(i);
		if (!(pCard->GetCardType() & CardType::Token).Any())
			continue;
		pCard->GetCardKeyword()->AddHexproof(TRUE);
		pCard->GetCardKeyword()->AddIndestructible(TRUE);
	}
	return true;
}

//____________________________________________________________________________
//
CLagomosHandofHatredCard::CLagomosHandofHatredCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Lagomos, Hand of Hatred"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Shaman), nID,
		_T("1") BLACK_MANA_TEXT RED_MANA_TEXT, Power(1), Life(3))
	, m_nTurn(-1)
	, m_nDeaths(0)
{
	// At the beginning of combat on your turn, create a 2/1 red Elemental creature token with trample and haste. Sacrifice it at
	// the beginning of the next end step.
	AddStepTrigger<CLagomosHandofHatredCard>(this, NodeId::BeginningOfCombatStep, false, NULL, &CLagomosHandofHatredCard::BeforeToken);

	// (counts the creatures that die this turn, from any zone, without triggering)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard, FALSE, TRUE, FALSE));
		cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
		cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CLagomosHandofHatredCard::SetDiesContext));
		AddAbility(cpAbility.GetPointer());
	}

	// {T}: Search your library for a card, put it into your hand, then shuffle. Activate only if five or more creatures died this
	// turn.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Search your library for a card and put it into your hand. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CLagomosHandofHatredCard::BeforeSearch));
	AddPlayableIf(this, cpAbility.GetPointer(), &CLagomosHandofHatredCard::CanSearch);
	AddAbility(cpAbility.GetPointer());
}

bool CLagomosHandofHatredCard::BeforeToken(CAbilityAction* pAction)
{
	CCountedCardContainer tokens;
	CTokenCreationModifier(GetGame(), ELEMENTAL_ZE_TOKEN_NAME_DMU, ELEMENTAL_ZE_TOKEN_ID_DMU, 1, FALSE, ZoneId::Battlefield, &tokens).ApplyTo(pAction->GetController());
	if (tokens.GetSize() > 0)
		CContainerEffectModifier(GetGame(), _T("End Step Sacrifice Effect"), 61058, &tokens).ApplyTo(pAction->GetController());
	return true;
}

bool CLagomosHandofHatredCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (m_nTurn != GetGame()->GetGameTurnNumber())
	{
		m_nTurn = GetGame()->GetGameTurnNumber();
		m_nDeaths = 0;
	}
	++m_nDeaths;
	return false;
}

BOOL CLagomosHandofHatredCard::CanSearch(BOOL bIncludeTricks)
{
	return m_nTurn == GetGame()->GetGameTurnNumber() && m_nDeaths >= 5;
}

bool CLagomosHandofHatredCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, CCardFilter::GetFilter(_T("cards")));
	return true;
}

//____________________________________________________________________________
//
CMeriaScholarofAntiquityCard::CMeriaScholarofAntiquityCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Meria, Scholar of Antiquity"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elf, Artificer), nID,
		_T("1") RED_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
	, m_ArtifactFilter(_T("an untapped nontoken artifact you control"), _T("untapped nontoken artifacts you control"),
		new AndCardComparer(new CardTypeComparer(CardType::Artifact, false),
			new NegateCardComparer(new CardTypeComparer(CardType::Token, false))))
{
	m_ArtifactFilter.AddNegateComparer(new TappedComparer);

	// Tap an untapped nontoken artifact you control: Add {G}. (as the emblem of Karn, Living Legacy)
	counted_ptr<CManaProductionAbility> cpAbility(
		::CreateObject<CManaProductionAbility>(this, _T(""), AbilityType::Activated, GREEN_MANA_TEXT));
	cpAbility->GetCost().AddTapCardCost(1, &m_ArtifactFilter);
	AddAbility(cpAbility.GetPointer());

	// Tap two untapped nontoken artifacts you control: Exile the top card of your library. You may play it this turn.
	// Not implemented: cards can't be played from exile
}

//____________________________________________________________________________
//
CNaelAvizoaAeronautCard::CNaelAvizoaAeronautCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Nael, Avizoa Aeronaut"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elf, Scout), nID,
		_T("2") GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(4))
{
	// Domain - Whenever Nael deals combat damage to a player, look at the top X cards of your library, where X is the number of
	// basic land types among lands you control. Put up to one of them on top of your library and the rest on the bottom in a
	// random order. Then if there are five basic land types among lands you control, draw a card. (partial: not in a random
	// order)
	AddCombatDamagePlayerTrigger(this, &CNaelAvizoaAeronautCard::BeforeLook);
}

bool CNaelAvizoaAeronautCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	int nX = CountDomain(pController);
	if (nX > 0)
		LookTopToTopRestBottom(GetGame(), pController, nX, 0, 1, CCardFilter::GetFilter(_T("cards")));
	if (nX >= 5)
		DrawCards(GetGame(), pController, 1);
	return true;
}

//____________________________________________________________________________
//
CNemataPrimevalWardenCard::CNemataPrimevalWardenCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Nemata, Primeval Warden"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Treefolk), nID,
		_T("2") BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(4))
	, m_SaprolingFilter(_T("a Saproling"), _T("Saprolings"), new CreatureTypeComparer(CREATURE_TYPE(Saproling), false))
{
	GetCreatureKeyword()->AddReach(FALSE);

	// If a creature an opponent controls would die, exile it instead. When you do, create a 1/1 green Saproling creature token.
	// Not implemented: there are no replacement effects on dying

	// {G}, Sacrifice a Saproling: Nemata gets +2/+2 until end of turn.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, GREEN_MANA_TEXT));
		cpAbility->GetCost().AddSacrificeCardCost(1, &m_SaprolingFilter);
		cpAbility->SetAbilityText(_T("Nemata gets +2/+2 until end of turn. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNemataPrimevalWardenCard::BeforePump));
		AddAbility(cpAbility.GetPointer());
	}

	// {1}{B}, Sacrifice two Saprolings: Draw a card.
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("1") BLACK_MANA_TEXT));
		cpAbility->GetCost().AddSacrificeCardCost(2, &m_SaprolingFilter);
		cpAbility->SetAbilityText(_T("Draw a card. Activates"));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CNemataPrimevalWardenCard::BeforeDraw));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CNemataPrimevalWardenCard::BeforePump(CAbilityAction* pAction)
{
	if (GetZoneId() == ZoneId::Battlefield)
		PumpCreature(this, 2, 2);
	return true;
}

bool CNemataPrimevalWardenCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CQueenAllenalofRuadachCard::CQueenAllenalofRuadachCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Queen Allenal of Ruadach"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elf, Noble), nID,
		GREEN_MANA_TEXT WHITE_MANA_TEXT WHITE_MANA_TEXT, Power(0), Life(0))
{
	// Queen Allenal of Ruadach's power and toughness are each equal to the number of creatures you control. (as Maro, with the
	// battlefield)
	counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
		::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Battlefield, new AnyCreatureComparer));
	AddAbility(cpAbility.GetPointer());

	// If one or more creature tokens would be created under your control, those tokens plus a 1/1 white Soldier creature token are
	// created instead. Not implemented: there are no replacement effects on token creation
}

//____________________________________________________________________________
//
CRadhaCoalitionWarlordCard::CRadhaCoalitionWarlordCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Radha, Coalition Warlord"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elf, Warrior), nID,
		_T("2") RED_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
{
	// Domain - Whenever Radha becomes tapped, another target creature you control gets +X/+X until end of turn, where X is the
	// number of basic land types among lands you control.
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenSelfOrientationChanged,
								 CWhenSelfOrientationChanged::EventCallback, &CWhenSelfOrientationChanged::SetTapEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTargeting().GetSubjectCardFilter().AddNegateComparer(new SpecificCardComparer(this));
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRadhaCoalitionWarlordCard::BeforePump));
	AddAbility(cpAbility.GetPointer());
}

bool CRadhaCoalitionWarlordCard::BeforePump(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	int nX = CountDomain(pAction->GetController());
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && nX > 0)
		PumpCreature(pCard, nX, nX);
	return false;
}

//____________________________________________________________________________
//
CRaffWeatherlightStalwartCard::CRaffWeatherlightStalwartCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Raff, Weatherlight Stalwart"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(1), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CRaffWeatherlightStalwartCard::OnSelected))
{
	// Whenever you cast an instant or sorcery spell, you may tap two untapped creatures you control. If you do, draw a card.
	// (the creatures are chosen at resolution)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSpellCast > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Optional);
		cpAbility->GetTrigger().SetMonitorControllerOnly(TRUE);
		cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("instant cards or sorcery cards")));
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRaffWeatherlightStalwartCard::BeforeTap));
		AddAbility(cpAbility.GetPointer());
	}

	// {3}{W}{W}: Creatures you control get +1/+1 and gain vigilance until end of turn.
	AddSelfAbility(this, _T("3") WHITE_MANA_TEXT WHITE_MANA_TEXT,
		_T("Creatures you control get +1/+1 and gain vigilance until end of turn. Activates"),
		&CRaffWeatherlightStalwartCard::BeforePump);
}

bool CRaffWeatherlightStalwartCard::BeforeTap(CAbilityAction* pAction)
{
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCard* pCard = creatures.GetAt(i);
		if (pCard->GetOrientation()->IsTapped())
			continue;
		SelectionEntry entry;
		entry.dwContext = (DWORD)pCard;
		entry.cpAssociatedCard = pCard;
		entry.strText.Format(_T("Tap %s"), pCard->GetCardName(TRUE));
		entries.push_back(entry);
	}
	if (entries.size() >= 2)
		m_Selection.AddSelectionRequest(entries, 2, 2, this, pAction->GetController());
	return true;
}

void CRaffWeatherlightStalwartCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	int nTapped = 0;
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() == ZoneId::Battlefield && !pCard->GetOrientation()->IsTapped())
		{
			CCardOrientationModifier(TRUE).ApplyTo(pCard);
			++nTapped;
		}
	}
	if (nTapped == 2)
		DrawCards(GetGame(), pSelectionPlayer, 1);
}

bool CRaffWeatherlightStalwartCard::BeforePump(CAbilityAction* pAction)
{
	PumpCreatures(GetGame(), pAction->GetController(), 1, 1, CreatureKeyword::Vigilance);
	return true;
}

//____________________________________________________________________________
//
CRatadrabikofUrborgCard::CRatadrabikofUrborgCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Ratadrabik of Urborg"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Zombie, Wizard), nID,
		_T("2") WHITE_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(3))
	, m_Ward(this)
{
	GetCreatureKeyword()->AddVigilance(FALSE);

	// Ward {2}
	m_Ward.SetManaCost(_T("2"));

	// Other Zombies you control have vigilance.
	AddOtherTypeLord(this, CREATURE_TYPE(Zombie), 0, CreatureKeyword::Vigilance);

	// Whenever another legendary creature you control dies, create a token that's a copy of that creature, except it's not
	// legendary and it's a 2/2 black Zombie in addition to its other colors and types. (the card is copied as Quasiduplicate,
	// then changed with a type modifier and a base power and toughness)
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::Battlefield, ZoneId::Graveyard));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetFromControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetFilterType(CCardFilterHelper::FilterType::Custom);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new AnyCreatureComparer);
	cpAbility->GetTrigger().GetCardFilterHelper().GetCustomFilter().AddComparer(new CardTypeComparer(CardType::Legendary, false));
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CRatadrabikofUrborgCard::SetDiesContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CRatadrabikofUrborgCard::BeforeCopy));
	AddAbility(cpAbility.GetPointer());
}

bool CRatadrabikofUrborgCard::SetDiesContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	if (pCard == this)
		return false;
	triggerContext.nValue1 = (DWORD)pCard;
	return true;
}

bool CRatadrabikofUrborgCard::BeforeCopy(CAbilityAction* pAction)
{
	CCard* pCard = (CCard*)(DWORD)GetTriggerValue1(pAction);
	if (!pCard || pCard->GetZoneId() != ZoneId::Graveyard)
		return true;

	CCountedCardContainer tokens;
	CCardCopyModifier(GetGame(), this, NULL, NULL, &tokens).ApplyTo(pCard);
	for (int i = 0; i < tokens.GetSize(); ++i)
	{
		CCreatureCard* pToken = dynamic_cast<CCreatureCard*>(tokens.GetAt(i));
		if (!pToken || pToken->GetZoneId() != ZoneId::Battlefield)
			continue;
		CCardTypeModifier(CardType::Black, FALSE, CardType::Legendary).ApplyTo(pToken);
		if (!CreatureTypeComparer(CREATURE_TYPE(Zombie), false)(pToken))
			CCreatureTypeModifier(SingleCreatureType::Zombie).ApplyTo(pToken);
		SetBasePowerToughness(pToken, 2, 2, FALSE);
	}
	return true;
}

//____________________________________________________________________________
//
CRonaSheoldredsFaithfulCard::CRonaSheoldredsFaithfulCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rona, Sheoldred's Faithful"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		_T("1") BLUE_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT, Power(3), Life(4))
{
	// Whenever you cast an instant or sorcery spell, each opponent loses 1 life.
	AddInstantSorceryCastTrigger(this, &CRonaSheoldredsFaithfulCard::BeforeDrain);

	// You may cast this card from your graveyard by discarding two cards in addition to paying its other costs. (a second spell
	// castable only from the graveyard, as Oathsworn Vampire)
	counted_ptr<CSpell> cpSpell(
		::CreateObject<CSpell>(this, GetSpells().GetAt(0)->GetAbilityType(), _T("1") BLUE_MANA_TEXT BLACK_MANA_TEXT BLACK_MANA_TEXT, TRUE));
	cpSpell->SetGraveyardOnly();
	cpSpell->SetMainSpell(FALSE);
	cpSpell->GetCost().AddDiscardCardCost(2, CCardFilter::GetFilter(_T("cards")));
	cpSpell->SetAbilityText(_T("Casts from your graveyard"));
	AddSpell(cpSpell.GetPointer());
}

bool CRonaSheoldredsFaithfulCard::BeforeDrain(CAbilityAction* pAction)
{
	EachOpponentLosesLife(this, pAction->GetController(), 1);
	return true;
}

//____________________________________________________________________________
//
CRulikMonsWarrenChiefCard::CRulikMonsWarrenChiefCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Rulik Mons, Warren Chief"), CardType::Creature | CardType::Legendary, CREATURE_TYPE(Goblin), nID,
		_T("1") RED_MANA_TEXT GREEN_MANA_TEXT GREEN_MANA_TEXT, Power(3), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CRulikMonsWarrenChiefCard::OnSelected))
{
	// Menace
	GetCreatureKeyword()->AddCantBeBlockedByOne(FALSE);

	// Whenever Rulik Mons attacks, look at the top card of your library. If it's a land card, you may put it onto the battlefield
	// tapped. If you didn't put a card onto the battlefield this way, create a 1/1 red Goblin creature token.
	AddSelfAttackTrigger(this, &CRulikMonsWarrenChiefCard::BeforeLook);
}

bool CRulikMonsWarrenChiefCard::BeforeLook(CAbilityAction* pAction)
{
	CPlayer* pController = pAction->GetController();
	CZone* pLibrary = pController->GetZoneById(ZoneId::Library);
	CCard* pTop = pLibrary->GetSize() > 0 ? pLibrary->GetAt(pLibrary->GetSize() - 1) : NULL;
	if (!pTop || !pTop->GetCardType().IsLand())
	{
		CreateTokens(GetGame(), pController, GOBLIN_C_TOKEN_NAME_DMU, GOBLIN_C_TOKEN_ID_DMU, 1);
		return true;
	}

	std::vector<SelectionEntry> entries;
	SelectionEntry entry;
	entry.dwContext = (DWORD)pTop;
	entry.cpAssociatedCard = pTop;
	entry.strText.Format(_T("Put %s onto the battlefield tapped"), pTop->GetCardName(TRUE));
	entries.push_back(entry);
	entry.dwContext = 0;
	entry.cpAssociatedCard = NULL;
	entry.strText = _T("Create a 1/1 red Goblin creature token");
	entries.push_back(entry);
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pController);
	return true;
}

void CRulikMonsWarrenChiefCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pLand = (CCard*)it->dwContext;
		if (pLand && pLand->GetZoneId() == ZoneId::Library)
		{
			CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Library, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer);
			pModifier.SetTapped(TRUE);
			pModifier.ApplyTo(pLand);
		}
		if (!pLand || pLand->GetZoneId() != ZoneId::Battlefield)
			CreateTokens(GetGame(), pSelectionPlayer, GOBLIN_C_TOKEN_NAME_DMU, GOBLIN_C_TOKEN_ID_DMU, 1);
	}
}

//____________________________________________________________________________
//
CSalvagedManaworkerCard::CSalvagedManaworkerCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Salvaged Manaworker"), CardType::_ArtifactCreature, CREATURE_TYPE(Construct), nID,
		_T("2"), Power(1), Life(3))
{
	// {1}: Add one mana of any color. Activate only once each turn. (one ability per color; partial: each one once per turn)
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
CShieldWallSentinelCard::CShieldWallSentinelCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Shield-Wall Sentinel"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("4"), Power(1), Life(3))
	, m_DefenderFilter(_T("a creature card with defender"), _T("creature cards with defender"),
		new AndCardComparer(new CardTypeComparer(CardType::Creature, false), new CreatureKeywordComparer(CreatureKeyword::Defender, false)))
{
	GetCreatureKeyword()->AddDefender(FALSE);

	// When this creature enters, you may search your library for a creature card with defender, reveal it, put it into your hand,
	// then shuffle.
	AddEnterTrigger(this, &CShieldWallSentinelCard::BeforeSearch, true);
}

bool CShieldWallSentinelCard::BeforeSearch(CAbilityAction* pAction)
{
	SearchToHand(GetGame(), pAction->GetController(), 1, &m_DefenderFilter);
	return true;
}

//____________________________________________________________________________
//
CSolKanartheTaintedCard::CSolKanartheTaintedCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Sol'Kanar the Tainted"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Elemental, Demon), nID,
		_T("2") BLUE_MANA_TEXT BLACK_MANA_TEXT RED_MANA_TEXT, Power(5), Life(5))
	, m_nChosenModes(0)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSolKanartheTaintedCard::OnSelected))
{
	// (forgets the chosen modes when it enters, without the stack)
	{
		typedef
			TTriggeredAbility< CTriggeredAbility<>, CWhenSelfInplay,
							   CWhenSelfInplay::EventCallback, &CWhenSelfInplay::SetEnterEventCallback > TriggeredAbility;

		counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
		cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
		cpAbility->SetSkipStack(TRUE);
		cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CSolKanartheTaintedCard::SetEnterContext));
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your end step, choose one that hasn't been chosen - Draw a card; or each opponent loses 2 life and you
	// gain 2 life; or Sol'Kanar deals 3 damage to up to one other target creature or planeswalker; or exile Sol'Kanar, then return
	// it to the battlefield under an opponent's control. (the mode is chosen at resolution, and the creature or planeswalker of the
	// third mode is chosen then too: partial, it isn't a target; the last mode gives control of Sol'Kanar to the opponent)
	AddStepTrigger<CSolKanartheTaintedCard>(this, NodeId::EndStep, false, NULL, &CSolKanartheTaintedCard::BeforeChoose);
}

bool CSolKanartheTaintedCard::SetEnterContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	m_nChosenModes = 0;
	return false;
}

bool CSolKanartheTaintedCard::BeforeChoose(CAbilityAction* pAction)
{
	LPCTSTR texts[] = {
		_T("Draw a card"),
		_T("Each opponent loses 2 life and you gain 2 life"),
		_T("Sol'Kanar deals 3 damage to up to one other creature or planeswalker"),
		_T("Exile Sol'Kanar, then return it to the battlefield under an opponent's control") };

	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 4; ++i)
	{
		if (m_nChosenModes & (1 << i))
			continue;
		SelectionEntry entry;
		entry.dwContext = i + 1;
		entry.strText = texts[i];
		entries.push_back(entry);
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 1, 1, NULL, pAction->GetController(), 0);
	return true;
}

void CSolKanartheTaintedCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;

		if (dwContext1 == 1)
		{
			// The creature or planeswalker of the third mode
			DealDamageToCreatureOrPlaneswalker(this, (CCard*)it->dwContext, 3);
			continue;
		}

		int nMode = (int)it->dwContext;
		m_nChosenModes |= 1 << (nMode - 1);
		if (nMode == 1)
			DrawCards(GetGame(), pSelectionPlayer, 1);
		else if (nMode == 2)
		{
			EachOpponentLosesLife(this, pSelectionPlayer, 2);
			GainLife(this, pSelectionPlayer, 2);
		}
		else if (nMode == 3)
		{
			CCountedCardContainer cards;
			GetCreaturesAndPlaneswalkers(GetGame(), cards);
			std::vector<SelectionEntry> entries;
			for (int i = 0; i < cards.GetSize(); ++i)
			{
				CCard* pCard = cards.GetAt(i);
				if (pCard == this)
					continue;
				SelectionEntry entry;
				entry.dwContext = (DWORD)pCard;
				entry.cpAssociatedCard = pCard;
				entry.strText.Format(_T("Deal 3 damage to %s"), pCard->GetCardName(TRUE));
				entries.push_back(entry);
			}
			if (!entries.empty())
				m_Selection.AddSelectionRequest(entries, 0, 1, NULL, pSelectionPlayer, 1);
		}
		else if (nMode == 4)
		{
			CPlayer* pOpponent = GetFirstOpponent(GetGame(), pSelectionPlayer);
			if (pOpponent && GetZoneId() == ZoneId::Battlefield)
				CTransferControlModifier(GetGame(), this, this).ApplyTo(pOpponent);
		}
	}
}

//____________________________________________________________________________
//
CSoulofWindgraceCard::CSoulofWindgraceCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Soul of Windgrace"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Cat, Avatar), nID,
		_T("1") BLACK_MANA_TEXT RED_MANA_TEXT GREEN_MANA_TEXT, Power(5), Life(4))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CSoulofWindgraceCard::OnSelected))
{
	// Whenever Soul of Windgrace enters or attacks, you may put a land card from a graveyard onto the battlefield tapped under your
	// control.
	AddEnterTrigger(this, &CSoulofWindgraceCard::BeforeLand, true);
	AddSelfAttackTrigger(this, &CSoulofWindgraceCard::BeforeLand, true);

	// {G}, Discard a land card: You gain 3 life.
	// {1}{R}, Discard a land card: Draw a card.
	// {2}{B}, Discard a land card: Soul of Windgrace gains indestructible until end of turn. Tap it.
	LPCTSTR costs[] = { GREEN_MANA_TEXT, _T("1") RED_MANA_TEXT, _T("2") BLACK_MANA_TEXT };
	LPCTSTR texts[] = { _T("You gain 3 life. Activates"), _T("Draw a card. Activates"),
		_T("Soul of Windgrace gains indestructible until end of turn. Tap it. Activates") };
	bool (CSoulofWindgraceCard::*callbacks[])(CAbilityAction*) = { &CSoulofWindgraceCard::BeforeGain, &CSoulofWindgraceCard::BeforeDraw,
		&CSoulofWindgraceCard::BeforeIndestructible };
	for (int i = 0; i < 3; ++i)
	{
		counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
			::CreateObject<CActivatedAbility<CGenericSpell>>(this, costs[i]));
		cpAbility->GetCost().AddDiscardCardCost(1, CCardFilter::GetFilter(_T("lands")));
		cpAbility->SetAbilityText(texts[i]);
		cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, callbacks[i]));
		AddAbility(cpAbility.GetPointer());
	}
}

bool CSoulofWindgraceCard::BeforeLand(CAbilityAction* pAction)
{
	std::vector<SelectionEntry> entries;
	for (int ip = 0; ip < GetGame()->GetPlayerCount(); ++ip)
	{
		CZone* pGraveyard = GetGame()->GetPlayer(ip)->GetZoneById(ZoneId::Graveyard);
		for (int i = 0; i < pGraveyard->GetSize(); ++i)
		{
			CCard* pCard = pGraveyard->GetAt(i);
			if (!pCard->GetCardType().IsLand())
				continue;
			SelectionEntry entry;
			entry.dwContext = (DWORD)pCard;
			entry.cpAssociatedCard = pCard;
			entry.strText.Format(_T("Put %s onto the battlefield tapped"), pCard->GetCardName(TRUE));
			entries.push_back(entry);
		}
	}
	if (!entries.empty())
		m_Selection.AddSelectionRequest(entries, 0, 1, this, pAction->GetController());
	return true;
}

void CSoulofWindgraceCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() != ZoneId::Graveyard)
			continue;
		// (under your control, as Zareth San in Zendikar Rising)
		CMoveCardModifier pModifier = CMoveCardModifier(ZoneId::Graveyard, ZoneId::Battlefield, FALSE, MoveType::Others, pSelectionPlayer);
		pModifier.SetToPlayer(pSelectionPlayer);
		pModifier.SetTapped(TRUE);
		pModifier.ApplyTo(pCard);
	}
}

bool CSoulofWindgraceCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 3);
	return true;
}

bool CSoulofWindgraceCard::BeforeDraw(CAbilityAction* pAction)
{
	DrawCards(GetGame(), pAction->GetController(), 1);
	return true;
}

bool CSoulofWindgraceCard::BeforeIndestructible(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	GetCardKeyword()->AddIndestructible(TRUE);
	if (!GetOrientation()->IsTapped())
		CCardOrientationModifier(TRUE).ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CStennParanoidPartisanCard::CStennParanoidPartisanCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Stenn, Paranoid Partisan"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT, Power(2), Life(2))
	, m_nChosenType(0)
	, m_pReduction(NULL)
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CStennParanoidPartisanCard::OnSelected))
{
	// As Stenn enters, choose a card type other than creature or land. (partial: chosen with an enter trigger)
	AddEnterTrigger(this, &CStennParanoidPartisanCard::BeforeChoose);

	// Spells you cast of the chosen type cost {1} less to cast. (restarted when the type is chosen, as the Commander module)
	{
		counted_ptr<CConsLessManaEnchantment> cpAbility(
			::CreateObject<CConsLessManaEnchantment>(this, new DmuChosenTypeComparer(&m_nChosenType), _T("1")));
		cpAbility->SetAffectControllerCardsOnly();
		m_pReduction = cpAbility.GetPointer();
		AddAbility(cpAbility.GetPointer());
	}

	// {1}{W}{U}: Exile Stenn. Return it to the battlefield under its owner's control at the beginning of the next end step.
	AddSelfAbility(this, _T("1") WHITE_MANA_TEXT BLUE_MANA_TEXT,
		_T("Exile Stenn. Return it to the battlefield at the beginning of the next end step. Activates"),
		&CStennParanoidPartisanCard::BeforeFlicker);
}

bool CStennParanoidPartisanCard::BeforeChoose(CAbilityAction* pAction)
{
	m_nChosenType = 0;
	LPCTSTR types[] = { _T("artifact"), _T("enchantment"), _T("instant"), _T("sorcery"), _T("planeswalker") };
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < 5; ++i)
	{
		SelectionEntry entry;
		entry.dwContext = i + 1;
		entry.strText.Format(_T("Choose %s"), types[i]);
		entries.push_back(entry);
	}
	m_Selection.AddSelectionRequest(entries, 1, 1, this, pAction->GetController());
	return true;
}

void CStennParanoidPartisanCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		m_nChosenType = (int)it->dwContext;
		if (m_pReduction && GetZoneId() == ZoneId::Battlefield)
		{
			m_pReduction->EndEnchantment();
			m_pReduction->StartEnchantment();
		}
	}
}

bool CStennParanoidPartisanCard::BeforeFlicker(CAbilityAction* pAction)
{
	// (as Nezahal in Rivals of Ixalan)
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	CPlayer* pController = pAction->GetController();
	CMoveCardModifier(ZoneId::Battlefield, ZoneId::Exile, TRUE, MoveType::Others, pController).ApplyTo(this);
	if (GetZoneId() != ZoneId::Exile)
		return true;
	CMoveCardModifier* pReturn = new CMoveCardModifier(ZoneId::Exile, ZoneId::Battlefield, TRUE, MoveType::Others, pController);
	CScheduledCardModifier pSchedule = CScheduledCardModifier(GetGame(), pReturn,
		TurnNumberDelta(-1), NodeId::EndStep, false, CScheduledCardModifier::Operation::ApplyToLater);
	pSchedule.ApplyTo(this);
	return true;
}

//____________________________________________________________________________
//
CTatyovaStewardofTidesCard::CTatyovaStewardofTidesCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tatyova, Steward of Tides"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Merfolk, Druid), nID,
		GREEN_MANA_TEXT GREEN_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(3))
{
	// Land creatures you control have flying.
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::_Land, false)),
				Power(+0), Life(+0), CreatureKeyword::Flying));
		cpAbility->SetAffectControllerCardsOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// Whenever a land you control enters, if you control seven or more lands, up to one target land you control becomes a 3/3
	// Elemental creature with haste. It's still a land. (an IsAlsoA for good, as Llanowar Loamspeaker)
	typedef
		TTriggeredTargetAbility< CTriggeredAbility<>, CWhenCardMoved > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this, ZoneId::_AllZones, ZoneId::Battlefield));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->GetTrigger().SetToControllerOnly(TRUE);
	cpAbility->GetTrigger().GetCardFilterHelper().SetPredefinedFilter(CCardFilter::GetFilter(_T("lands")));
	cpAbility->GetTargeting().GetSubjectCardFilter().AddComparer(new CardTypeComparer(CardType::_Land, false));
	cpAbility->GetTargeting().SetIncludeControllerCardsOnly();
	cpAbility->GetTargeting().SetSubjectCount(0, 1);
	cpAbility->GetTargeting().SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetContextFunction(TriggeredAbility::ContextFunction(this, &CTatyovaStewardofTidesCard::SetLandContext));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CTatyovaStewardofTidesCard::BeforeAnimate));
	AddAbility(cpAbility.GetPointer());
}

bool CTatyovaStewardofTidesCard::SetLandContext(CTriggeredAbility<>::TriggerContextType& triggerContext,
	CCard* pCard, CZone* pFromZone, CZone* pToZone, CPlayer* pByPlayer, MoveType moveType) const
{
	return CCardFilter::GetFilter(_T("lands"))->CountIncluded(GetController()->GetZoneById(ZoneId::Battlefield)->GetCardContainer()) >= 7;
}

bool CTatyovaStewardofTidesCard::BeforeAnimate(CAbilityAction* pAction)
{
	CCard* pCard = pAction->GetAssociatedCard();
	if (pCard && pCard->GetZoneId() == ZoneId::Battlefield && !pCard->GetIsAlsoA())
		CCardIsAlsoAModifier(ELEMENTAL_AO_TOKEN_NAME_DMU, ELEMENTAL_AO_TOKEN_ID_DMU, pAction->GetController()).ApplyTo(pCard);
	return false;
}

//____________________________________________________________________________
//
CToriDAvenantFuryRiderCard::CToriDAvenantFuryRiderCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Tori D'Avenant, Fury Rider"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Knight), nID,
		_T("1") RED_MANA_TEXT RED_MANA_TEXT WHITE_MANA_TEXT, Power(3), Life(3))
{
	GetCreatureKeyword()->AddVigilance(FALSE);
	GetCreatureKeyword()->AddTrample(FALSE);

	// Whenever Tori D'Avenant attacks, all other attacking creatures you control get +1/+1 until end of turn. Other red attacking
	// creatures you control gain trample until end of turn. Untap each other white attacking creature you control.
	AddSelfAttackTrigger(this, &CToriDAvenantFuryRiderCard::BeforePump);
}

bool CToriDAvenantFuryRiderCard::BeforePump(CAbilityAction* pAction)
{
	CCountedCardContainer attackers;
	GetYourAttackers(pAction->GetController(), attackers);
	for (int i = 0; i < attackers.GetSize(); ++i)
	{
		CCard* pCard = attackers.GetAt(i);
		if (pCard == this)
			continue;
		BOOL bRed = (pCard->GetCardType() & CardType::Red).Any();
		PumpCreature(pCard, 1, 1, bRed ? CreatureKeyword::Trample : CreatureKeyword::Null);
		if ((pCard->GetCardType() & CardType::White).Any() && pCard->GetOrientation()->IsTapped())
			CCardOrientationModifier(FALSE).ApplyTo(pCard);
	}
	return true;
}

//____________________________________________________________________________
//
CTuraKennerudSkyknightCard::CTuraKennerudSkyknightCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Tura Kennerud, Skyknight"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Knight), nID,
		_T("2") WHITE_MANA_TEXT BLUE_MANA_TEXT BLUE_MANA_TEXT, Power(3), Life(3))
{
	// Whenever you cast an instant or sorcery spell, create a 1/1 white Soldier creature token.
	AddInstantSorceryCastTrigger(this, &CTuraKennerudSkyknightCard::BeforeToken);
}

bool CTuraKennerudSkyknightCard::BeforeToken(CAbilityAction* pAction)
{
	CreateTokens(GetGame(), pAction->GetController(), SOLDIER_A_TOKEN_NAME_DMU_W, SOLDIER_A_TOKEN_ID_DMU_W, 1);
	return true;
}

//____________________________________________________________________________
//
CUurgSpawnofTurgCard::CUurgSpawnofTurgCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Uurg, Spawn of Turg"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Frog, Beast), nID,
		BLACK_MANA_TEXT BLACK_MANA_TEXT GREEN_MANA_TEXT, Power(0), Life(5))
{
	// Uurg's power is equal to the number of land cards in your graveyard. (as Old Stickfingers, power only)
	{
		counted_ptr<CTriggeredChgPwrTghWhenCardPlayedAbility> cpAbility(
			::CreateObject<CTriggeredChgPwrTghWhenCardPlayedAbility>(this, ZoneId::Graveyard, new CardTypeComparer(CardType::_Land, false)));
		cpAbility->SetChangePowerOnly();
		AddAbility(cpAbility.GetPointer());
	}

	// At the beginning of your upkeep, surveil 1.
	AddStepTrigger<CUurgSpawnofTurgCard>(this, NodeId::UpkeepStep, false, NULL, &CUurgSpawnofTurgCard::BeforeSurveil);

	// {B}{G}, Sacrifice a land: You gain 2 life.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, BLACK_MANA_TEXT GREEN_MANA_TEXT));
	cpAbility->GetCost().AddSacrificeCardCost(1, CCardFilter::GetFilter(_T("lands")));
	cpAbility->SetAbilityText(_T("You gain 2 life. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CUurgSpawnofTurgCard::BeforeGain));
	AddAbility(cpAbility.GetPointer());
}

bool CUurgSpawnofTurgCard::BeforeSurveil(CAbilityAction* pAction)
{
	CSurveilModifier(GetGame(), 1, this).ApplyTo(pAction->GetController());
	return true;
}

bool CUurgSpawnofTurgCard::BeforeGain(CAbilityAction* pAction)
{
	GainLife(this, pAction->GetController(), 2);
	return true;
}

//____________________________________________________________________________
//
CVoharVodalianDesecratorCard::CVoharVodalianDesecratorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Vohar, Vodalian Desecrator"), CardType::Creature | CardType::Legendary,
		CREATURE_TYPE3(Phyrexian, Merfolk, Wizard), nID,
		BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(1), Life(2))
{
	// {T}: Draw a card, then discard a card. If you discarded an instant or sorcery card this way, each opponent loses 1 life and
	// you gain 1 life. (partial: without the drain)
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Draw a card, then discard a card. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CVoharVodalianDesecratorCard::BeforeLoot));
	AddAbility(cpAbility.GetPointer());

	// {2}, Sacrifice Vohar: You may cast target instant or sorcery card from your graveyard this turn. ... Not implemented: cards of
	// other kinds can't be cast from the graveyard
}

bool CVoharVodalianDesecratorCard::BeforeLoot(CAbilityAction* pAction)
{
	Loot(GetGame(), pAction->GetController());
	return true;
}

//____________________________________________________________________________
//
CWalkingBulwarkCard::CWalkingBulwarkCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Walking Bulwark"), CardType::_ArtifactCreature, CREATURE_TYPE(Golem), nID,
		_T("1"), Power(0), Life(3))
{
	GetCreatureKeyword()->AddDefender(FALSE);

	// {2}: Until end of turn, target creature with defender gains haste, can attack as though it didn't have defender, and assigns
	// combat damage equal to its toughness rather than its power. Activate only as a sorcery. (partial: without the toughness
	// damage)
	counted_ptr<CActivatedAbility<CTargetSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CTargetSpell>>(this, _T("2"),
			new CreatureKeywordComparer(CreatureKeyword::Defender, false), FALSE));
	cpAbility->GetTargeting()->SetDefaultCharacteristic(Characteristic::Positive);
	cpAbility->SetAbilityType((cpAbility->GetAbilityType() & ~AbilityType::Activated) | AbilityType::AsSorcery);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CWalkingBulwarkCard::BeforeAttack));
	AddAbility(cpAbility.GetPointer());
}

bool CWalkingBulwarkCard::BeforeAttack(CAbilityAction* pAction)
{
	CCard* pCard = GetFirstCardTarget(pAction);
	if (!pCard || pCard->GetZoneId() != ZoneId::Battlefield)
		return false;
	PumpCreature(pCard, 0, 0, CreatureKeyword::Haste);
	PumpCreature(pCard, 0, 0, CreatureKeyword::DefenderMayAttack);
	return false;
}

//____________________________________________________________________________
//
CZarOjanenScionofEfravaCard::CZarOjanenScionofEfravaCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Zar Ojanen, Scion of Efrava"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Cat, Warrior), nID,
		_T("3") GREEN_MANA_TEXT WHITE_MANA_TEXT, Power(4), Life(4))
{
	// Domain - Whenever Zar Ojanen becomes tapped, put a +1/+1 counter on each creature you control with toughness less than the
	// number of basic land types among lands you control.
	typedef
		TTriggeredAbility< CTriggeredAbility<>, CWhenSelfOrientationChanged,
						   CWhenSelfOrientationChanged::EventCallback, &CWhenSelfOrientationChanged::SetTapEventCallback > TriggeredAbility;

	counted_ptr<TriggeredAbility> cpAbility(::CreateObject<TriggeredAbility>(this));
	cpAbility->SetOptionalType(TriggeredAbility::OptionalType::Required);
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CZarOjanenScionofEfravaCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CZarOjanenScionofEfravaCard::BeforeCounters(CAbilityAction* pAction)
{
	int nDomain = CountDomain(pAction->GetController());
	CCountedCardContainer creatures;
	GetCreatures(GetGame(), pAction->GetController(), TRUE, creatures);
	for (int i = 0; i < creatures.GetSize(); ++i)
	{
		CCreatureCard* pCreature = dynamic_cast<CCreatureCard*>(creatures.GetAt(i));
		if (pCreature && GET_INTEGER(pCreature->GetToughness()) < nDomain)
			AddPlusCounter(pCreature, 1);
	}
	return true;
}

//____________________________________________________________________________
//
CZurEternalSchemerCard::CZurEternalSchemerCard(CGame* pGame, UINT nID)
	: CFlyingCreatureCard(pGame, _T("Zur, Eternal Schemer"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Wizard), nID,
		WHITE_MANA_TEXT BLUE_MANA_TEXT BLACK_MANA_TEXT, Power(1), Life(4))
{
	// Enchantment creatures you control have deathtouch, lifelink, and hexproof. (one static ability per keyword)
	CardKeyword keywords[] = { CardKeyword::Deathtouch, CardKeyword::Lifelink, CardKeyword::Hexproof };
	for (int i = 0; i < 3; ++i)
	{
		counted_ptr<CPwrTghAttrEnchantment> cpAbility(
			::CreateObject<CPwrTghAttrEnchantment>(this,
				new AndCardComparer(new AnyCreatureComparer, new CardTypeComparer(CardType::_Enchantment, false)),
				Power(+0), Life(+0)));
		cpAbility->SetAffectControllerCardsOnly();
		cpAbility->GetCardKeywordMod().GetModifier().SetToAdd(keywords[i]);
		AddAbility(cpAbility.GetPointer());
	}

	// {1}{W}: Target non-Aura enchantment you control becomes a creature in addition to its other types and has base power and base
	// toughness each equal to its mana value. Not implemented: an enchantment can't become a creature with its own power
}

//____________________________________________________________________________
//
CJhoiraAgelessInnovatorCard::CJhoiraAgelessInnovatorCard(CGame* pGame, UINT nID)
	: CCreatureCard(pGame, _T("Jhoira, Ageless Innovator"), CardType::Creature | CardType::Legendary, CREATURE_TYPE2(Human, Artificer), nID,
		BLUE_MANA_TEXT RED_MANA_TEXT, Power(2), Life(3))
	, m_Selection(pGame, CSelectionSupport::SelectionCallback(this, &CJhoiraAgelessInnovatorCard::OnSelected))
{
	// {T}: Put two ingenuity counters on Jhoira, then you may put an artifact card with mana value X or less from your hand onto
	// the battlefield, where X is the number of ingenuity counters on Jhoira.
	counted_ptr<CActivatedAbility<CGenericSpell>> cpAbility(
		::CreateObject<CActivatedAbility<CGenericSpell>>(this, _T("")));
	cpAbility->AddTapCost();
	cpAbility->SetAbilityText(_T("Put two ingenuity counters on Jhoira, then you may put an artifact card from your hand onto the battlefield. Activates"));
	cpAbility->SetResolutionStartedCallback(CAbility::ResolutionStartedCallback(this, &CJhoiraAgelessInnovatorCard::BeforeCounters));
	AddAbility(cpAbility.GetPointer());
}

bool CJhoiraAgelessInnovatorCard::BeforeCounters(CAbilityAction* pAction)
{
	if (GetZoneId() != ZoneId::Battlefield)
		return true;
	CCardCounterModifier(_T("ingenuity counter"), +2).ApplyTo(this);
	int nX = CountCounters(this, _T("ingenuity counter"));

	CPlayer* pController = pAction->GetController();
	CZone* pHand = pController->GetZoneById(ZoneId::Hand);
	std::vector<SelectionEntry> entries;
	for (int i = 0; i < pHand->GetSize(); ++i)
	{
		CCard* pCard = pHand->GetAt(i);
		if (!pCard->GetCardType().IsArtifact() || pCard->GetConvertedManaCost() > nX)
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

void CJhoiraAgelessInnovatorCard::OnSelected(const std::vector<SelectionEntry>& selection, int nSelectedCount, CPlayer* pSelectionPlayer,
	DWORD dwContext1, DWORD dwContext2, DWORD dwContext3, DWORD dwContext4, DWORD dwContext5)
{
	for (std::vector<SelectionEntry>::const_iterator it = selection.begin(); it != selection.end(); ++it)
	{
		if (!it->bSelected)
			continue;
		CCard* pCard = (CCard*)it->dwContext;
		if (pCard->GetZoneId() == ZoneId::Hand)
			CMoveCardModifier(ZoneId::Hand, ZoneId::Battlefield, TRUE, MoveType::Others, pSelectionPlayer).ApplyTo(pCard);
	}
}

//____________________________________________________________________________
//
